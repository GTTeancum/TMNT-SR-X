#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3"
x="$d/xbox/recovery-r90-early-saving-reader";p="$d/xbox/recovery-r89-early-gamemenu-cache"
(cd "$r";sha256sum -c "$p/PROLOGUE-EARLY-GAMEMENU-CACHE-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
for row in 89:original-recursive-dialog-selection-source 90:original-recursive-legal-dialog-source 91:original-early-saving-popup-gamemenu-source;do
 n=${row%%:*}; patchname=${row#*:}; h="$d/high/recovery-r$n"
 case "$n" in
 89) expected=aef0b1534158c8cf1445de7eecfe84e810011b6cfab659605ed9e39ccc247d84;;
 90) expected=c0b276b18927c2bbd0f8bef7910d77fcab236be30f773ce5db96d3d03faac77f;;
 91) expected=40f74bf0288c4a859cbaa6c3f2c229c66600f03263a9bdb74925ca4d6b5528ca;;
 esac
 (cd "$h";printf '%s  SHA256SUMS\n' "$expected"|sha256sum -c -;sha256sum -c SHA256SUMS)
 (cd "$q/egr-stage";patch -p1 --fuzz=0 < "$h/$patchname.opt-in.patch")
done
python "$x/transform-early-saving-root.py" "$q"
cp "$r/build.py" "$q/build.py"

(cd "$q";sha256sum -c "$x/PROLOGUE-EARLY-SAVING-READER-STAGED-SOURCE-SHA256SUMS")
