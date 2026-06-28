#!/usr/bin/env bash
set -Eeuo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
source "$SCRIPT_DIR/logging"

rm -rf "$SCRIPT_DIR/build" "$SCRIPT_DIR/bin" "$SCRIPT_DIR/obj" "$SCRIPT_DIR/log" "$SCRIPT_DIR/out" "$SCRIPT_DIR/lib/headers.h.gch"

info "Removed generated build and log files."
