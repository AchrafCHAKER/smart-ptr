#!/usr/bin/env bash
set -Eeuo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
source "$SCRIPT_DIR/logging"

PROJECT_NAME="${PROJECT_NAME:-$(basename "$SCRIPT_DIR")}"
BUILD_DIR="${BUILD_DIR:-$SCRIPT_DIR/build}"
BUILD_TYPE="${BUILD_TYPE:-Debug}"

cmake -S "$SCRIPT_DIR" -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE="$BUILD_TYPE" -DPROJECT_NAME_OVERRIDE="$PROJECT_NAME"
cmake --build "$BUILD_DIR"

info "Built $BUILD_DIR/$PROJECT_NAME"
