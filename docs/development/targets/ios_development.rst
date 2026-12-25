iOS development
===============

Run the commands below from the root of the Navit source tree on a Mac.
Use a separate build directory for each generator and SDK. CMake caches
the toolchain, architecture and signing settings in that directory.

Build tools
-----------

Select an Xcode installation with the macOS, iOS and iOS Simulator SDKs.
Install the tools below with either Homebrew or MacPorts. The commands
cover the default build, including translations and the native macOS
``maptool``. Run CMake in the same shell after setting ``PATH``.

Homebrew
~~~~~~~~

.. code:: bash

   brew install cmake libxslt librsvg imagemagick
   brew install ninja gettext
   brew install pkgconf glib protobuf-c
   export PATH="$(brew --prefix libxslt)/bin:$(brew --prefix gettext)/bin:$PATH"

Homebrew keeps ``libxslt`` outside its usual executable directory. The
``PATH`` setting makes its ``xsltproc`` available to CMake on both Intel
and Apple silicon Macs.

MacPorts
~~~~~~~~

.. code:: bash

   sudo port install cmake libxslt librsvg ImageMagick7
   sudo port install ninja gettext
   sudo port install pkgconfig glib2 protobuf-c
   export PATH="/opt/local/lib/ImageMagick7/bin:/opt/local/bin:$PATH"

The default MacPorts prefix is ``/opt/local``. Adjust it for a custom
installation. The ``ImageMagick7`` directory provides the ``convert``
command used by the build.

Package requirements
~~~~~~~~~~~~~~~~~~~~

* Both generators require CMake 3.18 or newer. The build uses
  ``xsltproc`` from ``libxslt`` to generate the XML configuration,
  ``rsvg-convert`` from ``librsvg`` for SVG images and ImageMagick's
  ``convert`` for XPM images. If you already use Saxon, you can use
  it in place of ``xsltproc``.
* Install ``ninja`` for ``scripts/build_ios.sh``. Xcode builds use
  Xcode for the app and Unix Makefiles for the macOS tool.
* GNU ``gettext`` supplies ``xgettext``, ``msgmerge`` and ``msgfmt``
  for translations. To skip translations, pass
  ``-DUSE_NATIVE_LANGUAGE_SUPPORT=OFF`` when configuring the build.
* The default ``maptool`` build uses ``pkg-config`` (Homebrew
  ``pkgconf`` or MacPorts ``pkgconfig``), GLib and ``protobuf-c``.
  The latter includes the ``protoc-c`` compiler. Skip this group
  with ``-DBUILD_MAPTOOL=OFF``. For optional LZMA compression,
  install ``xz`` with ``brew install xz`` or ``sudo port install xz``.

Check the tools for the default build before configuring CMake.

.. code:: bash

   cmake --version
   command -v xsltproc rsvg-convert convert xgettext msgmerge msgfmt protoc-c
   pkg-config --modversion glib-2.0 gmodule-2.0 libprotobuf-c

Build directories
-----------------

The simulator uses the Mac's architecture and the ``iphonesimulator``
SDK. The device build uses arm64 and the ``iphoneos`` SDK. Both target
iOS 16.0 or later.

.. list-table::
   :header-rows: 1

   * - Generator
     - Target
     - Build directory
     - Debug app bundle
   * - Ninja
     - Simulator
     - ``build/ios-simulator``
     - ``build/ios-simulator/navit/navit.app``
   * - Ninja
     - Device
     - ``build/ios-device``
     - ``build/ios-device/navit/navit.app``
   * - Xcode
     - Simulator
     - ``build/xcode-ios``
     - ``build/xcode-ios/navit/Debug-iphonesimulator/navit.app``
   * - Xcode
     - Device
     - ``build/xcode-ios-device``
     - ``build/xcode-ios-device/navit/Debug-iphoneos/navit.app``

For an existing Xcode project, check its SDK before reusing the directory.
If you already use ``build/xcode-ios-simulator`` for the simulator, use
that path in place of ``build/xcode-ios`` throughout this guide.

.. code:: bash

   grep '^CMAKE_OSX_SYSROOT:' build/xcode-ios/CMakeCache.txt

Build with Ninja
----------------

Run the build script for the desired target.

.. code:: bash

   scripts/build_ios.sh simulator
   scripts/build_ios.sh device

The script defaults to Debug. Pass additional CMake options after the
target, for example ``-DCMAKE_BUILD_TYPE=Release`` or
``-DNAVIT_IOS_BUNDLE_IDENTIFIER=org.example.navit``.

To install the device bundle on an iPhone or iPad, sign it with an Apple
development identity and a provisioning profile matching the bundle
identifier and device. The script does not configure signing.

GitHub Actions
~~~~~~~~~~~~~~

The **Build Navit Binaries** workflow runs the ``build_ios`` job for
both targets on pushes and pull requests after ``sanity_check`` passes.
Each macOS runner uses ``scripts/build_ios.sh`` and checks the executable's
platform, the bundled configuration and Berlin map, and the host
``maptool``.

