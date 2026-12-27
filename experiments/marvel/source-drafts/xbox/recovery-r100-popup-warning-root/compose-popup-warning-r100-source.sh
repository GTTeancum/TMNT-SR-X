#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3"
p="$d/xbox/recovery-r99-popup-cache-source";x="$d/xbox/recovery-r100-popup-warning-root"
(cd "$r";sha256sum -c "$p/SAVING-POPUP-CACHE-R99-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done;cp "$r/build.py" "$q/build.py"
python "$x/transform-popup-warning-root.py" "$q"
(cd "$q";sha256sum -c "$x/POPUP-WARNING-R100-STAGED-SOURCE-SHA256SUMS")
