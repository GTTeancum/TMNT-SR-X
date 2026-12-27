#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage"
x="$d/xbox/recovery-r75-global-pixel-row6";p="$d/xbox/recovery-r74-input-actions";h="$d/high/recovery-r85";m="$d/mission/round98-prologue-diagnostic-camblock-001"
(cd "$r";sha256sum -c "$p/PROLOGUE-INPUT-ACTIONS-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
for i in "$h" "$m";do (cd "$i";sha256sum -c SHA256SUMS);done
for f in "$h/original-global-transparentpixel-menu-scene-cache.opt-in.patch" "$m/original-prologue-diagnostic-camblock-row6.opt-in.patch";do patch --batch --forward --fuzz=0 --dry-run -p1 -d "$s" < "$f";patch --batch --forward --fuzz=0 -p1 -d "$s" < "$f";done
cp "$h"/marvel_boot_global_texture2d.{c,h} "$s/experiments/marvel/"
cp "$x/build-pixel-row6-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-GLOBAL-PIXEL-ROW6-STAGED-SOURCE-SHA256SUMS")
