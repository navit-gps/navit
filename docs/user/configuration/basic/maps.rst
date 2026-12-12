.. _maps_options:

Map Options
===========

Navit can read various map formats, and can even show multiple maps at a time. This is done by defining a mapset. Each mapset can have one or more maps.


Mapset Configuration
--------------------

To configure maps in Navit, you use the ``<mapset>`` tag containing one or more ``<map>`` tags:

.. code-block:: xml

   <mapset>
     <map type="binfile" enabled="yes" data="/var/navit/maps/uk.bin" />
     <map type="binfile" enabled="yes" data="/var/navit/maps/france.bin" />
     <map type="binfile" enabled="yes" data="/var/navit/maps/*.bin" />
   </mapset>


Using Wildcards
---------------

You can use wildcards to include multiple map files from a directory:

.. code-block:: xml

   <maps type="binfile" enabled="yes" data="$NAVIT_SHAREDIR/maps/*.bin"/>


Map Attributes
--------------

The ``<map>`` tag supports the following attributes:

- **type**: Map format (e.g., "binfile" for binary files)
- **enabled**: Whether the map is enabled ("yes" or "no")
- **data**: Path to the map file (supports wildcards)


Multiple Maps
-------------

Navit can display multiple maps simultaneously. You can enable or disable specific maps at runtime using the GTK GUI.


Getting Maps
------------

Prebuilt Navit maps are available from the `GH Actions Mapserver
<https://github.com/navit-gps/gh-actions-mapserver/releases/latest>`__.
The :ref:`OpenStreetMap Quick Start <quick_start>` explains how to add
one to your mapset.


See Also
--------

- :doc:`Coordinate format </user/configuration/Coordinate_format>` for coordinate format options
- :doc:`advanced options </user/configuration/advanced/options>` for advanced configuration options
