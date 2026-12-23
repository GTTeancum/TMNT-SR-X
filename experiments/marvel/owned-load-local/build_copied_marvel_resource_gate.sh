#!/usr/bin/env bash
# Isolated native product-gate and original body/shared resource residency preflight.
# Never stack historical native patches or launch a fabricated Level/Stage.
set -euo pipefail
exp=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$exp/../../.." && pwd)
x="$root/xbox"; build="$exp/build-resource-gate"
if [[ ${MARVEL_ROOM_RESOURCE_GATE:-0} == 1 ]]; then
  build="$exp/build-room-resource-gate"
fi
if [[ ${MARVEL_ORIGINAL_PRODUCT_LAUNCH:-0} == 1 ]]; then
  [[ ${MARVEL_ROOM_RESOURCE_GATE:-0} == 1 ]] || { echo "Product launch gate requires retained StageData catalog mode" >&2; exit 2; }
  build="$exp/build-original-product-launch-gate"
fi
if [[ ${MARVEL_ATTACK_GATE:-0} == 1 ]]; then
  [[ ${MARVEL_ROOM_RESOURCE_GATE:-0} == 1 && ${MARVEL_ORIGINAL_PRODUCT_LAUNCH:-0} == 1 ]] || {
    echo "Attack gate requires original product launch and retained catalog mode" >&2; exit 2; }
  build="$exp/build-attack-gate"
fi
if [[ ${MARVEL_STAGE_ART_GATE:-0} == 1 ]]; then
  [[ ${MARVEL_ATTACK_GATE:-0} == 1 ]] || { echo "Stage art gate requires attack gate mode" >&2; exit 2; }
  build="$exp/build-stage-art-gate"
fi
if [[ ${MARVEL_FX_INIT_GATE:-0} == 1 ]]; then
  [[ ${MARVEL_STAGE_ART_GATE:-0} == 1 ]] || { echo "FX Init gate requires Stage/Attack gate" >&2; exit 2; }
  build="$exp/build-fx-init-gate"
fi
if [[ ${MARVEL_STATIC_ART_DRAW_GATE:-0} == 1 ]]; then
  [[ ${MARVEL_FX_INIT_GATE:-0} == 1 ]] || { echo "Static art draw gate requires FX Init mode" >&2; exit 2; }
  build="$exp/build-fx-art-gate"
fi
if [[ ${MARVEL_PRODUCT_LEVEL_METADATA_GATE:-0} == 1 ]]; then
  [[ ${MARVEL_STATIC_ART_DRAW_GATE:-0} == 1 ]] || { echo "Product TLVL metadata gate requires native static art mode" >&2; exit 2; }
  build="$exp/build-tlvl-gate"
fi
if [[ ${MARVEL_CHARACTER_FX_GATE:-0} == 1 ]]; then
  [[ ${MARVEL_PRODUCT_LEVEL_METADATA_GATE:-0} == 1 ]] || {
    echo "Character FX gate requires retained native paired metadata diagnostic" >&2; exit 2; }
  build="$exp/build-character-fx-gate"
fi
if [[ ${MARVEL_PARTICLE_POOL_GATE:-0} == 1 ]]; then
  [[ ${MARVEL_CHARACTER_FX_GATE:-0} == 1 ]] || { echo "Particle gate requires Character FX mode" >&2; exit 2; }
  build="$exp/build-particle-pool-gate"
fi
if [[ ${MARVEL_VISUAL_PACKAGE_GATE:-0} == 1 ]]; then
  [[ ${MARVEL_PARTICLE_POOL_GATE:-0} == 1 ]] || { echo "Visual package gate requires Particle mode" >&2; exit 2; }
  [[ ${MARVEL_VISUAL_MVIS_SHA256_HEX:-} =~ ^[0-9a-f]{64}$ && ${MARVEL_VISUAL_MART_SHA256_HEX:-} =~ ^[0-9a-f]{64}$ ]] || {
    echo "Provide independently approved exact private MVIS and MART SHA256 values" >&2; exit 2; }
  build="$exp/build-particle-visual-gate"
