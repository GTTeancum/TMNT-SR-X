#!/usr/bin/env bash
set -euo pipefail
# Absolute paths: exact R55 source root, new empty sibling, mapped source drafts.
r="$1";q="$2";d="$3";m="$d/mission";h="$d/high";out="$d/xbox/recovery-r56-prologue-scene-owners-abi";s="$q/egr-stage"
(cd "$r";sha256sum -c "$d/xbox/recovery-r55-prologue-physical-owners-abi/PROLOGUE-PHYSICAL-OWNERS-STAGED-SOURCE-SHA256SUMS")
mkdir "$q"
for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
for i in "$h/round58" "$m/round68" "$m/round69" "$m/round91-prologue-camera-block" "$h/recovery-r78";do (cd "$i";sha256sum -c SHA256SUMS);done
patch_exact(){ patch --batch --forward --fuzz=0 --dry-run -p1 -d "$s" <"$1";patch --batch --forward --fuzz=0 -p1 -d "$s" <"$1";}
patch_exact "$h/round58/original-stage-room-actual-sceneinfo-virtual-owner.opt-in.patch"
cp "$m/round68/"marvel_product_scene_open_owner.{c,h} "$s/experiments/marvel/"
cp "$m/round68/marvel_scene_open_list_order.h" "$s/experiments/marvel/"
patch_exact "$m/round69/original-top-level-scene-constructor-active.opt-in.patch"
cp "$m/round69/marvel_scene_constructor_active_receipt.h" "$s/experiments/marvel/"
# Full coherent R69, so never apply R78 alternative shared active marker patch.
cp "$m/round91-prologue-camera-block/"marvel_product_prologue_camblock.{c,h} "$s/experiments/marvel/"
cp "$m/round91-prologue-camera-block/marvel_prologue_source_block_sort.h" "$s/experiments/marvel/"
patch_exact "$m/round91-prologue-camera-block/original-prologue-camblock-live-source-sort.opt-in.patch"
patch_exact "$h/recovery-r78/original-prologue-body-constructor-registration.opt-in.patch"
cp "$h/recovery-r78/"marvel_prologue_scene_owner.{c,h} "$s/experiments/marvel/"
cp "$out/build-prologue-scene-owners-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$out/PROLOGUE-SCENE-OWNERS-STAGED-SOURCE-SHA256SUMS")
