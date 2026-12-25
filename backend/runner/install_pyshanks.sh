#!/usr/bin/env bash
set -euo pipefail

cd -- "$(dirname -- "${BASH_SOURCE[0]}")"

cmake_args=(-S ../bindings -B build -DSHANKS_ENABLE_PROFILING=OFF)
if [[ ! -f build/CMakeCache.txt ]] && command -v ninja >/dev/null 2>&1; then
    cmake_args+=(-G Ninja)
fi

echo "Building pyshanks..."
cmake "${cmake_args[@]}"
cmake --build build --target pyshanks --parallel "$(nproc)"

echo "Installing the extension into src/pyshanks..."
mkdir -p src/pyshanks
cp -- build/*.so src/pyshanks/
