#!/usr/bin/env bash
set -Eeuo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
source "$SCRIPT_DIR/logging"

info "Building.."

"$SCRIPT_DIR/build.sh"

info "Running.."

"$SCRIPT_DIR/run.sh"
