#!/usr/bin/env bash
set -Eeuo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
source "$SCRIPT_DIR/logging"

PROJECT_NAME="${PROJECT_NAME:-$(basename "$SCRIPT_DIR")}"
BUILD_DIR="${BUILD_DIR:-$SCRIPT_DIR/build}"
LOG_DIR="${LOG_DIR:-$SCRIPT_DIR/log}"
OUTPUT="$BUILD_DIR/$PROJECT_NAME"
LOG_FILE="$LOG_DIR/$PROJECT_NAME.log"

if [[ ! -x "$OUTPUT" ]]; then
    error "Executable not found: $OUTPUT"
    info "Run ./build.sh first."
    exit 1
fi

mkdir -p "$LOG_DIR"
"$OUTPUT" | tee "$LOG_FILE"
