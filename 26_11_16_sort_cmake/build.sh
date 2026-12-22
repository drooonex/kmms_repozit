#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
cmake -S src -B build_release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build_release
ctest --test-dir build_release --output-on-failure