fi
if [[ ${MARVEL_DIRECT_PARTICLE_GATE:-0} == 1 ]]; then
  [[ ${MARVEL_VISUAL_PACKAGE_GATE:-0} == 1 ]] || { echo "Direct Particle class gate requires paired visual metadata and source resources" >&2; exit 2; }
  build="$exp/build-direct-particle-gate"
fi
if [[ ${MARVEL_BASIC_SHELL_GATE:-0} == 1 ]]; then
  [[ ${MARVEL_DIRECT_PARTICLE_GATE:-0} == 1 ]] || { echo "Basic native source shell gate requires exact original direct class and visual metadata proofs" >&2; exit 2; }
  build="$exp/build-basic-shell-gate"
fi
mkdir -p "$build"
TMPDIR="$build" python3 "$x/tools/prepare.py" --root "$root" --stage "$build/stage" --local-coop
grep -Fxq 'TMNT-RS-X staged engine local co-op' "$build/stage/.tmnt-xbox-stage"
# Unified source-only product overlay: exact local-coop stage, no fuzz or retry.
patch --batch --fuzz=0 --forward -p1 -d "$build/stage" < "$exp/../stage01-native-product-path.unified.opt-in.patch"
# Explicit original product global/session owner route. No stock fallback.
if [[ ${MARVEL_ORIGINAL_PRODUCT_LAUNCH:-0} == 1 ]]; then
  patch --batch --fuzz=0 --forward -p1 -d "$build/stage" < "$exp/../stage01-original-product-session-launch.opt-in.patch"
fi
if [[ ${MARVEL_FX_INIT_GATE:-0} == 1 ]]; then
  patch --batch --fuzz=0 --forward -p1 -d "$build/stage" < "$exp/../stage01-native-product-version-settings.opt-in.patch"
  patch --batch --fuzz=0 --forward -p1 -d "$build/stage" < "$exp/../fx-original-detached-carrier.opt-in.patch"
fi
if [[ ${MARVEL_PRODUCT_LEVEL_METADATA_GATE:-0} == 1 ]]; then
  patch --batch --fuzz=0 --forward -p1 -d "$build/stage" < "$exp/../stage01-product-metadata-native-read.opt-in.patch"
  # Exact Max wire enums only for structural metadata; do not install an unqualified native cutscene dispatch.
  sed '/^--- a\/experiments\/marvel/,$d' "$exp/../stage01-native-cinematic-metadata.opt-in.patch" > "$build/metadata-enum.patch"
  sed '/^--- a\/source\/cutscene.c/,$d' "$exp/../stage01-eager-cutscene-native-kinds.opt-in.patch" > "$build/eager-enum.patch"
  patch --batch --fuzz=0 --forward -p1 -d "$build/stage" < "$build/metadata-enum.patch"
  patch --batch --fuzz=0 --forward -p1 -d "$build/stage" < "$build/eager-enum.patch"
fi
# Product-specific experiment overlay also stays off the source tree.
product_tree="$build/stage"
# Keep experiment relative includes (../../include, ../../source) inside
# the SAME staged engine tree, avoiding two distinct #pragma-once types.
prodroot="$product_tree/experiments/marvel"
mkdir -p "$prodroot"
cp "$exp/../"*.c "$exp/../"*.h "$prodroot/"
# The copied owned-load API is the canonical diagnostic authority superset.
# Only the private staged duplicate header is removed, never repo sources.
for duplicate in cooked_content_source.h marvel_stage01_source_admission.h; do
  if [[ -f "$exp/$duplicate" && -f "$prodroot/$duplicate" ]]; then rm "$prodroot/$duplicate"; fi
