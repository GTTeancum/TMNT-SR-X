#ifndef MARVEL_STAGE01_NATIVE_BODY_MATERIALIZER_H
#define MARVEL_STAGE01_NATIVE_BODY_MATERIALIZER_H

#include "marvel_stage01_native_charclass.h"
#include "marvel_stage01_body_native_resources.h"
#include "marvel_stage01_native_player_states.h"
#include "marvel_stage01_native_pool_registry.h"
#include "marvel_stage01_native_first_live.h"
#include "marvel_stage01_native_common_actor.h"
#include "marvel_stage01_native_hero_class.h"

typedef struct MarvelStage01DetachedBody MarvelStage01DetachedBody;
typedef struct MarvelStage01NativeBodyOwner MarvelStage01NativeBodyOwner;
typedef struct MarvelStage01HeroInitialPlan MarvelStage01HeroInitialPlan;
typedef struct MarvelStage01HeroInitialComponents MarvelStage01HeroInitialComponents;

typedef enum MarvelStage01NativeBodyPhase {
    MARVEL_NATIVE_BODY_EMPTY, MARVEL_NATIVE_BODY_ALLOCATED,
    MARVEL_NATIVE_BODY_CONSTRUCTED, MARVEL_NATIVE_BODY_INITIALIZING,
    MARVEL_NATIVE_BODY_READY, MARVEL_NATIVE_BODY_FAULT,
    MARVEL_NATIVE_BODY_RETIRING
} MarvelStage01NativeBodyPhase;

/* Actual original constructor/default values carried in native Character.
 * Typed body fields and native CharClass are separate. No stock HP,
 * arcade/PF defaults or placeholder component ownership. */
typedef struct MarvelStage01NativeCtorValues {
    uint64_t source_constructor_owner;
    Scene *actual_initial_scene; /* genuine detached context; may be NULL */
    Vec3 physical_position;
    float scale;
    int32_t hp,min_hp,max_hp;
    bool active,visible,body_enabled,can_be_hurt,can_do_damage;
    bool can_be_pushed,can_pushback_be_mirrored,displacement_enabled;
    bool boundary_x,boundary_y,camera_top,camera_bottom;
    int32_t camera_margin_override_x;
    bool base_keep_from_pool_removal;
} MarvelStage01NativeCtorValues;

typedef enum MarvelStage01BodyInitVisit {
    MARVEL_NATIVE_BODY_CTOR_TYPED, /* source subtype/base construction + all typed field setters */
    MARVEL_NATIVE_BODY_ACTOR_INIT_BEFORE_ANIMATOR, /* Actor2d body, FSM.Init, AddStates, base */
    MARVEL_NATIVE_BODY_ACTOR_INIT_AFTER_ANIMATOR, /* actual Animator subscriptions/base tail */
    MARVEL_NATIVE_BODY_CHARACTER_AFTER_CLIPS, /* real overlay attach, damage/freezable/etc, shadow/flash */
    MARVEL_NATIVE_BODY_PLAYER_BEFORE_THROWN, /* colors, pulse, replication/ring/trail, actual Grab HUD Init/Reset */
    MARVEL_NATIVE_BODY_PLAYER_AFTER_THROWN, /* actual AttackList.AddReloadableAssetUser */
    MARVEL_NATIVE_BODY_SUBCLASS_INIT, /* actual concrete virtual Init tail */
    MARVEL_NATIVE_BODY_SUBCLASS_BEFORE_PLAYER_INIT /* actual SilverSurfer source ID binding before base */
} MarvelStage01BodyInitVisit;

