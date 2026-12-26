#!/usr/bin/env bash
set -euo pipefail
r="$PWD/marvel-future-original-input-source";q="$PWD/marvel-future-prologue-source";m="$PWD/marvel-drafts/mission";h="$PWD/marvel-drafts/high/round52"
d="$PWD/marvel-drafts/xbox/recovery-r46-future-prologue-source-compile"
mkdir "$q"
for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
cp "$d/build-prologue-compile-only.py" "$q/build.py";cp "$d/build-prologue-source.sh" "$q/"
mkdir "$q/context-obj";cp "$r/context-obj/"*.obj "$q/context-obj/"
p="$q/egr-stage/experiments/marvel"
for d in "$m/round67" "$m/round75-full-retained-main-source" "$m/round76-prologue-cutscene-source" "$h" "$m/round77-prologue-switch-source" "$m/round78-prologue-stage-context" "$m/round79-prologue-stage-lifecycle";do (cd "$d";sha256sum -c SHA256SUMS);done
cp "$m/round67/"{marvel_product_main_story_switch.c,marvel_product_main_story_switch.h,marvel_main_story_occurrence_guard.h} "$p/"
cp "$m/round75-full-retained-main-source/"marvel_product_main_prologue_stage_lookup.{c,h} "$p/"
(cd "$q/egr-stage";patch --fuzz=0 -p1 < "$m/round75-full-retained-main-source/original-full-retained-main-input-source-owner.opt-in.patch")
cp "$m/round76-prologue-cutscene-source/"marvel_product_prologue_cutscene_source.{c,h} "$p/"
(cd "$q/egr-stage";patch --fuzz=0 -p1 < "$m/round76-prologue-cutscene-source/original-distinct-prologue-cutscene-registration.opt-in.patch")
cp "$h/"marvel_product_stage_selection_store.{c,h} "$p/"
(cd "$q/egr-stage";patch --fuzz=0 -p1 < "$h/original-current-stage-data-prior-uninit.opt-in.patch")
cp "$m/round77-prologue-switch-source/"marvel_product_prologue_switch_owner.{c,h} "$p/"
(cd "$q/egr-stage";patch --fuzz=0 -p1 < "$m/round77-prologue-switch-source/original-prologue-stage-store-source-kind.opt-in.patch")
cp "$m/round78-prologue-stage-context/"marvel_product_prologue_stage_request.{c,h} "$p/"
(cd "$q/egr-stage";patch --fuzz=0 -p1 < "$m/round78-prologue-stage-context/original-distinct-prologue-stage-registration.opt-in.patch")
cp "$m/round79-prologue-stage-lifecycle/"marvel_product_prologue_stage_source.{c,h} "$p/"