done
if [[ ${MARVEL_FX_INIT_GATE:-0} == 1 ]]; then
  patch --batch --fuzz=0 --forward -p1 -d "$product_tree" < "$exp/../stage01-story-retained-global-source.opt-in.patch"
  patch --batch --fuzz=0 --forward -p1 -d "$product_tree" < "$exp/../stage01-engine-shared-source-visitor.opt-in.patch"
fi
patch --batch --fuzz=0 --forward -p1 -d "$product_tree" < "$exp/../stage01-intro-active-room.opt-in.patch"
if [[ ${MARVEL_DIRECT_PARTICLE_GATE:-0} == 1 ]]; then
  patch --batch --fuzz=0 --forward -p1 -d "$product_tree" < "$exp/../typed-catalog-retained-row-tail.opt-in.patch"
fi
# Apply actual native v4 Animator hunks; host packer changes do not belong
# in an executable staging tree (already used to produce the verified pack).
sed '/^diff --git a\/tools\/pack_anims.py /,$d' "$exp/../animator-v4-authored-messages-loop.opt-in.patch" > "$build/animator-native-only.patch"
patch --batch --fuzz=0 --forward -p1 -d "$build/stage" < "$build/animator-native-only.patch"
patch --batch --fuzz=0 --forward -p1 -d "$build/stage" < "$exp/../stage01-native-anim-retained-extent.opt-in.patch"
if [[ ${MARVEL_PARTICLE_POOL_GATE:-0} == 1 ]]; then
  for k in stage01-original-runtime-disposition-gate stage01-original-wave-actor-dispatch stage01-original-scene-frame-dispatch; do
    patch --batch --fuzz=0 --forward -p1 -d "$build/stage" < "$exp/../$k.opt-in.patch"
  done
  # Preserve the exact native engine side of the already qualified material conversion.
  sed '/^--- a\/experiments\/marvel/,$d' "$exp/../level01-required-decor-native-owner.unapplied.patch" > "$build/required-decor-native.patch"
  patch --batch --fuzz=0 --forward -p1 -d "$build/stage" < "$build/required-decor-native.patch"
  patch --batch --fuzz=0 --forward -p1 -d "$build/stage" < "$exp/../level01-original-basic-flat-draw.opt-in.patch"
  patch --batch --fuzz=0 --forward -p1 -d "$build/stage" < "$exp/../level01-product-original-stage-render.opt-in.patch"
  patch --batch --fuzz=0 --forward -p1 -d "$build/stage" < "$exp/../particle-original-eager-lifecycle.opt-in.patch"
fi
if [[ ${MARVEL_BASIC_SHELL_GATE:-0} == 1 ]]; then
  patch --batch --fuzz=0 --forward -p1 -d "$build/stage" < "$exp/../stage01-original-basic-preinit-shell.opt-in.patch"
fi
# The real native loader resolves the exact canonical converted Marvel
# resource keys under its own read-only disc root, not stock TMNT data.
paths="$build/stage/marvel-paths"
mkdir -p "$paths"
python3 - "$x/include/tmnx_paths.h" "$paths/tmnx_paths.h" <<'PY'
import pathlib,sys
p=pathlib.Path(sys.argv[1]).read_text()
old=r'D:\\TMN3DS\\'
new=r'D:\\MarvelNative\\'
assert p.count(old)==1
pathlib.Path(sys.argv[2]).write_text(p.replace(old,new))
PY
: "${NXDK_DIR:?Set NXDK_DIR to the pinned nxdk checkout; see xbox/README.md.}"
NXDK_DIR=$(cd "$NXDK_DIR" && pwd); export NXDK_DIR
pin=848bc0e9b4cfbc07905b95acd63d7a08f82f89dc
if [[ $(git -C "$NXDK_DIR" rev-parse HEAD) != "$pin" ]]; then
  printf 'This Xbox HAL/audio patch expects nxdk %s. See xbox/README.md.\n' "$pin" >&2; exit 2
