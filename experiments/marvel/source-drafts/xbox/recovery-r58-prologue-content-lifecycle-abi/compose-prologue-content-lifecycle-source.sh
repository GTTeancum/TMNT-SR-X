#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";out="$d/xbox/recovery-r58-prologue-content-lifecycle-abi";s="$q/egr-stage"
x="$d/xbox/recovery-r57-prologue-content-source";h="$d/high/recovery-r79";m="$d/mission/round92-prologue-enemy-rusher"
(cd "$r";sha256sum -c "$d/xbox/recovery-r56-prologue-scene-owners-abi/PROLOGUE-SCENE-OWNERS-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
for i in "$x" "$h" "$m";do (cd "$i";sha256sum -c SHA256SUMS);done
patch_exact(){ patch --batch --forward --fuzz=0 --dry-run -p1 -d "$s" <"$1";patch --batch --forward --fuzz=0 -p1 -d "$s" <"$1";}
patch_exact "$x/original-context-serializing-independent-source-field.opt-in.patch"
cp "$x/"{marvel_prologue_named_content_file,marvel_prologue_scene_content_load}.{c,h} "$s/experiments/marvel/"
patch_exact "$h/original-prologue-registry-monitor-occurrence.opt-in.patch"
cp "$h/"marvel_prologue_scene_lifecycle.{c,h} "$s/experiments/marvel/"
patch_exact "$m/original-prologue-character-derived-owner.opt-in.patch"
cp "$m/"marvel_product_prologue_rusher.{c,h} "$s/experiments/marvel/"
cp "$out/build-prologue-content-lifecycle-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$out/PROLOGUE-CONTENT-LIFECYCLE-STAGED-SOURCE-SHA256SUMS")
