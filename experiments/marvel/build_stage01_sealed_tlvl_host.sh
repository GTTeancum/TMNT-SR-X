#!/usr/bin/env bash
# Reproducible host source seal, not native mount. Use one private coherent
# actual source tree (all authentic native and writer ABI patches applied).
# Keep all 12 inputs/output and compiled test private.
set -euo pipefail
if (($# != 15)); then
  echo "Usage: $0 <private coherent stage> <actual Xbox include> <private host output directory> <12 verify_stage01_product_metadata_level arguments>" >&2
  exit 2
fi
stage="$(realpath "$1")"; compat="$(realpath "$2")"; out="$(realpath "$3")"; shift 3
s="$stage/experiments/marvel"
: "${NXDK_DIR:?Set NXDK_DIR to the genuine restored SDK root}"
test -d "$s" && test -d "$compat" && test -d "$out"
grep -q 'marvel_ny_cut_program_read_complete' "$s/cooked_cutscene_actions_live.h"
grep -Fq '(unsigned)role->native_kind>SCENE_INFO_KIND' "$s/marvel_stage01_native_level_writer.c"
# -fsanitize=undefined and actual source reader/writer negative checks, not
# an invented packed-body writer or trusted artifact checksum alone.
cc -O0 -g -ffunction-sections -fdata-sections -fsanitize=undefined \
  -I"$stage/source" -I"$stage/include" -I"$compat" -I"$s" -I"$NXDK_DIR/lib/sdl/SDL2/include" \
  "$s/verify_stage01_product_metadata_level.c" \
  "$s"/marvel_stage01_native_{basic_writer,cinematic_writer,camblock_writer,scene_roles,sound_trigger,enemy_spawner,gameplay_roles,enemy_carrier,level_writer,cutscene_node,curve,cinematic_sections,common_character}.c \
  "$s"/marvel_stage01_{paired_stage_metadata_gate,product_level_writer,engine_shared_settings,character_pool_source,product_read_receipts,common_settings,product_level_format}.c \
  "$s"/{camera_handoff,marvel_product_sha256}.c \
  "$s"/cooked_{scene_read,stage01_catalog,stage01_roles,boot_settings,playfield_read,cutscene_actions_live,game_settings,stage_list,attack_list,animation_read,stage01_actions,stage01_content,scene_role_bind,content_source}.c \
  "$stage/source/animdata.c" -Wl,--gc-sections -lm -lz -o "$out/seal-pair"
UBSAN_OPTIONS=halt_on_error=1 "$out/seal-pair" "$@"
last="${!#}"
test "$(wc -c < "$last")" -eq 344168
printf '%s  %s\n' '9a673b7ddedbb57c734695026d7a5d66feab1fab342e6c8ba5387d899c31a822' "$last" | sha256sum -c -
