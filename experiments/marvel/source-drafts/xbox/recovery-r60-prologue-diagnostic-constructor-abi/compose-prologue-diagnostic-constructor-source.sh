#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";out="$d/xbox/recovery-r60-prologue-diagnostic-constructor-abi";s="$q/egr-stage"
x="$d/xbox/recovery-r59-content-process-static-monitor";h="$d/high/recovery-r80";m="$d/mission/round93-prologue-room-cutscene"
(cd "$r";sha256sum -c "$d/xbox/recovery-r58-prologue-content-lifecycle-abi/PROLOGUE-CONTENT-LIFECYCLE-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
for i in "$x" "$h" "$m";do (cd "$i";sha256sum -c SHA256SUMS);done
patch_exact(){ patch --batch --forward --fuzz=0 --dry-run -p1 -d "$s" <"$1";patch --batch --forward --fuzz=0 -p1 -d "$s" <"$1";}
patch_exact "$x/original-process-content-manager-static-monitor.opt-in.patch"
patch_exact "$h/original-prologue-diagnostic-scene-ctor-source.opt-in.patch"
cp "$m/"marvel_product_prologue_room_cutscene.{c,h} "$s/experiments/marvel/"
cp "$out/build-prologue-diagnostic-constructor-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$out/PROLOGUE-DIAGNOSTIC-CONSTRUCTOR-STAGED-SOURCE-SHA256SUMS")
