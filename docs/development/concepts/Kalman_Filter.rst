.. _kalman_filter:

Kalman Filter
=============

The tracking module can run a constant-acceleration Kalman filter over the
GPS position and velocity. It reduces position jitter and stabilises the
reported heading, especially at low speed.

The filter is used when the tracking projection is ``projection_mg``
(Mercator). Other projections keep the raw GPS position because the filter
needs the projection's ground scale to convert metres per second into
projection units.

State and inputs
----------------

The filter state contains position and velocity. Every fix is used as a
position measurement. The vehicle speed and course are converted to a
velocity measurement with ``transform_scale()``, which supplies the
Mercator scale factor at the current latitude. Low and zero speeds are also
fed to the filter; the larger velocity uncertainty at low speed keeps the
measurement from dominating the estimate.

Measurements
------------

Position and velocity are fused in a single update. The velocity innovation
is checked against a chi-square gate. If the velocity measurement is not
plausible, the filter falls back to a position-only update instead of
following a heading spike.

Heading
-------

``kalman_get_heading()`` returns the filtered heading in degrees clockwise
from north, in the range 0 to 360. At standstill the last valid heading is
retained rather than resetting to north.

Recovery
--------

The filter is reset when the position becomes invalid or when the vehicle
changes. This prevents a stale state from being predicted across gaps or
between different data sources.

Time
----

The integration passes the GPS fix time to the filter when it is available.
If no usable fix time is present, the filter falls back to the wall clock
and clamps the prediction interval to a safe maximum.

Limitations
-----------

* Only ``projection_mg`` is supported.
* The tuning constants live in ``navit/kalman.c``.
