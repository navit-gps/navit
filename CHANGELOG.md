# Changelog

All notable changes to this project will be documented in this file.

Changes and documentation about Navit can be found in the docs:
https://navit.readthedocs.io/en/latest/index.html
Please Report Bugs on our github project:
https://github.com/navit-gps/navit/issues


## semantic versioning
Navit follows the semantic versioning:

### major
`X.y.z` (major): at least one of the following:

* Major new functionality (such as Augmented Reality, inertial navigation or
support for live traffic services): de-facto standard for end-user apps
* New user interface (such as moving from the old pulldown menu UI to the Internal
GUI): this is definitely the UI equivalent of a breaking API change
* Dropped support for a data format or interface: also a breaking change and
usually tends to occur along with larger changes which would warrant a new major
version anyway

### minor
`x.Y.z` (minor): added or changed functionality but can be used as a drop-in
replacement for the previous version (all data formats and interfaces are still
supported); minor UI changes (such as moving individual menu items) are also
allowed

### patch
`x.y.Z` (patch): only bug fixes or refactoring, no changes in functionality

## [0.5.9] -- 2026-12-05

### 🚀 Features

- *(pedestrian)* Street types enabled for navigation

### 🐛 Bug Fixes

- *(android)* Memory Leak fixed
- *(ci)* Renovate config adjusted to do semantic commits
- *(build)* Preserve paths when filtering build-relevant files
- *(osd)* Add destroy methods for all OSD types
- *(osd/core)* Unregister navit callbacks and cancel timers on destroy
- *(osd)* Centralize padding application to avoid init/resize mismatch
- *(osd)* Destroy the reconfig callback of an OSD item on teardown
- *(gtk)* Use accessors
- *(command)* Release everything command_saved owns
- *(geoclue)* Validate DBus object path and add error handling
- *(maptool)* Reject malformed relation members
- *(font)* Release fontconfig state on shutdown
- *(gui)* Destroy callback list through owner
- *(bookmarks)* Free bookmark tree list nodes
- *(navigation)* Safely destroy callback list attributes
- *(osd)* Free navigation status text
- *(osd)* Destroy callback list through owner
- *(clones)* Case collisions in filenames resolved
- *(android)* Declare receiver export flags on Android 13+
- *(core)* Round coordinates before splitting them into minutes and seconds

### 📚 Documentation

- Route status is replaced with navigation status
- *(dbus)* Replace non-breaking spaces with ordinary spaces
- *(dbus)* Rebuild the org.navit_project.navit.navit method reference
- *(dbus)* Rebuild the remaining method references
- *(dbus)* Convert method lists to tables for all interfaces
- *(dbus)* Document all previously undocumented methods
- *(dbus)* Replace interleaved Python steps with complete code sample
- *(dbus)* Add remaining missing interfaces and methods
- *(dbus)* Fix all sphinx warnings on dbus page
- *(dbus)* Merge additional method tables into main tables
- *(dbus)* Restore list-style method layout for small screens
- *(core)* Document the event system API
- *(traffic)* Give the Traffic in Navit reference an explicit target
- *(traffic)* Convert the distortion parameter table to a list-table
- *(traffic)* Convert the remaining tables to list-tables
- *(cleanup)* Unsupported platform n810/scratchbox removed
- *(changelog)* Resolve sphinx warning
- *(osd)* Clean up OSD layout guidance
- *(targets)* Strip whitespace artifacts from code literals
- *(platforms)* Add the images referenced by the Android page
- *(platforms)* Fix a heading level and a broken cross-reference
- *(platforms)* Clean up the code literals on three platform pages
- *(platforms)* Restore the Openmoko screenshot
- *(platforms)* Align SailfishOS build docs with CI
- *(platforms)* Fill in the apt build instructions
- *(platforms)* Syntax fix the Sailfish vendor check result
- *(platforms)* Restore the Windows screenshot
- *(platforms)* Drop the dead Win32 SVN download link
- *(platforms)* Fix the Windows development link
- *(platforms)* Remove the stale Win32 GUI warning
- *(platforms)* Restore the WinCE screenshot
- *(platforms)* Restore XML examples dropped by wiki conversion
- *(platforms)* Fix stale wiki links and raw markup
- *(platforms)* Fix Maemo OSD code block layout
- *(platforms)* Fix Openmoko SHR list layout
- *(maps)* Clean up the code literals on the map format pages
- *(maps)* Rewrite the Marco Polo contents list as a nested bullet list
- *(maps)* Repair the place tag reference
- *(maps)* Restore the mapset XML examples
- *(changelog)* Fix GDK literal warning
- *(misc)* Fix two heading levels and three stray escapes
- *(index)* Drop the unreferenced project link target
- *(basic)* Remove the leftover blank line
- Translate the German content instead of allowlisting it
- *(links)* Use Sphinx references for stale links
- *(rst)* Normalize code directives and wiki leftovers
- *(maps)* Fix country tag wording and stale issue link
- *(osd)* Restore Mineque assets and wrap long gui example
- *(team)* Convert malformed hall of fame table
- *(speech)* Fix broken literals and links
- *(basic)* Migrate content from orphan pages
- *(speech)* Update Debian instructions to Trixie
- *(platforms)* Remove obsolete Maemo page
- *(Teams)* Reword Hall of fame description
- *(faq)* Restore and update the espeak examples
- *(speech)* Unquote %s in speech command examples
- *(angstrom)* documentation removed
- *(cegui)* documentation removed

### 🌐 Translation

- *(l10n)* Update German translation
- *(l10n)* Update Portuguese translation
- *(l10n)* Update Tamil translation
- *(l10n)* Update Tamil translation
- *(l10n)* Update French translation
- *(l10n)* Update Dutch translation
- *(l10n)* Update Russian translation
- *(l10n)* Update German translation
- *(l10n)* Update German translation
- *(l10n)* Update Tamil translation
- *(l10n)* Update Italian translation
- *(l10n)* Update English (United Kingdom) translation
- *(l10n)* Update Russian translation
- *(l10n)* Update Spanish translation
- *(l10n)* Update Spanish translation
- *(l10n)* Update Odia translation
- *(l10n)* Update Estonian translation
- *(l10n)* Update Georgian translation
- *(l10n)* Update translation files

### ⚙️ Miscellaneous Tasks

- *(renovate)* Utilize semantic commits
- *(build)* Resolve correct merge base for build detection
- *(sanity)* Validate only commits introduced by the branch
- *(github-actions)* Pass explicit base and activate git-cliff
- *(build)* Pin container images by digest
- *(docs)* Fail on any sphinx warning

## [0.5.8] - 2026-11-21

### 🚀 Features

- Android: New Map Downloader
- Icons: tram icon added
- *(navit)* Display map while panning via prefetched wide display list
- *(support/glib)* G_list_free_full() added for compatibility with glib 2.28
- *(build)* Add CMake check and compat fallback for g_list_free_full on old GLib
- Charging_Station display on map and searchable as POI
- *(core)* Synthesize NMEA sentences from structured position data
- *(navit)* Add LZMA decompression for binfile map reading
- *(maptool)* Add LZMA compression and refactored zip writing
- *(maptool)* Add --compression-method CLI option
- *(maptool)* Add threaded tile processing

### 🐛 Bug Fixes

