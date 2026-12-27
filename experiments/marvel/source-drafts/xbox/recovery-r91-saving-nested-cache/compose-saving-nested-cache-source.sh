#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3"
x="$d/xbox/recovery-r91-saving-nested-cache";p="$d/xbox/recovery-r90-early-saving-reader"
(cd "$r";sha256sum -c "$p/PROLOGUE-EARLY-SAVING-READER-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
cp "$x/marvel_saving_source_texture.h" "$q/egr-stage/experiments/marvel/"
python "$x/transform-saving-nested-cache.py" "$q"
cp "$r/build.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-SAVING-NESTED-CACHE-STAGED-SOURCE-SHA256SUMS")
