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

#include "coord.h"
#include "attr.h"
#include "attr_type_def.h"
#include "debug.h"
#include "projection.h"
#include "transform.h"
#include <glib.h>
#include <glib/gtypes.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
/**
 * @defgroup coord Coordinate handling functions
 * @{
 */

/**
 * Get a coordinate
 *
 * @param p Pointer to the coordinate
 * @returns the coordinate
 */

struct coord *coord_get(unsigned char **p) {
    struct coord *ret = (struct coord *)(*p);
    *p += sizeof(*ret);
    return ret;
}

struct coord *coord_new(int x, int y) {
    struct coord *c = g_new(struct coord, 1);

    c->x = x;
    c->y = y;

    return c;
}

struct coord *coord_new_from_attrs(struct attr *parent, struct attr **attrs) {
    struct attr *x, *y;
    x = attr_search(attrs, attr_x);
    y = attr_search(attrs, attr_y);
    if (!x || !y)
        return NULL;
    return coord_new(x->u.num, y->u.num);
}

void coord_destroy(struct coord *c) {
    g_free(c);
}

struct coord_rect *coord_rect_new(struct coord *lu, struct coord *rl) {
    struct coord_rect *r = g_new(struct coord_rect, 1);

    dbg_assert(lu->x <= rl->x);
    dbg_assert(lu->y >= rl->y);

    r->lu = *lu;
    r->rl = *rl;

    return r;
}

void coord_rect_destroy(struct coord_rect *r) {
    g_free(r);
}

int coord_rect_overlap(struct coord_rect *r1, struct coord_rect *r2) {
    if (r1->lu.x > r1->rl.x || r1->lu.y < r1->rl.y) {
        dbg(lvl_error, "r1 degenerate: lu=(0x%x,0x%x) rl=(0x%x,0x%x)", r1->lu.x, r1->lu.y, r1->rl.x, r1->rl.y);
        return 0;
    }
    if (r2->lu.x > r2->rl.x || r2->lu.y < r2->rl.y) {
        dbg(lvl_error, "r2 degenerate: lu=(0x%x,0x%x) rl=(0x%x,0x%x)", r2->lu.x, r2->lu.y, r2->rl.x, r2->rl.y);
        return 0;
    }
    dbg(lvl_debug, "0x%x,0x%x - 0x%x,0x%x vs 0x%x,0x%x - 0x%x,0x%x", r1->lu.x, r1->lu.y, r1->rl.x, r1->rl.y, r2->lu.x,
        r2->lu.y, r2->rl.x, r2->rl.y);
    if (r1->lu.x > r2->rl.x)
        return 0;
    if (r1->rl.x < r2->lu.x)
        return 0;
    if (r1->lu.y < r2->rl.y)
        return 0;
    if (r1->rl.y > r2->lu.y)
        return 0;
    return 1;
}

int coord_rect_contains(struct coord_rect *r, struct coord *c) {
    if (r->lu.x > r->rl.x || r->lu.y < r->rl.y)
        return 0;
    if (c->x < r->lu.x)
        return 0;
    if (c->x > r->rl.x)
        return 0;
    if (c->y < r->rl.y)
        return 0;
    if (c->y > r->lu.y)
        return 0;
    return 1;
}

void coord_rect_extend(struct coord_rect *r, struct coord *c) {
    if (c->x < r->lu.x)
        r->lu.x = c->x;
    if (c->x > r->rl.x)
        r->rl.x = c->x;
    if (c->y < r->rl.y)
        r->rl.y = c->y;
    if (c->y > r->lu.y)
        r->lu.y = c->y;
}