Download ``navit-ios-simulator.zip`` or ``navit-ios-device.zip`` from the
workflow run. Each archive contains ``navit.app``. Extract the simulator
bundle before installing it with ``simctl``. The device bundle requires
signing before installation on an iPhone or iPad.

Build maptool for macOS
-----------------------

The ``navit`` target builds ``maptool`` automatically for the Mac running
the build. CMake uses a separate native build directory under ``host``
in each iOS build tree. The tool stays outside the app bundle. For
example, use the simulator build to convert an OpenStreetMap file.

.. code:: bash

   build/ios-simulator/host/bin/maptool -i input.osm output.bin
   build/ios-simulator/host/bin/maptool --protobuf -i input.osm.pbf output.bin

The same relative path, ``host/bin/maptool``, applies to all four build
directories. To build just the tool, run the following command with the
desired build directory.

.. code:: bash

   cmake --build build/xcode-ios --target maptool

Pass ``-DBUILD_MAPTOOL=OFF`` to skip the host build. The ``SAMPLE_MAP``
option independently controls the bundled Berlin map.

Build with Xcode
----------------

For both iOS toolchains, CMake enables Xcode's **Run Build Script Phases
in Parallel** setting (``FUSE_BUILD_SCRIPT_PHASES=YES``). Independent
resource scripts can run concurrently. Xcode still follows the declared
input and output dependencies.

Simulator project
~~~~~~~~~~~~~~~~~

.. code:: bash

   cmake -S . -B build/xcode-ios -G Xcode \
       -DCMAKE_TOOLCHAIN_FILE=Toolchain/xcode-iphone-sim.cmake \
       -DCMAKE_XCODE_GENERATE_SCHEME=ON \
       -DCMAKE_XCODE_ATTRIBUTE_CODE_SIGNING_ALLOWED=NO
   open build/xcode-ios/navit.xcodeproj

If you already built the simulator app with Ninja, you can reuse its
downloaded map by adding this option to the CMake command above.

.. code:: bash

   -DSAMPLE_MAP_FILE="$PWD/build/ios-simulator/navit/maps/europe-germany-berlin-2026-11-12.bin"

In Xcode, select the ``navit`` scheme and an iOS simulator, such as the
iPhone 17 Pro. Press Command-B to build or Command-R to run.
Command-Shift-O opens a source file by name. Xcode edits the files in
your Git checkout directly.

The simulator example disables signing. To build from the terminal,
use the simulator scheme and destination.

.. code:: bash

   xcodebuild -project build/xcode-ios/navit.xcodeproj -scheme navit \
       -configuration Debug -destination 'generic/platform=iOS Simulator' build

Run in the simulator
~~~~~~~~~~~~~~~~~~~~

Choose an available simulator from the first command and substitute its
identifier for ``SIMULATOR_UDID``. Skip the boot command if it is
running. The default identifier is ``org.navitproject.navit.ios``. Use
the same identifier for all commands if you override it at build time.

.. code:: bash

   xcrun simctl list devices available
   SIM=SIMULATOR_UDID
   APP=org.navitproject.navit.ios
   xcrun simctl boot "$SIM"
   xcrun simctl bootstatus "$SIM" -b
   BUNDLE=build/ios-simulator/navit/navit.app
   xcrun simctl install "$SIM" "$BUNDLE"
   xcrun simctl launch "$SIM" "$APP"

For an Xcode Debug build, set
``BUNDLE=build/xcode-ios/navit/Debug-iphonesimulator/navit.app`` instead.

Device project and installation
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Sign in to your Apple developer account in Xcode. Use the Team ID from
your account's membership details or the Organizational Unit (OU) in
the subject of your Apple Development certificate in Keychain Access.
The identifier in parentheses in ``security find-identity`` can differ
from the Team ID.

Set ``TEAM_ID`` to your team's ten-character identifier. CMake caches
the signing settings, so you can regenerate the project without
selecting the team again in Xcode.

.. code:: bash

   TEAM_ID=YOUR_TEAM_ID
   cmake -S . -B build/xcode-ios-device -G Xcode \
       -DCMAKE_TOOLCHAIN_FILE=Toolchain/xcode-iphone.cmake \
       -DCMAKE_XCODE_GENERATE_SCHEME=ON \
       -DCMAKE_XCODE_ATTRIBUTE_DEVELOPMENT_TEAM="$TEAM_ID" \
       -DCMAKE_XCODE_ATTRIBUTE_CODE_SIGN_STYLE=Automatic
   open build/xcode-ios-device/navit.xcodeproj

In Xcode, check **Signing & Capabilities** for the ``navit`` target.
Select the ``navit`` scheme and your connected iPhone or iPad. Press
Command-R to build, install and launch the app.
If Xcode shows **Unknown Name**, check the Team ID and the account
selected in Xcode. To correct the ID, rerun CMake in the same build
directory with the updated ``TEAM_ID``.

