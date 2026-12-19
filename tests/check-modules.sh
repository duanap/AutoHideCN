#!/bin/sh
# Compile the units without the production unity build. No implicit includes.
set -eu
cd "$(dirname "$0")/.."
mkdir -p build/modules
set --
for src in src/*.c src/*/*.c; do
  [ "$src" != src/AutoHideCN_native.c ] || continue
  obj="build/modules/$(echo "$src" | tr / _).o"
  # Use the same freestanding options as scripts/build-linux.sh before auditing imports.
  gcc -std=c11 -O2 -fno-stack-protector -Wall -Wextra -Werror -fshort-wchar -fno-builtin \
    '-D__declspec(x)=' -Dmemset=test_memset -ffunction-sections -fdata-sections \
    -c "$src" -o "$obj"
  set -- "$@" "$obj"
done

# Inspect even the functions discarded by the portable test linker.
ld -r "$@" -o build/modules/combined.o
export LC_ALL=C
awk 'NF==1 && $1!="EXPORTS" {sub(/\r$/,"",$1); print $1}' imports/*.def | sort -u >build/modules/imports
nm -u build/modules/combined.o | awk '$NF!="_GLOBAL_OFFSET_TABLE_" {print $NF}' | sort -u >build/modules/used
comm -23 build/modules/used build/modules/imports >build/modules/missing
if [ -s build/modules/missing ]; then
  cat build/modules/missing >&2
  exit 1
fi
gcc -std=c11 -O2 -Wall -Wextra -Werror -fshort-wchar -fno-builtin \
  -DTEST_SEPARATE -ffunction-sections -fdata-sections -Wl,--gc-sections \
  tests/portable.c "$@" -o build/modules/portable
echo "Independent build ($# modules)"
./build/modules/portable
