/**
 * Navit, a modular navigation system.
 * Copyright (C) 2005-2008 Navit Team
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

#include "start_real.h"
#include "atom.h"
#include "command.h"
#include "config.h"
#include "config_.h"
#include "coord.h"
#include "debug.h"
#include "event.h"
#include "event_glib.h"
#include "file.h"
#include "geom.h"
#include "item.h"
#include "linguistics.h"
#include "main.h"
#include "navigation.h"
#include "navit.h"
#include "navit_nls.h"
#include "route.h"
#include "search.h"
#include "track.h"
#include "traffic.h"
#include "xmlconfig.h"
#include <glib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef HAVE_DBUS
#    include <dbus/dbus.h>
#endif
#ifdef HAVE_GETOPT_H
#    include <getopt.h>
#else
#    include <XGetopt.h>
#endif
#ifdef HAVE_API_WIN32_CE
#    include "libc.h"
#    include <windows.h>

#    include <winbase.h>
#endif

int main_argc;
char *const *main_argv;

static void print_usage(void) {
    printf("%s", _("navit usage:\n"
                   "navit [options] [configfile] [geo:lat,lon]\n"
                   "\t-c <file>: use <file> as config file, instead of using the default file.\n"
                   "\tA geo URI is forwarded to a running Navit instance when available.\n"
                   "\t-d <n>: set the global debug output level to <n> (0=error, 1=warning, 2=info, 3=debug).\n"
                   "\tSettings from config file will still take effect where they set a higher level.\n"
                   "\t-h: print this usage info and exit.\n"
                   "\t-v: print the version and exit.\n"));
}

#ifdef HAVE_DBUS
static int forward_position_to_running_navit(const char *position_string, const struct pcoord *position) {
    DBusConnection *connection;
    DBusError error;
    DBusMessage *message, *reply;
    DBusMessageIter args, point;
    const char *description = position_string;
    int owner;

    dbus_error_init(&error);
#ifdef DBUS_USE_SYSTEM_BUS
    connection = dbus_bus_get(DBUS_BUS_SYSTEM, &error);
#else
    connection = dbus_bus_get(DBUS_BUS_SESSION, &error);
#endif
    if (!connection) {
        dbg(lvl_warning, "Could not connect to D-Bus: %s", error.message);
        dbus_error_free(&error);
        return 0;
    }

    owner = dbus_bus_name_has_owner(connection, "org.navit_project.navit", &error);
    if (dbus_error_is_set(&error)) {
        dbg(lvl_warning, "Could not check for a running Navit instance: %s", error.message);
        dbus_error_free(&error);
        dbus_connection_unref(connection);
        return 0;
    }
    if (!owner) {
        dbus_connection_unref(connection);
        return 0;
    }

    message = dbus_message_new_method_call("org.navit_project.navit", "/org/navit_project/navit/default_navit",
                                           "org.navit_project.navit.navit", "set_destination");
    dbus_message_iter_init_append(message, &args);
    dbus_message_iter_open_container(&args, DBUS_TYPE_STRUCT, NULL, &point);
    dbus_message_iter_append_basic(&point, DBUS_TYPE_INT32, &position->pro);
    dbus_message_iter_append_basic(&point, DBUS_TYPE_INT32, &position->x);
    dbus_message_iter_append_basic(&point, DBUS_TYPE_INT32, &position->y);
    dbus_message_iter_close_container(&args, &point);
    dbus_message_iter_append_basic(&args, DBUS_TYPE_STRING, &description);
    reply = dbus_connection_send_with_reply_and_block(connection, message, DBUS_TIMEOUT_USE_DEFAULT, &error);
    dbus_message_unref(message);
    if (!reply) {
        dbg(lvl_error, "Could not forward position to the running Navit instance: %s", error.message);
        dbus_error_free(&error);
        dbus_connection_unref(connection);
        return -1;
    }
    dbus_message_unref(reply);

    message = dbus_message_new_method_call("org.navit_project.navit", "/org/navit_project/navit/default_navit",
                                           "org.navit_project.navit.navit", "set_center");
    dbus_message_iter_init_append(message, &args);
    dbus_message_iter_open_container(&args, DBUS_TYPE_STRUCT, NULL, &point);
    dbus_message_iter_append_basic(&point, DBUS_TYPE_INT32, &position->pro);
    dbus_message_iter_append_basic(&point, DBUS_TYPE_INT32, &position->x);
    dbus_message_iter_append_basic(&point, DBUS_TYPE_INT32, &position->y);
    dbus_message_iter_close_container(&args, &point);
    reply = dbus_connection_send_with_reply_and_block(connection, message, DBUS_TIMEOUT_USE_DEFAULT, &error);
    dbus_message_unref(message);
    if (!reply) {
        dbg(lvl_error, "Could not center the running Navit instance: %s", error.message);
        dbus_error_free(&error);
        dbus_connection_unref(connection);
        return -1;
    }
    dbus_message_unref(reply);
    dbus_connection_unref(connection);
    return 1;
}
#endif

#ifndef USE_PLUGINS
extern void builtin_init(void);
#endif /* USE_PLUGINS*/

