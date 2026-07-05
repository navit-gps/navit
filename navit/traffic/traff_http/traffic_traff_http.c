/**
 * Navit, a modular navigation system.
 * Copyright (C) 2005-2021 Navit Team
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the
 * Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA  02110-1301, USA.
 */

/**
 * @file traffic_traff_http.c
 *
 * @brief The TraFF plugin for HTTP
 *
 * This plugin receives TraFF feeds from a TraFF HTTP server, either on the local device or on a
 * remote system.
 *
 * Not yet handled: TraFF {@code replaces} (update) semantics, so updated messages are stored as
 * new messages while the old ones expire; the server-issued response timeout is parsed but not
 * acted upon.
 */

#include "attr.h"
#include "callback.h"
#include "config.h"
#include "coord.h"
#include "debug.h"
#include "event.h"
#include "map.h"
#include "navigation.h"
#include "navit.h"
#include "plugin.h"
#include "route.h"
#include "route_protected.h"
#include "thread.h"
#include "traffic.h"
#include "transform.h"
#include "util.h"
#include "vehicle.h"
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _POSIX_C_SOURCE
#    include <sys/types.h>
#endif

/**
 * @brief Default poll interval, in msec.
 *
 * Unless `attr_interval` is set, this interval will be used. 600000 msec = 10 minutes.
 */
#define DEFAULT_INTERVAL 600000

/** Minimum poll interval, in msec. Prevents a misconfigured source from polling in a tight loop. */
#define MIN_INTERVAL 1000

/**
 * @brief Minimum area around the current position for which to retrieve traffic updates.
 *
 * 100000 is equivalent to around 50 km on each side of the current position. The actual subscription area
 * can be larger, allowing for a subscription area to be kept over multiple position updates.
 *
 * The actual subscription area around the current location is stored in
 * {@link struct traffic_priv::position_rect} and updated in
 * {@link traffic_traff_http_position_callback(struct traffic_priv *, struct navit *, struct vehicle *)}.
 */
#define POSITION_RECT_SIZE 100000

/** Name for the worker thread */
#define TRAFF_HTTP_WORKER_THREAD_NAME "traff_http"

/** How often the worker thread re-checks for shutdown while waiting for the next poll due, in msec */
#define EXIT_RECHECK_INTERVAL 1000

/** Delay before dispatching a traffic feed to the main loop, in msec */
#define FEED_DISPATCH_DELAY 1

/** Timeout for establishing a connection to the TraFF server, in seconds */
#define CONNECT_TIMEOUT 15

/** Timeout for a complete HTTP request to the TraFF server, in seconds */
#define TRANSFER_TIMEOUT 60

/**
 * @brief Stores information about the plugin instance.
 */
struct traffic_priv {
    struct navit *nav;                      /**< The navit instance */
    struct traffic *traffic;                /**< The traffic instance */
    int position_valid;                     /**< Whether Navit currently has a valid position */
    struct coord_rect *position_rect;       /**< Rectangle around last known vehicle position (in `projection_mg`) */
    struct map_selection *route_map_sel;    /**< Map selection for the current route */
    thread *worker_thread;                  /**< Worker thread for network communication */
    int interval;                           /**< Poll interval for the source, in msec */
    char *source;                           /**< URL of the TraFF service */
    GList *queue;                           /**< Queue of requests to be processed by the worker thread */
    thread_lock *queue_lock;                /**< Lock for the request queue */
    thread_event *queue_event;              /**< Event that is signaled when a request is posted to the queue */
    char *subscription_id;                  /**< Subscription ID */
    int exiting;                            /**< Whether the plugin is shutting down */
    struct event_timeout *feed_dispatch_ev; /**< Pending feed dispatch event for the main loop */
    struct callback *feed_cb;               /**< Callback for the pending feed dispatch */
    struct traffic_message **feed_messages; /**< Messages awaiting main-thread dispatch */
    struct callback *traffic_cb;            /**< Callback registered with the navit instance */
    struct callback *position_cb;           /**< Callback registered with the navit instance */
    struct callback *destination_cb;        /**< Callback registered with the navit instance */
    struct callback *status_cb;             /**< Callback registered with the navigation instance */
    struct navigation *navigation;          /**< The navigation instance, registered callbacks on */
};

/**
 * @brief Stores HTTP response data.
 */
struct curl_result {
    char *data;  /**< Result data */
    size_t size; /**< Size of data stored in `memory` */
};

