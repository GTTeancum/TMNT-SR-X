#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage/experiments/marvel"
x="$d/xbox/recovery-r77-button-source-cache";p="$d/xbox/recovery-r76-renderer-pixel-circle"
(cd "$r";sha256sum -c "$p/PROLOGUE-RENDERER-PIXEL-CIRCLE-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
cp "$x"/marvel_product_button_texture_source.{c,h} "$x/marvel_button_texture_source_verify.h" "$s/"
python "$x/transform-button-source.py" "$s"
cp "$x/build-button-source-cache-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-BUTTON-SOURCE-CACHE-STAGED-SOURCE-SHA256SUMS")
