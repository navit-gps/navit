if(IOS)
	set(SAMPLE_MAP_NAME europe-germany-berlin-2026-11-12)
	set(SAMPLE_MAP_URL "https://github.com/navit-gps/gh-actions-mapserver/releases/download/2026-11-12/${SAMPLE_MAP_NAME}.bin")
else()
	set(SAMPLE_MAP_NAME osm_bbox_11.3,47.9,11.7,48.2)
	set(SAMPLE_MAP_URL "http://www1.navit-project.org/maps/${SAMPLE_MAP_NAME}.bin")
endif()
if(SAMPLE_MAP)
	set(SAMPLE_MAP_FILE "" CACHE FILEPATH "Local Navit sample map (.bin) for offline builds")
	set(maptool_args "--attr-debug-level=5")

	add_custom_target(sample_map ALL DEPENDS ${SAMPLE_MAP_NAME}.xml)
	add_custom_command (
		OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/${SAMPLE_MAP_NAME}.xml
		COMMAND ${CMAKE_COMMAND} -D TYPE=binfile -D DATA=${SAMPLE_MAP_NAME}.bin
		-D DST=${CMAKE_CURRENT_BINARY_DIR}/${SAMPLE_MAP_NAME}.xml
		-P ${PROJECT_SOURCE_DIR}/cmake/navit_writemapxml.cmake
		VERBATIM
		DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/${SAMPLE_MAP_NAME}.bin
		)
	if(SAMPLE_MAP_FILE)
		add_custom_command(
			OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/${SAMPLE_MAP_NAME}.bin"
			COMMAND ${CMAKE_COMMAND} -E copy_if_different
				"${SAMPLE_MAP_FILE}" "${CMAKE_CURRENT_BINARY_DIR}/${SAMPLE_MAP_NAME}.bin"
			DEPENDS "${SAMPLE_MAP_FILE}"
			VERBATIM)
	elseif(IOS OR DOWNLOAD_SAMPLE_MAP)
		add_custom_command (
			OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/${SAMPLE_MAP_NAME}.bin
			COMMAND ${CMAKE_COMMAND}
			-D URL=${SAMPLE_MAP_URL}
			-D DST=${CMAKE_CURRENT_BINARY_DIR}/${SAMPLE_MAP_NAME}.bin
			-P ${PROJECT_SOURCE_DIR}/cmake/navit_download.cmake
			VERBATIM
			)
	else()
		add_custom_command (
			OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/${SAMPLE_MAP_NAME}.bin
			COMMAND bzcat ${CMAKE_CURRENT_BINARY_DIR}/${SAMPLE_MAP_NAME}.osm.bz2
			| $<TARGET_FILE:maptool> ${maptool_args} ${CMAKE_CURRENT_BINARY_DIR}/${SAMPLE_MAP_NAME}.bin
			VERBATIM
			DEPENDS maptool ${CMAKE_CURRENT_BINARY_DIR}/${SAMPLE_MAP_NAME}.osm.bz2
			)
		add_custom_command (
			OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/${SAMPLE_MAP_NAME}.osm.bz2
			COMMAND ${CMAKE_COMMAND}
			-D URL=http://www1.navit-project.org/maps/${SAMPLE_MAP_NAME}.osm.bz2
			-D DST=${CMAKE_CURRENT_BINARY_DIR}/${SAMPLE_MAP_NAME}.osm.bz2
			-P ${PROJECT_SOURCE_DIR}/cmake/navit_download.cmake
			VERBATIM
			)
	endif()
	install(FILES ${CMAKE_CURRENT_BINARY_DIR}/${SAMPLE_MAP_NAME}.bin
		DESTINATION ${SHARE_DIR}/maps
		PERMISSIONS OWNER_READ OWNER_WRITE GROUP_READ WORLD_READ)
endif()

if(IOS)
	# Update the bundle even when a map-only change does not relink the executable.
	set(map_dir "${ios_bundle_dir}/${SHARE_DIR}/maps")
	if(SAMPLE_MAP)
		add_custom_target(sample_map_resource
			COMMAND ${CMAKE_COMMAND} -E make_directory "${map_dir}"
			COMMAND ${CMAKE_COMMAND} -E copy_if_different
				"${CMAKE_CURRENT_BINARY_DIR}/${SAMPLE_MAP_NAME}.bin"
				"${CMAKE_CURRENT_BINARY_DIR}/${SAMPLE_MAP_NAME}.xml" "${map_dir}"
			DEPENDS sample_map
			VERBATIM)
	else()
		# Discard only the generated sample when reusing a build with SAMPLE_MAP=OFF.
		add_custom_target(sample_map_resource
			COMMAND ${CMAKE_COMMAND} -E rm -f
				"${map_dir}/${SAMPLE_MAP_NAME}.bin" "${map_dir}/${SAMPLE_MAP_NAME}.xml"
			VERBATIM)
	endif()
endif()
