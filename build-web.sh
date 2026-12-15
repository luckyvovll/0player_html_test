#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
RAYLIB_DIR="${RAYLIB_DIR:-$ROOT/../raylib}"
if ! command -v em++ >/dev/null 2>&1; then
  echo "Emscripten em++ is required." >&2
  exit 2
fi
if [ ! -f "$RAYLIB_DIR/src/libraylib.a" ]; then
  echo "raylib Web library missing: $RAYLIB_DIR/src/libraylib.a" >&2
  exit 3
fi
mkdir -p "$ROOT/web"
cd "$ROOT"
em++ -std=c++20 -O2 -DPLATFORM_WEB -I"$RAYLIB_DIR/src" \
  src/web_main.cpp "$RAYLIB_DIR/src/libraylib.a" \
  -o web/0player.js \
  -s USE_GLFW=3 -s ASYNCIFY -s ALLOW_MEMORY_GROWTH=1 \
  -s INITIAL_MEMORY=134217728 -s MAXIMUM_MEMORY=536870912 \
  -s FULL_ES3=1 -s MIN_WEBGL_VERSION=2 -s MAX_WEBGL_VERSION=2 \
  -s ENVIRONMENT=web -s ASSERTIONS=1 -s STACK_SIZE=1048576 \
  -s FORCE_FILESYSTEM=1 \
  --preload-file assets@/assets \
  --preload-file assets/replays.bin@/replays.bin