typedef enum MarvelStage01BodyActorVisit {
    MARVEL_NATIVE_BODY_RESET_BEFORE_PLAYER_ANIMS, /* source Player-specific prefix BEFORE Character.Reset, after cleared PlayerInfo */
    MARVEL_NATIVE_BODY_RESET_GRAB_DETECTION, /* actual GenerateDamageInfo from retained named attack; payload exact AttackStats */
    MARVEL_NATIVE_BODY_RESET_BEFORE_COMBAT_RING, /* after body flags/team target, before original ring.Reset */
    MARVEL_NATIVE_BODY_RESET_AFTER_PLAYER_ANIMS, /* source remainder before SelectStartState(true) */
    MARVEL_NATIVE_BODY_RESET_WEB_SWING,
    MARVEL_NATIVE_BODY_RESET_WEB_ROPE_HIDE,
    MARVEL_NATIVE_BODY_POSTRESET,
    MARVEL_NATIVE_BODY_LOAD,
    MARVEL_NATIVE_BODY_JUSTSPAWN_BASE,
    MARVEL_NATIVE_BODY_PRETICK,
    MARVEL_NATIVE_BODY_TICK, /* source Player-specific Tick prefix AFTER CurrentHeroInfo gate up to Character.Tick */
    MARVEL_NATIVE_BODY_TICK_EARLY, /* source room exit, crush/prediction, trail BEFORE CurrentHeroInfo gate */
    MARVEL_NATIVE_BODY_TICK_AFTER_COMMON, /* source Player.Tick suffix AFTER Character.Tick */
    MARVEL_NATIVE_BODY_POSTTICK, /* source Player.PostTick suffix AFTER Character.PostTick */
    MARVEL_NATIVE_BODY_FREEZE_TICK,
    MARVEL_NATIVE_BODY_VISIBILITY,
    MARVEL_NATIVE_BODY_MESSAGE,
    MARVEL_NATIVE_BODY_LOSE_FOCUS,
    MARVEL_NATIVE_BODY_REGAIN_FOCUS,
    MARVEL_NATIVE_BODY_POST_REGAIN_FOCUS,
    MARVEL_NATIVE_BODY_ADD_MESSAGE_LINKS,
    MARVEL_NATIVE_BODY_UNINIT,
    MARVEL_NATIVE_BODY_SUBCLASS_TICK,
    MARVEL_NATIVE_BODY_SOURCE_CRUSH_TELEPORT,
    MARVEL_NATIVE_BODY_SOURCE_TOGGLE_FLYING,
    MARVEL_NATIVE_BODY_SOURCE_HP_RECOVERED,
    MARVEL_NATIVE_BODY_SOURCE_TEAM_PASSIVE,
    MARVEL_NATIVE_BODY_SOURCE_AMMO_REFILLED,
    MARVEL_NATIVE_BODY_SOURCE_STOP_GRAB_RECOVERY,
    MARVEL_NATIVE_BODY_SOURCE_SHOW_PLAYER_ID,
    MARVEL_NATIVE_BODY_SOURCE_COMBO_ZERO,
    MARVEL_NATIVE_BODY_SOURCE_SPECIAL_HOLD,
    MARVEL_NATIVE_BODY_SOURCE_SPECIAL_FREEZE,
    MARVEL_NATIVE_BODY_SOURCE_ENERGY_GAIN_FX,
    MARVEL_NATIVE_BODY_SOURCE_AMMO_GAIN_FX,
    MARVEL_NATIVE_BODY_SOURCE_NOVA_PASSIVE_CONSUME,
    MARVEL_NATIVE_BODY_SOURCE_WEB_PULL_BREAK
} MarvelStage01BodyActorVisit;

/* Actual class-specific source implementation. Native body can reuse
 * native Character operations only with verified equivalent semantics.
 * State0/1, exact source FSM change, native synchronous animation binding,
 * common setter ordering are implemented in High. Remaining actual
 * states/typed component lifecycles must be present in this provider,
 * not a stock PlayerVT or fabricated default success. */
