#!/bin/bash
# Copies what extgen generated on the Mac (and the Mac/iOS binaries) back into this repo.
# Run it after every extgen run, before the next sync_to_mac.sh / sync_to_windowspc.sh: those send this repo's
# GMJobs.yy, which must be the one extgen patched.
set -e
cd "$(dirname "$0")/../../.."
E=GMJobs/source/GMJobs_gml/extensions/GMJobs
ssh macmini "cd ~/Github && tar cf - GMJobs/docs GMJobs/source/GMJobs_gml/scripts/GMJobs_API GMJobs/source/GMJobs_gml/scripts/ExtensionCore_api \
  $E/GMJobs.yy $E/injections $E/AndroidSource/Java $E/source/code_gen $E/source/cmake $E/source/CMakeLists.txt \
  $E/source/CMakePresets.json $E/source/extgen.schema.json $E/source/src/native/GMJobs_native.h \
  \$(ls -d $E/libGMJobs.dylib $E/iOSSourceFromMac 2>/dev/null)" | tar xf -
