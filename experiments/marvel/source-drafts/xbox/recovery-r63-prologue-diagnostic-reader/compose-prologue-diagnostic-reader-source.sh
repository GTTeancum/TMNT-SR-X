#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage"
x="$d/xbox/recovery-r63-prologue-diagnostic-reader";p="$d/xbox/recovery-r62-source-object-cache";h="$d/high/recovery-r81";m="$d/mission/round94-prologue-tutorial01-program"
(cd "$r";sha256sum -c "$p/PROLOGUE-TYPED-OBJECT-CACHE-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
for i in "$h" "$m";do (cd "$i";sha256sum -c SHA256SUMS);done
patch_exact(){ patch --batch --forward --fuzz=0 --dry-run -p1 -d "$s" <"$1";patch --batch --forward --fuzz=0 -p1 -d "$s" <"$1";}
patch_exact "$h/original-prologue-diagnostic-physical-reader-scope.opt-in.patch"
cp "$h/"marvel_prologue_diagnostic_reader.{c,h} "$s/experiments/marvel/"
patch_exact "$m/original-prologue-room-cutscene-native-query-driver.opt-in.patch"
cp "$m/"marvel_product_prologue_tutorial01.{c,h} "$s/experiments/marvel/"
patch_exact "$m/original-prologue-room-cinematic-message.opt-in.patch"
cp "$x/build-prologue-diagnostic-reader-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-DIAGNOSTIC-READER-STAGED-SOURCE-SHA256SUMS")
