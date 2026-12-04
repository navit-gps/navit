/**
 * Navit, a modular navigation system.
 * Copyright (C) 2005-2026 Navit Team
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public License
 * version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with this program; if not, write to the
 * Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA  02110-1301, USA.
 */

#ifndef NAVIT_KALMAN_H
#define NAVIT_KALMAN_H

struct kalman_filter;

/**
 * @brief Create a Kalman filter instance.
 *
 * @return A new filter, or NULL if memory allocation failed.
 */
struct kalman_filter *kalman_new(void);

/**
 * @brief Destroy a Kalman filter instance.
 *
 * @param kf Filter to destroy.
 */
void kalman_destroy(struct kalman_filter *kf);

/**
 * @brief Reset the filter state while preserving the simulated clock.
 *
 * @param kf Filter to reset.
 */
void kalman_reset(struct kalman_filter *kf);

/**
 * @brief Feed a position and optional velocity measurement into the filter.
 *
 * Coordinates and velocities must be expressed in the active map projection.
 * The first call initializes the state. Subsequent calls predict over @p dt
 * seconds and update the state; if @p dt is not positive, elapsed wall or
 * simulated time is used instead.
 *
 * @param kf Filter instance.
 * @param dt Time since the previous measurement in seconds, or 0 to use the clock.
 * @param x Measured x coordinate.
 * @param y Measured y coordinate.
 * @param vx Measured x velocity.
 * @param vy Measured y velocity.
 * @param use_velocity Non-zero to update from velocity, zero for position only.
 */
void kalman_update(struct kalman_filter *kf, double dt, double x, double y, double vx, double vy, int use_velocity);

/**
 * @brief Get the filtered heading.
 *
 * @param kf Filter instance.
 * @return Heading in degrees in the range [0, 360). At standstill the last
 *         valid heading is retained.
 */
double kalman_get_heading(struct kalman_filter *kf);

/**
 * @brief Get the filtered speed.
 *
 * @param kf Filter instance.
 * @return Speed in map-projection units per second.
 */
double kalman_get_speed(const struct kalman_filter *kf);

/**
 * @brief Get the filtered position without extrapolation.
 *
 * @param kf Filter instance.
 * @param[out] x Receives the filtered x coordinate.
 * @param[out] y Receives the filtered y coordinate.
 */
void kalman_get_filtered_position(const struct kalman_filter *kf, double *x, double *y);

/**
 * @brief Override the filtered position.
 *
 * @param kf Filter instance.
 * @param x New x coordinate.
 * @param y New y coordinate.
 */
void kalman_set_position(struct kalman_filter *kf, double x, double y);

/**
 * @brief Override the filtered velocity.
 *
 * @param kf Filter instance.
 * @param vx New x velocity.
 * @param vy New y velocity.
 */
void kalman_set_velocity(struct kalman_filter *kf, double vx, double vy);

/**
 * @brief Set or disable the simulated clock used by @ref kalman_update.
 *
 * @param kf Filter instance.
 * @param now_s Simulated time in seconds since the epoch, or a negative value
 *              to use the wall clock.
 */
void kalman_set_simulated_time(struct kalman_filter *kf, double now_s);

#endif