typedef struct MarvelStage01NativeBodySourceOps {
    void *ctx;
    bool (*owns_original_dispatch)(void *,const MarvelStage01BodyLease *,
        const CharacterVT *actual_character_dispatch,unsigned source_state_count);
    const CharacterVT *character_dispatch; /* real source-backed common/combat callbacks */
    bool (*implements_source_state)(void *,MarvelStage01BodyClass,unsigned state);
    bool (*run_original_state)(void *,MarvelStage01DetachedBody *,Scene *,uint8_t,int,float);
    bool (*init_visit)(void *,MarvelStage01DetachedBody *,MarvelStage01BodyInitVisit);
    bool (*read_ctor_values)(void *,MarvelStage01DetachedBody *,MarvelStage01NativeCtorValues *);
    /* MESSAGE receives actual native transport ID + sender/payload.
     * Provider authenticates and maps reached source semantics, never
     * compares unrelated Marvel and TMNT numeric message IDs. */
    bool (*actor_visit)(void *,MarvelStage01DetachedBody *,Scene *,MarvelStage01BodyActorVisit,
                        float,SceneObject *,int,const void *);
    bool (*animation_message)(void *,MarvelStage01DetachedBody *,const Animator *,const char *);
    bool (*component_visit)(void *,MarvelStage01DetachedBody *,const void *,MarvelStage01CommonComponentPhase,float);
    bool (*component_pause)(void *,MarvelStage01DetachedBody *,bool);
    /* Native Scene setter: exact source Unregister(false), assign Scene,
     * source Register(actual Id) even if repeated same scene. */
    bool (*unregister_original)(void *,MarvelStage01DetachedBody *,Scene *);
    bool (*register_original)(void *,MarvelStage01DetachedBody *,Scene *);
    bool (*unlink_all_original_messages)(void *,MarvelStage01DetachedBody *);
    bool (*clear_original_creator)(void *,MarvelStage01DetachedBody *);
    bool (*read_local_datetime_ticks)(void *,int64_t *); /* actual DateTime.Now equivalent */
    bool (*has_active_collision_manager)(void *,MarvelStage01DetachedBody *,bool *);
    bool (*invalidate_original_game_object)(void *,MarvelStage01DetachedBody *);
    bool (*invalidate_original_rigid_body)(void *,MarvelStage01DetachedBody *);
    bool (*cleanup_original_linked_children)(void *,MarvelStage01DetachedBody *);
    bool (*reset_original_prediction)(void *,MarvelStage01DetachedBody *);
    bool (*read_original_authority)(void *,MarvelStage01DetachedBody *,bool *);
    bool (*read_original_editor)(void *,bool *);
    bool (*detect_original_cutscene_lock)(void *,MarvelStage01DetachedBody *);
    bool (*play_original_idle)(void *,MarvelStage01DetachedBody *);
    bool (*set_original_force_network_sync)(void *,MarvelStage01DetachedBody *,bool);
    /* Actual original retained fixed source HeroInfo lookup, no selected
     * slot fallback. Selected request carries HeroInfo/CharacterInfo
     * identities, runtime catalog/palette and exact template. */
    bool (*read_actual_fixed_hero_ref)(void *,MarvelSceneIdentity participant,unsigned,
                                        MarvelSceneIdentity *hero_info);
    /* The original CharacterInfo getter is reached only after both
     * fixed and alternate HeroInfo references have been stored. */
    bool (*read_actual_hero_character)(void *,MarvelSceneIdentity participant,
        MarvelSceneIdentity hero_info,MarvelStage01BodySelectedRequest *);
    bool (*read_actual_hero_palette)(void *,MarvelSceneIdentity hero_info,int32_t *);
    bool (*read_actual_hero_limit)(void *,MarvelSceneIdentity,unsigned *);
    bool (*read_original_player_id)(void *,MarvelSceneIdentity,int32_t *);
    bool (*set_original_just_swapped)(void *,MarvelSceneIdentity,bool);
    bool (*install_original_fixed_health_stat)(void *,MarvelStage01DetachedBody *,MarvelSceneIdentity,unsigned);
    bool (*setup_original_attacks)(void *,MarvelStage01DetachedBody *);
    bool (*activate_original_player)(void *,MarvelStage01DetachedBody *); /* null/null/0 */
    bool (*play_original_spawn_sound)(void *,MarvelStage01DetachedBody *,MarvelSceneIdentity character_info);
    /* Actual pool/room/native consumers withdrawn and safe full source
     * Uninit of this allocation, including any partial original visit. */
    bool (*owns_safe_uninit)(void *,MarvelStage01DetachedBody *);
    /* Release previous source references at actual Reset/null attach;
     * source native stored identities are explicitly cleared. */
    bool (*clear_original_player_references)(void *,MarvelStage01DetachedBody *);
    /* Abort actual product scheduler after any reached void-ABI failure;
     * body backing remains retained. No raw Active/stock recovery. */
    void (*report_product_failure)(void *,MarvelStage01DetachedBody *,const char *);
} MarvelStage01NativeBodySourceOps;

typedef struct MarvelStage01NativeBodyPlan {
    const MarvelStage01BodyLease *lease;
    MarvelStage01BodyNativeRegistry *assets;
    const MarvelStage01NativeCharClassInputs *class_inputs;
    const MarvelStage01NativeCharClassProof *class_proof;
    const MarvelStage01NativeBodySourceOps *source;
    const MarvelStage01NativeFirstLiveOps *first_live;
    const MarvelStage01NativeCommonActorOps *common_ops;
    const MarvelStage01HeroInitialPlan *hero_initial; /* real per-body source ring/flash/menu init */
    void *common_runtime_ctx;
    bool (*attach_common_runtime)(void *,MarvelStage01DetachedBody *,const MarvelStage01NativeCommonActorOps **);
} MarvelStage01NativeBodyPlan;

/* Real stable native Player allocation (Player is first). Distinct
 * source animator instances and per-source state are not TMNT Player's
 * six action buffers, mutant data, overlay UI or fabricated TCHR. */