/**
 * Parses \c char \a *coord_input and writes back the coordinates to \c coord \a *result, using \c projection \a
 * output_projection.
 * \a *coord_input may specify its projection at the beginning.
 * The format for \a *coord_input can be:
 * 	\li [Proj:][-]0xXX.... [-]0xXX... - Mercator coordinates, hex integers (XX), Proj can be "mg" or "garmin",
 * defaults to mg
 * 	\li [Proj:][D][D]Dmm.mm.. N/S [D][D]DMM.mm... E/W - lat/long (WGS 84), integer degrees (DD) and minutes as
 * decimal fraction (MM), Proj must be "geo" or absent
 * 	\li [Proj:][-][D]D.d[d]... [-][D][D]D.d[d]... - long/lat (WGS 84, note order!), degrees as decimal fraction,
 * Proj does not matter
 * 	\li utm<zone><n|s>:<easting> <northing> - UTM coordinates in metres. The utm prefix and the n|s
 * hemisphere letter are not case sensitive. An utmref<zone><band><x><y>:<easting> <northing> prefix is
 * accepted as well
 * 	\li utm<zone><band>:<easting> <northing> - as above, but with a UTM latitude band letter (C-X, e.g. U)
 * instead of the n|s hemisphere; the hemisphere is derived from the band
 *     \li [-][D]D.d[d]...,[-][D][D]D.d[d]... - comma-separated (but without space inside the string) lat/long degrees
 * as decimal fraction, Proj does not matter Note that the spaces are relevant for parsing.
 *
 * @param *coord_input String to be parsed
 * @param output_projection Desired projection of the result
 * @param *result For returning result
 * @returns The lenght of the parsed string
 */

int coord_parse(const char *coord_input, enum projection output_projection, struct coord *result) {
    char *proj = NULL, *s, *co;
    const char *str = coord_input;
    int args, ret = 0;
    struct coord_geo g;
    struct coord c, offset = {0};
    enum projection str_pro = projection_none;
    int comma_as_sep = 0;

    dbg(lvl_debug, "enter('%s',%d,%p)", coord_input, output_projection, result);
    s = strchr(str, ' ');
    if (s == NULL) {
        comma_as_sep = 1;
        s = strchr(str, ',');
    }
    co = strchr(str, ':');
    if (co && co < s) {
        proj = g_malloc(co - str + 1);
        g_strlcpy(proj, str, 1 + co - str);
        dbg(lvl_debug, "projection=%s", proj);
        str = co + 1;
        s = strchr(str, comma_as_sep ? ',' : ' ');
        if (!strcmp(proj, "geo"))
            str_pro = projection_none;
        else {
            str_pro = projection_from_name(proj, &offset);
            if (str_pro == projection_none) {
                dbg(lvl_error, "Unknown projection: %s", proj);
                goto out;
            }
        }
    }
    if (!s) {
        ret = 0;
        goto out;
    }
    while (*s == ' ') {
        s++;
    }
    if (!comma_as_sep && (!strncmp(s, "0x", 2) || !strncmp(s, "-0x", 3))) {
        args = sscanf(str, "%i %i%n", &c.x, &c.y, &ret);
        if (args < 2)
            goto out;
        dbg(lvl_debug, "str='%s' x=0x%x y=0x%x c=%d", str, c.x, c.y, ret);
        dbg(lvl_debug, "rest='%s'", str + ret);

        if (str_pro == projection_none)
            str_pro = projection_mg;
        if (str_pro != output_projection) {
            transform_to_geo(str_pro, &c, &g);
            transform_from_geo(output_projection, &g, &c);
        }
        *result = c;
    } else if (!comma_as_sep && (*s == 'N' || *s == 'n' || *s == 'S' || *s == 's')) {
        double lng, lat;
        char ns, ew;
        dbg(lvl_debug, "str='%s'", str);
        args = sscanf(str, "%lf %c %lf %c%n", &lat, &ns, &lng, &ew, &ret);
        dbg(lvl_debug, "args=%d", args);
        dbg(lvl_debug, "lat=%f %c lon=%f %c", lat, ns, lng, ew);
        if (args < 4)
            goto out;
        dbg(lvl_debug, "projection=%d str_pro=%d projection_none=%d", output_projection, str_pro, projection_none);
        if (str_pro == projection_none) {
            g.lat = floor(lat / 100);
            lat -= g.lat * 100;
            g.lat += lat / 60;
            g.lng = floor(lng / 100);
            lng -= g.lng * 100;
            g.lng += lng / 60;
            if (ns == 's' || ns == 'S')
                g.lat = -g.lat;
            if (ew == 'w' || ew == 'W')
                g.lng = -g.lng;
            dbg(lvl_debug, "transform_from_geo(%f,%f)", g.lat, g.lng);
            transform_from_geo(output_projection, &g, result);
            dbg(lvl_debug, "result 0x%x,0x%x", result->x, result->y);
        }
        dbg(lvl_debug, "str='%s' x=%f ns=%c y=%f ew=%c c=%d", str, lng, ns, lat, ew, ret);
        dbg(lvl_debug, "rest='%s'", str + ret);
    } else if (!comma_as_sep && (str_pro == projection_utm)) {
        double x, y;
        args = sscanf(str, "%lf %lf%n", &x, &y, &ret);
        if (args < 2)
            goto out;
        c.x = x + offset.x;
        c.y = y + offset.y;
        if (str_pro != output_projection) {
            transform_to_geo(str_pro, &c, &g);
            transform_from_geo(output_projection, &g, &c);
        }
        *result = c;
    } else if (comma_as_sep) {
        // When entering coords like google's format, we actually get strings like "52.5219,19.4127"
        double lng, lat;
        args = sscanf(str, "%lf,%lf%n", &lat, &lng, &ret);
        if (args < 2)
            goto out;
        dbg(lvl_debug, "str='%s' x=%f y=%f  c=%d", str, lng, lat, ret);
        dbg(lvl_debug, "rest='%s'", str + ret);
        g.lng = lng;
        g.lat = lat;
        transform_from_geo(output_projection, &g, result);
    } else {
        double lng, lat;
        args = sscanf(str, "%lf %lf%n", &lng, &lat, &ret);
        if (args < 2)
            goto out;
        dbg(lvl_debug, "str='%s' x=%f y=%f  c=%d", str, lng, lat, ret);
        dbg(lvl_debug, "rest='%s'", str + ret);
        g.lng = lng;
        g.lat = lat;
        transform_from_geo(output_projection, &g, result);
    }
    ret += str - coord_input;
    dbg(lvl_info, "ret=%d delta=%d ret_str='%s'", ret, GPOINTER_TO_INT(str - coord_input), coord_input + ret);
out:
    g_free(proj);
    return ret;
}

