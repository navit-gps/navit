#!/bin/bash
# Build the simulator or device bundle. See docs/development/targets/ios_development.rst.
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
case "${1:-}" in
    simulator) toolchain=xcode-iphone-sim ;;
    device) toolchain=xcode-iphone ;;
    *) echo "Usage: $0 simulator|device [CMake options...]" >&2; exit 2 ;;
esac
build="$root/build/ios-$1"
shift
cmake -S "$root" -B "$build" -G Ninja \
    -DCMAKE_TOOLCHAIN_FILE="$root/Toolchain/$toolchain.cmake" \
    -DCMAKE_BUILD_TYPE=Debug "$@"
cmake --build "$build" --target navit --parallel 8
