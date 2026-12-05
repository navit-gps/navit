.. _configuration_general:

General Options
===============

Configuration File
------------------
Navit is configured via an XML file, by default called ``navit.xml``. A specific file can be passed with ``-c <file>`` or as a positional argument on the command line; in that case only that file is tried.

Otherwise, Navit searches for the configuration file in the following order, using the first one found:

1. ``~/.navit/navit.xml``
2. ``navit.xml.local`` in the current directory
3. ``navit.xml`` in the current directory
4. ``$NAVIT_SHAREDIR/navit.xml.local``
5. ``$NAVIT_SHAREDIR/navit.xml``
6. ``/etc/navit/navit.xml`` (non-Windows only)

If none exist, Navit exits with an error.

In a default installation, Navit ships a preconfigured ``navit.xml`` under ``$NAVIT_SHAREDIR``. To customise your setup, copy it to ``~/.navit/navit.xml`` and edit from there.

Navit saves selected user settings, including the active layout, vehicle profile, and map view options, in
``navit-settings.ini`` in its user data directory. These saved values take precedence over the corresponding defaults
in the XML configuration. If any byte in the main configuration or an included XML file changes (including comments
or formatting), Navit discards the saved settings and uses the updated configuration.

Settings which affect Navit's general behaviour are located within the ``<navit .. >`` tag. In a default installation, the ``navit`` tag looks like this:

.. code-block:: xml

	<navit center="11.5666 48.1333" zoom="256" tracking="1" orientation="-1" recent_dest="250" drag_bitmap="0" default_layout="Car">


Some common attributes are discussed below. For more advanced features, see :doc:`advanced options </user/configuration/advanced/options>`.

Initial map position
--------------------
On Navit's very first startup, it needs a **center** to look at on the map. By default this is set to Munich in Germany, which is conveniently covered by the sample map created on installation.

.. code-block:: xml

	center="11.5666 48.1333"

Coordinates can be written in different formats; see :doc:`Coordinate format </user/configuration/Coordinate_format>` for the full list.
To determine a specific latitude and longitude for your location you can use http://itouchmap.com/latlong.html.
Usually, changing the "center" setting is not necessary, since it is only used during the first start.
On subsequent starts, Navit will remember the last map position (stored in "center.txt") and ignore the "center" setting.

When Navit starts, it will display the map at a pre-defined **zoom**. The default zoom level is 256. The lower the value, the closer you will be zoomed in.

.. code-block:: xml

	zoom="256"

For those using the SDL GUI, a level of 128 is recommended.

.. code-block:: xml

	zoom="128"

Note that once Navit has started, the zoom level can be altered using :doc:`OSD </user/configuration/OSD>` or menu items.


Use the **orientation** attribute to orient the map in either the direction of travel, or oriented North. To orient the map in the direction of travel:

.. code-block:: xml

	orientation="-1"

or to orient North:

.. code-block:: xml

	orientation="0"

Orienting the map North whilst in 3D mode will provide visually confusing results, and is not recommended. When in 3D mode, it's best to have the map oriented in the direction of travel.

Autozoom
--------
Navit has the ability to **autozoom** the map in or out dependent upon your speed.

.. code-block:: xml

	autozoom_active="1"

To de-activate autozoom:

.. code-block:: xml

	autozoom_active="0"

.. _initial_3d_pitch:

3D pitch
--------
Navit has the capability to display either a 2D map (bird's eye perspective) or a 3D map (some amount of tilt looking to the horizon). Navit's default configuration is to startup in the 2D perspective but it is possible to specify that Navit start with a 3D perspective. The amount of tilt is specified by setting the value of ``pitch``.

The **pitch** value defines default camera tilting, with a value from 0 to 359. Note that usable values lie between 0 and 90 where 0 is bird's eye perspective looking down and 90 is human perspective looking forward. Also note that values closer to 90 will slow down map drawing, because the line of sight gets longer and longer and more objects are seen.

For example, the following added to the ``navit`` tag will force Navit to start with a pitch of 30 degrees:

.. code-block:: xml

	pitch="30"

Imperial units
--------------
By default, Navit uses the metric system of measurements when displaying or announcing distances, speeds etc. However, you can configure Navit to display and announce these values in imperial units. Simply add an ``imperial`` attribute to the Navit tag, and set its value to 1, as shown below:

.. code-block:: xml

	imperial="1"

Speeds should now be displayed in units of miles-per-hour, whilst distances are converted to miles (large distances) and feet (small distances).

Default layout
--------------
When no specific layout has been specified by the user, Navit uses a default layout to draw maps.
The ``default_layout`` attribute of the navit tag allows to specify which layout to use as default;

.. code-block:: xml

	default_layout="Car"

This string should match the ``name`` attribute of the required ``<layout>`` tag.

See :doc:`layout options </user/configuration/basic/layout>` for more details.