void traffic_traff_http_destroy(struct traffic_priv *this_);
struct traffic_message **traffic_traff_http_get_messages(struct traffic_priv *this_);

/**
 * @brief Removes and returns the first request in the queue.
 *
 * Callers hold the queue lock if the worker thread is still running.
 *
 * @param this_ The plugin instance
 * @return The request, which the caller owns
 */
static char *traffic_traff_http_queue_pop(struct traffic_priv *this_) {
    char *request = this_->queue->data;
    this_->queue = g_list_remove(this_->queue, request);
    return request;
}

static void traffic_traff_http_messages_merge(struct traffic_priv *this_, struct traffic_message **messages) {
    int old_count = 0;
    int new_count = 0;

    if (!messages)
        return;
    if (!this_->feed_messages) {
        this_->feed_messages = messages;
        return;
    }
    while (this_->feed_messages[old_count])
        old_count++;
    while (messages[new_count])
        new_count++;
    this_->feed_messages = g_realloc(this_->feed_messages, (old_count + new_count + 1) * sizeof(*messages));
    memcpy(this_->feed_messages + old_count, messages, (new_count + 1) * sizeof(*messages));
    g_free(messages);
}

/**
 * @brief Destructor.
 */
void traffic_traff_http_destroy(struct traffic_priv *this_) {
    /* tell the worker thread to clean up and exit */
    thread_lock_acquire_write(this_->queue_lock);
    this_->exiting = 1;
    thread_lock_release_write(this_->queue_lock);
    thread_event_signal(this_->queue_event);
    if (this_->position_rect)
        g_free(this_->position_rect);
    this_->position_rect = NULL;
    if (this_->route_map_sel)
        route_free_selection(this_->route_map_sel);
    this_->route_map_sel = NULL;
    if (this_->worker_thread) {
        dbg(lvl_debug, "waiting for worker thread to clean up and terminate…");
        thread_join(this_->worker_thread);
        thread_destroy(this_->worker_thread);
        this_->worker_thread = NULL;
        dbg(lvl_debug, "worker thread terminated");
    }
    while (this_->queue) {
        char *request = traffic_traff_http_queue_pop(this_);
        g_free(request);
    }
    if (this_->queue_event) {
        thread_event_destroy(this_->queue_event);
        this_->queue_event = NULL;
    }
    if (this_->queue_lock) {
        thread_lock_destroy(this_->queue_lock);
        this_->queue_lock = NULL;
    }
    if (this_->feed_dispatch_ev) {
        event_remove_timeout(this_->feed_dispatch_ev);
        this_->feed_dispatch_ev = NULL;
    }
    if (this_->feed_cb) {
        callback_destroy(this_->feed_cb);
        this_->feed_cb = NULL;
    }
    if (this_->feed_messages) {
        int i;
        for (i = 0; this_->feed_messages[i]; i++)
            traffic_message_destroy(this_->feed_messages[i]);
        g_free(this_->feed_messages);
        this_->feed_messages = NULL;
    }
    if (this_->traffic_cb) {
        navit_remove_callback(this_->nav, this_->traffic_cb);
        callback_destroy(this_->traffic_cb);
        this_->traffic_cb = NULL;
    }
    if (this_->position_cb) {
        navit_remove_callback(this_->nav, this_->position_cb);
        callback_destroy(this_->position_cb);
        this_->position_cb = NULL;
    }
    if (this_->destination_cb) {
        navit_remove_callback(this_->nav, this_->destination_cb);
        callback_destroy(this_->destination_cb);
        this_->destination_cb = NULL;
    }
    if (this_->status_cb) {
        navigation_unregister_callback(this_->navigation, attr_nav_status, this_->status_cb);
        callback_destroy(this_->status_cb);
        this_->status_cb = NULL;
    }
    g_free(this_->subscription_id);
    this_->subscription_id = NULL;
    g_free(this_->source);
    g_free(this_);
}

/**
 * @brief Returns an empty traffic report.
 *
 * @return Always `NULL`
 */
struct traffic_message **traffic_traff_http_get_messages(struct traffic_priv *this_) {
    return NULL;
}

/**
 * @brief The methods implemented by this plugin
 */
static struct traffic_methods traffic_traff_http_meth = {
    traffic_traff_http_get_messages,
    traffic_traff_http_destroy,
};

