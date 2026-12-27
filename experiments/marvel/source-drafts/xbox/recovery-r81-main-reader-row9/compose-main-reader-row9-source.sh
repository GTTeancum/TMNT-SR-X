#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage/experiments/marvel"
x="$d/xbox/recovery-r81-main-reader-row9";p="$d/xbox/recovery-r80-fna-effect-prefix"
(cd "$r";sha256sum -c "$p/PROLOGUE-FNA-EFFECT-PREFIX-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
for patchfile in "$d/high/recovery-r87/original-main-gamemenu-reader-source.opt-in.patch" "$d/mission/round100-prologue-diagnostic-camblock-003/original-prologue-diagnostic-camblock-row8.opt-in.patch" "$d/mission/round101-prologue-diagnostic-camblock-005/original-prologue-diagnostic-camblock-row9.opt-in.patch";do
 patch --batch --forward --fuzz=0 --dry-run -p1 -d "$q/egr-stage" < "$patchfile"
 patch --batch --forward --fuzz=0 -p1 -d "$q/egr-stage" < "$patchfile"
done
cp "$d/high/recovery-r87"/marvel_original_main_gamemenu.{c,h} "$s/"
cp "$x/build-main-reader-row9-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-MAIN-READER-ROW9-STAGED-SOURCE-SHA256SUMS")
