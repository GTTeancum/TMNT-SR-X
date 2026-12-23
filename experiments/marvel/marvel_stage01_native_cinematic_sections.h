#ifndef MARVEL_STAGE01_NATIVE_CINEMATIC_SECTIONS_H
#define MARVEL_STAGE01_NATIVE_CINEMATIC_SECTIONS_H

#include "level_format.h"
#include "cooked_stage01_catalog.h"
#include "cooked_cutscene_actions_live.h"

/* Complete, same accepted room occurrence and actual effective resource
 * selection. The native writer and runtime retain these source identities;
 * path text or equal payload bytes alone don't establish an owner. */
typedef struct MarvelStage01CinematicRoomSource {
    const MarvelStage01TypedCatalog *room;
    MarvelCookedBytes scene_payload,logical_key,selected_payload;
    size_t actor_ordinal;
    MarvelCookedGuid actor_guid;
    const MarvelNYCutProgram *program;
} MarvelStage01CinematicRoomSource;

typedef struct MarvelStage01CinematicControllerSource {
    bool block_wave_completion,can_send_lock,fade_music_on_start,hide_bodies;
    bool host_send_end,boss_intro,pause_player_ko,rendered_as_overlay,takeover_camera;
    bool start_on_reset,network_host_synched,ignore_scene_camera,unlock_if_locked;
} MarvelStage01CinematicControllerSource;

typedef struct MarvelStage01CinematicCastReceipt {
    size_t local_ordinal;
    const MarvelCookedCutsceneCast *source;
    MarvelCookedGuid source_id;
    size_t named_room_members; /* exact source name occurrences, zero original null */
} MarvelStage01CinematicCastReceipt;

typedef struct MarvelStage01CinematicActionReceipt {
    size_t chapter_ordinal,chapter_action_ordinal,local_ordinal;
    const MarvelCookedCutsceneAction *source;
    MarvelCookedGuid base_cast_id,effective_cast_id,target_cast_id;
    int32_t base_cast,effective_cast,target_cast; /* local ordinals; -1 null or source-verified unresolved */
    bool unresolved_wait_cast; /* retained nonzero GUID for a Wait that ignores it */
    /* Source PlayAnimation retains typed ID and fallback separately. The
     * native legacy string carrier is fallback metadata, NOT the actual
     * resolved animation winner. Only the typed owner/preloader may
     * resolve actual Animator2d source ID and fallback semantics. */
    MarvelCookedBytes animation_id,animation_fallback;
    MarvelCookedBytes hop_end_animation; /* distinct from LandAnim */
    size_t voice_first,voice_count;
    const MarvelCookedVoice *voices;
} MarvelStage01CinematicActionReceipt;

typedef struct MarvelStage01NativeCinematicSections {
    MarvelStage01CinematicRoomSource source;
    MarvelStage01CinematicControllerSource flags;
    int32_t cutscene_index;
    LvlCutscene cutscene;
    LvlCutscenePlayer controller;
    LvlCutsceneCast *casts;
    LvlCutsceneAction *actions;
    LvlCutsceneVO *vos;
    MarvelStage01CinematicCastReceipt *cast_receipts;
    MarvelStage01CinematicActionReceipt *action_receipts;
    size_t cast_capacity,action_capacity,vo_capacity;
    size_t first_vo,vo_count;
    bool accepted;
} MarvelStage01NativeCinematicSections;

/* Project one actual typed native room CutscenePlayer into writer-owned
 * contiguous native sections plus separate retained typed receipts. Global
 * firstCast/firstAction and controller.cutscene come from the writer's
 * reached output allocation; individual cast/action references are
 * ORIGINAL LOCAL ordinals, not those global indices. Dedicated
 * CS_MARVEL_* kinds are source-owned metadata only: a stock cutscene
 * iterator or stock animation preloader cannot consume them as actions.
 * Keep accepted sources and arrays disjoint and retained through copy and
 * runtime owner installation. On refusal no accepted result is published;
 * discard scratch. */
bool marvel_stage01_project_native_cinematic(
    const MarvelStage01CinematicRoomSource *,size_t cutscene_index,
    size_t first_cast,size_t first_action,MarvelStage01NativeCinematicSections *);

/* Full eager program including copied native VO section. first_vo is a
 * global native LvlCutsceneVO ordinal, while voice receipts retain original
 * program-local source ordinals and complete typed ID slices. */
bool marvel_stage01_project_native_cinematic_complete(
    const MarvelStage01CinematicRoomSource *,size_t cutscene_index,
    size_t first_cast,size_t first_action,size_t first_vo,MarvelStage01NativeCinematicSections *);

/* Verify actual copied native rows at the reached writer/runtime boundary
 * rather than accepting lookalike paths/counts. Re-project against the
 * same retained source descriptors and exact source receipts. Does not
 * load an asset, install the actor driver or certify any runtime effect. */
bool marvel_stage01_native_cinematic_matches(
    const MarvelStage01NativeCinematicSections *,const LvlCutscene *,
    const LvlCutscenePlayer *,const LvlCutsceneCast *,size_t cast_extent,
    const LvlCutsceneAction *,size_t action_extent);

bool marvel_stage01_native_cinematic_matches_complete(
    const MarvelStage01NativeCinematicSections *,const LvlCutscene *,
    const LvlCutscenePlayer *,const LvlCutsceneCast *,size_t cast_extent,
    const LvlCutsceneAction *,size_t action_extent,const LvlCutsceneVO *,size_t vo_extent);
#endif