int main_real(int argc, char *const *argv) {
    xmlerror *error = NULL;
    char *config_file = NULL, *command = NULL, *startup_file = NULL;
    const char *position_string = NULL;
    char **cli_argv;
    int cli_argc;
    struct pcoord position;
    int opt, i;
    char *cp;
    struct attr navit, conf;

    GList *list = NULL, *li;
    main_argc = argc;
    main_argv = argv;

#ifdef HAVE_GLIB
    event_glib_init();
#else
    _g_slice_thread_init_nomessage();
#endif
    atom_init();
    main_init(argv[0]);
    navit_nls_main_init();
    debug_init(argv[0]);

    cp = getenv("NAVIT_LOGFILE");
    if (cp) {
        debug_set_logfile(cp);
    }
#ifdef HAVE_API_WIN32_CE
    else {
        debug_set_logfile("/Storage Card/navit.log");
    }
#endif
    file_init();
#ifndef USE_PLUGINS
    builtin_init();
#endif
    route_init();
    navigation_init();
    tracking_init();
    search_init();
    linguistics_init();
    geom_init();
    traffic_init();
    config_file = NULL;
#ifdef HAVE_GETOPT_H
    opterr = 0;  // don't bomb out on errors.
#endif           /* _MSC_VER */
    /* ingore iphone command line argument */
    if (argc == 2 && !strcmp(argv[1], "-RegisterForSystemEvents"))
        argc = 1;
    cli_argv = g_new(char *, argc + 1);
    cli_argc = 1;
    cli_argv[0] = (char *)argv[0];
    for (i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--")) {
            for (; i < argc; i++) {
                cli_argv[cli_argc++] = (char *)argv[i];
            }
            break;
        }
        if (g_str_has_prefix(argv[i], "geo:")) {
            position_string = argv[i];
        } else {
            cli_argv[cli_argc++] = (char *)argv[i];
        }
    }
    cli_argv[cli_argc] = NULL;

    char *normalized_position = NULL;
    if (position_string && g_str_has_prefix(position_string, "geo://")) {
        char *coordinates = g_strdup(position_string + strlen("geo://"));
        char *separator = strchr(coordinates, '/');
        if (separator)
            *separator = ',';
        normalized_position = g_strconcat("geo:", coordinates, NULL);
        g_free(coordinates);
        position_string = normalized_position;
    }

    if (position_string &&
        (!position_string[0] ||
         pcoord_parse(position_string, projection_mg, &position) != (int)strlen(position_string))) {
        fprintf(stderr, "navit: Error - Invalid position `%s'\n", position_string);
        print_usage();
        g_free(normalized_position);
        g_free(cli_argv);
        return 2;
    }
#ifdef HAVE_DBUS
    if (position_string) {
        int forwarded = forward_position_to_running_navit(position_string, &position);
        if (forwarded != 0) {
            g_free(normalized_position);
            g_free(cli_argv);
            return forwarded > 0 ? 0 : 1;
        }
    }
