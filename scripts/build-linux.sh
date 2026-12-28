#!/usr/bin/env bash
# Build + test DOTLK on Linux with the default generator available.
# Uses the Unix Makefiles fallback because that is what a fresh
# Debian/Ubuntu install has; with Ninja installed you can equivalently
# use: cmake --preset linux-x64-debug && cmake --build --preset linux-x64-debug
set -euo pipefail
cd "$(dirname "$0")/.."

BUILD_DIR="${BUILD_DIR:-build/m00}"
BUILD_TYPE="${BUILD_TYPE:-Debug}"

cmake -S . -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE="$BUILD_TYPE"
cmake --build "$BUILD_DIR"
ctest --test-dir "$BUILD_DIR" --output-on-failure
"$BUILD_DIR/dotlk" check examples/hello.dotlk examples/vector2.dotlk