fi
export PATH="$NXDK_DIR/bin:$PATH"
for cmd in python3 clang nxdk-cc nxdk-link; do command -v "$cmd" >/dev/null || { echo "Missing $cmd" >&2; exit 2; }; done
lib="$NXDK_DIR/lib"; sdl="$lib/sdl/SDL2"
names=(libpdclib winmm libwinapi libnxdk_hal libnxdk libnxdk_automount_d libpbkit nxdk_usb libxboxrt libzlib libpng libjpeg libSDL2)
libs=("$lib/xboxkrnl/libxboxkrnl.lib"); for k in "${names[@]}"; do libs+=("$lib/$k.lib"); done
for f in "${libs[@]}" "$NXDK_DIR/tools/cxbe/cxbe"; do [[ -f "$f" ]] || { echo "Missing $(basename "$f"); run make -C xbox sdk-libs with the SDK toolchain active." >&2; exit 2; }; done
mkdir -p "$build/obj" "$build/disc"
obj="$build/obj"; stage="$build/stage"
python3 "$x/tools/stage-sdk-video.py" "$lib/hal/video.c" "$obj/hal_single_scanout.c"
python3 "$x/tools/stage-sdk-audio.py" "$lib/hal/audio.c" "$sdl/src/audio/xbox/SDL_xboxaudio.c" "$obj"
case "${AUDIO_BACKEND:-analog}" in
  analog) python3 "$x/tools/patch-analog.py" "$obj";;
  irq) ;;
  *) echo 'AUDIO_BACKEND must be analog or irq' >&2; exit 2;;
esac
flags=(-std=gnu11 -ffunction-sections -fdata-sections -fno-fast-math -Wno-unused-command-line-argument -DTMNX_XBOX -DMARVEL_PRODUCT_GATE_BUILD -DMARVEL_RESOURCE_GATE_BUILD)
if [[ ${MARVEL_ROOM_RESOURCE_GATE:-0} == 1 ]]; then
  flags+=(-DMARVEL_ROOM_RESOURCE_GATE_BUILD)
fi
if [[ ${MARVEL_ATTACK_GATE:-0} == 1 ]]; then
  flags+=(-DMARVEL_ATTACK_GATE_BUILD)
fi
if [[ ${MARVEL_STAGE_ART_GATE:-0} == 1 ]]; then
  flags+=(-DMARVEL_STAGE_ART_GATE_BUILD)
fi
if [[ ${MARVEL_FX_INIT_GATE:-0} == 1 ]]; then flags+=(-DMARVEL_FX_INIT_GATE_BUILD); fi
if [[ ${MARVEL_STATIC_ART_DRAW_GATE:-0} == 1 ]]; then flags+=(-DMARVEL_STATIC_ART_DRAW_GATE_BUILD); fi
if [[ ${MARVEL_PRODUCT_LEVEL_METADATA_GATE:-0} == 1 ]]; then flags+=(-DMARVEL_PRODUCT_LEVEL_METADATA_GATE_BUILD); fi
if [[ ${MARVEL_CHARACTER_FX_GATE:-0} == 1 ]]; then flags+=(-DMARVEL_CHARACTER_FX_GATE_BUILD); fi
if [[ ${MARVEL_PARTICLE_POOL_GATE:-0} == 1 ]]; then flags+=(-DMARVEL_PARTICLE_POOL_GATE_BUILD); fi
if [[ ${MARVEL_VISUAL_PACKAGE_GATE:-0} == 1 ]]; then
  flags+=(-DMARVEL_VISUAL_PACKAGE_GATE_BUILD "-DMARVEL_VISUAL_MVIS_SHA256_HEX=\"$MARVEL_VISUAL_MVIS_SHA256_HEX\"" "-DMARVEL_VISUAL_MART_SHA256_HEX=\"$MARVEL_VISUAL_MART_SHA256_HEX\"")
