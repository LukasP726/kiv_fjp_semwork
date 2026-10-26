#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(cd -- "$SCRIPT_DIR/.." && pwd)"
PROJECT_NAME="$(basename "$PROJECT_DIR")"
PROJECT_PARENT="$(dirname "$PROJECT_DIR")"

# Cestu k JAR lze nastavit proměnnou ANTLR_JAR.
# Druhá možnost je umístění tools vedle projektu.
ANTLR_JAR="${ANTLR_JAR:-$PROJECT_PARENT/tools/antlr-4.13.2-complete.jar}"

if [[ ! -f "$ANTLR_JAR" ]]; then
    echo "ANTLR JAR not found: $ANTLR_JAR" >&2
    echo "Set ANTLR_JAR to the path of antlr-4.13.2-complete.jar." >&2
    exit 1
fi

if ! command -v java >/dev/null 2>&1; then
    echo "Java was not found. Install a compatible Java runtime." >&2
    exit 1
fi

cd "$PROJECT_PARENT"

java -jar "$ANTLR_JAR" \
    -Dlanguage=Cpp \
    -visitor \
    -no-listener \
    -o "$PROJECT_NAME/generated" \
    "$PROJECT_NAME/grammar/Jazyk.g4"

echo
echo "ANTLR parser generated successfully."
