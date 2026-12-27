#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage"
x="$d/xbox/recovery-r67-prologue-raw-texture-source";p="$d/xbox/recovery-r66-prologue-cinematic-receivers"
(cd "$r";sha256sum -c "$p/PROLOGUE-CINEMATIC-RECEIVERS-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
patch --batch --forward --fuzz=0 --dry-run -p1 -d "$s" <"$x/original-texture2d-current-cache-item-occurrence.opt-in.patch"
patch --batch --forward --fuzz=0 -p1 -d "$s" <"$x/original-texture2d-current-cache-item-occurrence.opt-in.patch"
cp "$x/"marvel_prologue_raw_texture_source.{c,h} "$x/marvel_prologue_raw_texture_file.h" "$s/experiments/marvel/"
cp "$x/build-prologue-raw-texture-source-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-RAW-TEXTURE-SOURCE-STAGED-SOURCE-SHA256SUMS")