- *(build)*: preserve paths when filtering build-relevant files
- *(font)*: defer cached-font teardown so layout switches cannot UAF
- *(workflow)* Update all checkout actions to v6 and use fetch-depth: 0 to have everything including tags fetched
- *(android)* Replace grgit by executing git directly
- Add DTD validation for osd data attribute (#1437)
- *(gui_internal)* Pass HAVE_SYSTEM as preprocessor flag to support calling browser
- *(gui_internal)* Document usage of navit-browser.sh
- *(maptool)* For Germany allow town search
- *(maptool)* Correct remove_countryfiles tempfile prefix
- *(maptool/tile)* Free tile_hash2 GHashTable in tile_collector_finish
- *(maptool/coastline)* Destroy tile_edges hash table and free sorted_segments on early return
- *(maptool)* Destroy zip_info in maptool_generate_tiles
- *(maptool)* Plug leak of relations_func structs
- *(maptool)* Free house number interpolation structs and boundary list nodes
- *(maptool)* Guard against empty node_buffer in ordered list search
- *(attr)* Fix uninitialized item_types terminator and prevent g_free of inline range data
- *(leak)* Free str_escape result in write_former_destinations
- *(leak)* Destroy log_to_cb hash table in vehicle_destroy
- *(leak)* Free g_convert result when map_search_new fails
- *(xmlconfig)* Free attrs only on create() error; plug xi_end_element leak
- *(graphics)* Free display items, GCs, and callback list; guard zero-count polygon draw
- *(graphics/gtk_drawing_area)* Free cairo context, overlays, dashes on destroy and unlink from parent
- *(gui/gtk)* Free GtkTreePath in row_activated to fix memory leak
- *(font/freetype)* Free strdup'd fontfile in face_requester on all paths
- *(search)* Uncomment hash table destroy in search_list_search_free
- *(leak)* Free linguistics_expand_special result in find_next_possible_key
- *(leak)* Free temporary GList in gui_internal_top_bar
- *(track)* Free CDF history data in tracking_destroy
- *(speech-cmdline)* Fix memory leak and infinite loop on destroy
- *(uaf)* Prevent transform_copy from sharing map_selection pointers
- *(uaf)* Guard callback_list iteration against list destruction during callback
- *(layout)* Add layout_destroy and proper destructors for layout subsystem types
- *(pedestrian)* Remove unused polygoncoord1 variable
- *(vehicleprofile)* Add vehicleprofile_destroy and free all allocated members
- *(navigation)* Free command list, fix dangling hash pointer, and plug way name string leak
- *(route)* Free route_graph_done_cb and cbl2 callback list on destroy
- *(shutdown)* Replace exit(0) with event loop quit and remove premature navit cleanup
- *(gui)* Add destroy method and free all gui_internal and gui resources on shutdown
- *(gui-internal)* Free intermediate string in gui_internal_cmd_write
- *(navit)* Comprehensive navit_destroy cleanup
- *(cleanup)* Simplify navit_destroy()
- *(search)* Free postal_mask in search_list_common_destroy to fix memory leak
- *(maptool)* Track associated_street allocation to prevent use-after-free
- *(gui)* Prevent out-of-bounds read in search completion
- *(graphics/gtk)* Destroy widget before parent window on shutdown
- *(graphics/gtk)* Remove unbalanced gtk_widget_ref causing GObject leak
- *(track)* Extract tracking_destroy_map for external callers
- *(navit)* Unref old speech object on runtime replacement
- *(file)* Add file_deinit to free global hash table and cache on shutdown
- *(search)* Clean up search levels in search_list_destroy to prevent leaks
- *(navigation)* Plug memory leaks in destroy and update
- *(route)* Destroy route_graph_flood_done_cb in route_destroy to prevent leak
- *(gpsd)* Guard attr_search against NULL priv->attrs
- *(maptool)* Avoid leaks on temp filenames and clean up temporary files after use
- *(binfile)* Nullify freed pointers in map_binfile_close
- *(gpsd)* Keep gpsd host string alive for libgps internal reference
- *(gypsy)* Use g_object_unref instead of g_free for GObject pointers
- *(geoclue)* Prevent use-after-free of callback list on vehicle destroy
- *(cleanup)* Prevent use-after-free by refcounting vehicles in navit_destroy
- *(gui)* Restart box_resize iteration when children list is modified by on_resize
- *(maptool)* Limit fscanf width to prevent buffer overflow (CWE-120)
- *(event)* Prevent use-after-free of GMainLoop in SIGTERM handler
- *(shutdown)* Remove dbg() call from SIGTERM handler to avoid deadlock
- *(signal)* Use self-pipe trick instead of calling g_main_loop_quit from signal handler
- *(xmlconfig,log)* Brace consistency and missing attr_data diagnostic
- *(gui/internal)* Prevent infinite loop when on_resize replaces children
- *(navit)* Add announcement thresholds for bicycle road types
- *(traffic)* Null plugin disabled in default config
- *(docs)* Maps: outdated known issue removed
- *(xmlconfig)* Free attrs list after successful create
- *(vehicle)* Dup attrs in plugins that store them
- *(navit)* Free coord buffer on early return
- *(cache)* Free remaining entries on cache_destroy
- *(file)* Use cache_flush_data on compressed read error
- *(navit)* Move callback_list_destroy after attr_list_free to prevent UAF
- *(traffic)* Free leaked memory in traffic processing and destroy
- *(vehicle)* Free NMEA buffers in vehicle_file_destroy
- *(navigation)* Free distance string before reassignment in show_maneuver
- *(SHPRead)* Increase buffer size to prevent format truncation
- *(coord)* Handle degenerate rects gracefully instead of asserting
- *(graphics)* Bounds-check multiline_label_draw before writing label_lines
- *(maptool)* Avoid invalid free of -t timestamp
- *(maptool)* Keep tmp files with -k
- *(route)* Prevent integer overflow in route_rect
- *(build)* Support C99 on the tomtom target
- *(ci)* Do not install deprecated Android SDK tools package
- *(graphics)* Suppress duplicate labels on screen
- *(binfile)* Stop forcing AF_CAR into attr_flags
- *(gui-internal)* Surface failure to execute external command
- *(navigation)* Remove leftover no-op name_attr statement
- *(nav,route)* Log long numeric attribute values with %ld
- *(osd/core)* Theme the scale bar with foreground_color
- *(osd/core)* Unconditionally end the draw mode of the scale
- *(maptool)* Write tiles in zipnum order after threaded compression
- *(glib/fake)* Include windows.h and define USE_POSIX_THREADS for Win32/CE builds
- *(build)* Add missing includes and rename near/far for wince
- *(build)* Sailfish USE_SAMPLE_MAP aligned with linux, set to n
- *(map)* Guard against failed tile reads and missing items
- *(route)* Detect cyclic segment chains in path walk
- *(plugins)* Log plugin_init traces at debug level
- *(gui)* Show waypoint menu items always when routing
- *(maptool)* Reset the access policy state for each node
- *(qt)* crash prevented when transformation is not possible # 1553
- *(qt)* delete syntax corrected
- *(vehicleprofile bike)* unused parameter distance_metric removed
- *(graphics_svg_debug)*: plugin_init syntax fixed

### 💼 Other

- Dead Code Removed: browserplugin
- *(github)* Add funding button on github
- Svg_debug: sprintf replaced with snprintf to make Codefactor happy
- Include added
- Include: speech.h missing include to attr.h added for struct attr
- Gui_internal_poi: include guard and missing include added
- Maptool: do not include stdio.h and adhere to warnings of navit_lfs.h
- Buffer.c: Ensure navit_lfs.h is included first
- Gui_internal.h: include guards added
- Gui_internal_widget: missing include to gui_internal.h added
- Gui.h: duplicate prototype pcoord removed
- Gui_internal_widget: missing includes added
- Csv.h: missing include added item.h, includes sorted
- Whitespace: Format all remaining c and h-files
- Help git blame by naming commits that did whitespace changes exclusively
- Windows build fixed by ordering windows includes
- Gui_internal_html: include guard added
- Traffic.h: missing includes to route.h and time.h added
- *(osm.c)* Missing include to file.h added
- *(build)* Use G_PI from glibc as universal pi constant
- *(build)* Most headers and C files processed with iwyu
- *(Update)* Cimg/base Docker tag to v2026 (#1453)
- *(Update)* Dependency checkstyle to v13 (#1454)
- *(Update)* Dependency com.android.support.test.espresso:espresso-core to v3 (#1455)
- *(Update)* Android-actions/setup-android action to v3 (#1452)
- *(update)* Actions/upload-artifact action to v6 (#1451)
- *(Update)* Devmasx/merge-branch action to v1.4.0 (#1450)
- *(Update)* Dependency sphinx_rtd_theme to v3 (#1458)
- Translations update from Hosted Weblate (#1461)
- *(ci)* Fix merge in main
- *(sanity_check)* Ensure sanity_check fails on po-file problems
- Translated using Weblate (Tamil)
- Translated using Weblate (Dutch)
- Fixed Neline in Translated Strings
- Remove broken Translations
- Translation comment was translated, not the msgid
- Core:Replaced debug flag with log statement
- Doc:Explain MODULE:function format in debug configuration
- Doc:Replace astyle references with clang-format in programming guidelines
- Docs:typos in table
- Docs(itemgra): item type list displayed as list
- Translated using Weblate (English (United Kingdom))
- Translated using Weblate (Dutch)
- Gui/internal:Removed function save_vehicle_xml (See #1403)
- Translated using Weblate (Estonian)
- Correct icon name for android
- Docs:Removed route_weight (#1514)
- Update to APG 8.13.2
- *(Android)* Replace acra by propper support lib instead of relying on transient dependencies
- Update to APG 9.0.1
- *(android)* Build Debug APK under different AppID
- Scan if we have stdlib.h and include it in the config.h.in.
- *(android)* Add support for 16k Page Size
- *(support/glib)* Fix Types in support glib to be able to compile on android ndk 27.3
- Fix missing includes
- Fix Pointer Types
- *(android)* Remove Javadoc
- Remove manual installation of ndk
- Update to APG 9.1.9
- Remove sharedUserId on none Release builds
- Fix Import order
- Core:Update navit.dtd with existing attributes of speech element
- Core:Update navit.dtd with existing attributes of speech element
- WinCE: add stdlib.h wrapper to override broken inline stubs
- Update actions/checkout action to v7 (#1560)
- Update dependency checkstyle to v13.6.0 (#1554)
- Update dependency gradle to v9.6.1 (#1563)
- Update dependency checkstyle to v13.7.0 (#1567)
- Update cimg/base Docker tag to v2026.07 (#1578)
- Core:Add debug statements for route_status
- Core:Some debug statements
- Translated using Weblate (Georgian)
- Core:Add debug statements in navigation.c
- Drop unused announce unit attribute
- Declare roadprofile maxspeed attribute
- Remove dead announcement element
- Order warning flags so the -Wno-* switches win on clang
- *(cmake)* Let users and toolchains supply their own Debug flags
- Script: Update some files to modern Unicode
- Remove test with sample map because of network dependency

### 🚜 Refactor

- *(vehicle/demo)* Remove native NMEA generation from demo vehicle
- *(maptool)* Remove Download Feature from Binfile driver
- Silence compiler warnings
- *(shapefile)* Align calloc arguments and avoid strncpy truncation
- *(xmlconfig)* Drop unused return value of unref
- *(gui)* Constify show_coord_actions arguments
- *(svg-debug)* Drop unimplemented overlay stubs
- *(ci)* Align the remaining container jobs' package install
- *(maptool)* Split write_tiles_for_slice into single-purpose helpers
- Extract custom POI icon handling to reduce function complexity

### 📚 Documentation

- *(release)* Add Task for Doxygen
- *(release)* Update Release doc to reflect the 0.5.7 Release
- fix Reporting Bugs link in issue template and readme and contribution guide
- Remove outdates donation targets
- *(cmake)* Highlight -DSAMPLE_MAP=n for offline building
- *(development)* Remove duplicate Linux_development.rst
- Consolidate dev landing pages and add architecture diagrams
- *(community)* IRC reference removed
- Fix dead/broken links in community pages
- Clean up community page navigation
- Remove old wiki duplicates and deduplicate images
- *(community)* Contact options hierarchy cleaned up, discord chapters merged
- Rewrite submitting_patches.rst - fix all broken refs and polish language
- Unreachable page Main_page_support_box removed
- *(contacts)* Bring back the rules of engagement from the IRC page, slightly reworded. They are relevant on discord too
- *(faq)* Migrate segfault reporting to Reporting Bugs page
- *(faq)* Remove obsolete graphics-to-gui error page
- *(faq)* Remove obsolete GPSd troubleshooting page
- *(configuration)* Migrate maps options page into basic/maps.rst
- *(configuration)* Add config file loading order to general options
- Remove dangling toctree entries from index.rst
- Migrate layout rendering guidance to basic/layout.rst
- Document day/night layout switching
- Migrate gpx log reference and vehicle notes to basic/vehicle.rst
- Remove obsolete Configuration_(old) page
- *(vehicleprofiles)* Duplicate empty header Vehicleprofiles/Vehicleprofile removed
- Fix dead link to icons page in basic/layout.rst
- Fold icons page into basic/layout.rst
- Fold Configuration_Layout_Options into basic/layout.rst
- Fold Configuration_Display_Options into basic/display.rst
- *(layout)* Correct icon directory references
- *(vehicle)* Mark all device-dependent attr_types
- Convert remaining wiki links in configuration pages
- Fix Vehicleprofile links
- Correct layout override semantics
- *(Brainstorming)* Remove outdated page
- *(mapserver)* Update references to use the github mapserver
- Fold Configuration_Full_list_of_options into basic/advanced pages
- Clarify default config before XML structure
- Migrate Configuration_General_Options into basic/general.rst
- Migrate Configuration_Vehicle_Options into basic/vehicle.rst
- Reclassify Coordinate_format as reference page
- Fix contents of migrated pages to match the source code
- Drop deprecated Gui_internal page, port View-in-Browser note
- Migrate Internal_GUI page, fold config into basic/display.rst
- *(typos)* Fix spelling errors in the documentation
- Migrate OSD page from old wiki
- *(maptool)* Document -C, -T and update -z in man page
- *(maps)* Update binfile page for accuracy, drop old-wiki duplicate listing
- *(vehicle)* Fold vehicle profile flags reference into vehicle options
- *(osd-layouts)* Render the restored QVGA and Yakumo screenshots
- *(menu)* Drop the speculative Menu page
- *(concepts)* Drop the canceled Augmented Reality concept
- *(navitconfigurator)* Drop the page and its remaining references
- *(osd-layouts)* Move the page under the advanced configuration toctree
- *(osd-layouts)* Fix the references and the usage block in the preamble
- *(osd-layouts)* Rebuild the Nokia NSeries layout examples as literal blocks
- *(osd-layouts)* Rebuild the Neo FreeRunner layout examples as literal blocks
- *(osd-layouts)* Unwrap the neo-cs screenshots and attribute tables
- *(osd-layouts)* Rewrite the PC layout instructions as prose
- *(osd-layouts)* Drop the raw HTML rules and the broken LCARS resizer link
- *(osd-layouts)* Rebuild Netbook Layout 1 and fix its cross-references
- *(osd-layouts)* Rebuild Netbook Layout 2 and fix its cross-references
- *(osd-layouts)* Rebuild the Windows Mobile layouts and restore screenshots
- *(osd-layouts)* Rebuild the Yakumo Delta 5 X layout and restore screenshots
- *(osd-layouts)* Render the Sony nav-u92T and Palm Pre layouts as literal blocks
- *(osd-layouts)* Fix the garbled comment in the Nokia N900 layout
- *(osd-layouts)* Drop the dead Freenode and wandersleb links
- *(osd-layouts)* Replace the dangling wiki references
- *(osd-layouts)* Repair the doubled sentence and stray directive
- *(osd-layouts)* Translate German comments and labels to English
- Consolidate Vehicleprofile examples into single page
- *(wishlist)* Remove empty wishlist
- *(osd)* Convert the Navit commands table to a list-table
- *(osd)* Say() unclear description of limitation removed
- *(QML_GUI)* Syntax error on incorrect use of emphasis resolved
- *(Changelog)* Sphinx render error resolved on Changelog
- *(team)* Convert team-table to list-table
- *(team)* Fix reference syntax
- *(team)* Fix contacts reference
- *(team)* Undefined references to tomtom and android fixed
- *(layouts)* Drop the bike layout page
- *(layouts)* Document the layouts that ship with Navit
- *(team)* Fix of misplaced text in team-table
- *(Changelog)* Preliminary changelog added for topics since 0.5.7

### ⚙️ Miscellaneous Tasks

- *(build)*: resolve correct merge base for build detection
- Translations update from Hosted Weblate (#1428)
- Translations update from Hosted Weblate
- *(workflow)* Update cimg/base Docker tag to v2020.12 (#1444)
- *(Update)* Dependency readthedocs-sphinx-search to v0.3.2 (#1443)
- *(CI)* Update actions/upload-artifact action to v7 (#1466)
- *(CI)* Update cimg/base Docker tag to v2026.03 (#1470)
- Remove unused code (#1497)
- *(translation)* Translated using Weblate (Estonian) (#1527)
- *(whitespace)* All CPP files formatted
- Icons for 2D/3D toggle button
- *(android)* Update NDK to last LTS
- Map author arno to adevoss
- *(AUTHORS)* Update AUTHORS-File with generate_contributors.sh
- Update dependency com.android.tools.build:gradle to v9.2.1 (#1456)
- Update dependency checkstyle to v13.5.0 (#1547)
- Update cimg/base Docker tag to v2026.06 (#1548)
- *(navit_destroy)* Extracting helper functions for clarity
- *(boundaries)* Extract helper functions from process_boundaries_finish
- Remove stray blank line in navit_destroy
- *(treewide)* Replace deprecated g_memdup with g_memdup2
- *(ci)* Finalize migration from CircleCI to GitHub Actions
- *(ci)* Sailfish OS build fixed
- *(ci)* Deploy doxygen via Pages artifact
- *(ci)* Add typos spell check for the docs
- *(docs)* Deduplicate internal GUI menu configurations page
- *(docs)* Migrate Layout page from old wiki
- Install the container jobs' tooling before actions/checkout
- Stop fetching history and installing rsync for the doxygen job
- *(docs)* Pin the line endings of the documentation
- *(Changelog)* Cliff.toml updated to exclude merge commits

## [0.5.7] - 2026-02-08

### 💼 Other

- Switch from pocketpc-cab to gcab
- WinCE: offer cab as separate download

### 📚 Documentation

- Update Releas Process to not forget to reset Release on spec next time

### ⚙️ Miscellaneous Tasks

- *(release)* Update to 0.5.7 for release

## [0.5.7-rc1] - 2026-01-30

### 🚀 Features

- Maptool: Allow to run multiple instances concurrently
- Maptool: circular junctions allow oneway to be specified
- Routing: Consider one-way property of circular junctions
- Routing: Improve Time of Arrival Estimation

### ⚡ Breaking Changes

- navit.xml: roadprofile: route_weight parameter removed
- navit.xml: vehicleprofile: maxspeed_handling attribute removed

### 🐛 Bug Fixes

- Geoclue: speed conversion from mps to kph
- Core Do not crash if center has no coordinates
- Core Correctly parse coordinates from string
- Core:Do not crash on recursive navit_add_attr
- Core:Redraw map when the orientation attribute is changed
- Python_bindings: Try to build if python 2 only.
- Build:Fix build warnings
- Build:Add Target scopes
- Build:tomtom:Update tomtom image to our github image which was updated to debian bookworm
- Unterminated strings avoided, compiler warnings mitigated
- Traffic:Fix error on missing error message
- Memory: Corruption fix on homedir edge case
- Search_houseno_interpol: Ensure distance is allocated to desired size
- CI Artefacts fixed to contain all necessary resources
- DTD: polygon: missing attributes src, w, h added

### 🌏 Translations

- I18n: break build on outdated msgid on ci_sanity_checks
- I18n: Update PO files to current strings
- Translation updates for:
  - Basque
  - Dutch
  - English
  - German
  - Hindi
  - Italian
  - Odia
  - Polish
  - Portuguese
  - Romanian
  - Russian
  - Spanish
  - Tamil

### 📚 Documentation

- Piper-tts, speech2wave install and configuration instructions added
- Vehicle: GUI vehicle activating procedure added
- Vehicle: Give example for activated, enabled demo vehicle
- Fix Formatting of Commands Table
- Remove outdated reference to slow script
- Fix Links to Contact info
- Rename files with whitespace
- Remove old backup file
- Automatically convert svg to png to avoid problems with latex
- Only show gif's in html
- Remove Layout's from doc as those are better suited as xml files
- Update Link to the old wiki to point to the doc's
- Migrate all wiki link to the docs for non doc files
- def files are not generated from wiki any more

### ⚙️ Miscellaneous Tasks

- Core Print stacktrace on SIG11 without gdb
- Convert gif to jpg because of errors with gif
- clang-format introduced and CI check implemented
- Debug: Switch ASAN introduced
- Command: dangling pointer ctx.attr resolved
- Main: compiler warning about ifdef AND ifdef fixed
- Linux: Dead Code removal for CircleCI icon logic
- Build: ci_sanity_check fail with exit code on error
- Build:Introduce GitHub actions (#1162)
- Build: cmake upgraded to 3.18
- Build: On CMAKE_BUILDE_TYPE=Debug set gdb-friendly compiler options
- Container:Added wget to container image so mapserver can download mapfiles
- Core:cmake correctly detect protbuf-c
- Core:Add missing import
- Missing includes added
- Qt5 Allow to disable QML rotation.
- Qt5 allow to set source from outside
- Glib Fix compile warning
- Build: Plugin loading fixed
- Generate_contributors speed up
- Migrate from circleCI to GHA
- Build Fdroid fixed by switching buildserver to bookworm
- Warning on String Truncation resolved
- Build:Dockerfile: Add Dockerfile for maptool Container
- Improve CI_sanity_check (speedup, provide patch on formatting errors, provide
  summary)
- Ci_sanity_check: check xml for validity towards dtd always
- Map_Textfile: Error message unable to get line clarified

#### Sailfish

- Sailfish version bump
- Sailfish speed up build
- Sailfish use newer sdk

#### Ubuntu Touch

- Ubuntutouch First working build.
- Qt5 fix ubtouch loader. This now disables screensaver
- Ubuntutouch Prevent screen saver if application runs

#### Android

- Fix ci build
- Build Android/F-droid libnavit.so added to apk
- do not update containers prior build
- Android: NDK upgraded to 25.2.9519653
- Permissions fixed
- Android/F-Droid: Warning about buildToolsVersion resolved
- Android intent export flag specified for upgrade to android 12
- Android:GUI/Internal: Show contextual GUI menu when receiving geo intent
- Fdroid: compileSdkVersion increased to satisfy linter
- Build: Ninja conditions removed from Android-builds


## [v0.5.6](https://github.com/navit-gps/navit/compare/v0.5.5...v0.5.6) - 2021-03-06

### Added

* Add:traffic:Log class/type of unrecognized events during XML parsing. [mvglasow]
* Add:traffic:Log ID for messages discarded as invalid. [mvglasow]
* Add:graphics:svg\_debug:Add svg\_debugging plugin (#1061) [jkoan]
* Add:vehicle:Add first Prototype of the geoclue Plugin. [jkoan]
* Add:port/android:Adaptive app icon. [mvglasow]
* Added license information to fix #1048 (#1060) [Patrick Höhn]
* Add:traffic/traff\_android:Process heartbeat requests. [mvglasow]
* Add:traffic/traff\_android:Log subscription operations in detail. [mvglasow]
* Add:port/android:Adaptive app icon. [mvglasow]
* Add:traffic:Complete TraFF 0.8 subscription suport. [mvglasow]
* Add:traffic:Add basic TraFF 0.8 support. [mvglasow]

### Changed

* Update macos\_development.rst. [Patrick Höhn]
* Change:android:Remove map download size limit on modern Android versions (#1029) [Johan Fitié]

### Fixed

* Build:Use NDK libraries when building for Android. [mvglasow]
* Build:Keep generated Android resource files in build dir. [mvglasow]
* Build:Reduce source tree pollution by Android build CMake output now moved to android-builddir Generated XML, PNG and translations still get written to source tree. [mvglasow]
* Vehicle:gpsd:Fix #1090, plugin\_init not found. [jkoan]
* Fixed:android:build:Fixed the apk outputname and the corresponding locations within the scripts. [jkoan]
* Build:do not request CXX if explicitly disabled. [mvglasow]
* Build/android:do not double-define getcwd on recent NDK versions. [mvglasow]
* Build:android: Fix VersionCode after 31.12.2020 (#1082) [jkoan]
* Fix Link to full Changelog. [jkoan]
* Build:Remove install of git as the baseimage already has it. [jkoan]
* Builds:Revert baseimage back and oly set merge\_trunk\_in\_master to cimg/base. [jkoan]
* Core:Prevent crash if destination is set before acquiring a location. [mvglasow]
* Vehicle\_geoclue:Fix speed and direction and do some cleanup. [jkoan]
* Vehicle:Fix codestyle. [jkoan]
* Android:Add possibility to use background position usage. [jkoan]
* Build:Prevent try\_compile() from choking on CXX. [mvglasow]
* Plugin/j1850: Replace graphic\_fg\_white with graphic\_fg. [James Hilliard]
* Build:core:Fix two issues where the wrong enum type is used, but both have the same value of 0. [jkoan]
* Core:osd:Altitude in metric with imperial defined. [Patrick Höhn]
* Build:android:Add extra security check for gradle. [jkoan]
* Android:Add possibility to use background position usage. [jkoan]
* Vehicle:gpsd:minor comment fix. [jkoan]
* Fix:graphics:win32:Fix build with newer libpng versions. Thx @bignaux fixes #984. [jkoan]
* Build:Fix usage of inkscape 1.0 commandline usage. [jkoan]
* Build:Fix Codesigning with newer ndk image versions. [jkoan]
* Maptool:Add missing external, fixes #1045. [barbeque-squared]
* Graphics/qt5:Add missing include. [barbeque-squared]
* Vehicle:gpsd:Add Support for Gpsd 3.21. [jkoan]
* Core:Optimize log message for required vehicle attributes. [jkoan]
* Traffic/traff\_android:Get subscription ID from request where applicable. [mvglasow]
* Traffic/traff\_android:Fix log messages when subscription ID is missing. [mvglasow]
* Traffic/traff\_android:Fix log messages when content URI is missing. [mvglasow]
* Traffic/traff\_android:Fix subscription lookup. [mvglasow]
* Core:Prevent crash if destination is set before acquiring a location. [mvglasow]
* Core:Fix invalid pointer which would cause unpredictable crashes. [mvglasow]
* Core:set destination before firing callbacks. [mvglasow]
* Build:Prevent try\_compile() from choking on CXX. [mvglasow]

### Other

* Refactor:fdroid:Remove build.xml generation. [mvglasow]
* Refactor:core:Documentation update (#1095) [mvglasow]
* Refactor:build:merge into one single build.gradle. [mvglasow]
* Refactor:traffic/traff\_android:remove TODO comment. [mvglasow]
* Refactor:traffic:Make sanity check happy. [mvglasow]
* Docs: fix simple typo, useage -\> usage. [Tim Gates]
* Refactor:core:Fix documentation for route\_graph\_build() [mvglasow]
* Refactor:core:make sanity\_check happy (sort of, see #1041) [mvglasow]
* Refactor:core:Fix documentation for route\_graph\_build() [mvglasow]
* Refactor:traffic/traff\_android:Fix checkstyle issues. [mvglasow]
* Refactor:traffic/traff\_android:Fix Javadoc formatting. [mvglasow]
* Refactor:traffic/traff\_android:More sanity check fixes. [mvglasow]
* Refactor:traffic:Make sanity check happy. [mvglasow]
* Refactor:core:Add documentation. [mvglasow]
* Refactor:core:Add documentation. [mvglasow]


## [v0.5.5](https://github.com/navit-gps/navit/compare/v0.5.4...v0.5.5) - 2020-08-08

### Added

* Add poly\_swimming\_pool. [Stefan Wildemann]
* Add:maptool:enhance leisure=track handling and add poi\_archeaological\_site (#1005) [Stefan Wildemann]
* Add:graphics:gtk\_drawing\_area:textured polygons (#1004) [Stefan Wildemann]
* Add:maptool:add waterway=weir as poly\_dam to map. [Stefan Wildemann]
* Add:layout:add textures for quarry and scrub. (#997) [Stefan Wildemann]
* Add:Core:Add mapfeatures (#990) [Stefan Wildemann]
* Add:Core+Graphics+Qt5:Add support for textured polygons (#989) [Stefan Wildemann]
* Add:build:Android build and signing. Also add fastlane for metadata. Set execute on scripts/\\*.sh. [jkoan]
* Add:cmake: add compilation flags to harden the security of navit (#969) [Joseph Herlant]

### Changed

* Change:core:Remove unused argument from attr\_search. [jkoan]
* Change\_layout:Make sure park, meadow, scrub, and wood render in correct order (#1017) [Johan Fitié]
* Change:style:Reformated style to match gradle. [jkoan]
* Change:core:Reformat all files for ci check (even those i havent touched) [jkoan]
* Change:fastlane:Remove tailing whitespaces from files. [jkoan]
* Change:android:build:Fix empty Variable handling. [jkoan]
* Change:metadata:Rename Title to "Navit" only because everybody knows that its for Android when found within F-Droid or Google Play store. [jkoan]

### Fixed

* Android:Remove old, confusing AndroidManifest.xml. [jkoan]
* Android:Readd android:sharedUserId to allow for Updates. [jkoan]
* Readme:Fixed broken link #914 (#1031) [Benjamin Davies]
* Maptool:better map aerodroms and military areas (#1022) [Stefan Wildemann]
* Maptool:Duplicte multipolygons if required (#1019) [Stefan Wildemann]
* Layout:Order Parking (can be covered by Meadow, Wood) and Playground (can cover Meadow) (#1023) [Johan Fitié]
* Build:android: Don't sign apk if no valid keyring is available. [Stefan Wildemann]
* Icons:Update svgz files to be valid for librsvg \> 2.47 (#991) [jkoan]
* POI/poly/labels:Small visual improvements to POI order, poly colors, and labels (#993) [Johan Fitié]
* Android:build:Check if Variables are filled before useing them to avoid errors. [jkoan]
* Metadata:Move Screenshots with German text to German translation. [jkoan]
* Metadata:Rename directorys to prepare for Translations. [jkoan]
* Build:versioncode needs to use 24h format. [jkoan]
* Build:Only master, not all others :D booleans. [jkoan]
* Gui:qml:Fix format string. [jkoan]
* Gui:qml:Add missing NULL to vehicle\_attr\_iter\_new. [jkoan]
* Change:Disable CXX on the the build\_script as well. [jkoan]
* Android:build:css is the other way around, so enable the disable. [jkoan]
* Build:Fdroid buildenviroment has no CXX and failes doue to this/CXX not needed anyway. [jkoan]
* Graphics/android: polygons with hole drawing (#973) [Stefan Wildemann]
* Plugins: too few arguments to functions navit\_attr\_iter\_new and config\_attr\_iter\_new (#966) [Joseph Herlant]
* Port/android:Use new icon for notification (#963) [mvglasow]

### Other

* Android: Activate downloaded maps automatically (#1027) [Johan Fitié]
* Improvement:layout:car-dark Improve Car-Dark layout colors (#1028) [Johan Fitié]
* Improvement:layout: Improve Car Dark layout colors, bring all layers up to date with Car Light, automate changes in all layers with script (#1026) [Johan Fitié]
* Improve:layout Improve Car Dark layout polygon colors, bring up to date with Car Light polys, automate changes with script (#1025) [Johan Fitié]
* Improvement:layout: Small color tweaks and added polylines (#1024) [Johan Fitié]
* Enhancement:layout\_car:Add stripes to danger\_area (#1020) [Stefan Wildemann]
* Make sure industry, sport, meadow, scrub, and cemetery render in correct order (#1021) [Johan Fitié]
* Refactor Member Ignoring Method smell in NavitMapDownloader class. [emaiannone]
* Treat sports\_centres as building if building=yes. [Stefan Wildemann]
* Refactoring:GTK: use `GDK_KEY` for keys instead of `GDK_` [David Heidelberg]
* Improve layout (#1002) [Johan Fitié]
* Use debian:latest in the CI to get more up-to-date tools (#971) [Joseph Herlant]

## [v0.5.4](https://github.com/navit-gps/navit/compare/v0.5.3...v0.5.4) - 2020-01-18

### Added

- Android: Speech: Do not pronounce hyphens during textual directions [\#732](https://github.com/navit-gps/navit/issues/732)
- Add support to display OSM multipolygons [\#398](https://github.com/navit-gps/navit/issues/398)
- core:feature:multipolygon support [\#824](https://github.com/navit-gps/navit/pull/824) ([metalstrolch](https://github.com/metalstrolch))
- Add/Android: Provide geo coordinates for clicked position in contextual menu [\#794](https://github.com/navit-gps/navit/pull/794) ([lains](https://github.com/lains))
- Add:Gui/Internal: Adding missing escape modes and fixing generic html escape mode [\#785](https://github.com/navit-gps/navit/pull/785) ([lains](https://github.com/lains))
- Refactor:GUI/GTK:Adding pointer and label when displaying POI on map [\#729](https://github.com/navit-gps/navit/pull/729) ([lains](https://github.com/lains))
- enhancement:maptool:slice big polygons into smaller parts [\#906](https://github.com/navit-gps/navit/pull/906) ([metalstrolch](https://github.com/metalstrolch))
- enhancement:maptool:improve processing speed and fix some memory holes [\#901](https://github.com/navit-gps/navit/pull/901) ([metalstrolch](https://github.com/metalstrolch))
- feature:graphics/android: add polygons with holes support [\#889](https://github.com/navit-gps/navit/pull/889) ([metalstrolch](https://github.com/metalstrolch))
- traffic:Improve startup performance [\#822](https://github.com/navit-gps/navit/pull/822) ([mvglasow](https://github.com/mvglasow))
- feature:gui\_internal: include post code in town serch [\#818](https://github.com/navit-gps/navit/pull/818) ([metalstrolch](https://github.com/metalstrolch))
- add:graphics:dpi scaling support [\#813](https://github.com/navit-gps/navit/pull/813) ([metalstrolch](https://github.com/metalstrolch))
- Add/Android Supporting sending & receiving geo: intents [\#812](https://github.com/navit-gps/navit/pull/812) ([lains](https://github.com/lains))
- enhancement:layout\_car:use transparency to draw some map features [\#879](https://github.com/navit-gps/navit/pull/879) ([metalstrolch](https://github.com/metalstrolch))
- Add watch after reopen the gps file [\#872](https://github.com/navit-gps/navit/pull/872) ([gefin](https://github.com/gefin))
- Add:graphics/windows: polygons with holes for windows CE [\#862](https://github.com/navit-gps/navit/pull/862) ([metalstrolch](https://github.com/metalstrolch))
- Add:graphics/sdl: Polygon with holes support. [\#861](https://github.com/navit-gps/navit/pull/861) ([metalstrolch](https://github.com/metalstrolch))
- Admin levels for additional countries [\#859](https://github.com/navit-gps/navit/pull/859) ([mvglasow](https://github.com/mvglasow))
- countries:add:Kosovo [\#846](https://github.com/navit-gps/navit/pull/846) ([metalstrolch](https://github.com/metalstrolch))
- Feature:Support USERPROFILE folder for Windows target [\#758](https://github.com/navit-gps/navit/pull/758) ([OLFDB](https://github.com/OLFDB))

### Updated

- Update:Android:Navit logo [\#943](https://github.com/navit-gps/navit/pull/943) ([lains](https://github.com/lains))
- Update:Navit logo according to proposal in issue \#436 [\#724](https://github.com/navit-gps/navit/pull/724) ([lains](https://github.com/lains))
- Update:i18n:Updated German \(Switzerland\) translation from launchpad [\#934](https://github.com/navit-gps/navit/pull/934) ([pgrandin](https://github.com/pgrandin))
- Update:i18n:Updated Danish translation from launchpad [\#933](https://github.com/navit-gps/navit/pull/933) ([pgrandin](https://github.com/pgrandin))
- Update:i18n:Updated Welsh translation from launchpad [\#932](https://github.com/navit-gps/navit/pull/932) ([pgrandin](https://github.com/pgrandin))
- Update:i18n:Updated Kurdish \(Sorani\) translation from launchpad [\#931](https://github.com/navit-gps/navit/pull/931) ([pgrandin](https://github.com/pgrandin))
- Update:i18n:Updated Swedish translation from launchpad [\#912](https://github.com/navit-gps/navit/pull/912) ([hoehnp](https://github.com/hoehnp))
- Update:i18n:Updated English \(United Kingdom\) translation from launchpad [\#896](https://github.com/navit-gps/navit/pull/896) ([hoehnp](https://github.com/hoehnp))
- Update:i18n:Updated German translation from launchpad [\#895](https://github.com/navit-gps/navit/pull/895) ([hoehnp](https://github.com/hoehnp))
- cleanup:qt:Whitespaces and blank lines cleanup according to cpplint [\#930](https://github.com/navit-gps/navit/pull/930) ([aerostitch](https://github.com/aerostitch))
- cleanup:search:Remove duplicate code for search\_fix\_spaces [\#917](https://github.com/navit-gps/navit/pull/917) ([aerostitch](https://github.com/aerostitch))
- cleanup:search:Minor - Use fallthrough like the rest of the cases [\#886](https://github.com/navit-gps/navit/pull/886) ([aerostitch](https://github.com/aerostitch))
- update: Navit logo for \(sailfish\) desktop [\#874](https://github.com/navit-gps/navit/pull/874) ([metalstrolch](https://github.com/metalstrolch))
- Disable maptool if protobuf-c not found [\#797](https://github.com/navit-gps/navit/pull/797) ([metalstrolch](https://github.com/metalstrolch))

### Fixed

- Fix run when in build dir [\#957](https://github.com/navit-gps/navit/pull/957) ([jkoan](https://github.com/jkoan))
- fix/enhancement:graphics/layout:get default icon size from layout + draw tunnels transparent + mark oneway streets [\#884](https://github.com/navit-gps/navit/pull/884) ([metalstrolch](https://github.com/metalstrolch))
- Fix:Speech:Android: Replace hyphens with white spaces when using android speech [\#761](https://github.com/navit-gps/navit/pull/761) ([lains](https://github.com/lains))
- Android notification bar covers part of content [\#904](https://github.com/navit-gps/navit/issues/904)
- Crash on start when reading traffic data [\#900](https://github.com/navit-gps/navit/issues/900)
- Missing clipping for polygons with holes leads to slow rendering performance on Windows CE and SDL [\#869](https://github.com/navit-gps/navit/issues/869)
- Bicycle routing is close to unusable outside built-up areas [\#844](https://github.com/navit-gps/navit/issues/844)
- Wrong behaviour on Screen rotation or Windows resize [\#433](https://github.com/navit-gps/navit/issues/433)
- fix:tomtom: Make sure the tomtom\_plugin and tomtom\_minimal contain navit.xml [\#875](https://github.com/navit-gps/navit/pull/875) ([gefin](https://github.com/gefin))
- vehicle:fix: add compatibility for gpsd 3.20 [\#959](https://github.com/navit-gps/navit/pull/959) ([aerostitch](https://github.com/aerostitch))
- fix:build:android:Fix android build on circleci [\#955](https://github.com/navit-gps/navit/pull/955) ([jkoan](https://github.com/jkoan))
- fix:various:fix compiler warnings [\#940](https://github.com/navit-gps/navit/pull/940) ([metalstrolch](https://github.com/metalstrolch))
- fix:all:fix compiler warnings [\#935](https://github.com/navit-gps/navit/pull/935) ([metalstrolch](https://github.com/metalstrolch))
- fix:core:Don't flood stack on big map elements [\#928](https://github.com/navit-gps/navit/pull/928) ([metalstrolch](https://github.com/metalstrolch))
- Fix:Android:fixes [\#919](https://github.com/navit-gps/navit/pull/919) ([jandegr](https://github.com/jandegr))
- fix:maptool:create valid zip64 central directory [\#915](https://github.com/navit-gps/navit/pull/915) ([metalstrolch](https://github.com/metalstrolch))
- Fix:traffic:Determine item delay correctly [\#903](https://github.com/navit-gps/navit/pull/903) ([mvglasow](https://github.com/mvglasow))
- Fix:traffic:Use correct coord count for restored items, fixes \#900 [\#902](https://github.com/navit-gps/navit/pull/902) ([mvglasow](https://github.com/mvglasow))
- fix:core:prevent stack overflow on drawing huge polygons [\#897](https://github.com/navit-gps/navit/pull/897) ([metalstrolch](https://github.com/metalstrolch))
- Fix:Android:system bars  [\#890](https://github.com/navit-gps/navit/pull/890) ([jandegr](https://github.com/jandegr))
- fix:graphics/qt5; Allow to draw transparent polygons [\#878](https://github.com/navit-gps/navit/pull/878) ([metalstrolch](https://github.com/metalstrolch))
- Fix:android:64 bit and cleanup2 [\#877](https://github.com/navit-gps/navit/pull/877) ([jandegr](https://github.com/jandegr))
- Fix:toolchain:Remove privileged operation from build script [\#839](https://github.com/navit-gps/navit/pull/839) ([mvglasow](https://github.com/mvglasow))
- Fix:graphics/android:Fix crash on startup [\#838](https://github.com/navit-gps/navit/pull/838) ([mvglasow](https://github.com/mvglasow))
- Fix:core: NULL pointer when calling iso8601\_to\_secs [\#837](https://github.com/navit-gps/navit/pull/837) ([gefin](https://github.com/gefin))
- fix:core:add clipping to polygons with holes [\#870](https://github.com/navit-gps/navit/pull/870) ([metalstrolch](https://github.com/metalstrolch))
- Fix:xml:Fix bike routing [\#850](https://github.com/navit-gps/navit/pull/850) ([mvglasow](https://github.com/mvglasow))
- Fix: Fix pkgconfig detection, and multiple subsequent build for Android [\#833](https://github.com/navit-gps/navit/pull/833) ([lains](https://github.com/lains))
- fix: vehicle: Increase layer for cursor for rotation [\#817](https://github.com/navit-gps/navit/pull/817) ([metalstrolch](https://github.com/metalstrolch))
- fix:core: Correct default layout handling. [\#816](https://github.com/navit-gps/navit/pull/816) ([metalstrolch](https://github.com/metalstrolch))
- fix: no redraw of map when stopping drag over osd\_speed\_warner, osd\_stopwatch and osd\_odometer [\#814](https://github.com/navit-gps/navit/pull/814) ([hoehnp](https://github.com/hoehnp))
- Fixed typos [\#787](https://github.com/navit-gps/navit/pull/787) ([pgrandin](https://github.com/pgrandin))
- Fix:core:Fix Warning in IDE for Items not found [\#778](https://github.com/navit-gps/navit/pull/778) ([jkoan](https://github.com/jkoan))
- fix:graphics:Fix issue when try to close the SDL window ion non webos [\#775](https://github.com/navit-gps/navit/pull/775) ([jkoan](https://github.com/jkoan))
- Fix:core:Fix item\_def.h when used whithout defined macros \(like in IDE\) [\#771](https://github.com/navit-gps/navit/pull/771) ([jkoan](https://github.com/jkoan))
- Fix:port/Android:Create notification channel on API 26+ [\#756](https://github.com/navit-gps/navit/pull/756) ([mvglasow](https://github.com/mvglasow))
- Refactoring:xml: Fix a typo of the OpenStreetMap name in the shipped XML [\#857](https://github.com/navit-gps/navit/pull/857) ([aerostitch](https://github.com/aerostitch))
- qt5: Remove unnecessary moc includes. [\#798](https://github.com/navit-gps/navit/pull/798) ([metalstrolch](https://github.com/metalstrolch))

### Other

- We started to migrate the documentation from the old wiki to the docs folder to be displayed by readthedocs.
- Add:graphics/windows: draw polygon with holes [\#855](https://github.com/navit-gps/navit/pull/855) ([metalstrolch](https://github.com/metalstrolch))
- update building of sailfish OS to version 3.1.0.12 [\#843](https://github.com/navit-gps/navit/pull/843) ([hoehnp](https://github.com/hoehnp))
- Reverting part of e7a70e9dc04b94b47fb7786aab4edfd25132c70f [\#835](https://github.com/navit-gps/navit/pull/835) ([lains](https://github.com/lains))
- jandegr's fix for the windows builds issues [\#806](https://github.com/navit-gps/navit/pull/806) ([pgrandin](https://github.com/pgrandin))
- Adding comments and const [\#788](https://github.com/navit-gps/navit/pull/788) ([lains](https://github.com/lains))
- Sync bookmarks 2 [\#782](https://github.com/navit-gps/navit/pull/782) ([jkoan](https://github.com/jkoan))
- Android: Do not reinitialize everything when the activity is recreated [\#754](https://github.com/navit-gps/navit/pull/754) ([mvglasow](https://github.com/mvglasow))
- Refactoring:cmake:simplify version management [\#710](https://github.com/navit-gps/navit/pull/710) ([bignaux](https://github.com/bignaux))
- Refactoring:mingw:simplify toolchain [\#659](https://github.com/navit-gps/navit/pull/659) ([bignaux](https://github.com/bignaux))
- Refactoring:cmake:from 2.6 to 3.2 [\#651](https://github.com/navit-gps/navit/pull/651) ([bignaux](https://github.com/bignaux))

## [v0.5.3](https://github.com/navit-gps/navit/compare/v0.5.2...v0.5.3) - 2018-08-31

Release 0.5.2 had issues with the version not properly updated in the `CMakeLists.txt`. This release fixes that issue.

### Changed

* Update Sailfish spec for release 0.5.3. [Joseph Herlant]
* Update Patch version for release 0.5.3. [Joseph Herlant]

## [v0.5.2](https://github.com/navit-gps/navit/compare/v0.5.1...v0.5.2) - 2018-08-30

### Added

* Add:build:Make gradlew executable. [mvglasow]
* Add:build:Ignore gradle artifacts. [mvglasow]
* Add:doc:add codefactor.io (#599) [jkoan]
* Add:desktop:Add keywords to application desktop file (#610) [Joseph Herlant]
* Add:Android:checkstyle-javadoc (#595) [jandegr]
* Add:build:Add cmake4eclipse artifacts to .gitignore (#594) [mvglasow]
* Add Slovakia and Belgium to the maplist. [jandegr]

### Changed

* Update:doc:Update AUTHORS file. [Joseph Herlant]
* Update in-tree espeak to espeak-1.48.04 (#624) [Stefan Wildemann]
* Update:scripts:change the sanity script to exclude fib and support. [Joseph Herlant]
* Update:scripts:simplify the variables concatenation (#620) [Joseph Herlant]
* Change parenthesis substitutuin as per CodeFactor request. [Stefan Wildemann]
* Update:scripts:change the scripts that use non-POSIX functionnalities to bash v2 (#618) [Joseph Herlant]
* Update:scripts:avoid iterating over ls output by using glob (#614) [Joseph Herlant]
* Update:scripts:change the scripts that use non-POSIX functionnalities to bash (#613) [Joseph Herlant]
* Update:style:optimize the usage of cat in shell scripts (#612) [Joseph Herlant]
* Change:gui:Add underscore to internal gui keyboard. (#607) [tengel]
* Update:i18n:Updated Čeština translation from launchpad (#602) [Pierre GRANDIN]
* Update:i18n:Updated Dutch translation from launchpad (#601) [Pierre GRANDIN]
* Update:i18n:Updated Serbian translation from launchpad (#600) [Pierre GRANDIN]
* Update:doc:Remove overused space characters from README.md (#591) [KAMiKAZOW]
* Updated header. [Pierre Grandin]
* Update:i18n:Updated German translation from launchpad (#567) [Pierre GRANDIN]
* Update:i18n:Updated Spanish translation from launchpad (#566) [Pierre GRANDIN]
* Update:gtk:use user-configured units in Points of Interest (POI) window. (#557) [Charles Curley]
* Update:xmlconfig:Use g\_strndup instead of strncpy. [Joseph Herlant]
* Update:xmlconfig:Make sure we use g\_malloc/g\_free instead of malloc/free. [Joseph Herlant]
* Update:doc:Update the AUTHORS file. [Joseph Herlant]
* Update:i18n:Updated French (fr) translation from launchpad (#453) [Pierre GRANDIN]
* Curley distance poi (#638) [Charles Curley]
* Refactor:gui/internal: Add pointer and label when using function "view on map" (#631) [lains]
* Refactor:core:Minor documentation amendment. [mvglasow]
* Refactoring:graphics Improving quality of circles on platforms without native circle method (#628) [lains]
* Refactor:core:Improve documentation of route\_value\_seg() [mvglasow]
* Update:release:Add more keywords for gitchangelog

### Fixed

* Fix Android apk VersionCode  (#633) [jkoan]
* Fix latlon2bookmark (#627) [jkoan]
* Build:Disable map/garmin on Android. [mvglasow]
* Build:Disable vehicle/gpsd on Android. [mvglasow]
* Scripts:WinCE build script (remove sample map, add espeak-data) (#632) [lains]
* Scripts:replace \s with the supported use of the space class (#617) [Joseph Herlant]
* Scripts:fix malformed shebang (#615) [Joseph Herlant]
* Cmake:Fix the way we set the LIB\_DIR when LIBDIR is set for backward compatibility (#574) [Joseph Herlant]
* Debug:Fix potential unterminated C--string and refactoring debug\_vprintf() (#564) [lains]
* Maptool:coverity #262887 - leaked\_storage: Variable f going out of scope leaks the storage it points to. (#598) [Joseph Herlant]
* Config:Fix dtd to allow real xmlint (#583) [jkoan]
* Fixed typos. [Pierre Grandin]
* Fixed debug statement. [Pierre Grandin]
* Core:fix log replay. [Pierre Grandin]
* Vehicle\_android:Doc update (#571) [jandegr]
* Graphics:Remove missing endif from if else block. [jkoan]
* Core:Fixing dbg() change introduced in 221f783ea1caaaab2f5ceadc6b0fb3e720aac3df (#560) [lains]
* CI convert with librsvg2-bin xxsmal cleanup (#554) [jandegr]
* Debug:Change line separators for dbg to work also on win\* platform (#546) [Joseph Herlant]
* Android:Fix for the permissions dialog (#459) [jkoan]
* Revert Fix because the docker image was fixed. [jkoan]
* Icons:Remove links to unknown image from gui\_map.svg (#542) [Joseph Herlant]
* Gui\_internal:use max/min instead of fmax/fmin as absent from wince. [Joseph Herlant]
* Cleanup:android:Fix android checkstyle complains (#645) [Joseph Herlant]
* Cleanup:scripts:Fix condefactor complaints (#646) [Joseph Herlant]
* Cleanup:maptool: use g\_strcmp0 instead of strcmp (#434) [Joseph Herlant]
* Cleanup:scripts:Use $(..) instead of legacy `..` to make codefactor happy (#623) [Joseph Herlant]
* Cleanup:python:cleanup python scripts (#622) [Joseph Herlant]
* Cleanup:global:force the re-attach the return type to the function declaration (#605) [Joseph Herlant]
* Cleanup:android: re-attach return type to function declaration. [Joseph Herlant]
* Cleanup:cmake:retab all CMakeLists.txt files. [Joseph Herlant]
* Cleanup:global:Use astyle to reformat everything. [Joseph Herlant]
* Android lint check (#586) [jandegr]
* Android:Fix:graphics (#580) [jandegr]
* Move the file name to the right spot. [Joseph Herlant]
* Revert #612 for sailfish build script. [Stefan Wildemann]
* Android translations (#589) [jandegr]
* Refactor:Android (#572) [jandegr]
* Rework:android:Move build system from ant to grandle (#553) [jandegr]
* Refactor:Android (#563) [jandegr]
* Refactoring:Android:cleanup (#458) [jandegr]

### Removed

* Cleanup:osd&support\_espeak:get rid of unused-variables compilation warnings (#619) [Joseph Herlant]
* Cleanup:scripts:removes deprecated usage of egrep (#616) [Joseph Herlant]
* Cleanup:win32:Remove unused variables (#611) [Joseph Herlant]
* Cleanup:cmake:remove trailing spaces. [Joseph Herlant]
* Cleanup:wince:remove unused header (#576) [Joseph Herlant]
* Cleanup:general:Declaring war to control-M. [Joseph Herlant]
* Cleanup:xmlconfig:Remove unreachable code. [Joseph Herlant]
* Cleanup:global:Cleanup some unreachable code. [Joseph Herlant]
* Android:Fix:remove unused dependency libpng (#592) [jandegr]


## [v0.5.1](https://github.com/navit-gps/navit/compare/v0.5.0...v0.5.1) - 2018-04-19

### Added

* Adding question mark to icon for position pending (#423) [lains]
* Add:icon:forbidden\_area (#331) [youte62]
* Add:build:Add download center (#405) [jkoan]
* Add:icon:danger\_area. [youte62]
* Add:icon:carwash. [youte62]
* Add:graphics-qt5:add missing watchEvent slot (#387) [Pierre GRANDIN]
* Add drinking\_water.svg designed by me - free to use. [youte62]
* Add governement\_building.svg designed by me - free to use. [youte62]
* Add:icon:communication (#343) [youte62]
* Add some Documentation to Plugins (#375) [jkoan]
* Add:icon:concert (#342) [youte62]
* Add:doc:added errors and usage messages to navit\_svg2png script (#369) [naggety]
* Add:icon:fish (#330) [youte62]
* Add:icon:update ghost\_town icon (#332) [youte62]
* Add:icon:bridge (#339) [youte62]
* Add:icon:emergency (#326) [youte62]
* Add:gtk:add menu entry to toggle vehicle tracking (#362) [Charles Curley]
* Add:icon:hotspring (#335) [youte62]
* Add:icon:diving. [youte62]
* Add:icon:diving (#329) [youte62]
* Add:icon:drinking\_water (#325) [youte62]
* Add:icon:dam (#324) [youte62]
* Add:Icon:crossing (#323) [youte62]
* Add:Icon:concert (#322) [youte62]
* Add:Icon:communication (#321) [youte62]
* Add:icon:carwash (#320) [youte62]
* Add:Icon bridge (#319) [youte62]
* Add:icon:bowling (#318) [youte62]
* Add:icon:autoservice (#317) [youte62]
* Add msissing items. [jkoan]
* Add multicountry towns support in maptool (#305) [mdankov]
* Add a script to get bbox out of geojson. [jkoan]
* Added an install target for support libs. [Pierre Grandin]
* Add some more common landuse polygons (#262) [Johan Fitié]
* Add Zoom to route button to Route section in menu (#264) [Johan Fitié]
* Add some more common landuse polygons. [Johan Fitié]
* Add:maptool:Better error messages for wrong cmdline parameters. [Sebastian Leske]
* Add:xml:Add 43 polys to Car and Car-dark layouts. [Johan Fitié]
* Add:xpm:New SVG icon for hunting stand, to replace XPM, made by myself :-). [Sebastian Leske]
* Add:xpm:POI Icon for playground, from openstreetmap-carto. [Sebastian Leske]
* Add:gui\_internal:New POI filter for bus&train. [Sebastian Leske]
* Add feature poly\_reservoir. [Johan Fitié]
* Add grass, grassland, wetland and sand. [Johan Fitié]
* Add poly\_basin. [Johan Fitié]
* Add: Add speech module using espeak on QMultimedia. (#233) [Stefan Wildemann]
* Add auto zoom toggle to gui\_internal (#237) [Johan Fitié]
* Add Qt5 qml gui skeleton (#236) [Stefan Wildemann]
* Add desktop icons in sizes required by Sailfish OS. (#220) [Stefan Wildemann]
* Add 'Follow' and 'Active' to vehicle\_demo to remove the corresponding error messages (Unsupported Attribute) (#229) [Robert Pohlink]
* Add network info menu in gui/internal for Linux (#228) [Pierre GRANDIN]
* Add rules to build sailfish package (#221) [Stefan Wildemann]
* Add strings for permission dialog. [jandegr]
* Add libqt5svg5-dev to test environment. [Stefan Wildemann]
* Add screen blanking for Sailfish OS. [Stefan Wildemann]
* Add Qt5 based vehicle. [Stefan Wildemann]
* Add QT5 graphics. Works on Sailfish OS. [Stefan Wildemann]
* Add:graphics:RaspberryPI hardware accelerated graphics support (#208) [Cedric PAILLE]
* Added automatic publishing to Playstore Beta. [Pierre Grandin]
* Added download links for PlayStore and F-Droid in the README. [Pierre GRANDIN]
* Added some usage images to the README.md. [Pierre GRANDIN]
* Add CI badge. [jandegr]
* Add gui\_layers.svg. [jandegr]
* Add a feature to change zoom level in autozoom mode. [pohlinkzei]
* Add set\_position to command table. [jandegr]
* Add destination forward/backward. [jandegr]
* Add:gui\_internal:Support mode for native virtual keyboard. [mvglasow]
* Add:gui\_internal:Rudimentary native on-screen keyboard implementation. [mvglasow]
* Add:graphics\_android:Use background\_color attribute for system bar tint. [mvglasow]
* Add:port\_android:Add custom tint to system bars on API 19+ Still with hardcoded colors and minor rendering bugs. [mvglasow]
* Add:core:Use padding for vehicle cursor if supported by graphics driver. [mvglasow]
* Add:gui\_internal:Use padding if supported by graphics driver. [mvglasow]
* Add:osd:Use padding if supported by graphics driver Still buggy (race condition) [mvglasow]
* Add:graphics\_android:Implement padding for areas obstructed by system UI. [mvglasow]
* Add:port\_android:Make system bars translucent on API 19+, transparent on API 21+ [mvglasow]
* Add:port\_android:Apply color theme. [mvglasow]
* Add:port\_android:Notification icon which complies with Android style guide for all densities. [mvglasow]
* Add configurability for speed\_warner timeout. [Robert Pohlink]
* Add:port\_android:Remove ActionBar as it is no longer needed. [mvglasow]
* Add:port\_android:OSD button and command to show Android menu. [mvglasow]
* Adding a androix/x86 build script. [Pierre GRANDIN]

### Changed

* Update NavitVehicle.java. [jandegr]
* Update NavitVehicle.java. [jandegr]
* Change\_android:Android no acra (#438) [jandegr]
* Update build\_win32.sh. [jandegr]
* Update:i18n:Updated Arabic translation from launchpad (#415) [Pierre GRANDIN]
* Change:osd: compass appearance update (#413) [lains]
* Change:build:Move update of doxygen to own script (#404) [jkoan]
* Update build\_win32.sh (#402) [jandegr]
* Update config.yml. [jandegr]
* Update config.h.cmake. [jandegr]
* Update osm\_psql.c. [jandegr]
* Update CMakeLists.txt. [jandegr]
* Update:icon:update drinking\_water icon. [youte62]
* Update:icon:update government\_building icon. [youte62]
* Update:doc:Update changelog to follow semver rules (#355) [Joseph Herlant]
* Change:android:always build apk release (#364) [Pierre GRANDIN]
* Update:icon:bowling (#338) [youte62]
* Update:i18n:Updated French (fr) translation from launchpad (#353) [Pierre GRANDIN]
* Update:i18n:Updated Spanish translation from launchpad (#352) [Pierre GRANDIN]
* Update:i18n:Updated Čeština translation from launchpad (#351) [Pierre GRANDIN]
* Update:doc:Build doxygen doc and push the result to a gh-pages branch (#354) [Joseph Herlant]
* Update:icon:updated dam.svg. [youte62]
* Update:QML2:Various updates on the QML2 UI (#316) [Pierre GRANDIN]
* Updated shapefile driver (#295) [Pierre GRANDIN]
* Update Android screenshot in README.md. [Johan Fitié]
* Change default cursor in Car and Car-dark layouts (#296) [Johan Fitié]
* Update:i18n:Updated Portuguese translation from launchpad. [Pierre Grandin]
* Update size estimations in Android map downloader (#272) [Johan Fitié]
* Change Android default layout from Car-Android to Car (#224) [Johan Fitié]
* Update:i18n:Updated German translation from launchpad. [Pierre Grandin]
* Update:Allow zipcode or town seamless search. [jandegr]
* Updated: F-Droid download link (#199) [zintor]
* Update:i18n:Updated German translation from launchpad. [Pierre GRANDIN]
* Update build\_tomtom\_plugin.sh. [jandegr]
* Update build\_tomtom\_minimal.sh. [jandegr]
* Update build\_tomtom\_plugin.sh. [jandegr]
* Update build\_tomtom\_minimal.sh. [jandegr]
* Update:i18n:Updated Ukrainian translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Sinhalese translation from launchpad. [CircleCI]
* Update:i18n:Use rebase instead of a PR for translations updates. [Pierre Grandin]
* Update:i18n:Updated Turkish (tr)  translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Piemontese translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Telugu translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Serbian translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Polish translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Urdu translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Simplified Chinese translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Chinese (Hong Kong) translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Ukrainian translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Slovak translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Tamil translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Slovenian translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Thai translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Albanian translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Vietnamese translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Sardinian translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Swahili translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Russian (ru) translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Romanian translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Norwegian Nynorsk translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated German, Low translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated German, Low translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Dutch translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Norwegian translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Marathi translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Bosnian translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Kurdish (Sorani) translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Frisian translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Latvian translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Esperanto translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Galician translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Hebrew translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Filipino translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Japanese translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated French/Switzerland translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Hungarian translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Hindi translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Croatian translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Kazakh translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Italian translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Indonesian translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Kurdish translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Javanese translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Korean translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Kannada translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Luxembourgish translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Macedonian (mk)  translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Lithuanian translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Mongolian translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Malayalam translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Faroese translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Finnish translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Persian translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Basque translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated French (fr) translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Estonian translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated English (United Kingdom) translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated English (Canada) translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated German translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Spanish translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Welsh translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Greek translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated English (Australia) translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated German (Switzerland) translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Catalan translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Danish translation for Navit translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Čeština translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Belarusian translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Asturian translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Arabic translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Afrikaans translation from launchpad. [Pierre GRANDIN]
* Update build\_linux.sh. [jandegr]
* Update build\_linux.sh. [jandegr]
* Update Navit.java. [jandegr]
* Update circle.yml. [jandegr]
* Update build\_android\_x86.sh. [jandegr]
* Update build\_android.sh. [jandegr]
* Update arm-eabi.cmake. [jandegr]
* Update build\_android.sh. [jandegr]
* Update tomtom. [jandegr]
* Update:i18n:Updated Norwegian translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Portuguese translation from launchpad. [Pierre GRANDIN]
* Update Makefile.am. [jandegr]
* Update xml for heightlines. [jandegr]
* Update doc. [jandegr]
* Update:i18n:Updated Chinese (Traditional) translation from launchpad. [Pierre GRANDIN]
* Update gui\_internal\_command.c. [jandegr]
* Update:i18n:Updated German translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated French (fr) translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Čeština translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Russian (ru) translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Spanish translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Italian translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Lithuanian translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Welsh translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Chinese (Traditional) translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Chinese (Traditional) translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Dutch translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Chinese (Traditional) translation from launchpad. [Pierre GRANDIN]
* Update navit.c. [jandegr]
* Update:i18n:Updated German, Low translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Polish translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated French (fr) translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated English (United Kingdom) translation from launchpad. [Pierre GRANDIN]
* Update link to wiki for OSD commands. [jandegr]
* Change format\_distance to more proper values. [Robert Pohlink]
* Update:i18n:Updated French (fr) translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated English (United Kingdom) translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Danish translation for Navit translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Updated Polish translation from launchpad. [Pierre GRANDIN]
* Update:i18n:Fixing po import script. [Pierre GRANDIN]
* Update osd\_core.c. [Robert Pohlink]
* Update attr.h. [jandegr]
* Updated Hungarian translation from launchpad. [Pierre GRANDIN]
* Updated Lithuanian translation from launchpad. [Pierre GRANDIN]
* Updated Catalan translation from launchpad. [Pierre GRANDIN]
* Update circle.yml. [jandegr]
* Update circle.yml. [jandegr]
* Update build\_android\_x86.sh. [jandegr]
* Update i686-android.cmake. [jandegr]
* Update build\_android\_x86.sh. [jandegr]
* Update i686-android.cmake. [jandegr]
* Update build\_android\_x86.sh. [jandegr]
* Update circle.yml. [jandegr]
* Update build\_android\_x86.sh. [jandegr]
* Update build\_android\_x86.sh. [jandegr]
* Update build\_android\_x86.sh. [jandegr]
* Updated COPYRIGHT for 2016. [Pierre GRANDIN]

### Fixed

* Contrib:New version for sailfish 0.5.1-r5 (#444) [Stefan Wildemann]
* OSD:Make Image and Scale osd types obey osd\_configuration setting (trac:1202) (#439) [Robert Pohlink]
* Icons:fix typo business not bussines (#430) [Joseph Herlant]
* Fix coverity builds (#432) [Pierre GRANDIN]
* Typo:Fix various mispells (#421) [Joseph Herlant]
* Maptool: prevent memory leak when fread fails (#420) [Joseph Herlant]
* Wince:Remove useless files from the output (#412) [Pierre GRANDIN]
* Fix:XML:Adding missing sea/ocean display in T@H layout theme. [lains]
* Build:Fix keyscan for wince (#410) [jkoan]
* Cmake:Fix getting the version from git to fix the wince build (#408) [jkoan]
* Build:Fix download of Cov (#400) [jkoan]
* Corrected files considering more comments by @pgrandin. [Patrick Höhn]
* Fix: added changes as suggested by @pgrandin on github. [Patrick Höhn]
* Corrected header file to change of return type of load\_buffer. [Patrick Höhn]
* Wrong use of boolean values. [Patrick Höhn]
* Changes in buffer.c. [Patrick Höhn]
* Avoid NULL pointer in ch.c. [Patrick Höhn]
* Build:fixed compiler warning in maptool module. [Patrick Höhn]
* Navit:navigation.c:distance\_set\_last (#373) [Charles Curley]
* Build:fixed compiler warning in vehicle module (#394) [Patrick Höhn]
* Build:fixed compiler warning in graphics module. [Patrick Höhn]
* Android:Use date of commit as version code instead of system time (#376) [jkoan]
* Gtk:Initialize Follow menu entry correctly. (#390) [Charles Curley]
* Wince:fixed the wince build (#386) [Pierre GRANDIN]
* Cmake:Make copy of files more reliable (#377) [jkoan]
* Cmake:Rework of xslt convert process to fix the copy issue of the navit.dtd file in android build (see process\_xslt) (#381) [jkoan]
* Gtk:Fix imperial factors. (#380) [Charles Curley]
* Android:reworked notification system for sdk 23 (#374) [jkoan]
* Core:Wrong default png size with ksvgtopng (#371) [naggety]
* Gtk:Fix imperial factors (#367) [Charles Curley]
* Improved follow vehicle toggle doc function for GTK (#363) [Charles Curley]
* Export more doxygen content. [Pierre Grandin]
* Ensure that the custom domain is set for doxygen (#361) [Pierre GRANDIN]
* Android:Fixed forced colors in layout to have android auto adaptation (#358) [jkoan]
* Android Fix dialogs and replace \_ with T for Translate because \_ is deprecated (#350) [jkoan]
* Core:Remove dependency on OpenSSL. [Sebastian Leske]
* Maptool:Remove option -5 (MD5 checksum) from maptool. [Sebastian Leske]
* Core:Remove binfile map encryption support. [Sebastian Leske]
* Gtk:fixed missing imperial units in the GTK ui. (#359) [Charles Curley]
* Android:Add workaround for android platform tools (#357) [jkoan]
* Android:Ensures that we capture all build errors. [Pierre Grandin]
* Core:Reduce POST\_SHIFT to avoid int overflow. [Sebastian Leske]
* Build:Add -Wformat-security. [Sebastian Leske]
* Core:Fix warnings from -Wstrict-prototypes. [Sebastian Leske]
* Core:Fix warnings from -Wmissing-prototypes. [Sebastian Leske]
* Core:Fix compiler warnings. [Sebastian Leske]
* Build:Fix conditional compiler warning options. [Sebastian Leske]
* Core:Remove unused macros min/max, which conflict with C++ standard macros. [Sebastian Leske]
* Core:Use fprintf with string literal instead of variable. [trldp]
* Core:Rename README.md to README, since some external builds need a README. [Sebastian Leske]
* Fixes displaying the heightline route info (#294) [Pierre GRANDIN]
* Maptool Accept ISO3166-1:alpha2 tag. [mdankov]
* Xpm:Resize overlooked POI icons to 22x22. [Sebastian Leske]
* Fixed variables name in support lib macro. [Pierre Grandin]
* Xml:Fix XML formatting. [Johan Fitié]
* Android cursor size (#267) [Stefan Wildemann]
* Build:Fix typo which causes CMake warning. [Sebastian Leske]
* Build:Regenerate navit\*.xml if XSLT files change. Fixes first part of #1333. [Sebastian Leske]
* Xml:Remove unused XSLT files android\_\*.xslt. [Sebastian Leske]
* Gui\_internal:Add missing types to POI filter bus&train. [Sebastian Leske]
* Graphics\_qt5 fix layer drawing and dragging. [Stefan Wildemann]
* Make rotating compatible to Qt 5.2 (#256) [Stefan Wildemann]
* Maptool:Update maptool help and manpage. [Sebastian Leske]
* Xml:Change colors for wetland in Car and Car-dark (#257) [Johan Fitié]
* Xpm:Remove obsolete XPM icons. [Sebastian Leske]
* Xpm:Add white outline to black SVG icons. [Sebastian Leske]
* Xpm:Add white outline to new icon hunting\_stand. [Sebastian Leske]
* Fix Car layout issues with wood and water (#240) [Johan Fitié]
* Apply coding style to vehicle\_qt5. [Wildemann Stefan]
* Apply coding style to graphics\_qt5. [Wildemann Stefan]
* Add autozoom switch to sailfosh config. [Wildemann Stefan]
* Fix trac981: Add Align-Attr to osd type Odometer (#230) [Robert Pohlink]
* Don't crash if LANG environment not set (#232) [Stefan Wildemann]
* Fix POI toggle bug with Car-dark layout (#223) [Johan Fitié]
* Allow unusual building (#215) [Stefan Wildemann]
* Fix #1345 crash on Android. [mdankov]
* Gui\_internal:Rename new option to hide\_impossible\_next\_keys. [Sebastian Leske]
* Fix apk signing and bump sdk to 25 - nougat (#209) [jandegr]
* Remove autotools leftovers. [Wildemann Stefan]
* Qt5: only update navit geometry if root window changed size. [Stefan Wildemann]
* Qt5: fix resizing. Add config params w,h,fullscreen. [Stefan Wildemann]
* Qt5: clean up things even if there i no app object. [Stefan Wildemann]
* Qt5: allow passing Qt backend via config.xml. [Stefan Wildemann]
* Qt5: integer to pinter cast as suggested by GLib. [Stefan Wildemann]
* Fix overlay text functions. [Stefan Wildemann]
* Fixed Store client\_secrets path. [Pierre Grandin]
* Fixed keyrings path. [Pierre Grandin]
* Port/android:Fix "invalid DT\_NEEDED" warnings on API 23+, fixes #1348. [mvglasow]
* Tomtom:Switching to mirrored toolchain. [Pierre Grandin]
* I18n:Ensure that we pull from trunk before rebasing. [Pierre Grandin]
* I18n:Escape commit message when merging updates. [Pierre Grandin]
* I18n:Rebase i18n updates against trunk, not master. [Pierre Grandin]
* Core:Fix iPhone build broken by plugin refactoring. [Sebastian Leske]
* Fixed pot file path when building trunk. [Pierre Grandin]
* Maptool:Correct OSM tag is shop=chemist, not drogist. [Sebastian Leske]
* Map\_csv:If we cannot open a CSV map file, log error and return failure. [Sebastian Leske]
* Fixed typo in build\_android.sh. [Pierre Grandin]
* Fixing dbus tests dependencies. [Pierre Grandin]
* Fixed libpng version check. [Pierre Grandin]
* Fixed typo in circle.yaml. [Pierre Grandin]
* Fix old iOS jailbreak build. [jandegr]
* Maptool:properly check node reference mark. [Michael Dankov]
* Maptool:proper signedness. [Michael Dankov]
* Core:Added link to the OSD wiki page in navit\_shipped.xml. [Pierre Grandin]
* Core:Prevent crash on exit if csv map was used Do not attempt to free(attr-\>data) of attr\_item\_type attribute, it holds a number, not a pointer. [Michael Dankov]
* Core:initialize value to suppress valgrind warning The warning had no actual effect, as final result of the expression was not depending on uninitialized value being tested in it. [Michael Dankov]
* Gui\_internal:Properly switch keyboard to lower/uppercase Do the automatic switch in gui\_internal\_keypress\_do instead of gui\_internal\_search\_changed so that other text input widgets would benefit, e.g. poi search. [Michael Dankov]
* Gui\_internal:Fix Cyrillic caps switch button. [Michael Dankov]
* Port\_android:Hide osd buttons during map scroll Setting use\_overlay attr of \<osd type="button"\> now is supported and enabled in default config. [Michael Dankov]
* Port\_android:No system bars tinting before KITKAT There's no way to make navigation and status bar translucent nor transparent before KITKAT, see https://developer.android.com/about/versions/android-4.4.html#UI So corresponding code realted to SystemBarTintView should be enabled since API 19, KITKAT. It actually was breaking navit on my API 17 device, drawing unrelated semitransparent bars on the top and right sides of the screen. [Michael Dankov]
* Port\_android:Do not tint on pre-API-17 Tinting the navigation and status bars (introduced in a3e9e7) makes the whole screen tinted on my Gingerbread (API level 9) device. As the actual tint code in handleResize is anyway activated on API\>=17, there's no reason to create navigationTintView and statusTintView on API\<17. [Michael Dankov]
* Core:Make some counters unsigned to avoid UB on overflow. [Sebastian Leske]
* Gui\_internal:Repair "Set distance to"/"Get more" menu items. Fixes #1342. [Sebastian Leske]
* Gui\_internal:Hide native keyboard when displaying POI search results. [mvglasow]
* Gui\_internal:Make native keyboard compatible with changes after R6421. [mvglasow]
* Port\_android:Restore soft keyboard when resuming activity. [mvglasow]
* Gui\_internal:Further native keyboard refinements. [mvglasow]
* Port\_android:Remove noisy debug code. [mvglasow]
* Gui\_internal:Correctly handle fullscreen toggle on Android API 17+ [mvglasow]
* Port\_android:Prevent system bar tint views from overlapping. [mvglasow]
* I18n:Fixing translations import. [Pierre GRANDIN]
* Fix wait\_before\_warn. [Robert Pohlink]
* Core:Fix typo in nav\_status\_to\_text() [mvglasow]
* Osd:Draw correct icon for navigation\_status OSD when resizing window. [mvglasow]
* Core:Make attr\_dup\_content support attr\_item\_type. Fixes trac #1340. [Sebastian Leske]
* Core:Exit if GUI or graphics init / connection fails. [Sebastian Leske]
* Osd: Convert zero button size to magic indicator size -1. [Stefan Wildemann]
* Osd: Make osd "Button" accept h and w props. [Stefan Wildemann]
* Core:Crash in country\_search\_new Properly handle coutry search by attr\_country\_id to fix crash in internal gui when there's a gps fix and a map supporting attr\_country\_id such as Reiseplaner is active. Fixes #1337. [Michael Dankov]

### Removed

* Removed deprecated files and fixed a configuration example. [jkoan]
* Cleanup old xpm icons (#292) [Johan Fitié]
* Removed autotools lefotover (#204) [jandegr]
* Cleanup. [jandegr]

### Other

* Show min/max elevation and distance in height profile. [Timo]
* Maptool: migrate strdup to g\_strdup. [Joseph Herlant]
* Maptool use g\_realloc instead of realloc. [Joseph Herlant]
* Maptool: migrate free to g\_free. [Joseph Herlant]
* Maptool: migrate malloc to g\_malloc. [Joseph Herlant]
* Refactor:core:Refine documentation of attr.c. [mvglasow]
* Navit/fib: cleanup unused configure\* files (#422) [Joseph Herlant]
* Maptool: prevent issues when realloc fails (#419) [Joseph Herlant]
* Doc: fix misspell. [Joseph Herlant]
* Refactor:core:Some doxygen additions and corrections (#406) [mvglasow]
* Store win32 nsis installer in artifacts. [jandegr]
* Remove outdated tts interface (#397) [jkoan]
* Correct header file considering earlier changes. [Patrick Höhn]
* Further adjustments according comments. [Patrick Höhn]
* Doc: added doxygen documentation to buffer.c. [Patrick Höhn]
* Refactor:core:Add more documentation (#392) [mvglasow]
* Refactor:route:Improve documentation. [mvglasow]
* Sailfish build on newer SDKs (#388) [Stefan Wildemann]
* Refactor:route:More documentation (#385) [mvglasow]
* Modify icons designed by me - free to use. [youte62]
* Modify icons designed by me - free to use. [youte62]
* 200\*200. [youte62]
* Modify icons designed by me - free to use. [youte62]
* 200\*200. [youte62]
* Refactor:core:Documentation in trasform.c. [mvglasow]
* Refactor:route:Improve struct route documentation. [mvglasow]
* Refine documentation (#378) [mvglasow]
* Refactor:core:Improve documentatio. [mvglasow]
* Refactor:core:Improve documentation. [mvglasow]
* Core:only GGA or RMC message required, ticket #913 (#365) [naggety]
* Refactor:route:Improve documentation (#372) [mvglasow]
* Refactor:core:Refine documentation. [mvglasow]
* Refactor:route:Improve documentation. [mvglasow]
* Once more with feeling. More indentation issues. [Charles Curley]
* Indentation fixes in my last commit. I did not re-indent the entire file. I will leave that for another time. [Charles Curley]
* The road book now respects imperial for two more columns. The first column (Command) was good for both feet and miles. However, column 2 (Length), and the 4th column (Destination Length), were showing up only in metric. This commit fixes columns 2 and 4. This should fix bug 780. [Charles Curley]
* Refactor:route:Add documentation. [mvglasow]
* Refactor:route:Add documentation. [mvglasow]
* Refactor:route:Add documentation. [mvglasow]
* Revert "Always build 'release' package for android" [Pierre Grandin]
* Revert "Fix:android:Ensures that we capture all build errors" [Pierre Grandin]
* Always build 'release' package for android. [Pierre Grandin]
* Moved Taiwan into its own map download entry. [Pierre Grandin]
* Navit medium GUI icon size fix. [Stefan Wildemann]
* Sailfsh version bump. [Stefan Wildemann]
* Patch:core:More Talker IDs other than GP accepted (#314) [naggety]
* Importing wince build script. [Pierre Grandin]
* Revert last commit. [Pierre Grandin]
* Coverity upgrade (#313) [Pierre GRANDIN]
* Revert "Fix:core:Rename README.md to README..." - does not work on GitHub. [Sebastian Leske]
* Moved xpm to icons (#307) [jkoan]
* We always want the failed code from bash not from tee. [jkoan]
* Little quick change to make it working fast. [jkoan]
* Auto pitch and orientation (#306) [Johan Fitié]
* \#1352 workaround. [mdankov]
* Smaller Android screenshot for README.md. [Johan Fitié]
* Pitch correction (#303) [Johan Fitié]
* [POI] Resize SVG icons to 22x22 (#304) [Johan Fitié]
* Improve cursor in Car and Car-dark layouts (#302) [Johan Fitié]
* [POI] Improve Bus stop icon (#301) [Johan Fitié]
* [POI] Improve Bicycle shop, Cemetery, Bus stop, Museum, School, Fountain and Tower icons (#300) [Johan Fitié]
* [POI] Improve Public office icon (#299) [Johan Fitié]
* [POI] Improve Bicycle shop icon (#298) [Johan Fitié]
* [POI] Improve Drinking water, Shopping, Sport and Tower icons (#297) [Johan Fitié]
* Display label for heightlines (#284) [jandegr]
* [POI] Improve Attraction, Cemetery, Heliport, Hotel, Parking and Pharmacy icons (#293) [Johan Fitié]
* [POI] Improve Emergency, Golf, Pharmacy, Picnic and Wifi icons (#291) [Johan Fitié]
* [POI] Improve Parking, Shop computer, Shop department, Zoo, TEC common, Unknown and Sport icons (#290) [Johan Fitié]
* [POI] Improve Attraction, Bicycle shop, Boat ramp, Bus, Cemetery and Cinema icons (#289) [Johan Fitié]
* [POI] Improve Car dealer, Castle, Fountain, Hospital, Parking, Peak and Pharmacy icons (#288) [Johan Fitié]
* [POI] Improve Drinking water, Fastfood, Theater, Information, Museum, Shop grocery, Taxi, Toilets and Townhall icons (#287) [Johan Fitié]
* [POI] Improve Bar, Beer, Bus stop, Fountain, Level crossing, Library, Memorial, Post, Repair service, Shopping and Stadium icons (#286) [Johan Fitié]
* [POI] Improve Bank, Bench, Police, School, Tower, Traffic signals, Viewpoint, Shop apparel and Worship icons (#285) [Johan Fitié]
* [POI] Improve Fuel icon (#283) [Johan Fitié]
* [POI] Improve Exit and Hotel icons (#282) [Johan Fitié]
* [POI] Improve ATM, Fire brigade and Restaurant icons. [Johan Fitié]
* [POI] Improve tower icon more. [Johan Fitié]
* [POI] Improve tower icon (#280) [Johan Fitié]
* Use cached copy for libpng / tomtom (#276) [jkoan]
* Use all available Cores on CI (#273) [jkoan]
* Use datecode insted of Tags as Android id (#274) [jkoan]
* [Android] Delete MapInfoFile (.tmp.info) after successful download. [Johan Fitié]
* Sailfish config (#271) [Stefan Wildemann]
* [Android] Enable autozoom by default (#225) [Johan Fitié]
* Correctly implement draw\_drag on graphics\_qt5. [Stefan Wildemann]
* Qt5 qml gui - POC update (#263) [Pierre GRANDIN]
* Revert "Add some more common landuse polygons" [jandegr]
* Refactor:maptool:rename variables. [Sebastian Leske]
* QT5/qml2 UI proof of concept (#254) [Pierre GRANDIN]
* Graphics\_qt5 QML: Add screen rotation support (#255) [Stefan Wildemann]
* Make the speed\_warner toggle on click. [Pierre Grandin]
* Remove Qt5 fonts dependency on Freetype (#253) [Stefan Wildemann]
* Revert: move poly\_water\_tiled in Car layout. [Johan Fitié]
* Trac-1246: Draw background color even if text label is empty. (#234) [Robert Pohlink]
* Navigation\_analyze\_roundabout : central\_angle may lead to division by 0. [Marc CAPDEVILLE]
* [Android] 'Toggle POIs' button also toggle POI labels (#226) [Johan Fitié]
* Keep active vehicle profile when deactivating vehicle (#217) [mcapdeville]
* Graphics Qt5 keyboard (#214) [Stefan Wildemann]
* Qt5 Graphics: Add QML support (#213) [Stefan Wildemann]
* Hide impossible keys at the internal keyboard instead of highlighting the possible ones (leftover from PR5) (#210) [Robert Pohlink]
* Import android.Manifest. [jandegr]
* Ask permissions on sdk \>= 23. [jandegr]
* Publish arm packages only on Playstore. [Pierre Grandin]
* Revert "Temporary: Enable Qt5 graphics in navit\_shipped.xml" [Wildemann Stefan]
* Temporary: Enable Qt5 graphics in navit\_shipped.xml. [Wildemann Stefan]
* Refactor: qt5: follow api changes brought with commit 60bc2797f0bd71d87a4eece306e2368afe2a8866. [Stefan Wildemann]
* Qt5: Use default svg size if size not given. [Stefan Wildemann]
* Qt5 image loading more robust on navit image guessing. [Stefan Wildemann]
* Improve dash handling. Cope with impair patterns. [Stefan Wildemann]
* Ignore old fix provided by Qt5 on startup. [Stefan Wildemann]
* Clear surfaces if transparent. Fix dash setting. [Stefan Wildemann]
* Sailfish needs periodic trigger for display on. [Stefan Wildemann]
* Remove most debug messages. [Stefan Wildemann]
* Ensure that we use jarsigner w/ jdk 1.8. [Pierre Grandin]
* Extract android publishing credentials to current folder. [Pierre Grandin]
* Extract publishing credentials in the right folder. [Pierre Grandin]
* Ensures that google-api-python-client is installed for apk publishing. [Pierre Grandin]
* Sunrise near poles simplification (#206) [jandegr]
* Reducing code duplication in the tomtom builds (#201) [Pierre GRANDIN]
* Jandegr patch 1 (#203) [jandegr]
* Android patches from Jandegr (#202) [Pierre GRANDIN]
* Improved documentation. [Pierre Grandin]
* Bump zlib. [jandegr]
* Bump zlib. [jandegr]
* Removing autotools support. [Pierre GRANDIN]
* Moving the linux bin to a more generic place to match other builds. [Pierre Grandin]
* Android ci optimization (#195) [Pierre GRANDIN]
* Switch badge to trunk. [jandegr]
* Correctly escape PR message. [Pierre Grandin]
* Better PR content for automatic i18n PR. [Pierre Grandin]
* Process translation template update as part of the linux build. [Pierre Grandin]
* Ensure that we build with gtk\_drawing\_area enabled. [Pierre Grandin]
* Refactor:core:For plugins, use term 'category' instead of 'type'. [Sebastian Leske]
* Only setup coverity when needed. [Pierre Grandin]
* Reworking android build scripts. [Pierre Grandin]
* Ensure that we build all targets in 4 containers. [Pierre Grandin]
* Ensure that we build all targets in 4 containers. [Pierre Grandin]
* Moved win32 dependencies to the build script. [Pierre Grandin]
* Install junit-xml dbus-python in the user's env. [Pierre Grandin]
* Install ndk only when needed. [Pierre Grandin]
* Ensures that python-dev is installed for tests. [Pierre Grandin]
* Ensures that libdbus-glib-1-dev is installed for tests. [Pierre Grandin]
* Bumped libpng version to 1.6.26. [Pierre Grandin]
* Temporarily disabled translation updates. [Pierre Grandin]
* Enabling build parallelization. [Pierre Grandin]
* Ensures that python-dbus is installed, needed for tests. [Pierre Grandin]
* Reduced tomtom CI downloads verbosity. [Pierre Grandin]
* Moving linux dependencies installation to the build script. [Pierre Grandin]
* Sdk 23. [jandegr]
* Install ndk. [jandegr]
* Convert CI to trusty. [jandegr]
* Bump libpng. [jandegr]
* Switch to tomtom minimal build. [jandegr]
* Missing layer. [jandegr]
* Wrapper cleanup. [jandegr]
* Cmake based build for tomtom. [jandegr]
* Gui\_internal: free heightlines and diagram\_points. [jandegr]
* Autotools. [jandegr]
* Create gui\_heightprofile.svg. [jandegr]
* Delete gui\_heightprofile.xpm. [jandegr]
* Gui\_internal\_heightprofile. [jandegr]
* Create gui\_heightprofile.xpm. [jandegr]
* Gui\_internal: fix occasional crash of heightprofile. [jandegr]
* Gui\_internal: layer control. [jandegr]
* Gui internal : some more heightprofile fixes. [jandegr]
* CI trigger. [jandegr]
* Gui\_internal : fix heightprofile. [jandegr]
* Refactor:maptool:Support 56 bit node IDs. [Michael Dankov]
* Android: disable pedestrian default build. [jandegr]
* Revert "Fix:gui\_internal:Hide native keyboard when displaying POI search results" [Michael Dankov]
* Refactor:port\_android:Move system bars tinting code to a separate function. [Michael Dankov]
* Remove debug message. [pohlinkzei]
* Refactor:gui\_internal:Remove out-ifdefed code and unused widget states. [Sebastian Leske]
* Refactor:gui\_internal:Code cleanup. [Sebastian Leske]
* Typo. [jandegr]
* Layoutswitcher command. [jandegr]
* Delete android\_all\_densities.xslt. [jandegr]
* Android: remove unused and unmaintained XSLT files. [jandegr]
* Delete NavitGraphics2.java. [jandegr]
* Delete NavitAndroidOverlay.java. [jandegr]
* Android: remove unused classfiles. [jandegr]
* Refactor:gui\_internal:Determine menu widget size based on parent size. [mvglasow]
* Importing 241569203/pl from launchpad. [Pierre GRANDIN]
* No-HOV. [jandegr]
* No-HOV. [jandegr]
* Refactor:core:Document navit\_get\_cursor\_pnt() [mvglasow]
* Refactor:gui\_internal:Document gui\_internal\_menu.c. [mvglasow]
* Refactor:core:Add Doxygen docs, #define IMAGE\_W\_H\_UNSET for image dimensions. [Sebastian Leske]
* Refactor:core:Update Doxyfile to Doxygen 1.8.9.1. [Sebastian Leske]
* Refactor:core:Fix Doxygen comments; @code only for code blocks. [Sebastian Leske]
* Refactor:osd:Document osd\_set\_std\_graphic. [mvglasow]
* Refactor:osd:Minor documentation improvements. [mvglasow]
* Refactor:core:Document window.h. [mvglasow]
* Refactor:core:Fix GCC warning about uninitialized data.dangerous\_goods. [Sebastian Leske]
* Refactor:core:Remove out-ifdefed code. [Sebastian Leske]
* Archive the xpms from the linux build on CI. [Pierre Grandin]
* Archive the xpms from the linux build on CI. [Pierre Grandin]
* Applying patch from trac-832. [Pierre GRANDIN]
* Refactor:osd\_core:Document osd\_button\_adjust\_sizes() [mvglasow]
* Trac-1064 render OSM shop=mall as poi\_mall. [Pierre GRANDIN]
* Bumping the trunk to 0.5.1. [Pierre GRANDIN]

## [v0.5.0](https://github.com/navit-gps/navit/compare/v0.5.0-rc.2...v0.5.0) - 2015-12-31

This release was done before the adoption of this changelog format. Use
[this v0.5.0-rc.2 to v0.5.0 comparison link](https://github.com/navit-gps/navit/compare/v0.5.0-rc.2...v0.5.0)
to view the corresponding changes.

## [v0.5.0-rc2](https://github.com/navit-gps/navit/compare/v0.5.0-rc.1...v0.5.0-rc.2) - 2015-09-02

This release was done before the adoption of this changelog format. Use
[this v0.5.0-rc.1 to v0.5.0-rc.2 comparison link](https://github.com/navit-gps/navit/compare/v0.5.0-rc.1...v0.5.0-rc.2)
to view the corresponding changes.

## [v0.5.0-rc1](https://github.com/navit-gps/navit/compare/v0.5.0-beta.1...v0.5.0-rc.1) - 2015-08-08

This release was done before the adoption of this changelog format. Use
[this v0.5.0-beta.1 to v0.5.0-rc.1 comparison link](https://github.com/navit-gps/navit/compare/v0.5.0-beta.1...v0.5.0-rc.1)
to view the corresponding changes.