/**
 * A wrapper for coord_parse that also returns the projection.
 * For parameters see coord_parse.
 */

int pcoord_parse(const char *c_str, enum projection pro, struct pcoord *pc_ret) {
    struct coord c;
    int ret;
    ret = coord_parse(c_str, pro, &c);
    pc_ret->x = c.x;
    pc_ret->y = c.y;
    pc_ret->pro = pro;
    return ret;
}

void coord_print(enum projection pro, struct coord *c, FILE *out) {
    unsigned int x;
    unsigned int y;
    char *sign_x = "";
    char *sign_y = "";

    if (c->x < 0) {
        x = -c->x;
        sign_x = "-";
    } else {
        x = c->x;
    }
    if (c->y < 0) {
        y = -c->y;
        sign_y = "-";
    } else {
        y = c->y;
    }
    fprintf(out, "%s: %s0x%x %s0x%x\n", projection_to_name(pro), sign_x, x, sign_y, y);
    return;
}

/**
 * @brief Converts a lat/lon into a text formatted text string.
 * @param lat The latitude (if lat is 360 or greater, the latitude will be omitted)
 * @param lng The longitude (if lng is 360 or greater, the longitude will be omitted)
 * @param fmt The format to use:
 *    @li DEGREES_DECIMAL_ABSOLUTE=>Degrees with decimal places, i.e. -20.500000 -110.500000 (max: 22 bytes)
 *    @li DEGREES_DECIMAL=>Degrees with decimal places, i.e. 20.500000°N 110.500000°E (max: 26 bytes)
 *    @li DEGREES_MINUTES=>Degrees and minutes, i.e. 20°30.0000' N 110°30.0000' E (max: 30 bytes)
 *    @li DEGREES_MINUTES_SECONDS=>Degrees, minutes and seconds, i.e. 20°30'30.00" N 110°30'30.00" E (max: 32 bytes)
 *    @li DEGREES_MINUTES_SECONDS_BRIEF=>Degrees, minutes and seconds but with the shortest possible string, i.e.
 * 20°30'30"N 110°30'30"E (max 24 bytes)
 * @param[out] buffer A buffer large enough to hold the output (bearing in mind '°' uses 2 bytes in UTF-8).
 *                    Maximum size depends on the format, see values above, and add an extra character for the
 * terminating NUL character
 * @param size The size of the buffer
 * @param[in] sep The separator to use (if needed) between latitude and longitude (if NULL we will use a space)
 *
 */
