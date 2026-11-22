Quickstart guide
================

Basics
''''''

This page aims to point out the most common options which a first-time user may want to change - power users may want to consult the :doc:`advanced`.

The ideal Navit setup consists of:

1. A device running Navit (see :doc:`../platforms/index` if you haven't already)
2. A display to show the map and navigation instructions
3. A GPS receiver to let Navit know where you are

Setting up Navit is done by editing a configuration file called "**navit.xml**".

Navit comes **shipped** with a default ``navit.xml`` together with ``navit_layout_*.xml`` files that are stored at various locations (depending on your system).

Currently Navit doesn't provide a graphical tool to change settings, so you have to edit the configuration manually with a text editor.

Editing XML configuration files is simple - they are just plain text XML files that can be edited with any editor.
Just remember to turn off 'save UTF8 byte mark' in Preferences or navit may complain very much on the first byte of the file.

.. hint::
    If you are unfamiliar with XML files you can take a look at `Learn XML in Y minutes <https://learnxinyminutes.com/docs/xml/>`__

The Navit Configuration XML is split into sections with this hierarchy:

.. code-block:: xml

	<config>
		<plugins></plugins>
		<navit>
			<osd></osd>
			<vehicle></vehicle>
			<vehicleprofile></vehicleprofile>
			<mapset></mapset>
			<layout></layout>
		</navit>
	</config>


For Linux-like OSes:
 * in ``~/.navit/``: e.g: ``/home/myusername/.navit/navit.xml`` (This is probably to best place to customize your settings!)
 * in ``/usr/share/navit`` or ``/etc/navit``

Navit will apply settings in the following order:
 * in the current directory (used on Windows)
 * location supplied as first argument on the command line, e.g.: ``navit /home/myusername/navittestconfig.xml``
 * in the current directory as ``navit.xml.local`` (Used mainly for development)
 * in the system configuration-directory

.. note::
    In any case, you have to **adapt settings** to your system!
    This includes especially GPS, map provider and vehicle.



*******************
Basic Configuration
*******************

Currently Navit doesn't provide a graphical tool to change settings, so you have to do the changes manually using a texteditor.
Get a supported map package
---------------------------

Navit can use different :doc:`maps/index` formats, including free `OpenStreetMap` data. Download a map for your desired area and store it in a local folder (such as ``navit/maps`` or ``/usr/share/navit/maps``).

Install TTS
-----------

To get speech support, you need to install a text-to-speech tool such as
**espeak**, **mbrola**, **festival**, **pico2wave** or **piper-tts**.
These tools can be invoked from the command line. Test your setup by
invoking the tools manually, e.g.:

For installation notes and configuration examples, see :ref:`speech_engines`.

.. code-block:: bash

  espeak "This is a text!"

On some systems Navit comes with integrated espeak support, so you don't need to download it separately.

Connect GPS
-----------

Connect your GPS receiver. The exact procedure depends on the type of GPS device and how you connect it to your computer. On Linux/Unix systems, your GPS should typically show up as a character device in the ``/dev`` folder. Most GPS receivers output position in NMEA format, which can be used directly in Navit or via a GPS daemon such as **gpsd**.

A simple way to test whether your GPS receiver works and outputs NMEA data is to dump its output to a console. For example, if your GPS receiver is at ``/dev/rfcomm0``:

.. code-block:: bash

   cat /dev/rfcomm0

The output should give you steady NMEA position updates. You can feed this information into **gpsd**/**xgps** or **QLandkarte** to see a graphical representation of your position.

*******************
Basic Configuration
*******************

Please open your current **navit.xml** file and do the following steps:

Setup proper startup-position
-----------------------------
On Navit's very first startup, it needs a **center** to look at on the map. By default this is set to Munich in Germany (at latitude 48.08 and longitude, which is conveniently covered by the sample map created on installation).

.. code-block:: xml

   <navit center="4808 N 1134 E" />

See furthermore: :doc:`basic/general`


Setup GPS
---------
Add the GPS connection

.. code-block:: xml

   <vehicle name="My" enabled="yes" source="file://dev/ttyS0" active="1"/>

See furthermore: :doc:`basic/vehicle`


Enable Map
----------
Just change the map entry corresponding to your local folders

.. code-block:: xml

  <map type="binfile" enabled="yes" data="/var/navit/maps/uk.bin" />

**********************
Advanced Configuration
**********************

After those first setup there is probably a lot more you might want to tinker with.
There are many more options, including debugging, specific plugins, speech announcements, trip logging, ...

See :doc:`advanced`

.. toctree::
   :hidden:


   basic/general
   basic/display
   basic/vehicle
   basic/maps
   basic/layout

:doc:`basic/general`

:doc:`basic/display`

:doc:`basic/vehicle`

:doc:`basic/maps`

:doc:`basic/layout`
