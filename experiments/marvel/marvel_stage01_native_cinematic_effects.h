#ifndef MARVEL_STAGE01_NATIVE_CINEMATIC_EFFECTS_H
#define MARVEL_STAGE01_NATIVE_CINEMATIC_EFFECTS_H

#include "marvel_stage01_native_intro_casts.h"
#include "marvel_stage01_native_camera_effects.h"
#include "marvel_stage01_native_vo.h"

/* Exact live source controller/context view. Query the actual product
 * mode/authority/audio/player settings, not hardcoded local ready flags. */
typedef struct MarvelStage01CinematicLiveMode {
    MarvelStage01Id active_scene;
    bool authority,can_start_without_authority,audio_initialized,can_send_lock;
    bool editor,step_playing,force_paused,preview_environment;
    bool forced_spawn_nonzero,force_spawn_should_skip,stage_intro_disabled;
    bool wait_override_present,wait_override;
} MarvelStage01CinematicLiveMode;

typedef struct MarvelStage01CinematicProductOps {
    void *ctx;
    bool (*read_mode)(void *,MarvelStage01Id,MarvelStage01CinematicLiveMode *);
    /* Original Cutscene.Stop sets StepPlaying=false even without unlock. */
    bool (*write_step_playing)(void *,MarvelStage01Id,bool);
    /* Actual GameObject2d common owner: Tick includes HitEvents and
     * HandoffUpdate. Preserve original visits; do not tick the Scene again. */
    bool (*visit_base_reset)(void *,MarvelStage01Id,CutscenePlayer *);
    bool (*visit_base_tick)(void *,MarvelStage01Id,CutscenePlayer *,float);
    bool (*scene_ready)(void *,MarvelStage01Id,bool *);
    bool (*set_actor_active)(void *,MarvelStage01Id,SceneObject *,bool);
    /* Actual original Scene message owner, by semantic operations; normal
     * lock means source #15, boss lock #30 and unlock #16. Never feed those
     * raw integers into the incompatible native stock MSG slots.
     * For unlock the sender/payload is genuinely absent. */
    bool (*send_cinematic_lock)(void *,Scene *,SceneObject *,bool boss,bool hide_bodies);
    bool (*send_cinematic_unlock)(void *,Scene *);
    /* Original real Scene.SpawnPlayers path if reached (not native
     * stock single-player fallback). Initial Intro uses individual seats. */
    bool (*spawn_players)(void *,MarvelStage01Id,const float[3],bool at_spawn,bool force);

    /* Actual retained typed animator instance and native resource owner.
     * Animator index operations are source-equivalent only after this
     * provider confirms real source data/runtime mapping (TANM, clips,
     * message/loop semantics). The owner pins the animator through use. */
    bool (*resolve_native_animator)(void *,MarvelStage01Id,MarvelStage01Id *actor,Animator **);
    bool (*native_animator_ready)(void *,MarvelStage01Id actor,Animator *);
    bool (*prepare_native_clip)(void *,MarvelStage01Id animator,Animator *,int32_t clip);
    /* Original PlayAnimation.Start always sets AnimationID.Source to real
     * Animator; only read GetAnimID if fallback Name is empty. Return
     * genuine resolved source index on that branch, not a guessed name. */
    bool (*bind_typed_animation_id)(void *,MarvelStage01Id,Animator *,
        MarvelCookedBytes typed_id,bool read_index,int32_t *index);
    bool (*actor_play_animation)(void *,MarvelStage01Id,SceneObject *,
        MarvelCookedBytes fallback_name,bool keep_frame,float speed);
    bool (*set_animator_rgba)(void *,MarvelStage01Id,Animator *,const uint8_t [4]);

    /* Actual source AudioManager owners: preserve SoundID semantics, not
     * a stock sound-group name or duration approximation. Source SFX.Start
     * queries IsSoundLooped(SoundID); reads SoundID.GetIndex only when
     * looped, otherwise PlaySound(SoundID,-1). Loop requests are actual
     * audio indices from that source registry. */
    bool (*sound_is_looped)(void *,MarvelCookedBytes,bool *);
    bool (*sound_index)(void *,MarvelCookedBytes,int32_t *);
    bool (*play_sound_id)(void *,MarvelCookedBytes,int32_t variant);
    bool (*play_loop_index)(void *,int32_t);
    bool (*sound_is_playing)(void *,MarvelCookedBytes,bool *);
    bool (*play_music_id)(void *,MarvelCookedBytes,bool loop,bool allow_resume,float volume);
    bool (*music_is_playing)(void *,bool *);
    bool (*stop_music)(void *,float fade_seconds);
    bool (*despawn_actor)(void *,MarvelStage01Id,SceneObject *);
    bool (*play_sound_index)(void *,int32_t,int32_t variant);
    bool (*sound_index_playing)(void *,int32_t,bool *);
    const MarvelStage01VOOps *vo;
    MarvelStage01VOCharacter *vo_characters;
    size_t vo_character_capacity;
    int32_t *vo_sound_scratch;
    size_t vo_sound_capacity;
    MarvelStage01NativeCameraEffects *camera; /* same room-owned selected actual camera */
} MarvelStage01CinematicProductOps;

typedef struct MarvelStage01NativeCinematicEffects {
    MarvelStage01IntroCastOwner *casts;
    const MarvelStage01NativeCinematicSections *sections;
    const MarvelStage01CinematicProductOps *product;
    MarvelStage01CinematicControllerSource flags;
    size_t native_vo_total; /* exact actual Level table count, supplied before configure */
    MarvelNYCutFadeFX fade; /* true selected controller FadeFX, not Scene/global Fader */
    uint8_t background[4];
    float render_offset[2],client_failsafe;
    MarvelNYCutPlayerPhase previous_phase;
    bool force_network_sync,bound,failed;
} MarvelStage01NativeCinematicEffects;

/* Configure for an actual armed native-cast owner, actual matched
 * typed source sections and genuine product providers, before driver
 * bind/Resolve. The selected source program and arrays remain retained.
 * Fills all remaining native typed inner and outer callbacks and the
 * source constructor's FSM uninitialized state; no Init, Reset, Tick,
 * lock/music side effect or asset load is performed. */
bool marvel_stage01_native_cinematic_effects_configure(
    MarvelStage01NativeCinematicEffects *,MarvelStage01IntroCastOwner *,
    const MarvelStage01NativeCinematicSections *,const MarvelStage01CinematicProductOps *,
    MarvelNYCutOps *,MarvelNYCutPlayerOps *);

#endif
