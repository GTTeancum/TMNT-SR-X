#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage"
x="$d/xbox/recovery-r69-prologue-diagnostic-path-reader";p="$d/xbox/recovery-r68-process-manifest";h="$d/high/recovery-r83";m="$d/mission/round96-prologue-diagnostic-spawnpoint"
(cd "$r";sha256sum -c "$p/PROLOGUE-PROCESS-MANIFEST-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
for i in "$h" "$m";do (cd "$i";sha256sum -c SHA256SUMS);done
patch_exact(){ patch --batch --forward --fuzz=0 --dry-run -p1 -d "$s" <"$1";patch --batch --forward --fuzz=0 -p1 -d "$s" <"$1";}
patch_exact "$h/original-prologue-diagnostic-waypoint-row3.opt-in.patch"
cp "$m/marvel_prologue_diagnostic_spawnpoint_source.h" "$s/experiments/marvel/"
patch_exact "$m/original-prologue-diagnostic-spawnpoint-row4.opt-in.patch"
cp "$x/build-prologue-diagnostic-path-reader-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-DIAGNOSTIC-PATH-READER-STAGED-SOURCE-SHA256SUMS")
