.. configuration_vehicle:

Vehicle Options
===============
It's important to understand the separate but linked Navit concepts of a **vehicle** and a :doc:`vehicleprofile </user/configuration/Vehicleprofile>` element. A vehicle defines the source of positional data (suchas a USB GPS device), and how to present that data to the user on the map, where the vehicleprofile defines all aspects of routing.

A simple vehicle definition looks like this:


.. code-block:: xml

  <vehicle name="My" enabled="yes" source="file://dev/ttyS0" active="1"/>


Here some of the available options:

* **active**: If set to 1, makes the vehicle the default active one. Routing, view centering and map redraw would be applied to this one by default. The demo vehicle will not work without being active. Vehicles can also be activated via the gui by switching the vehicle after planning a route.
* **enabled**: If set to yes, Navit connects to the vehicle data source and shows the vehicle on the map.
* **follow**: map follows after "n" gps updates (where n=0 means only when the vehicle leaves the map->saving CPU time)
* **source** : source of GPS (required)
* **profilename**: link the vehicleprofile for this vehicle.

You can have as many vehicles as you like! It's for example useful to
track your friends, etc.

.. do we need to keep this keys or note them elsewhere?
   Obsolete options:
   * **update**: This will force the map to be recentered at your main cursor's position.
   * **color**/**color2**: The color of the cursor is now specified within the cursor tag itself.
   * **animate**: If set to 1, the cursor will be animated as a moving dotted line, to make it easier to see.


GPS
---
Most essential detail is the gps source, that need to be adapted to your local setup.


**Local:**

Windows:

- source="serial:COM2 baud=4800 parity=N data=8 stop=1"

 - For Locosys GT31 (or BGT31 plugged by USB), settings are: source="serial:COM3 baud=38400 parity=N data=8 stop=1" where COM3 should be replaced by the correct COM over USB number.

Windows Mobile:

* source="wince:GPD1:" - using the internal GPS driver, configured from Windows Remote GPS Settings.

 * To use a BT GPS it must be configured as outgoing com port and paired, then selected as hardware port in GPS Settings.
 * To start bluetooth on navit startup add bluetooth="yes". When exiting navit, the previous bluetooth state is recovered.

* source="wince:COM1:" baudrate="57600"

There is useful `SirfTech utility <http://w5.nuinternet.com/s660100031/SirfTech.htm>`_ that can automatically scan existing serial ports trying different baudrates to detect GPS source.

Linux:

* source="file:/dev/rfcomm0"	- BlueTooth GPS
* source="file:/dev/ttyS0"	- serial GPS connected to the first serial port

  (you may need to add the correct baudrate eg.: freerunner source="file:/dev/ttySAC1" baudrate="9600")
* source="gpsd_dbus:"           - via dbus, position reported by gpsd

**Network based:**

If you want to connect multiple tools to your GPS, you need an multiplexer tool, as gpsd or gypsy.

* source="gpsd://host[:port]"	 - gpsd://localhost, the default one, will try to connect to gpsd on localhost
* source="socket:ipaddr:port"    - socket connection (expects nmea stream)
* source="socket:ipaddr:2947:r=1" - connect to gpsd in nmea mode (gpsd versions 2.39 or older)
* source='socket:ipaddr:2947:?WATCH={"enable":true,"nmea":true};' - connect to gpsd in nmea mode (gpsd versions newer than 2.39)
* source="gypsy://connectstring" - gypsy

**Tricks:**

* source="file:/home/myhome/mynmea.log" : here, navit will replay the nmea logfile (under Windows it is currently not possible in Navit)
* source="pipe:/usr/bin/gpspipe -r" - any executable that produces NMEA output - gpsbabel, gpspipe, ...
* source="demo://" : to use the demo vehicle. Set your Position and Destination, and vehicle will follow the calculated route. Useful if you have no nmea data source. A demo vehicle spec could look like this:

.. code-block:: xml

  <vehicle name="Demo" profilename="car" enabled="yes" active="yes" source="demo://" follow="1"/>

* source="null://" : no GPS at all

Logging tracks
--------------
To record your trip , you can add a sub-instance "log" to the vehicle. It is possible to add multiple logs.


.. code-block:: xml

 <log type="gpx" data="track_%Y%m%d%i.gpx" flush_size="1048576" flush_time="900" />
 <log type="nmea" data="track_%Y%m%d%i.nmea" flush_size="1048576" flush_time="900" />


This will give a log file named YearMonthDaySequencenumber.gpx/.nmea which will be kept in memory and flushed to disk when it is 1048576 bytes large or the oldest data is older than 900 seconds.
.. how to define, where the file get's stored?

To display your track for more than one hour, you must use ``binfile`` to create a cache file that get's display
.. do I need to add it as a map source?

.. code-block:: xml

 <log type="binfile" data="track.bin" flush_size="0"/>


For customizing what is stored in the GPX log, the ``log`` tag supports an
``attr_types`` attribute with a comma-separated list of values. Make sure
not to use any spaces after the commas, as this will break parsing and the
attribute after the space will be missing.

Values marked with a ``*`` denote values that are GPS device dependent and
will only be stored if your GPS device actually reports it.

+-----------------------+-----------------+------------------------+
| Attribute type        | Device-specific | Meaning                |
+=======================+=================+========================+
| position_time_iso8601 |                 | Store the current time |
|                       |                 | in ISO8601 format      |
+-----------------------+-----------------+------------------------+
| position_direction    | *               | Store the current      |
|                       |                 | direction              |
+-----------------------+-----------------+------------------------+
| position_speed        | *               | Store the current      |
|                       |                 | speed                  |
+-----------------------+-----------------+------------------------+
| profilename           |                 | Save the ID of the     |
|                       |                 | active vehicleprofile  |
|                       |                 | with the track points  |
+-----------------------+-----------------+------------------------+
| position_radius       | *               | Stores the estimated   |
|                       |                 | position error radius  |
+-----------------------+-----------------+------------------------+
| position_height       | *               | Elevation in meters    |
+-----------------------+-----------------+------------------------+
| position_sats_used    | *               | Satellites used to     |
|                       |                 | determine position     |
+-----------------------+-----------------+------------------------+
| position_hdop         | *               | Horizontal dilution of |
|                       |                 | precision              |
+-----------------------+-----------------+------------------------+

With all options enabled, a gpx file with trackpoints which look like the
following will be created:

.. code-block:: xml

   <trkpt lat="52.207269" lon="-0.935199">
       <time>2010-10-30T13:22:39Z</time>
       <ele>76.875000</ele>
       <sat>10</sat>
       <hdop>0.000000</hdop>
       <course>295.0</course>
       <speed>31.35</speed>
       <extensions>
           <navit:profilename>car</navit:profilename>
       </extensions>
   </trkpt>

Vehicleprofile
--------------
See :doc:`Profiles to add in the navit.xml </user/configuration/Vehicleprofile>`.

Defines the behaviour of the routing and are usually linked to a vehicle section, so switching the "vehicle" (type of mobility) from within Navit, routing also will change its behaviour. This way, it is possible to include steps for pedestrian routing, but to exclude it for bike, horse or car routing. Within the vehicleprofile section, roadprofile sections are used to describe the routing behaviour of different roads. Here's a very basic example:


.. code-block:: xml

  <vehicleprofile name="bike" flags="0x40000000" flags_forward_mask="0x40000000" flags_reverse_mask="0x40000000" maxspeed_handling="1" route_mode="0">
    <roadprofile item_types="path,track_ground" speed="12" >
    </roadprofile>
    <roadprofile item_types="track_gravelled,track_paved,cycleway,street_service,street_parking_lane,street_0,street_1_city,living_street,street_2_city,street_1_land,street_2_land,street_3_city" speed="25" >
    </roadprofile>
    <roadprofile item_types="roundabout" speed="20" />
    <roadprofile item_types="ferry" speed="40" />
  </vehicleprofile>

For details on the flags, see :ref:`vehicle_profile_flags` below.
The speeds are in km/h.

Only the vehicle profile names "car", "bike" and "pedestrian" are translated in the GUI. Others appear as-is from the XML config file.

.. _vehicleprofile_attributes:

Vehicleprofile attributes
^^^^^^^^^^^^^^^^^^^^^^^^^

The ``vehicleprofile`` tag supports the following routing attributes:

* **name** - the name of the profile, used by the ``profilename``
  attribute inside the ``vehicle`` tag.
* **flags** - the road flags (as defined by the AF\_\* constants in
  ``attr.h``) that must be set for a way to be passable for this
  profile. See :ref:`vehicle_profile_flags` for a comprehensive list of
  bit values.
* **flags_forward_mask** - the bits that, in addition to ``flags``, a
  way must *not* have set in order to be used in the forward direction.
  More technically: a way's ``flags`` are ANDed with this mask; the
  result must match ``flags`` or the way must not be used.
* **flags_reverse_mask** - identical to ``flags_forward_mask``, but for
  ways used in the reverse direction.
* **route_depth** - sets which roads to consider for routing, as a
  comma-separated list of ``order:rectsize`` tuples (e.g.
  ``route_depth="4:25%,8:40000,18:10000"``). Order of the tuples is
  insignificant. ``order`` is the depth of roads to consider (highest is
  18); ``rectsize`` is the size of the rectangle (in metres) around each
  waypoint in which these roads are considered, or a percentage of the
  longer side of the route when followed by a ``%`` sign. Increasing
  these values increases time and memory needed to calculate routes.
  On devices with little memory, lower values such as
  ``route_depth="4:15%,8:20000,18:4000"`` can help, but Navit may then
  miss routes that use small roads far away from the waypoints.
* **route_mode** - ``0`` automatically selects between an on-road and an
  off-road route, ``1`` always uses an on-road route, ``2`` always uses
  an off-road route.
* **static_speed** *(km/h)* - the maximum speed at which the vehicle is
  still considered stationary. If the current speed drops below this
  value *and* the distance moved since the previous GPS position stays
  below ``static_distance``, Navit marks the position as static and does
  not update the map or the voice announcements while the vehicle is
  standing still. The default is 3 km/h.
* **static_distance** *(metres)* - the maximum distance moved from the
  previous GPS position at which the vehicle is still considered
  stationary. If the distance moved since the previous position stays
  below this value *and* the speed drops below ``static_speed``, Navit
  marks the position as static. The default is 10 m.

  The two options work together to avoid unnecessary map updates that
  would otherwise be caused by a stationary GPS receiver drifting in
  place. Making the values smaller makes Navit more sensitive to
  movement (it will detect motion sooner).
* **cycle_dismount_penalty** *(tenths of a second)* - the routing cost
  added each time the route passes a barrier that has to be dismounted,
  such as a cycle barrier that the map data marks as passable only by
  dismounting. Raising it makes Navit prefer a detour over dismounting;
  set it to 0 to treat dismounting as free. The default is 300 (30
  seconds).

.. _vehicle_profile_flags:

Vehicle profile flags
^^^^^^^^^^^^^^^^^^^^^

The bits used by the ``flags``, ``flags_forward_mask`` and
``flags_reverse_mask`` attributes are defined by the ``AF_*`` constants in
``attr.h``:

====== ============ ==============================
Bit    Value (hex)  Flag
====== ============ ==============================
0      0x00000001   ``AF_ONEWAY``
1      0x00000002   ``AF_ONEWAYREV``
2      0x00000004   ``AF_SEGMENTED``
3      0x00000008   ``AF_ROUNDABOUT``
4      0x00000010   ``AF_ROUNDABOUT_VALID``
5      0x00000020   ``AF_ONEWAY_EXCEPTION``
6      0x00000040   ``AF_SPEED_LIMIT``
7      0x00000080   ``AF_RESERVED1``
8      0x00000100   ``AF_SIZE_OR_WEIGHT_LIMIT``
9      0x00000200   ``AF_THROUGH_TRAFFIC_LIMIT``
10     0x00000400   ``AF_TOLL``
11     0x00000800   ``AF_SEASONAL``
12     0x00001000   ``AF_UNPAVED``
13     0x00002000   ``AF_FORD``
14     0x00004000   ``AF_UNDERGROUND``
15     0x00008000   ``AF_CYCLE_DISMOUNT``
18     0x00040000   ``AF_HIGH_OCCUPANCY_CAR_ONLY``
19     0x00080000   ``AF_DANGEROUS_GOODS``
20     0x00100000   ``AF_EMERGENCY_VEHICLES``
21     0x00200000   ``AF_TRANSPORT_TRUCK``
22     0x00400000   ``AF_DELIVERY_TRUCK``
23     0x00800000   ``AF_PUBLIC_BUS``
24     0x01000000   ``AF_TAXI``
25     0x02000000   ``AF_HIGH_OCCUPANCY_CAR``
26     0x04000000   ``AF_CAR``
27     0x08000000   ``AF_MOTORCYCLE``
28     0x10000000   ``AF_MOPED``
29     0x20000000   ``AF_HORSE``
30     0x40000000   ``AF_BIKE``
31     0x80000000   ``AF_PEDESTRIAN``
====== ============ ==============================

Bits 16 and 17 are unused.

The names above are C constants from ``attr.h``; the configuration file
only accepts numeric values, written in decimal or hexadecimal
(``0x…``). The following composite masks are handy when a set of vehicles
should share a profile -- use their numeric values in the configuration:

* ``AF_PBH`` = ``0xE0000000`` - pedestrian, bike or horse
  (``AF_PEDESTRIAN | AF_BIKE | AF_HORSE``)
* ``AF_MOTORIZED_FAST`` = ``0x0FF00000`` - all fast motorized vehicles
  (motorcycle, car, high occupancy car, taxi, public bus, delivery truck,
  transport truck and emergency vehicles)
* ``AF_ALL`` = ``0xFFF00000`` - all vehicles
  (``AF_PBH | AF_MOPED | AF_MOTORIZED_FAST``)
* ``AF_NOPASS`` = ``0x00000003`` - both directions of a one-way street
  (``AF_ONEWAY | AF_ONEWAYREV``, also ``AF_ONEWAYMASK``)

For example, ``AF_CAR`` is ``0x04000000`` and ``AF_BIKE`` is
``0x40000000``.

Roadprofile attributes
^^^^^^^^^^^^^^^^^^^^^^
Routing behaviour of different road types is described by ``roadprofile``
elements nested inside a ``vehicleprofile`` (see the example above):

* **item_types** - the types of ways for which this profile is valid
  (e.g. ``steps``).
* **speed** *(km/h)* - the assumed maximum speed of the vehicle on roads
  of this type. It caps the routing speed used to compute travel time,
  so it influences both which route is chosen and the estimated time of
  arrival. If unset, no such cap is applied.
* **maxspeed** *(km/h)* - the speed limit on roads of this type, used as
  a fallback when the map data provides no explicit (OSM) speed limit
  for a road. In that case it caps the routing speed (and is also shown
  by the ``speed_warner`` OSD item as the current speed limit). When a
  road does carry an explicit OSM speed limit, that value takes
  precedence.


