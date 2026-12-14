#!/bin/bash
# Regenerates the glue code after a change of the API (laptop): spec.gmidl -> Mac (extgen) -> back here.
set -e
cd "$(dirname "$0")/../.."
bash tools/mac/sync_to_mac.sh
ssh macmini 'cd ~/Github/GMJobs/source/GMJobs_gml/extensions/GMJobs/source && ~/tools/extgen/extgen --config config.json && perl ~/Github/GMJobs/tools/mac/patch_ios_min.pl'
bash tools/mac/pull_generated.sh
perl tools/patch_extcore_web.pl source/GMJobs_gml/scripts/ExtensionCore_api/ExtensionCore_api.gml
python tools/patch_callbacks_web.py
python tools/web/make_web.py --yy
