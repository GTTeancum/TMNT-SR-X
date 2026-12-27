#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3"
p="$d/xbox/recovery-r96-cold-audio-source";x="$d/xbox/recovery-r97-live-source-progress"
(cd "$r";sha256sum -c "$p/SAVING-PREFIX-COLD-R96-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
cp "$r/build.py" "$q/build.py"
python "$x/transform-live-source-progress.py" "$q"
(cd "$q";sha256sum -c "$x/SAVING-PREFIX-LIVE-R97-STAGED-SOURCE-SHA256SUMS")
