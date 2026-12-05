/*
 * Navit, a modular navigation system.
 * Copyright (C) 2026 Navit Team
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 */

#include "settings.h"
#include "attr.h"
#include "debug.h"
#include "layout.h"
#include "navit.h"
#include "vehicleprofile.h"
#include <errno.h>
#include <glib.h>
#include <glib/gstdio.h>
#include <string.h>

struct settings {
    gchar *config_fingerprint;
    gboolean loading;
};

#if GLIB_CHECK_VERSION(2, 16, 0)
static GChecksum *config_checksum;
#else
static guint64 config_checksum;
#endif
static gchar *config_fingerprint;

static void checksum_update(const guchar *data, gsize length) {
#if GLIB_CHECK_VERSION(2, 16, 0)
    g_checksum_update(config_checksum, data, length);
#else
    while (length--)
        config_checksum = (config_checksum ^ *data++) * G_GUINT64_CONSTANT(1099511628211);
#endif
}

void config_checksum_begin(void) {
    g_free(config_fingerprint);
    config_fingerprint = NULL;
#if GLIB_CHECK_VERSION(2, 16, 0)
    if (config_checksum)
        g_checksum_free(config_checksum);
    config_checksum = g_checksum_new(G_CHECKSUM_SHA256);
#else
    config_checksum = G_GUINT64_CONSTANT(14695981039346656037);
#endif
}

void config_checksum_add_file(const char *filename, const char *contents, gsize length) {
    guint64 content_length;
    guchar length_bytes[8];
    int i;

#if GLIB_CHECK_VERSION(2, 16, 0)
    if (!config_checksum)
        return;
#endif
    content_length = GUINT64_TO_BE((guint64)length);
    for (i = 7; i >= 0; i--) {
        length_bytes[i] = (guchar)(content_length & 0xff);
        content_length >>= 8;
    }
    checksum_update((const guchar *)filename, strlen(filename) + 1);
    checksum_update(length_bytes, sizeof(length_bytes));
    checksum_update((const guchar *)contents, length);
}

void config_checksum_finish(int success) {
    if (success) {
#if GLIB_CHECK_VERSION(2, 16, 0)
        config_fingerprint = g_strdup(g_checksum_get_string(config_checksum));
#else
        static const char digits[] = "0123456789abcdef";
        int i;
        config_fingerprint = g_malloc(17);
        for (i = 0; i < 16; i++)
            config_fingerprint[i] = digits[(config_checksum >> ((15 - i) * 4)) & 0xf];
        config_fingerprint[16] = '\0';
#endif
    }
#if GLIB_CHECK_VERSION(2, 16, 0)
    if (config_checksum)
        g_checksum_free(config_checksum);
    config_checksum = NULL;
#else
    config_checksum = 0;
#endif
}

const char *config_get_fingerprint(void) {
    return config_fingerprint;
}

static const struct {
    enum attr_type type;
    const char *key;
} persistent_settings[] = {
    {attr_pitch, "pitch"},
    {attr_orientation, "orientation"},
    {attr_autozoom_active, "autozoom_active"},
    {attr_follow_cursor, "follow_cursor"},
    {attr_layout_daynightauto, "layout_daynightauto"},
    {attr_tunnel_nightlayout, "tunnel_nightlayout"},
    {attr_imperial, "imperial"},
};

struct settings *settings_new(void) {
    return g_new0(struct settings, 1);
}

void settings_destroy(struct settings *settings) {
    if (!settings)
        return;
    g_free(settings->config_fingerprint);
    g_free(settings);
}

int settings_is_persistent(int attr_type) {
    unsigned int i;

    if (attr_type == attr_layout || attr_type == attr_vehicleprofile)
        return 1;
    for (i = 0; i < G_N_ELEMENTS(persistent_settings); i++) {
        if (persistent_settings[i].type == attr_type)
            return 1;
    }
    return 0;
}

void settings_save(struct settings *settings, struct navit *navit) {
    struct attr attr, name_attr;
    GKeyFile *key_file;
    gchar *directory, *filename, *data = NULL;
    gsize length;
    GError *error = NULL;
    unsigned int i;

    if (!settings || !navit || !settings->config_fingerprint || settings->loading)
        return;
    directory = navit_get_user_data_directory(TRUE);
    if (!directory) {
        dbg(lvl_error, "Cannot save settings: user data directory is not available");
        return;
    }
    filename = g_build_filename(directory, "navit-settings.ini", NULL);
    key_file = g_key_file_new();
    g_key_file_set_integer(key_file, "meta", "version", 1);
    g_key_file_set_string(key_file, "meta", "config_fingerprint", settings->config_fingerprint);

    if (navit_get_attr(navit, attr_layout, &attr, NULL) && attr.u.layout &&
        layout_get_attr(attr.u.layout, attr_name, &name_attr, NULL))
        g_key_file_set_string(key_file, "settings", "layout", name_attr.u.str);
    if (navit_get_vehicleprofile(navit)) {
        const char *profile_name = vehicleprofile_get_name(navit_get_vehicleprofile(navit));
        if (profile_name)
            g_key_file_set_string(key_file, "settings", "vehicleprofile", profile_name);
    }
    for (i = 0; i < G_N_ELEMENTS(persistent_settings); i++) {
        if (navit_get_attr(navit, persistent_settings[i].type, &attr, NULL))
            g_key_file_set_integer(key_file, "settings", persistent_settings[i].key, attr.u.num);
    }

    data = g_key_file_to_data(key_file, &length, &error);
    if (!data) {
        dbg(lvl_error, "Cannot serialize settings: %s", error ? error->message : "unknown error");
        g_clear_error(&error);
    } else if (!g_file_set_contents(filename, data, length, &error)) {
        dbg(lvl_error, "Cannot write settings file '%s': %s", filename, error ? error->message : "unknown error");
        g_clear_error(&error);
    }
    g_free(data);
    g_key_file_unref(key_file);
    g_free(filename);
}