/**
 * @brief Callback function to process HTTP response data.
 *
 * `userp` must point to a `struct curl_result`, which will receive the result data. Data will be
 * null-terminated when this function returns. Data may be received in chunks, with this function called
 * multiple times.
 *
 * @param contents Points to a chunk of result data
 * @param size Number of characters in `contents`
 * @param nmemb Number of bytes per character
 * @param userp Points to the buffer structure as passed in `CURLOPT_WRITEDATA`
 *
 * @return Number of bytes stored, or 0 if an error occurred
 */
static size_t curl_result_callback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    struct curl_result *mem = (struct curl_result *)userp;

    char *ptr = g_realloc(mem->data, mem->size + realsize + 1);
    if (ptr == NULL) {
        /* out of memory! */
        dbg(lvl_error, "not enough memory (realloc returned NULL)");
        return 0;
    }

    mem->data = ptr;
    memcpy(&(mem->data[mem->size]), contents, realsize);
    mem->size += realsize;
    mem->data[mem->size] = 0;

    return realsize;
}

/**
 * @brief Sends an HTTP request and returns the result.
 *
 * @param url The URL to request
 * @param postdata Data to be sent as part of the HTTP POST operation
 *
 * @result Pointer to a `struct curl_result` representing the data returned. The caller is responsible
 * for freeing up both the struct and the memory pointed to by its `data` member.
 */
static struct curl_result *curl_post(char *url, char *data) {
    CURL *curl_handle = curl_easy_init();
    if (!curl_handle) {
        dbg(lvl_error, "curl initialization failed");
        return NULL;
    }

    struct curl_result *ret = g_new0(struct curl_result, 1);
    ret->data = g_malloc0(1);
    ret->size = 0;

    struct curl_slist *headers = NULL;
    headers = curl_slist_append(headers, "Content-Type: text/xml");
    headers = curl_slist_append(headers, "Accept: text/xml");

    curl_easy_setopt(curl_handle, CURLOPT_URL, url);
    curl_easy_setopt(curl_handle, CURLOPT_POSTFIELDS, data);
    curl_easy_setopt(curl_handle, CURLOPT_HTTPHEADER, headers);

    /* provide a callback and buffer for result data */
    curl_easy_setopt(curl_handle, CURLOPT_WRITEFUNCTION, curl_result_callback);
    curl_easy_setopt(curl_handle, CURLOPT_WRITEDATA, (void *)ret);

    char useragent[256];
    snprintf(useragent, sizeof(useragent), "Navit/%d.%d.%d (TraffXML)", NAVIT_VERSION_MAJOR, NAVIT_VERSION_MINOR,
             NAVIT_VERSION_PATCH);
    curl_easy_setopt(curl_handle, CURLOPT_USERAGENT, useragent);

    /* follow redirects */
    curl_easy_setopt(curl_handle, CURLOPT_FOLLOWLOCATION, 1L);

    /* a stalled server must not block the worker thread indefinitely */
    curl_easy_setopt(curl_handle, CURLOPT_CONNECTTIMEOUT, CONNECT_TIMEOUT);
    curl_easy_setopt(curl_handle, CURLOPT_TIMEOUT, TRANSFER_TIMEOUT);

    CURLcode curl_res = curl_easy_perform(curl_handle);
    long response_code = 0;
    if (curl_res == CURLE_OK) {
        curl_easy_getinfo(curl_handle, CURLINFO_RESPONSE_CODE, &response_code);
        if (response_code < 200 || response_code >= 300) {
            dbg(lvl_error, "HTTP request failed with status %ld", response_code);
            curl_res = CURLE_HTTP_RETURNED_ERROR;
        }
    }
    curl_slist_free_all(headers);
    curl_easy_cleanup(curl_handle);
    if (curl_res != CURLE_OK) {
        dbg(lvl_error, "curl status: %s", curl_easy_strerror(curl_res));
        g_free(ret->data);
        g_free(ret);
        return NULL;
    }
    return ret;
}

/**
 * @brief Called when a new TraFF feed is received.
 *
 * The worker thread posts this function to run on the main thread by registering a single-shot
 * timeout event. The callback and the messages are owned by the plugin until this function runs;
 * the destructor releases them if shutdown happens first.
 *
 * @param this_ Private data for the module instance
 */
