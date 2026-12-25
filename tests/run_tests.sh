#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
bin="$(mktemp)"
trap 'rm -f "$bin"' EXIT
g++ -std=c++17 -Wall -Wextra -Werror -I mocks test_firmware.cpp -o "$bin"
"$bin"
