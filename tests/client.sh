#!/bin/bash
# The C API from a library that doesn't link to GMJobs (Linux, macOS): tests/client.sh. Build libGMJobs first.
cd "$(dirname "$0")/.." || exit 1
E=source/GMJobs_gml/extensions/GMJobs; O=${OUT:-/tmp/gmjobs_client}; mkdir -p "$O"
L=$(ls "$PWD/$E"/libGMJobs.{dylib,so} 2>/dev/null | head -1)
[ "$(uname)" = Darwin ] && L="$PWD/$E/libGMJobs.dylib"
${CC:-clang} -std=c99 -Wall -Wextra -O1 -fPIC -shared -I$E/source/src/include tests/client_lib.c -o "$O/client.so" -ldl || exit 1
${CC:-clang} -O1 -w tests/client_host.c -o "$O/client_host" -ldl || exit 1
"$O/client_host" "$O/client.so" "$L"
