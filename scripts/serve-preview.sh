#!/usr/bin/env bash
set -euo pipefail

PORT="${PORT:-5173}"
HOST="${HOST:-127.0.0.1}"

python3 -m http.server "$PORT" --bind "$HOST" --directory web

