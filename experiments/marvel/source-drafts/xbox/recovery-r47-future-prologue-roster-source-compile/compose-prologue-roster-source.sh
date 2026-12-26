#!/usr/bin/env bash
set -euo pipefail
r="$PWD/marvel-future-prologue-source";q="$PWD/marvel-future-prologue-roster-source"
d="$PWD/marvel-drafts/xbox/recovery-r47-future-prologue-roster-source-compile"
h="$PWD/marvel-drafts/high/round67";m="$PWD/marvel-drafts/mission/round80-prologue-scripted-roster"
mkdir "$q"
for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
mkdir "$q/context-obj";cp "$r/context-obj/"*.obj "$q/context-obj/"
cp "$d/build-prologue-roster-compile-only.py" "$q/build.py";cp "$d/build-prologue-roster-source.sh" "$q/"
(cd "$h";sha256sum -c SHA256SUMS);(cd "$m";sha256sum -c SHA256SUMS)
cp "$h/"marvel_product_prologue_player_start.{c,h} "$q/egr-stage/experiments/marvel/"
cp "$m/"marvel_product_prologue_roster.{c,h} "$q/egr-stage/experiments/marvel/"
