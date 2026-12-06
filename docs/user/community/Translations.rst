Translations
============

.. _submitting_translations:

Submitting translations
=======================

Navit uses `gettext <http://en.wikipedia.org/wiki/Gettext>`__ to display
translated text. Gettext uses so-called ".po files" to hold the
translated texts. The .po files for Navit are located in the source tree
under navit/po. In Navit, they have the file ending .po.in (the .po
files are generated from these files during the build).

.. _web_based_translation_tool:

Web-based translation tool
--------------------------

The easiest and preferred way to contribute translations is through
Weblate:

-  https://hosted.weblate.org/projects/navit/

Sign in to Weblate, choose a language, and use the translation editor to
browse and update strings. In case of any questions, please get in contact
with the :ref:`team`.

.. _po.in_files:

.po.in files
------------

Please submit manual translations as patches against the .po.in files.
Before correcting the translations, please update the .po.in file as
described below.

Before working on the translations, it's important for the **po.in files
to be current** - the original texts in the source code change
regularly, and if the .po.in files are not current, you may translate
text that is no longer part of Navit.

During Navit's build, .po files are generated automatically from the
.po.in files under navit/po, taking into account any changed texts in
the source code. To update a .po.in file, just do a complete build (make
all), then copy the [language].po file that was created over the
[language].po.in file. This new .po.in file will contain the strings as
they appear in the source code, along with the old translations from the
previous .po.in file. Old translations for texts that no longer occur in
the source code will appear commented out (with a leading "#"). New
strings from the source code will have empty translations.

You can now correct/add translations, possibly using the old
translations.

.. _developers_with_commit_access:

Developers with commit access
-----------------------------

Even if you have commit access, please ensure your translations go
through Weblate! Otherwise the next update from Weblate may overwrite
your work. Translating through Weblate also makes your changes visible to
other translators and avoids duplicate work.

Weblate can be used online or offline. For offline work, export the
translation file from Weblate, edit the .po file locally, and upload it
back to Weblate. Base your changes on a recent export so that you do not
inadvertently revert translations made by others.

To update the .po.in files in the source tree from Weblate:

-  Export the latest translations for the language from Weblate and copy
   the .po file into your source tree.
-  Build Navit (for whichever platform you like) – this will regenerate
   the .po files in your build directory.
-  Rename the regenerated .po files to .po.in and copy them over the
   existing ones in the Navit code tree.
-  Review the resulting diff and commit the changes to Git, then open a
   pull request against the Navit repository.

Dictionary
==========

To have a consistent user experience, we have a dictionary of terms used
in different places in our application. Please refer to this dictionary
for translations.

============ ================
English      German
============ ================
Bookmark     Lesezeichen
Waypoint     Wegpunkt
street, road | Straße
             | Straßenverlauf
exit         Ausfahrt
ramp         Auffahrt
roundabound  Kreisverkehr
position     Standort
roadbook     Wegbeschreibung
destination  Ziel
navigation   Navigation
position     Position
command      Befehl
Point        ?Punkt
Map point    ?Kartenpunkt
screen coord Bildschirm
settings     Einstellungen
vehicle      Fahrzeug
\
============ ================

.. _not_to_translate:

Not to translate
----------------

-  (OSM) "tag"
-  "POI"