void coord_format_with_sep(float lat, float lng, enum coord_format fmt, char *buffer, int size, const char *sep) {

    char lat_c = 'N';
    char lng_c = 'E';
    long lat_units, lng_units;
    int size_used = 0;
    if (sep == NULL)
        sep = " ";

    if (fmt == DEGREES_DECIMAL_ABSOLUTE) {
        if (lat < 360)
            size_used += g_snprintf(buffer + size_used, size - size_used, "%02.6f", lat);
        if ((lat < 360) && (lng < 360))
            size_used += g_snprintf(buffer + size_used, size - size_used, "%s", sep);
        if (lng < 360)
            size_used += g_snprintf(buffer + size_used, size - size_used, "%03.7f", lng);
        return;
    }

    if (lng < 0) {
        lng = -lng;
        lng_c = 'W';
    }
    if (lat < 0) {
        lat = -lat;
        lat_c = 'S';
    }

    if (fmt == DEGREES_DECIMAL) {
        if (lat < 360)
            size_used += g_snprintf(buffer + size_used, size - size_used, "%02.6f°%c", lat, lat_c);
        if ((lat < 360) && (lng < 360))
            size_used += g_snprintf(buffer + size_used, size - size_used, "%s", sep);
        if (lng < 360)
            size_used += g_snprintf(buffer + size_used, size - size_used, "%03.7f°%c", lng, lng_c);
        return;
    }
    /* Round to the last printed digit first and split that, so a value that rounds up carries into the
     * minutes and degrees instead of being printed as 60. */
    switch (fmt) {
    case DEGREES_MINUTES:
        if (lat < 360) {
            lat_units = lround(lat * 600000.0); /* 1/10000 of a minute */
            size_used += g_snprintf(buffer + size_used, size - size_used, "%02ld°%07.4f' %c", lat_units / 600000,
                                    (lat_units % 600000) / 10000.0, lat_c);
        }
        if ((lat < 360) && (lng < 360))
            size_used += g_snprintf(buffer + size_used, size - size_used, "%s", sep);
        if (lng < 360) {
            lng_units = lround(lng * 600000.0);
            size_used += g_snprintf(buffer + size_used, size - size_used, "%03ld°%07.4f' %c", lng_units / 600000,
                                    (lng_units % 600000) / 10000.0, lng_c);
        }
        break;
    case DEGREES_MINUTES_SECONDS:
        if (lat < 360) {
            lat_units = lround(lat * 360000.0); /* 1/100 of a second */
            size_used += g_snprintf(buffer + size_used, size - size_used, "%02ld°%02ld'%05.2f\" %c", lat_units / 360000,
                                    lat_units / 6000 % 60, (lat_units % 6000) / 100.0, lat_c);
        }
        if ((lat < 360) && (lng < 360))
            size_used += g_snprintf(buffer + size_used, size - size_used, "%s", sep);
        if (lng < 360) {
            lng_units = lround(lng * 360000.0);
            size_used += g_snprintf(buffer + size_used, size - size_used, "%03ld°%02ld'%05.2f\" %c", lng_units / 360000,
                                    lng_units / 6000 % 60, (lng_units % 6000) / 100.0, lng_c);
        }
        break;
    case DEGREES_MINUTES_SECONDS_BRIEF:
        if (lat < 360) {
            lat_units = lround(lat * 3600.0); /* seconds */
            size_used += g_snprintf(buffer + size_used, size - size_used, "%ld°%ld'%ld\"%c", lat_units / 3600,
                                    lat_units / 60 % 60, lat_units % 60, lat_c);
        }
        if ((lat < 360) && (lng < 360))
            size_used += g_snprintf(buffer + size_used, size - size_used, "%s", sep);
        if (lng < 360) {
            lng_units = lround(lng * 3600.0);
            size_used += g_snprintf(buffer + size_used, size - size_used, "%ld°%ld'%ld\"%c", lng_units / 3600,
                                    lng_units / 60 % 60, lng_units % 60, lng_c);
        }
        break;
    /* compiler warned about those not being handled. What to do with them?*/
    case DEGREES_DECIMAL_ABSOLUTE:
    case DEGREES_DECIMAL:
        break;
    }
}

