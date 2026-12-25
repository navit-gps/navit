if(BUILD_MAPTOOL AND IOS)
	# Keep the host compiler, SDK and dependencies separate from the iOS toolchain.
	include(ExternalProject)
	if(POLICY CMP0114)
		cmake_policy(SET CMP0114 NEW)
	endif()
	set(host_build_dir "${PROJECT_BINARY_DIR}/host")
	set(host_generator "${CMAKE_GENERATOR}")
	set(host_cmake "${CMAKE_COMMAND}")
	if(CMAKE_GENERATOR STREQUAL "Xcode")
		# Use a single native build for all Xcode configurations.
		set(host_generator "Unix Makefiles")
		# Xcode exports the iOS deployment target even when the SDK is overridden.
		set(host_cmake "${CMAKE_COMMAND}" -E env --unset=SDKROOT --unset=IPHONEOS_DEPLOYMENT_TARGET "${CMAKE_COMMAND}")
	endif()
	ExternalProject_Add(maptool
		SOURCE_DIR "${PROJECT_SOURCE_DIR}"
		BINARY_DIR "${host_build_dir}"
		CONFIGURE_COMMAND ${host_cmake} -S <SOURCE_DIR> -B <BINARY_DIR> -G "${host_generator}"
			-DCMAKE_OSX_SYSROOT=macosx
			-DCMAKE_BUILD_TYPE=Release
			"-DCMAKE_RUNTIME_OUTPUT_DIRECTORY=${host_build_dir}/bin"
			-DBUILD_MAPTOOL=ON
			-DBUILD_BUNDLE=OFF
			-DSAMPLE_MAP=OFF
			-DUSE_NATIVE_LANGUAGE_SUPPORT=OFF
			-DDISABLE_QT=ON
		BUILD_COMMAND ${host_cmake} --build <BINARY_DIR> --target maptool --parallel 8
		BUILD_BYPRODUCTS "${host_build_dir}/bin/maptool"
		BUILD_ALWAYS TRUE
		INSTALL_COMMAND "")
	add_dependencies(navit maptool)
elseif(BUILD_MAPTOOL)

	find_package(PROTOBUF_C REQUIRED)
	include_directories(${PROTOBUF_C_INCLUDE_DIR})
	include_directories(${CMAKE_CURRENT_BINARY_DIR})
	#PROTOBUF_C_GENERATE_C(PROTO_SRCS PROTO_HDRS zfs.proto)

	add_definitions( -DMODULE=maptool ${NAVIT_COMPILE_FLAGS})

	add_executable (maptool maptool.c)
	add_library (maptool_core STATIC boundaries.c buffer.c ch.c coastline.c itembin.c
		itembin_buffer.c itembin_slicer.c misc.c osm.c osm_o5m.c osm_psql.c
		osm_relations.c sourcesink.c tempfile.c tile.c zip.c osm_xml.c)

	if(NOT MSVC)
		PROTOBUF_C_GENERATE_C (PROTO_SRCS PROTO_HDRS osmformat.proto)
		PROTOBUF_C_GENERATE_C (PROTO_SRCS PROTO_HDRS fileformat.proto)
		target_sources(maptool_core PRIVATE osm_protobuf.c osm_protobufdb.c
			fileformat.pb-c.c osmformat.pb-c.c)
		target_link_libraries(maptool_core ${PROTOBUF_C_LIBRARY})
	endif(NOT MSVC)

	if(NOT MSVC)
		SET(NAVIT_LIBS ${NAVIT_LIBS} m)
	endif(NOT MSVC)

	target_link_libraries(maptool maptool_core ${NAVIT_LIBNAME} ${NAVIT_LIBS})

	install(TARGETS maptool
		DESTINATION ${BIN_DIR}
		PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE)

endif()