static void traffic_traff_http_on_feed_received(struct traffic_priv *this_) {
    struct traffic_message **messages;
    struct callback *cb;

    dbg(lvl_debug, "enter");
    thread_lock_acquire_write(this_->queue_lock);
    messages = this_->feed_messages;
    this_->feed_messages = NULL;
    this_->feed_dispatch_ev = NULL;
    cb = this_->feed_cb;
    this_->feed_cb = NULL;
    thread_lock_release_write(this_->queue_lock);
    callback_destroy(cb);
    traffic_process_messages(this_->traffic, messages);
    g_free(messages);
}

/**
 * @brief Processes a TraFF response.
 *
 * This runs on the worker thread. If messages are received, they are posted to the main thread for
 * processing.
 *
 * @param this_ The plugin instance
 * @param response The parsed response
 *
 * @return True if messages were posted for main-thread processing, false if not
 */
static int traffic_traff_http_process_response(struct traffic_priv *this_, struct traffic_response *response) {
    struct traffic_message **messages;
    int ok, dispatched = 0;

    if (!response)
        return 0;
    messages = response->messages;
    ok = response->status != NULL
         && (!strcmp(response->status, "OK") || !strcmp(response->status, "PARTIALLY_COVERED"));
    if (ok) {
        if (response->subscription_id) {
            g_free(this_->subscription_id);
            this_->subscription_id = response->subscription_id;
            response->subscription_id = NULL;
        }
        /* TODO subscription timeout */
        if (messages && *messages) {
            dbg(lvl_debug, "response contains messages, posting traffic feed");
            response->messages = NULL;
            thread_lock_acquire_write(this_->queue_lock);
            traffic_traff_http_messages_merge(this_, messages);
            if (!this_->feed_cb) {
                this_->feed_cb = callback_new_1(callback_cast(traffic_traff_http_on_feed_received), this_);
                this_->feed_dispatch_ev = event_add_timeout(FEED_DISPATCH_DELAY, 0, this_->feed_cb);
            }
            thread_lock_release_write(this_->queue_lock);
            dispatched = 1;
        }
    } else {
        dbg(lvl_error, "TraFF request failed with status %s", response->status ? response->status : "unknown");
    }
    if (!ok && messages) {
        int i;
        for (i = 0; messages[i]; i++)
            traffic_message_destroy(messages[i]);
    }
    g_free(response->messages);
    g_free(response->subscription_id);
    g_free(response->status);
    g_free(response);
    return dispatched;
}

/**
 * @brief Checks whether the plugin is shutting down.
 *
 * The flag is owned and set by the main thread, so reads are guarded by the queue lock to avoid a data race.
 *
 * @param this_ The instance to check
 *
 * @return Whether the plugin is shutting down
 */
static int traffic_traff_http_is_exiting(struct traffic_priv *this_) {
    int exiting;
    thread_lock_acquire_read(this_->queue_lock);
    exiting = this_->exiting;
    thread_lock_release_read(this_->queue_lock);
    return exiting;
}

/**
 * @brief Cleans up the worker thread's resources on shutdown.
 *
 * Drains the request queue and unsubscribes from the source. The queue infrastructure is owned by
 * the destructor and is released after the worker thread has been joined.
 *
 * @param this_ The plugin instance
 */
static void traffic_traff_http_worker_cleanup(struct traffic_priv *this_) {
    while (this_->queue) {
        char *request = traffic_traff_http_queue_pop(this_);
        dbg(lvl_debug, "discarding request: \n%s", request);
        g_free(request);
    }

    /* unsubscribe if we are subscribed */
    if (this_->subscription_id) {
        char *request =
            g_strdup_printf("<request operation='UNSUBSCRIBE' subscription_id='%s'/>", this_->subscription_id);
        struct curl_result *chunk = curl_post(this_->source, request);
        g_free(request);
        if (chunk) {
            g_free(chunk->data);
            g_free(chunk);
        }
    }
}

/**
 * @brief Sends all pending requests from the queue.
 *
 * Runs on the worker thread. For each queued request, the lock is released for the duration of the
 * network request, then reacquired so the loop condition is protected.
 *
 * @param this_ The plugin instance
 *
 * @return Whether the loop should still poll the source. Skipped if a response contained messages.
 */