static gboolean settings_get_integer(GKeyFile *key_file, const char *key, int *value) {
    GError *error = NULL;

    if (!g_key_file_has_key(key_file, "settings", key, NULL))
        return FALSE;
    *value = g_key_file_get_integer(key_file, "settings", key, &error);
    if (error) {
        dbg(lvl_warning, "Ignoring invalid persisted setting '%s': %s", key, error->message);
        g_error_free(error);
        return FALSE;
    }
    return TRUE;
}

void settings_load(struct settings *settings, struct navit *navit, const char *config_fingerprint) {
    struct attr attr;
    GKeyFile *key_file;
    gchar *directory, *filename, *data = NULL, *stored_fingerprint, *name = NULL;
    gsize length;
    GError *error = NULL;
    int version, value;
    unsigned int i;

    if (!settings || !navit || !config_fingerprint)
        return;
    g_free(settings->config_fingerprint);
    settings->config_fingerprint = g_strdup(config_fingerprint);

    directory = navit_get_user_data_directory(TRUE);
    if (!directory) {
        dbg(lvl_error, "Cannot load settings: user data directory is not available");
        return;
    }
    filename = g_build_filename(directory, "navit-settings.ini", NULL);
    if (!g_file_test(filename, G_FILE_TEST_EXISTS)) {
        g_free(filename);
        return;
    }
    if (!g_file_get_contents(filename, &data, &length, &error)) {
        dbg(lvl_error, "Cannot read settings file '%s': %s", filename, error ? error->message : "unknown error");
        g_clear_error(&error);
        g_free(filename);
        return;
    }

    key_file = g_key_file_new();
    if (!g_key_file_load_from_data(key_file, data, length, G_KEY_FILE_NONE, &error)) {
        dbg(lvl_warning, "Ignoring invalid settings file '%s': %s", filename,
            error ? error->message : "unknown error");
        g_clear_error(&error);
        goto done;
    }
    version = g_key_file_get_integer(key_file, "meta", "version", &error);
    if (error) {
        dbg(lvl_warning, "Ignoring settings file '%s' without a valid version: %s", filename, error->message);
        g_clear_error(&error);
        goto done;
    }
    stored_fingerprint = g_key_file_get_string(key_file, "meta", "config_fingerprint", &error);
    if (error) {
        dbg(lvl_warning, "Ignoring settings file '%s' without a valid config fingerprint: %s", filename,
            error->message);
        g_clear_error(&error);
        goto done;
    }
    if (version != 1 || strcmp(stored_fingerprint, config_fingerprint)) {
        dbg(lvl_info, "Discarding saved settings because the configuration or settings format changed");
        if (g_remove(filename) != 0 && errno != ENOENT)
            dbg(lvl_error, "Cannot remove stale settings file '%s': %s", filename, g_strerror(errno));
        g_free(stored_fingerprint);
        goto done;
    }
    g_free(stored_fingerprint);

    settings->loading = TRUE;
    if (g_key_file_has_key(key_file, "settings", "layout", NULL)) {
        name = g_key_file_get_string(key_file, "settings", "layout", &error);
        if (error) {
            dbg(lvl_warning, "Ignoring invalid persisted layout: %s", error->message);
            g_clear_error(&error);
        } else if (!navit_set_layout_by_name(navit, name)) {
            dbg(lvl_warning, "Ignoring unknown persisted layout '%s'", name);
        }
        g_free(name);
        name = NULL;
    }
    if (g_key_file_has_key(key_file, "settings", "vehicleprofile", NULL)) {
        name = g_key_file_get_string(key_file, "settings", "vehicleprofile", &error);
        if (error) {
            dbg(lvl_warning, "Ignoring invalid persisted vehicle profile: %s", error->message);
            g_clear_error(&error);
        } else if (!navit_set_vehicleprofile_name(navit, name)) {
            dbg(lvl_warning, "Ignoring unknown persisted vehicle profile '%s'", name);
        }
        g_free(name);
    }
    for (i = 0; i < G_N_ELEMENTS(persistent_settings); i++) {
        enum attr_type type = persistent_settings[i].type;
        if (!settings_get_integer(key_file, persistent_settings[i].key, &value))
            continue;
        if ((type == attr_pitch && (value < 0 || value > 90)) ||
            (type == attr_orientation && (value < -1 || value > 359)) ||
            ((type == attr_autozoom_active || type == attr_follow_cursor || type == attr_layout_daynightauto ||
              type == attr_tunnel_nightlayout || type == attr_imperial) &&
             value != 0 && value != 1)) {
            dbg(lvl_warning, "Ignoring out-of-range persisted setting '%s'", persistent_settings[i].key);
            continue;
        }
        attr.type = type;
        attr.u.num = value;
        navit_set_attr(navit, &attr);
    }
    settings->loading = FALSE;

done:
    g_key_file_unref(key_file);
    g_free(data);
    g_free(filename);
}