To build the signed device bundle from the terminal, use the device
project and the generic iOS destination.

.. code:: bash

   xcodebuild -project build/xcode-ios-device/navit.xcodeproj -scheme navit \
       -configuration Debug -destination 'generic/platform=iOS' build

For a signed simulator build, use the same signing options with
``Toolchain/xcode-iphone-sim.cmake`` in the simulator build directory.
If that directory previously disabled signing, also pass
``-DCMAKE_XCODE_ATTRIBUTE_CODE_SIGNING_ALLOWED=YES``.

Regenerate Xcode projects
~~~~~~~~~~~~~~~~~~~~~~~~~

Edit the relevant ``CMakeLists.txt`` for new source files or build settings.
To pick up new targets such as ``maptool``, regenerate the existing project
with its cached settings before building in Xcode. Run the command
for the project you have already configured.

.. code:: bash

   cmake -S . -B build/xcode-ios
   cmake -S . -B build/xcode-ios-device

Maps
----

The default iOS build enables ``SAMPLE_MAP``. The ``sample_map`` target
downloads the `Berlin
binfile <https://github.com/navit-gps/gh-actions-mapserver/releases/download/2026-11-12/europe-germany-berlin-2026-11-12.bin>`__
and generates its XML descriptor. Both files go into
``share/navit/maps`` in the app bundle. Navit loads the map at startup,
centered on Berlin (52.5200 N, 13.4050 E).

For an offline build, pass ``-DSAMPLE_MAP_FILE=/path/to/map.bin`` to the
build script or the CMake configuration command. To restore the download
after using a local file, pass ``-USAMPLE_MAP_FILE``. Use
``-DSAMPLE_MAP=OFF`` to omit the bundled map.
If the map view is blank, check whether the current location is within
the map coverage.

Copy an additional Navit binfile covering the desired area to the app's
own ``Documents`` directory. Each bundle identifier has a separate
directory. For the simulator, run the following after installation,
using the same ``SIM`` and ``APP`` variables as above.

.. code:: bash

   DATA=$(xcrun simctl get_app_container "$SIM" "$APP" data)
   cp -n /path/to/your-map.bin "$DATA/Documents/"
   xcrun simctl launch --terminate-running-process "$SIM" "$APP"

On a device, use file sharing in Finder to copy the map to Navit and
restart the app. Use Navit maps only. The default configuration scans
``$NAVIT_USER_DATADIR/*.bin`` at startup. A ``navit.xml`` in Documents
takes precedence over the bundled configuration. Check its map paths and
graphics type if you have copied a configuration from another build.

Build layout
------------

The simulator toolchain shares the device settings in
``Toolchain/xcode-iphone.cmake``. CMake registers the selected modules
statically in ``builtin.c`` and generates ``navit.xml`` from
``navit_shipped.xml`` with ``navit/xslt/iphone.xslt``. The app uses
``graphics/cocoa`` with UIKit, ``gui/internal``, Core Location and
AVFoundation speech. The bundle contains the configuration, layouts, PNG
icons, textures and any enabled translations under ``share``.

The ``UILaunchScreen`` dictionary in ``navit/iphone/Info.plist.in`` tells
iOS to center the bundled ``navit.png`` on the full display during launch.
The map and controls use the safe area after launch. CMake regenerates
the app's ``Info.plist`` when the template changes.

When the safe area changes, UIKit sends Navit the new map dimensions.
Navit recalculates the on-screen controls and their touch targets.
The Cocoa renderer moves each overlay to its updated position and
recreates its drawing layer only when its size changes. To check this
in the simulator, rotate the device and use the zoom and speaker buttons
at their new positions.

The iOS speech plugin uses the ``playback`` audio category and the
``voicePrompt`` mode so that navigation prompts can play in silent mode.
It mixes with other audio and releases the session after the last queued
prompt finishes or is cancelled. iOS chooses the output route.

If prompts are quiet, check the speaker button on the map and adjust
the media volume during a prompt. To log the selected output and volume,
add ``<debug name="speech_iphone" dbg_level="debug"/>`` inside
``<config>`` in ``navit.xml`` and check the Xcode console.

The Cocoa renderer uses the requested dimensions for drawing and centering
icons, even when it loads a PNG of a different size. For example, the
Car layout sets ``icon_w`` and ``icon_h`` to 22, so the 200 × 200 pixel
``drinking_water.png`` appears at 22 × 22 points on iOS. An icon's
``w`` and ``h`` attributes override the layout defaults. Each unspecified
dimension falls back to the corresponding PNG dimension.

The ``navit_config_xml`` target generates the XML files once.
``navit_config_xml_resource`` depends on that target and stages the
files for copying. This avoids duplicate generation rules in Xcode. The
resource targets use the active configuration and SDK to locate the
Xcode bundle, for example ``navit/Debug-iphonesimulator/navit.app``
under the build directory. They refresh the configuration and maps even
when the executable does not need to be relinked.
