#ifndef MARVEL_STAGE01_CINEMATIC_BRIDGE_H
#define MARVEL_STAGE01_CINEMATIC_BRIDGE_H

#include "cooked_story_stage01.h"
#include "cooked_cutscene_actions_live.h"

typedef enum MarvelNYCutPlayerPhase {
    MARVEL_NY_CUT_PLAYER_IDLE=0, MARVEL_NY_CUT_PLAYER_PLAYING=1,
    MARVEL_NY_CUT_PLAYER_FINISHED=2, MARVEL_NY_CUT_PLAYER_UNINITIALIZED=255
} MarvelNYCutPlayerPhase;

typedef struct MarvelNYCutPlayerView {
    MarvelNYCutPlayerPhase phase;
    bool authority, can_start_without_authority, network_host_synched, host_send_end;
    bool audio_initialized, editor, step_playing, force_paused, can_send_lock;
    /* forced_spawn_skips = native ForcedSpawnPos != Zero && opt-in flag. */
    bool forced_spawn_skips, stage_intro_disabled, start_active, start_on_reset;
    bool wait_override_present, wait_override;
    MarvelStage01Id active_scene;
    float time, client_failsafe;
} MarvelNYCutPlayerView;

typedef struct MarvelNYCutPlayerOps {
    void *ctx;
    bool (*view)(void *,MarvelStage01Id,MarvelNYCutPlayerView *);
    /* Actual conditional ApplyLockIfLevelStartCutscene: not editor,
     * Scene.Active exists, StartActive, ForcedSpawnPos==Zero, CanSendLock. */
    bool (*apply_level_start_spawner_lock)(void *,MarvelStage01Id);
    bool (*set_failsafe)(void *,MarvelStage01Id,float);
    bool (*base_reset)(void *,MarvelStage01Id);
    bool (*fade_reset)(void *,MarvelStage01Id);
    bool (*publish_cut_lock_flag)(void *,MarvelStage01Id,bool);
    bool (*set_time)(void *,MarvelStage01Id,float);
    bool (*disable_active_and_start_active)(void *,MarvelStage01Id);
    bool (*set_force_network_sync)(void *,MarvelStage01Id,bool);
    /* Publish the real FSM field, including its native previous convention.
     * No virtual state code: this bridge is the state-dispatch owner. */
    bool (*publish_state)(void *,MarvelStage01Id,MarvelNYCutPlayerPhase,bool reset);
    bool (*set_background_black)(void *,MarvelStage01Id);
    bool (*base_tick)(void *,MarvelStage01Id,float);
    bool (*scene_ready)(void *,MarvelStage01Id,bool *);
    bool (*fade_tick)(void *,MarvelStage01Id,float);
} MarvelNYCutPlayerOps;

typedef struct MarvelNYCutPlayerBridge {
    MarvelNYCutProgram *program;
    const MarvelNYCutOps *inner;
    const MarvelNYCutPlayerOps *outer;
    bool reset_done, failed;
} MarvelNYCutPlayerBridge;

/* Each bridge corresponds to one actual initialized CutscenePlayer. Use
 * this bridge OR the existing stage01_intro FSM/iterator, never both. */
bool marvel_ny_cut_player_reset(MarvelNYCutPlayerBridge *);
bool marvel_ny_cut_player_tick(MarvelNYCutPlayerBridge *,float dt);

typedef enum MarvelNYRoomIntroPhase {
    MARVEL_NY_ROOM_INTRO_EMPTY,
    MARVEL_NY_ROOM_INTRO_BOUND,
    MARVEL_NY_ROOM_INTRO_BUSY,
    MARVEL_NY_ROOM_INTRO_LIVE,
    MARVEL_NY_ROOM_INTRO_FAILED
} MarvelNYRoomIntroPhase;

typedef struct MarvelNYRoomIntroBridge {
    MarvelNYRoomIntroPhase phase;
    MarvelStage01Id actor,first_cast_target,scene,selected_cutscene;
    MarvelNYCutProgram program;
    MarvelNYCutPlayerBridge player;
} MarvelNYRoomIntroBridge;

/* Called from the first room's existing bind_hooks visit with the actual
 * IntroCutscene and Player0Spawn identities, before their Init. Zero the
 * caller-owned storage for this one actor incarnation. Retain it at a
 * stable address until genuine scene/actor retirement. This only binds
 * roles; no asset read, Cast Init, reset, tick or scene append happens. */
static inline bool marvel_ny_room_intro_bind(MarvelNYRoomIntroBridge *b,
                                             MarvelStage01Id actor,
                                             MarvelStage01Id first_cast_target)
{
    if (!b || b->phase!=MARVEL_NY_ROOM_INTRO_EMPTY || !actor ||
        !first_cast_target || actor==first_cast_target)
        return false;
    b->actor=actor;
    b->first_cast_target=first_cast_target;
    b->phase=MARVEL_NY_ROOM_INTRO_BOUND;
    return true;
}

/* At this actual actor's original reached Cutscene.Init, not at room
 * binding. Supply its real owning Scene and already selected persistent
 * Cutscene identity and complete typed decoded payload. Retain that same
 * payload, arrays, selected object and actual native providers through all
 * upcoming uses. Never reload a guessed path or borrow the illustration.
 * This is the inner Init (including its own Reset), not the later
 * actor Reset, a spawn, or a Stage/Level-complete receipt. Once attempted
 * it is not replayed after a failed decode, arm, or Init. */