static int traffic_traff_http_worker_drain_queue(struct traffic_priv *this_) {
    int poll = 1;

    thread_lock_acquire_write(this_->queue_lock);
    while (this_->queue) {
        char *rdata = traffic_traff_http_queue_pop(this_);
        thread_lock_release_write(this_->queue_lock);

        char *request;
        if (this_->subscription_id)
            request = g_strdup_printf("<request operation='CHANGE' subscription_id='%s'>\n%s\n</request>",
                                      this_->subscription_id, rdata);
        else
            request = g_strdup_printf("<request operation='SUBSCRIBE'>\n%s\n</request>", rdata);
        dbg(lvl_debug, "sending request: \n%s", request);
        struct curl_result *chunk = curl_post(this_->source, request);
        if (chunk) {
            struct traffic_response *response = traffic_get_response_from_xml_string(this_->traffic, chunk->data);
            g_free(chunk->data);
            g_free(chunk);
            /* TODO repeat if subscription unknown */
            poll &= !traffic_traff_http_process_response(this_, response);
        }
        g_free(request);
        g_free(rdata);

        /* reacquire the lock so the loop condition is protected */
        thread_lock_acquire_write(this_->queue_lock);
    }
    /* the queue is empty, ensure the event is unset before releasing the lock */
    thread_event_reset(this_->queue_event);
    thread_lock_release_write(this_->queue_lock);

    return poll;
}

/**
 * @brief Polls the source for updates.
 *
 * Runs on the worker thread.
 *
 * @param this_ The plugin instance
 */
static void traffic_traff_http_worker_poll(struct traffic_priv *this_) {
    char *request = g_strdup_printf("<request operation='POLL' subscription_id='%s'/>", this_->subscription_id);
    struct curl_result *chunk = curl_post(this_->source, request);
    if (chunk) {
        struct traffic_response *response = traffic_get_response_from_xml_string(this_->traffic, chunk->data);
        g_free(chunk->data);
        g_free(chunk);
        /* TODO handle unknown subscription */
        traffic_traff_http_process_response(this_, response);
    }
    g_free(request);
}

/**
 * @brief Sleeps until the next poll is due or a new request arrives.
 *
 * Wakes regularly to notice a shutdown request.
 *
 * @param this_ The plugin instance
 */
static void traffic_traff_http_worker_wait(struct traffic_priv *this_) {
    long wait_left = this_->interval;
    while (wait_left > 0 && !traffic_traff_http_is_exiting(this_)) {
        long wait_slice = wait_left > EXIT_RECHECK_INTERVAL ? EXIT_RECHECK_INTERVAL : wait_left;
        thread_event_wait(this_->queue_event, wait_slice);
        thread_lock_acquire_write(this_->queue_lock);
        int has_work = this_->queue != NULL;
        thread_lock_release_write(this_->queue_lock);
        if (has_work)
            break;
        wait_left -= wait_slice;
    }
}

/**
 * @brief Main function for the worker thread.
 *
 * The worker thread handles all network I/O and, if a feed has been received, notifies the main thread
 * by adding a callback to its message loop.
 *
 * @param this_gpointer Pointer to the `struct traffic_priv` for the plugin instance
 */
static int traffic_traff_http_worker_thread_main(void *this_gpointer) {
    struct traffic_priv *this_ = (struct traffic_priv *)this_gpointer;

    while (1) {
        /* if we're exiting, clean up and exit */
        if (traffic_traff_http_is_exiting(this_)) {
            traffic_traff_http_worker_cleanup(this_);
            break;
        }

        /* process all pending requests; skip the poll if a response contained messages */
        int poll = traffic_traff_http_worker_drain_queue(this_);

        if (traffic_traff_http_is_exiting(this_))
            continue;

        if (this_->subscription_id && poll) {
            traffic_traff_http_worker_poll(this_);
        }

        /* finally, sleep until the next poll is due or we receive a new request; wake regularly to notice shutdown */
        traffic_traff_http_worker_wait(this_);
    }
    return 0;
}

/**
 * @brief Sets the route map selection
 *
 * @param this_ The instance which will handle the selection update
 */
