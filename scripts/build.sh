#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(cd -- "$SCRIPT_DIR/.." && pwd)"

# Preferujeme explicitně nastavenou proměnnou.
# Jinak CMake použije svou výchozí cestu.
if [[ -n "${ANTLR4_RUNTIME_DIR:-}" ]]; then
    CMAKE_ANTLR_ARGS=(
        "-DANTLR4_RUNTIME_DIR=${ANTLR4_RUNTIME_DIR}"
    )
else
    CMAKE_ANTLR_ARGS=()
fi

cmake -S "$PROJECT_DIR" -B "$PROJECT_DIR/build" \
    -DCMAKE_BUILD_TYPE=Release \
    "${CMAKE_ANTLR_ARGS[@]}"

cmake --build "$PROJECT_DIR/build" --parallel

echo
echo "Build completed successfully."
echo "Executable: $PROJECT_DIR/build/jazyk"
