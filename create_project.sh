#!/usr/bin/env bash
set -Eeuo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
source "$SCRIPT_DIR/logging"

usage() {
    cat <<USAGE
Usage: $(basename "$0") <project-name> [destination-parent]

Examples:
  $(basename "$0") my_app
  $(basename "$0") my_app ~/dev

Creates a new C++ project from this skeleton.
USAGE
}

if [[ $# -lt 1 || $# -gt 2 ]]; then
    usage
    exit 2
fi

PROJECT_NAME="$1"
DESTINATION_PARENT="${2:-$(dirname "$SCRIPT_DIR")}"
DESTINATION_PARENT="$(cd -- "$DESTINATION_PARENT" && pwd)"
DESTINATION="$DESTINATION_PARENT/$PROJECT_NAME"

if [[ ! "$PROJECT_NAME" =~ ^[A-Za-z_][A-Za-z0-9_-]*$ ]]; then
    error "Invalid project name: $PROJECT_NAME"
    info "Use letters, numbers, underscores, or hyphens; start with a letter or underscore."
    exit 1
fi

if [[ -e "$DESTINATION" ]]; then
    error "Destination already exists: $DESTINATION"
    exit 1
fi

mkdir -p "$DESTINATION"

tar \
    --exclude='./.agents' \
    --exclude='./.codex' \
    --exclude='./.git' \
    --exclude='./build' \
    --exclude='./bin' \
    --exclude='./obj' \
    --exclude='./log' \
    --exclude='./out' \
    --exclude='*.gch' \
    --exclude='*.o' \
    --exclude='*.exe' \
    -C "$SCRIPT_DIR" \
    -cf - . \
    | tar -C "$DESTINATION" -xf -

info "Created project: $DESTINATION"
info "Next:"
info "  cd $DESTINATION"
info "  ./build_and_run.sh"
