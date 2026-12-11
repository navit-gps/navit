###################
Navit's User Manual
###################

What is Navit?
##############

Navit is an open source (GPL) navigation system with routing engine. Navit is highly customizable in its map layouts, on-screen display and aspects of the routing engine.
Its modular design is capable of using vector maps from OpenStreetMap and other  formats for routing and rendering of the displayed map. It is possible to use multiple maps at the same time.

The user interface is designed to work well with touch screen displays. Points of Interest from the map or a custom feed can be displayed.
The current vehicle position is either read from a gps provider like gpsd or geoclue or from NMEA GPS sensors or from recorded tracks.

The routing engine calculates an optimal route to your destination, it can consider traffic congestion and it generates directions and can emit speech.

Navit currently speaks over 70 languages!


Main Features
-------------

.. image:: navit.png

.. toctree::
   :hidden:
   :glob:
   :numbered:
   :maxdepth: 2
   :caption: Navit User Manual

   user/getting_started
   user/platforms/index
   user/configuration/basic
   user/configuration/advanced
   user/community/index
   user/faq/index

.. toctree::
   :hidden:
   :maxdepth: 2
   :glob:
   :caption: Navit Developer Documentation

   development/index
   development/targets
   development/concepts
   development/guides
   development/programming_guidelines
   development/commit_guidelines
   development/changelog_wrapper

.. toctree::
   :hidden:
   :maxdepth: 1
   :glob:
   :caption: Other Documents

   team
   privacy

.. Indices and tables
.. ------------------

.. * :ref:`genindex`
.. * :ref:`modindex`
.. * :ref:`search`