bool marvel_ny_room_intro_init(MarvelNYRoomIntroBridge *,
    MarvelStage01Id scene,MarvelStage01Id actor,MarvelStage01Id selected_cutscene,
    MarvelCookedBytes payload,const MarvelNYCutBuffers *,MarvelCookedActionIssue *,
    const MarvelNYCutOps *,const MarvelNYCutPlayerOps *);

/* Same reached inner Init when the genuine selected resource already owns
 * a full typed parse. Transfer use of its arrays from the prepared value
 * to this one live bridge (their backing is not copied). The prepared
 * value is consumed before Init effects. Retain immutable decoded bytes
 * and the exclusively claimed writable arrays through this actor's lifetime. */
bool marvel_ny_room_intro_init_prepared(MarvelNYRoomIntroBridge *,
    MarvelStage01Id scene,MarvelStage01Id actor,MarvelStage01Id selected_cutscene,
    MarvelNYCutProgram *prepared,const MarvelNYCutOps *,const MarvelNYCutPlayerOps *);

/* Connect at this same actor's original Reset and ordinary Tick sites,
 * instead of running a second outer or inner cinematic driver. Actual
 * owner routing supplies the stable retained identities, not extra
 * gameplay getter observations. A false visited operation is not replayed
 * through the previous adapter. */
bool marvel_ny_room_intro_reset(MarvelNYRoomIntroBridge *,
    MarvelStage01Id scene,MarvelStage01Id actor,MarvelStage01Id selected_cutscene);
bool marvel_ny_room_intro_tick(MarvelNYRoomIntroBridge *,
    MarvelStage01Id scene,MarvelStage01Id actor,MarvelStage01Id selected_cutscene,float dt);


typedef struct MarvelNYIllustrationTickOps {
    void *ctx;
    bool (*menu_base_tick)(void *,MarvelStage01Id,float);
    bool (*dialog_tick)(void *,MarvelStage01Id,float);
    bool (*disconnect_on_start_if_set)(void *,MarvelStage01Id);
    bool (*owns_cutscene_player)(void *,MarvelStage01Id context,MarvelStage01Id actor);
    bool (*hold_to_skip_tick)(void *,MarvelStage01Id,float);
} MarvelNYIllustrationTickOps;

/* Only for actual CutsceneContext.Tick while the story bridge owns its
 * ticket. Story observe_illustration_tail reads this native published FSM
 * and actual Active/input AFTER these operations. Use no other Tick here. */
bool marvel_ny_illustration_context_tick(MarvelNYStoryStartup *,MarvelStage01Id,
    const MarvelNYIllustrationTickOps *,MarvelNYCutPlayerBridge *,float dt);

typedef struct MarvelNYCutSceneReadyOps {
    void *ctx;
    size_t (*seat_count)(void *);
    bool (*seat_at)(void *,size_t,MarvelStage01Id *);
    bool (*roster_ready)(void *,MarvelStage01Id seat,bool *);
    bool (*get_player)(void *,MarvelStage01Id scene,MarvelStage01Id seat,MarvelStage01Id *);
    bool (*player_ready)(void *,MarvelStage01Id live_player,bool *);
} MarvelNYCutSceneReadyOps;

/* Actual Scene.IsReadyForCutsceneLock. A ready seat NOT YET SPAWNED does
 * count; do not confuse this with Scene.Ready or normal spawn admission. */
bool marvel_ny_cinematic_scene_ready(const MarvelNYCutSceneReadyOps *,
                                    MarvelStage01Id scene,bool *);

typedef enum MarvelNYCutSpawnVisit {
    MARVEL_NY_CUT_SPAWN_UNAVAILABLE,
    MARVEL_NY_CUT_SPAWN_ORIGINAL_REFUSED,
    MARVEL_NY_CUT_SPAWN_ORIGINAL_RETURNED,
    MARVEL_NY_CUT_SPAWN_INCOMPLETE
} MarvelNYCutSpawnVisit;

typedef struct MarvelNYCutSpawnBridge {
    void *ctx;
    bool (*active_scene)(void *,MarvelStage01Id *);
    /* Actual original Scene2d.SpawnPlayer with the retained receiver,
       real PlayerInfo, requested position and both original flags.
       The owner preserves its eligibility, native pool/roster effects
       and original success-only participant notice. ORIGINAL_REFUSED
       is a genuine normal false return, not unsupported preparation. */
    MarvelNYCutSpawnVisit (*visit_original_scene_spawn_player)(
        void *,MarvelStage01Id scene,MarvelStage01Id participant,
        MarvelNYPosition requested,bool at_spawn_point,bool force_spawn);
} MarvelNYCutSpawnBridge;

/* Fits MarvelNYCutOps.spawn_player for the positively scoped authored
 * in-room forced single-seat action. Keep the actual scene and PlayerInfo
 * retained through this visit. The caller re-resolves its own original
 * PlayerCast after a genuine normal result, not from a fixed array or
 * a success-only output here. False can follow partial native effects;
 * do not retry, synthesize a guard decline or fall through to stock. */
bool marvel_ny_cinematic_spawn_player(void *,MarvelStage01Id seat,
                                        const float xyz[3],bool at_spawn,bool force);

#endif
