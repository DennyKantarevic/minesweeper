#!/usr/bin/env bash
set -euo pipefail

if ! command -v cmake >/dev/null 2>&1; then
  echo "cmake is required. Install it with: brew install cmake"
  exit 1
fi

cmake -S . -B build -DCMAKE_PREFIX_PATH=/opt/homebrew/opt/sfml@2
cmake --build build
./build/Minesweeper