struct MarvelStage01DetachedBody {
    Player player;
    MarvelStage01NativeBodyOwner *owner;
    const MarvelStage01NativeBodyPlan *plan;
    /* Stack-owned only during synchronous original common Actor2d/
     * Character.Init, actual complete lease begin/end. NULL otherwise. */
    const MarvelStage01BodyNativeReadBatch *common_init_batch;
    bool source_reset_batch_active;
    uint64_t allocation_generation;
    MarvelCookedGuid source_instance_guid; /* fresh actual original pooled object identity */
    MarvelStage01NativeBodyPhase phase;
    CharacterVT native_character_dispatch;
    MarvelStage01HeroInitialComponents *hero_components;
    MarvelStage01NativeCommonActor common;
    MarvelStage01NativeCommonActorInput common_input;
    MarvelStage01NativeAnimatedInput common_animated_input;
    MarvelStage01CommonCharacterFields common_fields;
    const MarvelNativeHeroClassSpec *source_class;
    MarvelNativeHeroStateBinding source_states[MARVEL_NATIVE_HERO_MAX_STATES];
    unsigned source_state_count, action_buffer_count;
    float action_back_buffers[MARVEL_NATIVE_SOURCE_SPIDERMAN_BUFFER_COUNT];
    int32_t character_clip[MARVEL_STAGE01_CHARACTER_INIT_CLIPS];
    int32_t silhouette_source_label_index, web_idle_clip, web_grazed_clip;
    Animator special_hud,spawn_hud,swap_out,swap_in,web_tip;
    MarvelStage01BodyNativeResourceView primary_view,special_hud_view,spawn_hud_view,swap_view,
        shadow_view,web_view,throw_attack_view,grab_detection_view,grab_menu_view,grab_button_view;
    int32_t swap_out_clip,swap_in_clip;
    bool has_overlay,has_shadow,has_web,base_scene_object,source_saveable;
    bool source_base_keep,disposed_time_observed,source_force_network_sync;
    bool source_animation_messages_enabled,source_reenable_animation_messages;
    int64_t disposed_time;
    MarvelSceneIdentity player_info,fixed_hero,alternate_hero,character_info,alternate_character_info;
    MarvelSceneIdentity source_current_cutscene;
    bool source_hidden_by_cinematic;
    MarvelStage01BodySelectedView selected_draw;
    float nova_force_time_remaining,web_pull_unroll_timer,last_show_player_id_time;
    MarvelStage01FixedHealth fixed_health;
    MarvelStage01PlayerAttackBank source_attacks;
    const MarvelStage01CharacterInfo *source_character_info;
    char effective_idle[128];
    uint8_t source_state_before_deactivated,source_delay_next_state;
    bool source_hero_swap_attacked,source_team_swap_active,source_is_flying;
    unsigned source_current_attack_step;
    float source_time_since_attack,source_hero_swap_cancel_window,source_delay_activation_timer;
    int32_t old_energy,old_ammo;
    uint32_t collide_with_tiles;
    char source_name[128];
};

struct MarvelStage01NativeBodyOwner {
    MarvelStage01DetachedBody **allocations; /* retained zeroed product storage */
    size_t capacity;
    uint64_t *allocation_serial; /* survives all pool and scene recreation */
    bool failed;
    /* Optional explicit guest diagnostic words [stage, allocation_low32].
     * Observation only; no change to allocation/source/lifecycle gates. */
    volatile uint32_t *diagnostic_progress;
    void *serial_ctx;
    bool (*next_allocation_serial)(void*,uint64_t*);
};
typedef enum MarvelNativeBodyDiagnosticStage {
    MARVEL_HERO_DIAG_ENTER=1,MARVEL_HERO_DIAG_LEASE_VALID,
    MARVEL_HERO_DIAG_DISPATCH_VALID,MARVEL_HERO_DIAG_CLASS_VALID,
    MARVEL_HERO_DIAG_ALLOCATED,MARVEL_HERO_DIAG_RESOURCES_CTOR,
    MARVEL_HERO_DIAG_CTOR_VALUES,MARVEL_HERO_DIAG_COMMON_INIT,
    MARVEL_HERO_DIAG_PLAYER_ANIMATORS,MARVEL_HERO_DIAG_PLAYER_COMPONENTS,
    MARVEL_HERO_DIAG_THROWN_ATTACK,MARVEL_HERO_DIAG_SUBCLASS_INIT,
    MARVEL_HERO_DIAG_DISPOSE_INACTIVE,MARVEL_HERO_DIAG_READY
} MarvelNativeBodyDiagnosticStage;

/* Caller is actual original global pool materializer, with exact
 * authenticated retained input and independently complete native assets.
 * On success real stable, initialized/disposed/inactive/non-saveable
 * Player allocation returned; caller then appends same actual pool row
 * and publishes native registry proof. Failure after side effects leaves
 * allocation retained and owner failed for actual Uninit, never retry. */
