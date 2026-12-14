#!/bin/bash
# Compiles the extension to WebAssembly on the Mac (emsdk 4.0.15) and makes GMJobs.js here. From the laptop, Git Bash.
set -e
cd "$(dirname "$0")/../.."
bash tools/mac/sync_to_mac.sh
ssh macmini "~/tools/heavy.sh bash -s" <<'R'
set -e -o pipefail
source ~/tools/emsdk/emsdk_env.sh >/dev/null 2>&1
S=~/Github/GMJobs/source/GMJobs_gml/extensions/GMJobs/source; O=/tmp/gmjobs_wasm; rm -rf $O; mkdir -p $O; cd $O
INC="-I$S/third_party -I$S/third_party/miniz -I$S -I$S/src -I$S/src/native -I$S/src/core -I$S/src/include -I$S/code_gen"
F="-O2 -DNDEBUG -msimd128 -ffp-contract=off -fno-exceptions -fvisibility=hidden -ffunction-sections -fdata-sections"
emcc -std=gnu99 $F -w $INC -c $S/third_party/gmjobs_miniz.c -o miniz.o
export INC F
printf '%s\n' $S/src/core/*.cpp $S/src/web/*.cpp $S/src/native/*.cpp $S/code_gen/native/*.cpp $S/code_gen/core/*.cpp \
  | xargs -P 4 -I{} sh -c 'em++ -std=c++17 $F -fno-rtti -Wall -Wextra $INC -c $1 -o $(basename $1).o' _ {}
EXPORTS=$(grep -o '__EXT_NATIVE__[A-Za-z0-9_]*' $S/code_gen/native/GMJobsInternal_exports.h | sort -u | sed 's/^/,_/' | tr -d '\n')
em++ $F *.o -o GMJobs.wasm -sSTANDALONE_WASM --no-entry -sALLOW_MEMORY_GROWTH=1 -sINITIAL_MEMORY=16MB -sSTACK_SIZE=1MB \
  -sEXPORTED_FUNCTIONS=_malloc,_free$EXPORTS$(grep -o 'gmj_[a-z_]*(' $S/src/web/web_remote.cpp | sort -u | grep -v 'slots\|cores\|remote_start\|remote_cancel\|fetch' | tr -d '(' | sed 's/^/,_/' | tr -d '\n') -sERROR_ON_UNDEFINED_SYMBOLS=0 -sFILESYSTEM=0 -Wl,--gc-sections
ls -la GMJobs.wasm
R
mkdir -p _work/web
scp -q macmini:/tmp/gmjobs_wasm/GMJobs.wasm _work/web/
python tools/web/make_web.py _work/web/GMJobs.wasm
python tools/web/make_web.py --yy
