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
#ifndef VEHICLE_IPHONE_CORELOCATION_H
#define VEHICLE_IPHONE_CORELOCATION_H

/** The timestamp is borrowed and valid only during the callback. */
typedef void (*FT_LOCATION_CB)(void *, double, double, double, double, const char *, double);
void corelocation_update(double lat, double lng, double dir, double spd, const char *time, double radius);
void corelocation_init(void *pv_arg, FT_LOCATION_CB pf_cb);
void corelocation_exit(void);

#endif