bool marvel_stage01_native_materialize_detached_player(MarvelStage01NativeBodyOwner *,
    const MarvelStage01NativeBodyPlan *,Player **);
bool marvel_stage01_native_materialized_body(MarvelStage01NativeBodyOwner *,
    const Player *,MarvelStage01DetachedBody **);
bool marvel_stage01_native_body_allocation_generation(void *,const Player *,uint64_t *);
bool marvel_stage01_native_body_recorded_disposed_time(void *,const Player *,int64_t *);
bool marvel_stage01_native_body_owns_materialization(void *,const MarvelStage01PoolTemplateRow *,
    const Player *,uint64_t);
/* Only a same synchronous exact template pool proof. Full retained
 * source lease and source dispatch qualified at begin; each actual
 * native body/plan/allocation checked independently; full lease
 * requalified at end. No open batch survives the synchronous reader. */
typedef struct MarvelNativeBodyPoolReadBatch {
    MarvelStage01BodyNativeReadBatch resources;
    const MarvelStage01NativeBodyPlan *plan;
    const MarvelStage01PoolTemplateRow *row;
    unsigned states;
} MarvelNativeBodyPoolReadBatch;
bool marvel_stage01_native_body_pool_batch_begin(MarvelNativeBodyPoolReadBatch *,
    const MarvelStage01NativeBodyPlan *,const MarvelStage01PoolTemplateRow *);
bool marvel_stage01_native_body_pool_batch_member(const MarvelNativeBodyPoolReadBatch *,void *,const Player *,uint64_t);
bool marvel_stage01_native_body_pool_batch_end(MarvelNativeBodyPoolReadBatch *);
bool marvel_stage01_native_body_resource_scope_live(const MarvelStage01DetachedBody *);
bool marvel_stage01_native_body_retire(MarvelStage01NativeBodyOwner *,Player *,uint64_t);

/* Actual lifecycle provider entrypoints for High placement. Native
 * ctx is stable materializer owner, no generic stock PlayerInit. */
bool marvel_stage01_native_body_attach_scene(void *,Player *,Scene *);
bool marvel_stage01_native_body_base_scene(void *,Player *,bool);
bool marvel_stage01_native_body_set_disposed(void *,Player *,bool);
bool marvel_stage01_native_body_clear_creator(void *,Player *);
bool marvel_stage01_native_body_reset(void *,Player *);
bool marvel_stage01_native_body_post_reset(void *,Player *);
bool marvel_stage01_native_body_load(void *,Player *);
bool marvel_stage01_native_body_just_spawned(void *,Player *);
bool marvel_stage01_native_body_active(void *,Player *,bool);
/* Source RigidBody.Enabled is distinct from GameObject2d.Active. */
bool marvel_stage01_native_body_set_enabled(MarvelStage01DetachedBody *,bool);
bool marvel_stage01_native_body_owns_ordinary_spawn(void *,const Player *,MarvelSceneIdentity);
bool marvel_stage01_native_body_change_state(MarvelStage01DetachedBody *,uint8_t source_state);
bool marvel_stage01_native_body_set_player_info(MarvelStage01DetachedBody *,MarvelSceneIdentity);
bool marvel_stage01_native_body_clear_action_buffers(MarvelStage01DetachedBody *);
/* Actual CommonActor source owner adapters for retained live Player stat and
 * source FSM; common owner context still authenticates native allocation. */
bool marvel_stage01_native_body_common_external_health(void *,const MarvelStage01NativeCommonActor *,bool *);
bool marvel_stage01_native_body_common_run_state(void *,MarvelStage01NativeCommonActor *,uint8_t,int,float);
bool marvel_stage01_native_body_common_reset_health(MarvelStage01NativeCommonActor *,bool);
bool marvel_stage01_native_body_common_add_states(void *,MarvelStage01NativeCommonActor *,unsigned *);
bool marvel_stage01_native_body_common_known_bool(const MarvelStage01NativeCommonActor *,
    MarvelStage01CommonBool,bool *handled,bool *value);
bool marvel_stage01_native_body_common_read_gravity(void *,const MarvelStage01NativeCommonActor *,float *,float *);
bool marvel_stage01_native_body_animated_set_active(void *,MarvelStage01NativeAnimatedBase *,bool);
bool marvel_stage01_native_body_animated_set_position(void *,MarvelStage01NativeAnimatedBase *,Vec3);
bool marvel_stage01_native_body_animated_set_flipped(void *,MarvelStage01NativeAnimatedBase *,bool);
bool marvel_stage01_native_body_animated_set_force_sync(void *,MarvelStage01NativeAnimatedBase *,bool);
#endif
