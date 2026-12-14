#!/bin/bash
# Builds and runs the native tests of the core (Linux or macOS): tests/run.sh [thread|address]
cd "$(dirname "$0")/.." || exit 1
S=source/GMJobs_gml/extensions/GMJobs/source
CXX=${CXX:-clang++}; CC=${CC:-clang}
O=${OUT:-/tmp/gmjobs_tests$1}; mkdir -p "$O"
X="-O2 -g"; [ -n "$1" ] && X="-O1 -g -fsanitize=$1"
[ "$1" = address ] && X="$X,undefined -fno-sanitize-recover=undefined"
$CC $X -w -c $S/third_party/gmjobs_miniz.c -I$S/third_party/miniz -o "$O/miniz.o" || exit 1
export CXX S O X
printf '%s\n' $S/src/core/*.cpp tests/core_test.cpp | xargs -P 3 -I{} sh -c '$CXX $X -std=c++17 -Wall -Wextra -Wconversion -Wno-sign-conversion \
  -ffp-contract=off -I$S/src/core -I$S/src/include -isystem $S/third_party -isystem $S/third_party/miniz -c $1 -o $O/$(basename $1).o' _ {} || exit 1
$CXX $X "$O"/*.o -o "$O/core_test" -lpthread || exit 1
time "$O/core_test" || exit 1
[ -n "$1" ] && exit 0
$CC -std=c99 -O1 -Wall -Wextra -pedantic -I$S/src/include tests/local_test.c -o "$O/local_test" -ldl && "$O/local_test" || exit 1
command -v python3 >/dev/null && python3 -I tests/verify.py
