/*
 * Navit, a modular navigation system.
 * Copyright (C) 2026 Navit Team
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 */

#ifndef SETTINGS_H
#define SETTINGS_H

#include <glib.h>

#ifdef __cplusplus
extern "C" {
#endif

struct navit;
struct settings;

struct settings *settings_new(void);
void settings_destroy(struct settings *settings);
void settings_load(struct settings *settings, struct navit *navit, const char *config_fingerprint);
void settings_save(struct settings *settings, struct navit *navit);
int settings_is_persistent(int attr_type);

void config_checksum_begin(void);
void config_checksum_add_file(const char *filename, const char *contents, gsize length);
void config_checksum_finish(int success);
const char *config_get_fingerprint(void);

#ifdef __cplusplus
}
#endif

#endif
