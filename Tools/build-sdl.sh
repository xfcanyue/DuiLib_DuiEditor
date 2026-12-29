#!/usr/bin/env bash
# From the repository root: bash Tools/build-sdl.sh /absolute/sdk/prefix
set -euo pipefail
prefix=${1:?specify the SDL installation prefix}
mkdir -p "$prefix"
prefix=$(cd "$prefix" && pwd)
for dep in SDL SDL_ttf; do
    build="build/deps/$dep"
    if [[ $dep == SDL ]]; then
        options=(-DSDL_STATIC=OFF -DSDL_TEST_LIBRARY=OFF -DSDL_TESTS=OFF -DSDL_EXAMPLES=OFF)
    else
        options=(-DSDLTTF_VENDORED=OFF -DSDLTTF_SAMPLES=OFF -DSDLTTF_PLUTOSVG=OFF)
    fi
    cmake -S "3rd/$dep" -B "$build" -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_INSTALL_PREFIX="$prefix" -DCMAKE_INSTALL_LIBDIR=lib \
        -DCMAKE_PREFIX_PATH="$prefix" -DBUILD_SHARED_LIBS=ON "${options[@]}"
    cmake --build "$build" --parallel "${CMAKE_BUILD_PARALLEL_LEVEL:-4}"
    cmake --install "$build"
done