#endif
    g_free(normalized_position);

    if (cli_argc > 1) {
        /* Don't forget to update the manpage if you modify theses options */
        while ((opt = getopt(cli_argc, cli_argv, ":hvc:d:e:s:")) != -1) {
            switch (opt) {
            case 'h':
                print_usage();
                exit(0);
                break;
            case 'v':
                printf("%s %s\n", "navit", NAVIT_VERSION);
                exit(0);
                break;
            case 'c':
                printf("config file n is set to `%s'\n", optarg);
                config_file = optarg;
                break;
            case 'd':
                debug_set_global_level(atoi(optarg), 1);
                break;
            case 'e':
                command = optarg;
                break;
            case 's':
                startup_file = optarg;
                break;
#ifdef HAVE_GETOPT_H
            case ':':
                fprintf(stderr, "navit: Error - Option `%c' needs a value\n", optopt);
                print_usage();
                exit(2);
                break;
            case '?':
                fprintf(stderr, "navit: Error - No such option: `%c'\n", optopt);
                print_usage();
                exit(3);
#endif
            }
        }
        // use 1st cmd line option that is left for the config file
        if (optind < cli_argc)
            config_file = cli_argv[optind];
    }
    g_free(cli_argv);

    // if config file is explicitely given only look for it, otherwise try std paths
    if (config_file) {
        list = g_list_append(list, g_strdup(config_file));
    } else {
        list = g_list_append(list, g_strjoin(NULL, getenv("NAVIT_USER_DATADIR"), "/navit.xml", NULL));
        list = g_list_append(list, g_strdup("navit.xml.local"));
        list = g_list_append(list, g_strdup("navit.xml"));
        list = g_list_append(list, g_strjoin(NULL, getenv("NAVIT_SHAREDIR"), "/navit.xml.local", NULL));
        list = g_list_append(list, g_strjoin(NULL, getenv("NAVIT_SHAREDIR"), "/navit.xml", NULL));
#ifndef _WIN32
        list = g_list_append(list, g_strdup("/etc/navit/navit.xml"));
#endif
    }
    li = list;
    for (;;) {
        if (li == NULL) {
            // We have not found an existing config file from all possibilities
            dbg(lvl_error, "%s", _("No config file navit.xml, navit.xml.local found"));
            return 4;
        }
        // Try the next config file possibility from the list
        config_file = li->data;
        dbg(lvl_debug, "trying %s", config_file);
        if (file_exists(config_file)) {
            break;
        }
        g_free(config_file);
        li = g_list_next(li);
    }

    dbg(lvl_debug, "Loading config from '%s'", config_file);
    if (!config_load(config_file, &error)) {
        dbg(lvl_error, _("Error parsing config file '%s': %s"), config_file, error ? error->message : "");
    } else {
        dbg(lvl_info, _("Using config file '%s'"), config_file);
    }
    if (!config) {
        dbg(lvl_error, _("Error: No configuration found in config file '%s'"), config_file);
    }
    while (li) {
        g_free(li->data);
        li = g_list_next(li);
    }
    g_list_free(list);
    if (!(config && config_get_attr(config, attr_navit, &navit, NULL))) {
        dbg(lvl_error, "%s", _("Internal initialization failed, exiting. Check previous error messages."));
        exit(5);
    }
    conf.type = attr_config;
    conf.u.config = config;
    if (startup_file) {
        FILE *f = fopen(startup_file, "r");
        if (f) {
            char buffer[4096];
            int fclose_ret;
            while (fgets(buffer, sizeof(buffer), f)) {
                command_evaluate(&conf, buffer);
            }
            fclose_ret = fclose(f);
            if (fclose_ret != 0) {
                dbg(lvl_error, "Could not close the specified startup file: %s", startup_file);
            }
        } else {
            dbg(lvl_error, "Could not open the specified startup file: %s", startup_file);
        }
    }
    if (command) {
        command_evaluate(&conf, command);
    }
    if (position_string) {
        navit_set_destination(navit.u.navit, &position, NULL, 1);
        navit_set_center(navit.u.navit, &position, 1);
    }
    event_main_loop_run();

    /* TODO: Android actually has no event loop, so we can't free all allocated resources here. Have to find better
     * place to free all allocations on program exit. And don't forget to free all the stuff allocated in the code
     * above.
     */
#ifndef HAVE_API_ANDROID
    config_clear_attrs();
    navit_destroy(navit.u.navit);
    config_destroy(config_get());

    linguistics_free();
    file_deinit();
    debug_finished();
#endif
    return 0;
}