static void traffic_traff_http_set_selection(struct traffic_priv *this_) {
    struct route *route;
    gchar *filter_list;
    struct map_selection *sel;
    gchar *min_road_class;

    if (this_->route_map_sel)
        route_free_selection(this_->route_map_sel);
    this_->route_map_sel = NULL;
    if (navit_get_destination_count(this_->nav) && (route = (navit_get_route(this_->nav))))
        this_->route_map_sel = route_get_selection(route);

    /* the server rejects requests with an empty filter_list (status INVALID); this can happen when
     * the destination changes before a position is known and no route selection exists yet */
    if (!this_->position_rect && !this_->route_map_sel)
        return;

    /* start building the filter list */
    filter_list = g_strconcat_printf(NULL, "<filter_list>\n");
    if (this_->position_rect) {
        traffic_add_filter(&filter_list, this_->position_rect, NULL);
    }
    for (sel = this_->route_map_sel; sel; sel = sel->next) {
        min_road_class = order_to_min_road_class(sel->order);
        traffic_add_filter(&filter_list, &sel->u.c_rect, min_road_class);
    }
    filter_list = g_strconcat_printf(filter_list, "</filter_list>");
    thread_lock_acquire_write(this_->queue_lock);
    this_->queue = g_list_append(this_->queue, filter_list);
    thread_event_signal(this_->queue_event);
    thread_lock_release_write(this_->queue_lock);
}

/**
 * @brief Callback for the traffic attribute
 *
 * This is needed because the traffic instance is not available until our constructor and init methods
 * have returned. To finish initialization, i.e. obtain a reference to the traffic instance and launch
 * the worker thread (which needs that instance), we register a callback when the attribute changes.
 * This happens only once at startup.
 *
 * @param this_ The instance which will handle the update
 */
static void traffic_traff_http_traffic_callback(struct traffic_priv *this_) {
    struct attr *attr;
    struct attr_iter *a_iter;

    attr = g_new0(struct attr, 1);
    a_iter = navit_attr_iter_new(NULL);
    if (navit_get_attr(this_->nav, attr_traffic, attr, a_iter))
        this_->traffic = (struct traffic *)attr->u.navit_object;
    navit_attr_iter_destroy(a_iter);
    g_free(attr);

    if (this_->traffic && !this_->worker_thread) {
        dbg(lvl_debug, "traffic module fully initialized, starting worker thread");
        this_->worker_thread = thread_new(traffic_traff_http_worker_thread_main, this_, TRAFF_HTTP_WORKER_THREAD_NAME);
    }
}

/**
 * @brief Callback for destination changes
 *
 * @param this_ The instance which will handle the destination update
 */
static void traffic_traff_http_destination_callback(struct traffic_priv *this_) {
    traffic_traff_http_set_selection(this_);
}

/**
 * @brief Callback for navigation status changes
 *
 * This callback is necessary to force an update of existing subscriptions when Navit acquires a new
 * position (after not having had valid position information), as the map selection will change when
 * the current position becomes known for the first time.
 *
 * @param this_ The instance which will handle the navigation status update
 * @param status The status of the navigation engine (the value of the {@code nav_status} attribute)
 */
static void traffic_traff_http_status_callback(struct traffic_priv *this_, int status) {
    int valid = (status != status_position_wait);
    if (valid == this_->position_valid)
        return;
    this_->position_valid = valid;
    if (valid) {
        traffic_traff_http_set_selection(this_);
    }
}

/**
 * @brief Callback for position changes
 *
 * This updates {@link struct traffic_priv::position_rect} if the vehicle has moved far enough from its
 * center to be within {@link POSITION_RECT_SIZE} of one of its boundaries. The new rectangle is created
 * with twice that amount of padding, allowing the vehicle to move for at least that distance before the
 * subscription needs to be updated again.
 *
 * @param this_ The instance which will handle the position update
 * @param navit The Navit instance
 * @param vehicle The vehicle which delivered the position update and from which the position can be queried
 */
static void traffic_traff_http_position_callback(struct traffic_priv *this_, struct navit *navit,
                                                 struct vehicle *vehicle) {
    struct attr attr;
    struct coord c;
    struct coord_rect cr;
    if (!vehicle_get_attr(vehicle, attr_position_coord_geo, &attr, NULL))
        return;
    transform_from_geo(projection_mg, attr.u.coord_geo, &c);
    if (!this_->position_rect)
        this_->position_rect = g_new0(struct coord_rect, 1);
    cr = traffic_padded_rect(c, POSITION_RECT_SIZE);
    if (!coord_rect_contains(this_->position_rect, &cr.lu) || !coord_rect_contains(this_->position_rect, &cr.rl)) {
        *(this_->position_rect) = traffic_padded_rect(c, 2 * POSITION_RECT_SIZE);
        traffic_traff_http_set_selection(this_);
    }
}

/**
 * @brief Initializes a traff_http plugin
 *
 * @return True on success, false on failure
 */
