#!/usr/bin/env bash
# Builds HereWeGoAgain.asi with MinGW-w64 (Linux, WSL or MSYS2).
#   Debian/Ubuntu: sudo apt install g++-mingw-w64-x86-64
# Output: plugin/build/HereWeGoAgain.asi
set -euo pipefail
cd "$(dirname "$0")"

CXX="${CXX:-x86_64-w64-mingw32-g++-win32}"
command -v "$CXX" >/dev/null 2>&1 || CXX=x86_64-w64-mingw32-g++
STRIP="${STRIP:-x86_64-w64-mingw32-strip}"

mkdir -p build
"$CXX" -O2 -std=c++17 -Wall -Wextra -Wno-unused-parameter \
    -Isrc -Ithird_party/vise -Ithird_party/minimp3 -Ithird_party/stb \
    -shared -static -static-libgcc -static-libstdc++ \
    src/*.cpp \
    -o build/HereWeGoAgain.asi \
    -lwinmm -lgdi32 -luser32 -Wl,--kill-at
"$STRIP" build/HereWeGoAgain.asi
echo "built plugin/build/HereWeGoAgain.asi"
