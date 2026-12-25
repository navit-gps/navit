# Set the simulator SDK and architecture before the shared toolchain supplies its defaults.
set(CMAKE_OSX_SYSROOT iphonesimulator CACHE STRING "Simulator SDK")
set(CMAKE_OSX_ARCHITECTURES "${CMAKE_HOST_SYSTEM_PROCESSOR}" CACHE STRING "Simulator architecture")
include("${CMAKE_CURRENT_LIST_DIR}/xcode-iphone.cmake")
