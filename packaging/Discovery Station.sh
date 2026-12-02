#!/bin/sh
set -eu

PORT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
APP_DIR="$PORT_DIR/discovery-station"
BIN="$APP_DIR/discovery-station"

if [ ! -x "$BIN" ]; then
    echo "Discovery Station executable missing: $BIN" >&2
    exit 1
fi

cd "$APP_DIR"
export SDL_VIDEO_CENTERED=1
exec "$BIN"
