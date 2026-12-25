#!/usr/bin/env bash
# Isolated source-stage recovery only. Historical experiment-only patches
# that conflict with newer verified branch C/H are explicitly logged,
# NEVER represented as applied or as a coherent native build.
set -euo pipefail
[[ $# == 2 ]] || { echo "usage: $0 <verified-source-root> <new-private-output>" >&2;exit 2; }
src=$(realpath "$1");out=$(realpath -m "$2")
[[ ! -e "$out" ]] || { echo "choose new private copied source root" >&2; exit 2; }
: "${NXDK_DIR:?Set exact restored NXDK and LLVM PATH}"
cp -a "$src" "$out"
exp="$out/experiments/marvel/owned-load-local";p="$out/experiments/marvel"
# Exact branch c73df7b already integrates the visitor alongside merged
# UI/audio fields; old exact delta no longer applies to this newer file.
python3 - "$exp/build_copied_marvel_resource_gate.sh" <<'PY'
from pathlib import Path
import sys
p=Path(sys.argv[1]);s=p.read_text();old='  patch --batch --fuzz=0 --forward -p1 -d "$product_tree" < "$exp/../stage01-engine-shared-source-visitor.opt-in.patch"'
assert old in s
s=s.replace(old,'  grep -q "marvel_cooked_boot_engine_settings_visit" "$prodroot/cooked_boot_settings.c"\n  grep -q "marvel_cooked_boot_engine_settings_visit" "$prodroot/cooked_boot_settings.h"')
p.write_text(s)
PY
export MARVEL_ROOM_RESOURCE_GATE=1 MARVEL_ORIGINAL_PRODUCT_LAUNCH=1 MARVEL_ATTACK_GATE=1 MARVEL_STAGE_ART_GATE=1 MARVEL_FX_INIT_GATE=1 MARVEL_STATIC_ART_DRAW_GATE=1 MARVEL_PRODUCT_LEVEL_METADATA_GATE=1 MARVEL_CHARACTER_FX_GATE=1 MARVEL_PARTICLE_POOL_GATE=1 MARVEL_VISUAL_PACKAGE_GATE=1 MARVEL_DIRECT_PARTICLE_GATE=1 MARVEL_BASIC_SHELL_GATE=1
export MARVEL_VISUAL_MVIS_SHA256_HEX=49a9da5e150a193e88e304e278910ad5f635a121c01a20fb21c73f9ec3840e59 MARVEL_VISUAL_MART_SHA256_HEX=9aa807967f260a0b4cdc10e6570d630ee68a8c772e86957d6130d63262fb38fe
if bash "$exp/build_copied_marvel_resource_gate.sh" >"$out/base-build.log" 2>&1;then echo "archived base source build completed";else echo "archived base halted; inspect base-build.log (current experiments may require later ABI patches)";fi
base="$exp/build-basic-shell-gate"
# Require actual already-built native platform objects, not a mere staged tree.
for k in runtime xbox_fs memory render textures ndsp_xbox hal_single_scanout hal_audio_release sdl_xbox_audio_release;do test -s "$base/obj/$k.obj";done
cp -a "$base/stage" "$out/egr-stage";cp -a "$base/obj" "$out/egr-obj"
s="$out/egr-stage";log="$out/egr-recovery-patches.log"
for k in stage01-native-static-scene-roles stage01-eager-cutscene-retention room-owner-native-scene-roles live-character-before-reset live-character-original-pool-clone isolated-live-class-proof enemy-eager-local-settings stage01-native-sound-trigger-contact room-owner-native-sound-trigger source-registry-local-class-scope native-class-batch-local-scope newspaper-physical-allocation enemy-reset-original-visit-order enemy-spawn-fsm-states newspaper-loose-authored-guid scoped-native-character-factory-capacity eager-source-paused-components native-class-batch-reached-progress newspaper-reached-spawn-progress stage01-eager-cutscene-reader stage01-native-enemy-spawner-kind stage01-camera-effects-owner room-owner-original-draw stage01-native-explicit-start native-cinematic-no-stock-fallback.rebased;do
 echo "CHECK $k" |tee -a "$log"
 f="$p/$k.opt-in.patch"
 if patch --batch --fuzz=0 --forward --dry-run -p1 -d "$s" < "$f" >"$out/patch-current.log" 2>&1;then
  patch --batch --fuzz=0 --forward -p1 -d "$s" < "$f" >>"$log";echo APPLIED |tee -a "$log"
 elif patch --batch --fuzz=0 -R --dry-run -p1 -d "$s" < "$f" >/dev/null 2>&1;then echo "EXACT ALREADY APPLIED" |tee -a "$log"
 elif ! grep '^+++ b/\(source\|include\|xbox\)/' "$f" >/dev/null;then
  echo "CURRENT BRANCH EXPERIMENT REPLACEMENT; HISTORICAL PATCH DOES NOT APPLY; REQUIRE COHERENT SOURCE REVIEW" |tee -a "$log";cat "$out/patch-current.log" >>"$log"
 else cat "$out/patch-current.log" |tee -a "$log";exit 1;fi
done
for k in level01-native-completed-source-target native-original-boot-renderer-state;do
 patch --batch --fuzz=0 --forward --dry-run -p1 -d "$out" < "$p/$k.opt-in.patch"
 patch --batch --fuzz=0 --forward -p1 -d "$out" < "$p/$k.opt-in.patch"
done
echo "Private base stage restored. Later actual source ABI reconciliation and native link remain required."
