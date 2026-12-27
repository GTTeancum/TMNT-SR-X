#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage"
x="$d/xbox/recovery-r65-prologue-first-static-camera";p="$d/xbox/recovery-r64-prologue-texture-cache";h="$d/high/recovery-r82";a="$d/assets/recovery-r94";w="$d/wave/recovery-r113-first-static-draw"
(cd "$r";sha256sum -c "$p/PROLOGUE-TEXTURE-CACHE-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
for i in "$h" "$a" "$w";do (cd "$i";sha256sum -c SHA256SUMS);done
patch --batch --forward --fuzz=0 --dry-run -p1 -d "$s" <"$h/original-prologue-diagnostic-camera-row2.opt-in.patch"
patch --batch --forward --fuzz=0 -p1 -d "$s" <"$h/original-prologue-diagnostic-camera-row2.opt-in.patch"
cp "$a/"marvel_prologue_first_static_backing.{c,h} "$s/experiments/marvel/"
cp "$w/"marvel_prologue_static_draw.{c,h} "$s/experiments/marvel/"
cp "$x/build-prologue-first-static-camera-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-FIRST-STATIC-CAMERA-STAGED-SOURCE-SHA256SUMS")
