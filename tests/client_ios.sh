#!/bin/bash
# The C API on iOS, where every extension is linked into the app: tests/client_ios.sh [a simulator's id or name]. After tools/mac/jb_ios_build.sh.
# Links for a phone and for the simulator; with a simulator given it runs the simulator's programs there. INC, MZ = other copies of the headers.
cd "$(dirname "$0")/.." || exit 1
J=source/GMJobs_gml/extensions/GMJobs/source; X=$J/out/ios_xcframework/GMJobs.xcframework; O=/tmp/gmjobs_client_ios; mkdir -p $O
INC=${INC:-$J/src/include}; MZ=${MZ:-$J/third_party/gmjobs_miniz.h}; bad=0
say() { echo "$1: $2"; [ "$2" = ok ] || { bad=1; grep -E "ndefined|_gmjobs|_tdefl|duplicate|error" $O/log | sort -u | head -5; }; }
# another extension that carries the miniz wrapper under its own prefix, and a second one that uses the C API (from C++)
sed 's/gmjobs_/gmother_/g;s/GMJOBS/GMOTHER/g' "$MZ" > $O/gmother_miniz.h
printf '#include "gmother_miniz.h"\n#include "miniz.c"\n' > $O/other_miniz.c
printf '#include "gmjobs.h"\nextern "C" int other_run() { return gmjobs_api() != nullptr; }\n' > $O/other.cpp
for P in iphoneos iphonesimulator; do
    D=$O/$P; mkdir -p $D; T=arm64-apple-ios15.0; [ $P = iphonesimulator ] && T=$T-simulator
    L=$(ls $X/ios-arm64/libGMJobs.a); [ $P = iphonesimulator ] && L=$(ls $X/ios-*simulator/libGMJobs.a)
    cc() { xcrun -sdk $P clang -target $T -O1 "$@"; }
    cc -std=c99 -Wall -Wextra -Werror -I"$INC" -c tests/client_lib.c -o $D/client.o || exit 1
    cc -std=c++17 -Wall -Wextra -Werror -I"$INC" -c $O/other.cpp -o $D/other.o || exit 1
    cc -w -I$O -I$J/third_party/miniz -c $O/other_miniz.c -o $D/other_miniz.o || exit 1
    rm -f $D/*.a; ar -rcs $D/libclient.a $D/client.o 2>/dev/null; ar -rcs $D/libother.a $D/other.o $D/other_miniz.o 2>/dev/null
    for W in 0 1; do cc -w -DCLIENT_STATIC=$W -c tests/client_host.c -o $D/host$W.o || exit 1; done
    C=$D/libclient.a; F="-lc++ -framework Foundation -framework UIKit"
    link() { N=$1; shift; rm -f $D/$N; cc "$@" $F -o $D/$N > $O/log 2>&1; R=failed; [ -f $D/$N ] && { R=ok; grep -q "newer" $O/log && R="linked, but built for a newer iOS"; }; say "$P, $N" "$R"; }
    # a game as Igor links it (-all_load): two extensions use the C API, the game has no GMJobs
    link without -all_load -ObjC $D/host0.o $C $D/libother.a
    # with GMJobs, before and behind them; and without -all_load
    link with_first -all_load -ObjC $D/host1.o $L $C $D/libother.a
    link with_last -all_load -ObjC $D/host1.o $C $D/libother.a $L
    link with_last_lazy $D/host1.o $C $D/libother.a $L
    # everything GMJobs brings must have a name of its own
    nm -gU $L 2>/dev/null | awk '/ [A-Z] _(mz_|tdefl_|tinfl_|miniz_)/{print $3}' | sort -u > $O/log; R=ok; [ -s $O/log ] && R="not renamed: $(tr '\n' ' ' < $O/log)"; say "$P, miniz names" "$R"
    echo "$P, minimum iOS of libGMJobs.a: $(otool -l $L | awk '/minos/{print $2}' | sort | uniq -c | xargs)"
done
if [ -n "$1" ]; then
    for N in without with_first with_last with_last_lazy; do echo "run $N:"; xcrun simctl spawn "$1" $O/iphonesimulator/$N || bad=1; done
else echo "not run: no simulator given"; fi
[ $bad = 0 ] && echo "client iOS PASS" || { echo "client iOS FAIL"; exit 1; }