/**
 * @brief Converts a lat/lon into a text formatted text string.
 * @param lat The latitude (if lat is 360 or greater, the latitude will be omitted)
 * @param lng The longitude (if lng is 360 or greater, the longitude will be omitted)
 * @param fmt The format to use.
 *    @li DEGREES_DECIMAL=>Degrees with decimal places, i.e. 20.500000°N 110.500000°E
 *    @li DEGREES_MINUTES=>Degrees and minutes, i.e. 20°30.0000' N 110°30.0000' E
 *    @li DEGREES_MINUTES_SECONDS=>Degrees, minutes and seconds, i.e. 20°30'30.00" N 110°30'30.00" E
 *    @li DEGREES_MINUTES_SECONDS_BRIEF=>Degrees, minutes and seconds but with the shortest possible string, i.e.
 * 20°30'30"N 110°30'30"E
 * @param[out] buffer A buffer large enough to hold the output + a terminating NUL character (up to 31 bytes)
 * @param size The size of the buffer
 *
 */
inline void coord_format(float lat, float lng, enum coord_format fmt, char *buffer, int size) {
    coord_format_with_sep(lat, lng, fmt, buffer, size, NULL);
}

/**
 * @brief Converts a WGS84 coordinate pair to its string representation.
 *
 * This function takes a coordinate pair with latitude and longitude in degrees and converts them to a
 * string of the form {@code 45°28'0"N 9°11'26"E}.
 *
 * @param gc A WGS84 coordinate pair
 * @param[out] buffer A buffer large enough to hold the output + a terminating NUL character (at least 25 bytes)
 * @param size The size of the buffer
 * @param[in] sep The separator to use (if needed) between latitude and longitude (if NULL we will use a space)
 */
inline void coord_geo_format_short(const struct coord_geo *gc, char *buffer, int size, char *sep) {
    dbg_assert(gc != NULL);
    coord_format_with_sep(gc->lat, gc->lng, DEGREES_MINUTES_SECONDS_BRIEF, buffer, size, sep);
}

/**
 * @brief Converts an integer mercator coordinate pair to its string representation.
 *
 * This function takes a coordinate pair, transforms it to WGS84 and converts it to a string of the form
 * {@code 45°28'0"N 9°11'26"E}.
 *
 * @param pc Coordinates as integer mercator
 * @param[out] buffer A buffer large enough to hold the output + a terminating NUL character (at least 25 bytes)
 * @param size The size of the buffer
 * @param[in] sep The separator to use (if needed) between latitude and longitude (if NULL we will use a space)
 */
inline void pcoord_format_degree_short(const struct pcoord *pc, char *buffer, int size, char *sep) {
    dbg_assert(pc != NULL);
    struct coord_geo g;
    struct coord c;
    c.x = pc->x;
    c.y = pc->y;
    transform_to_geo(pc->pro, &c, &g);
    coord_format_with_sep(g.lat, g.lng, DEGREES_MINUTES_SECONDS_BRIEF, buffer, size, sep);
}

/**
 * @brief Converts an integer mercator coordinate pair to its string representation.
 *
 * This function takes a coordinate pair, transforms it to WGS84 and converts it to a string of the form
 * {@code 45.28 -9.114333}.
 *
 * @param pc Coordinates as integer mercator
 * @param[out] buffer A buffer large enough to hold the output + a terminating NUL character (at least 23 bytes)
 * @param size The size of the buffer
 * @param[in] sep The separator to use (if needed) between latitude and longitude (if NULL we will use a space)
 */
inline void pcoord_format_absolute(const struct pcoord *pc, char *buffer, int size, char *sep) {
    dbg_assert(pc != NULL);
    struct coord_geo g;
    struct coord c;
    c.x = pc->x;
    c.y = pc->y;
    transform_to_geo(pc->pro, &c, &g);
    coord_format_with_sep(g.lat, g.lng, DEGREES_DECIMAL_ABSOLUTE, buffer, size, sep);
}

/**
 * @brief Generate a hash from a struct coord pointed by key
 *
 * @param[in] key A pointer to the struct coord to hash
 * @return The resulting hash
 */
unsigned int coord_hash(const void *key) {
    const struct coord *c = key;
    return c->x ^ c->y;
}

/**
 * @brief Test if two struct coord structures are equal
 *
 * @param[in] a A pointer to the first struct coord
 * @param[in] b A pointer to the second struct coord
 *
 * @return TRUE if a and b are equal, FALSE otherwise
 */
int coord_equal(const void *a, const void *b) {
    const struct coord *c_a = a;
    const struct coord *c_b = b;
    if (c_a->x == c_b->x && c_a->y == c_b->y)
        return TRUE;
    return FALSE;
}

/** @} */
