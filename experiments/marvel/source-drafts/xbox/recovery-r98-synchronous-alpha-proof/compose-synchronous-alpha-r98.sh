#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3"
p="$d/xbox/recovery-r97-live-source-progress";x="$d/xbox/recovery-r98-synchronous-alpha-proof"
(cd "$r";sha256sum -c "$p/SAVING-PREFIX-LIVE-R97-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
cp "$r/build.py" "$q/build.py"
python "$x/transform-synchronous-alpha-proof.py" "$q"
(cd "$q";sha256sum -c "$x/SAVING-PREFIX-ALPHA-R98-STAGED-SOURCE-SHA256SUMS")
