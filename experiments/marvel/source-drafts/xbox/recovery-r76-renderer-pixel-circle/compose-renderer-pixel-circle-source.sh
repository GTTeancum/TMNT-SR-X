#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage/experiments/marvel"
x="$d/xbox/recovery-r76-renderer-pixel-circle";p="$d/xbox/recovery-r75-global-pixel-row6"
(cd "$r";sha256sum -c "$p/PROLOGUE-GLOBAL-PIXEL-ROW6-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
cp "$x/marvel_renderer_pixel_circle_source.h" "$s/"
python "$x/transform-pixel-circle.py" "$s"
cp "$x/build-renderer-pixel-circle-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-RENDERER-PIXEL-CIRCLE-STAGED-SOURCE-SHA256SUMS")