fi
if [[ ${MARVEL_DIRECT_PARTICLE_GATE:-0} == 1 ]]; then flags+=(-DMARVEL_DIRECT_PARTICLE_GATE_BUILD); fi
if [[ ${MARVEL_BASIC_SHELL_GATE:-0} == 1 ]]; then flags+=(-DMARVEL_BASIC_SHELL_GATE_BUILD); fi
coop_usb_include=()
if grep -Fxq 'TMNT-RS-X staged engine local co-op' "$stage/.tmnt-xbox-stage"; then
  flags+=(-DTMNX_LOCAL_COOP)
  coop_usb_include=(-I"$lib/usb/libusbohci/inc" -I"$lib/usb/libusbohci_xbox" '-DUSBH_USE_EXTERNAL_CONFIG="usbh_config_xbox.h"')
fi
includes=(-I"$x/compat" -I"$paths" -I"$x/include" -I"$stage/include" -I"$stage/source")
shared=("${flags[@]}" -O1 -D__3DS__ "${includes[@]}" -include "$x/compat/posix.h" -include "$x/compat/fs-wrap.h" -Werror=implicit-function-declaration)
# No playtest cheats, debug-room entrypoints, recorder overrides or scripted inputs.
objects=(); skip='^(libctru_apt|crash|drawcall|pal)$'; n=0
for f in "$stage"/source/*.c; do
  k=$(basename "$f" .c); [[ $k =~ $skip ]] && continue
  entry=(); [[ $k != main ]] || entry=(-Dmain=tmnx_copied_original_main)
  nxdk-cc "${shared[@]}" "${entry[@]}" -c "$f" -o "$obj/$k.obj"; objects+=("$obj/$k.obj"); n=$((n+1))
done
[[ $n == 60 ]]
platform=("${flags[@]}" -O2 -DXBOX "${includes[@]}" -I"$sdl/include" -I"$x/render" -I"$x/sound")
for k in xbox_fs decimal; do nxdk-cc "${platform[@]}" -c "$x/src/$k.c" -o "$obj/$k.obj"; objects+=("$obj/$k.obj"); done
nxdk-cc "${flags[@]}" -O2 -fno-builtin -c "$x/src/memory.c" -o "$obj/memory.obj"
nxdk-cc "${platform[@]}" "${coop_usb_include[@]}" -O1 -DTMNX_ADAPTIVE_SCANOUT -c "$x/src/runtime.c" -o "$obj/runtime.obj"
nxdk-cc "${platform[@]}" -D__3DS__ -O1 -DTMNX_TD_TARGET -DTMNX_A8_DEPTH_EXPERIMENT -DTMNX_RASTER_LANES -DTMNX_SHADER_TABLE -DTMNX_DEPTH_LANES -c "$x/render/render.c" -o "$obj/render.obj"
nxdk-cc "${platform[@]}" -D__3DS__ -DTMNX_TD_TARGET -DTMNX_SCX_DEFLATE -DZ_SOLO -I"$lib/zlib/zlib" -c "$x/render/textures.c" -o "$obj/textures.obj"
nxdk-cc "${platform[@]}" -c "$x/sound/ndsp_xbox.c" -o "$obj/ndsp_xbox.obj"
nxdk-cc "${flags[@]}" -O2 -c "$obj/hal_single_scanout.c" -o "$obj/hal_single_scanout.obj"
nxdk-cc "${flags[@]}" -O2 -c "$obj/hal_audio_release.c" -o "$obj/hal_audio_release.obj"
nxdk-cc "${flags[@]}" -O2 -DXBOX -I"$x/sound" -I"$sdl/include" -iquote "$sdl/src/audio/xbox" -c "$obj/sdl_xbox_audio_release.c" -o "$obj/sdl_xbox_audio_release.obj"
for k in memory runtime render textures ndsp_xbox hal_single_scanout hal_audio_release sdl_xbox_audio_release; do objects+=("$obj/$k.obj"); done
for k in cooked_content_source cooked_deflate_nxdk cooked_scene_read cooked_stage_list cooked_boot_settings cooked_game_settings cooked_stage01_roles cooked_scene_role_bind cooked_stage01_catalog cooked_playfield_read marvel_owned_files marvel_stage01_source_admission; do
  src="$exp/$k.c"; case "$k" in cooked_scene_read|cooked_stage_list|cooked_boot_settings|cooked_game_settings|cooked_stage01_roles|cooked_scene_role_bind|cooked_stage01_catalog|cooked_playfield_read) src="$prodroot/$k.c";; esac
  nxdk-cc "${flags[@]}" -O1 -DZ_SOLO -I"$exp" -I"$prodroot" -I"$lib/zlib/zlib" -Werror=implicit-function-declaration -c "$src" -o "$obj/$k.obj"
  objects+=("$obj/$k.obj")
done
# Product-native objects borrow the actual staged engine API and source
# admission layout. Only real implementation sources are linked; no stubs.
prod=(marvel_scene_identity marvel_scene_participants marvel_native_player_pool
      marvel_spawn_owner marvel_spawn_in_policy cooked_stage01_actions
      cooked_cutscene_actions_live cooked_stage01_cinematic_bridge cooked_story_stage01
      stage01_roster stage01_boot cooked_stage01_content stock_actor_pool
      marvel_stage01_room_intro_source marvel_tstg_v5_structural_extent
      marvel_stage01_native_cutscene_node marvel_stage01_native_intro_casts
      marvel_stage01_native_placement marvel_stage01_native_placement_owner
      marvel_stage01_native_pool_registry marvel_stage01_room_owner
      marvel_stage01_native_level_writer)
if [[ ${MARVEL_ROOM_RESOURCE_GATE:-0} == 1 ]]; then
  prod+=(marvel_stage_data_catalog_owner)
fi
product_entry=()
if [[ ${MARVEL_ORIGINAL_PRODUCT_LAUNCH:-0} == 1 ]]; then
  prod+=(marvel_stage01_product_story_join marvel_ny_native_context_owner)
  product_entry=(-include:_gameRunProductWithLevelAdmission
      -include:_marvel_stage01_product_story_join
      -include:_marvel_stage01_product_story_selection
      -include:_marvel_stage01_product_camera_seed
      -include:_marvel_ny_native_context_tick -include:_marvel_ny_native_context_request)
fi
if [[ ${MARVEL_ATTACK_GATE:-0} == 1 ]]; then
  prod+=(cooked_attack_list marvel_attack_lineage_verify marvel_stage01_guid_attack_lease marvel_native_attack_owner)
fi
if [[ ${MARVEL_FX_INIT_GATE:-0} == 1 ]]; then
  prod+=(marvel_stage01_product_attack_join marvel_native_anim_backing marvel_attack_fx_runtime
      marvel_attack_fx_assets marvel_source_sha256 marvel_stage01_attack_fx_pool
      marvel_stage01_attack_fx_input marvel_stage01_native_animated_base)
  product_entry+=(-include:_marvel_stage01_product_attack_attach)
fi
if [[ ${MARVEL_PRODUCT_LEVEL_METADATA_GATE:-0} == 1 ]]; then
  prod+=(marvel_stage01_product_level_format marvel_stage01_common_settings marvel_product_sha256
      marvel_stage01_engine_shared_settings)
fi
if [[ ${MARVEL_PARTICLE_POOL_GATE:-0} == 1 ]]; then
  prod+=(marvel_stage01_product_settings_join marvel_particle_assets marvel_particle_fx_native
    marvel_particle_project_native marvel_particle_runtime_owner)
  product_entry+=(-include:_marvel_stage01_product_settings_attach)
fi
if [[ ${MARVEL_VISUAL_PACKAGE_GATE:-0} == 1 ]]; then
  prod+=(marvel_level01_visual_package marvel_native_artifact_manifest
      marvel_stage01_native_basic_writer marvel_stage01_paired_stage_metadata_gate
      marvel_stage01_product_read_receipts)
fi
for k in "${prod[@]}"; do
  nxdk-cc "${flags[@]}" -O1 -D__3DS__ -DZ_SOLO "${includes[@]}" -I"$exp" -I"$prodroot" -I"$lib/zlib/zlib" -Werror=implicit-function-declaration -c "$prodroot/$k.c" -o "$obj/$k.obj"
  objects+=("$obj/$k.obj")
done
preflight=(marvel_stage01_product_preflight marvel_stage01_native_resource_preflight marvel_data_load)
if [[ ${MARVEL_ATTACK_GATE:-0} == 1 ]]; then
  preflight+=(marvel_stage01_attack_preflight)
fi
if [[ ${MARVEL_STAGE_ART_GATE:-0} == 1 ]]; then
  preflight+=(marvel_stage01_native_stage_preflight)
fi
if [[ ${MARVEL_FX_INIT_GATE:-0} == 1 ]]; then preflight+=(marvel_stage01_fx_init_preflight); fi
if [[ ${MARVEL_STATIC_ART_DRAW_GATE:-0} == 1 ]]; then preflight+=(marvel_stage01_native_static_art_draw); fi
if [[ ${MARVEL_PRODUCT_LEVEL_METADATA_GATE:-0} == 1 ]]; then preflight+=(marvel_stage01_native_level_metadata_preflight); fi
if [[ ${MARVEL_PARTICLE_POOL_GATE:-0} == 1 ]]; then preflight+=(marvel_stage01_particle_pool_preflight); fi
if [[ ${MARVEL_VISUAL_PACKAGE_GATE:-0} == 1 ]]; then preflight+=(marvel_stage01_visual_package_preflight); fi
if [[ ${MARVEL_DIRECT_PARTICLE_GATE:-0} == 1 ]]; then preflight+=(marvel_stage01_direct_particle_preflight); fi
if [[ ${MARVEL_BASIC_SHELL_GATE:-0} == 1 ]]; then preflight+=(marvel_stage01_basic_shell_preflight); fi
for k in "${preflight[@]}"; do
  preflight_source="$exp/$k.c"
  [[ "$k" != marvel_stage01_native_static_art_draw ]] || preflight_source="$prodroot/$k.c"
  nxdk-cc "${flags[@]}" -O1 -D__3DS__ -DZ_SOLO "${includes[@]}" -I"$exp" -I"$prodroot" -I"$lib/zlib/zlib" -Werror=implicit-function-declaration -c "$preflight_source" -o "$obj/$k.obj"
  objects+=("$obj/$k.obj")
done
printf "COMPILE_OK %s Xbox object files\n" "${#objects[@]}"
# Force real dormant product integration boundaries into the XBE even though
# this source/terrain diagnostic does not invoke a nonexistent launch owner.
nxdk-link "${product_entry[@]}" -include:_automount_d_drive -include:_tmnx_copied_original_main \
  -include:_gameRunPartyWithLevelAdmission -include:_marvel_stage01_room_owner_configure \
  -include:_marvel_stage01_room_hooks -include:_marvel_stage01_room_admit_level \
  -include:_marvel_stage01_assemble_paired_native_level -stack:524288 -map:"$build/main.map" -out:"$build/main.exe" "${objects[@]}" "${libs[@]}"
printf "LINK_OK %s\n" "$build/main.exe"
"$NXDK_DIR/tools/cxbe/cxbe" -OUT:"$build/disc/default.xbe" '-TITLE:Marvel Resource Gate' "$build/main.exe"
echo "Built $build/disc/default.xbe (source/terrain/resource preflight; product native launch not invoked)."
