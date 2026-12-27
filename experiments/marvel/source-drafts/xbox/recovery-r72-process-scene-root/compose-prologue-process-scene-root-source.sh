#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage"
x="$d/xbox/recovery-r72-process-scene-root";p="$d/xbox/recovery-r71-early-asset-source";h="$d/high/recovery-r84";m="$d/mission/round97-prologue-diagnostic-camblock"
(cd "$r";sha256sum -c "$p/PROLOGUE-EARLY-GAME-SETTINGS-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
for i in "$h" "$m";do (cd "$i";sha256sum -c SHA256SUMS);done
patch_exact(){ patch --batch --forward --fuzz=0 --dry-run -p1 -d "$s" <"$1";patch --batch --forward --fuzz=0 -p1 -d "$s" <"$1";}
patch_exact "$h/original-scene-static-type-use-and-native-root.opt-in.patch"
cp "$h/"marvel_prologue_process_scene_root.{c,h} "$s/experiments/marvel/"
cp "$m/marvel_prologue_diagnostic_camblock_source.h" "$s/experiments/marvel/"
patch_exact "$m/original-prologue-diagnostic-camblock-row5.opt-in.patch"
cp "$x/build-prologue-process-scene-root-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-PROCESS-SCENE-ROOT-STAGED-SOURCE-SHA256SUMS")
