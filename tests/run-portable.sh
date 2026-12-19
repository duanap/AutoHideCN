#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p build
gcc -std=c11 -O2 -Wall -Wextra -Werror -fshort-wchar -fno-builtin \
  -ffunction-sections -fdata-sections -Wl,--gc-sections tests/portable.c -o build/portable
./build/portable
sh tests/check-modules.sh
python3 -m unittest discover -s tests -p '*_test.py'