static int traffic_traff_http_init(struct traffic_priv *this_) {
    /* TODO verify event system, accept if thread-safe, warn if functions are missing, else exit
     *
     * Thread-safe and OK to use: glib, android
     * Functions missing, won’t work: null, opengl
     * Probably not thread-safe: win32, qt (for qt_qpainter), qt5
     * Needs in-depth verification: cocoa, sdl
     */
    const char *system = event_system();
    if (!system) {
        dbg(lvl_error, "event system not initialized, preventing the traff_http plugin from working");
        return 0;
    } else if (!strcmp("null", system) || !strcmp("opengl", system)) {
        /* null and opengl do not implement functions we require */
        dbg(lvl_error, "event system %s is incomplete, preventing the traff_http plugin from working", system);
        return 0;
    } else if (strcmp("glib", system) && strcmp("android", system)) {
        /*
         * glib and android are known to be thread-safe
         * win32, qt (from qt_painter) and qt5 are not thread-safe and cannot be used
         * cocoa and sdl need in-depth verification
         */
        dbg(lvl_error, "event system %s is not thread-safe and cannot be used with the traff_http plugin", system);
        return 0;
    }
    /* TODO anything else to do here? */

    /* register callback for traffic module so we can finish setting up */
    this_->traffic_cb = callback_new_attr_1(callback_cast(traffic_traff_http_traffic_callback), attr_traffic, this_);
    navit_add_callback(this_->nav, this_->traffic_cb);

    /* register callbacks for position and destination changes */
    this_->position_cb =
        callback_new_attr_1(callback_cast(traffic_traff_http_position_callback), attr_position_coord_geo, this_);
    navit_add_callback(this_->nav, this_->position_cb);
    this_->destination_cb =
        callback_new_attr_1(callback_cast(traffic_traff_http_destination_callback), attr_destination, this_);
    navit_add_callback(this_->nav, this_->destination_cb);
    if ((this_->navigation = navit_get_navigation(this_->nav))) {
        this_->status_cb =
            callback_new_attr_1(callback_cast(traffic_traff_http_status_callback), attr_nav_status, this_);
        navigation_register_callback(this_->navigation, attr_nav_status, this_->status_cb);
    }

    return 1;
}

/**
 * @brief Registers a new traff_http traffic plugin
 *
 * @param nav The navit instance
 * @param meth Receives the traffic methods
 * @param attrs The attributes for the map
 * @param cbl
 *
 * @return A pointer to a `traffic_priv` structure for the plugin instance
 */
static struct traffic_priv *traffic_traff_http_new(struct navit *nav, struct traffic_methods *meth, struct attr **attrs,
                                                   struct callback_list *cbl) {
    struct traffic_priv *ret;
    struct attr *attr;

    dbg(lvl_debug, "enter");

    ret = g_new0(struct traffic_priv, 1);
    ret->nav = nav;
    /* worker_thread will be set when we initialize */
    attr = attr_search(attrs, attr_interval);
    ret->interval = attr ? attr->u.num : DEFAULT_INTERVAL;
    if (ret->interval < MIN_INTERVAL)
        ret->interval = MIN_INTERVAL;
    attr = attr_search(attrs, attr_source);
    if (!attr) {
        dbg(lvl_error, "traffic source unset. Unable to use traff-http plugin");
        g_free(ret);
        return NULL;
    }
    if (strncmp(attr->u.str, "http://", 7) && strncmp(attr->u.str, "https://", 8)) {
        dbg(lvl_error, "source must be an HTTP(S) URI: %s", attr->u.str);
        g_free(ret);
        return NULL;
    }
    ret->source = g_strdup(attr->u.str);
    ret->queue_lock = thread_lock_new();
    ret->queue_event = thread_event_new();
    *meth = traffic_traff_http_meth;

    if (!traffic_traff_http_init(ret)) {
        thread_event_destroy(ret->queue_event);
        thread_lock_destroy(ret->queue_lock);
        g_free(ret);
        return NULL;
    }

    return ret;
}

/**
 * @brief Initializes the traffic plugin.
 *
 * This function is called once on startup.
 */
void plugin_init(void) {
    dbg(lvl_debug, "enter");
    curl_global_init(CURL_GLOBAL_ALL);
    atexit(curl_global_cleanup);

    plugin_register_category_traffic("traff_http", traffic_traff_http_new);
}
