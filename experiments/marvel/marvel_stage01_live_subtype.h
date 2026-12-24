#ifndef MARVEL_STAGE01_LIVE_SUBTYPE_H
#define MARVEL_STAGE01_LIVE_SUBTYPE_H
#include "marvel_stage01_live_actor_dispatch.h"
#include "marvel_stage01_common_runtime.h"
#include "marvel_native_attack_owner.h"
typedef struct MarvelStage01SubtypeActor MarvelStage01SubtypeActor;
typedef struct MarvelStage01SubtypeRuntime MarvelStage01SubtypeRuntime;
typedef enum MarvelStage01SubtypeVisit {
    MARVEL_SUB_ENEMY_MOVEMENT_CONSTRUCT,MARVEL_SUB_ENEMY_SPAWN_FSM_INIT,
    MARVEL_SUB_ENEMY_LOAD_ATTACK_INSTANCES,MARVEL_SUB_ENEMY_SETUP_SPAWN_SEQUENCE,
    MARVEL_SUB_ENEMY_REGISTER_RELOADABLES,MARVEL_SUB_ENEMY_ATTACK_ACTION_FLAGS,
    MARVEL_SUB_RUSHER_INIT_ATTACKS,MARVEL_SUB_BOSS_INIT_ENRAGED_ATTACK,
    MARVEL_SUB_BOSS_INIT_OUTRO,MARVEL_SUB_BEETLE_INIT_BEAM,
    MARVEL_SUB_BREAKABLE_HURT_FLASH,MARVEL_SUB_NPC_RESET_RECIPIENTS,
    MARVEL_SUB_ENEMY_SETUP_ATTACKS_AND_RESET_INSTANCES,
    MARVEL_SUB_ENEMY_RESET_CURRENT_ATTACK_STEP,
    MARVEL_SUB_ENEMY_RESET_MOVEMENT_AND_FLYING,
    MARVEL_SUB_ENEMY_RESET_ROAM_TIMER,MARVEL_SUB_RUSHER_RESET_SHADOW,
    MARVEL_SUB_BOSS_RESET_SUMMONS_AND_AUDIO,MARVEL_SUB_BREAKABLE_RESET_SPAWNER_AND_STATE,
    MARVEL_SUB_BREAKABLE_RESET_CUBE_SAVE,
    MARVEL_SUB_POST_RESET,MARVEL_SUB_PRE_TICK,MARVEL_SUB_TICK,MARVEL_SUB_POST_TICK
} MarvelStage01SubtypeVisit;
typedef struct MarvelStage01SubtypeOps {
    void *ctx;
    bool (*effective_inputs)(void *,MarvelStage01SubtypeActor *,MarvelStage01NativeCharClassInputs *);
    bool (*owns_effective_source_class)(void *,const MarvelStage01SubtypeActor *);
    /* Actual concrete source subsystem visit, ordered at its original
     * class method. Required even when native body fields are directly set. */
    bool (*visit)(void *,MarvelStage01SubtypeActor *,MarvelStage01SubtypeVisit,float);
    bool (*read_tougher_enemies)(void *,const MarvelStage01SubtypeActor *,bool *,int *);
    bool (*read_enemy_passive_speed)(void *,const MarvelStage01SubtypeActor *,bool *);
    bool (*read_autoscroll_level)(void *,const MarvelStage01SubtypeActor *,bool *);
    /* Exact actual ActiveScene.GameObjectRegistry lookup of nonempty
     * original handle. True NULL is genuine absence, false unavailable. */
    bool (*read_registry_handle)(void *,const MarvelStage01SubtypeActor *,MarvelCookedGuid,SceneObject **);
    bool (*add_group_pool)(void *,MarvelStage01SubtypeActor *,const MarvelStage01TypedGroup *,int);
    bool (*owns_group_pool)(void *,const MarvelStage01SubtypeActor *,const MarvelStage01TypedGroup *,int);
    bool (*message)(void *,MarvelStage01SubtypeActor *,SceneObject *,int,const void *);
    void (*fault)(void *,MarvelStage01SubtypeActor *);
    /* Actual original NonPlayerCharacter.Reset direct message to
     * authentic source Pickup/Trigger receiver. Scoped class cannot
     * route through absent production wave owner. */
    bool (*send_registry_message)(void*,MarvelStage01SubtypeActor*,SceneObject*,int32_t);
} MarvelStage01SubtypeOps;
struct MarvelStage01SubtypeActor {
    MarvelStage01SubtypeRuntime *runtime;
    MarvelStage01LiveCharacter *actor;
    MarvelStage01NativeCharClassInputs inputs;
    MarvelCookedStageType type;
    const MarvelCookedRoleField *fields;size_t field_count;
    int original_max_hp,clip_count,clips[20];
    MarvelCookedBytes clip_keys[20]; /* source ID bound even if genuine missing name */
    const AttackStats *rusher_attacks[4];
    bool class_prepared,init_complete,failed,is_autoscroll;
    float debug_text_offset_y,block_timer,next_attack_delay,switch_flying_timer,flying_recover_timer;
    float burn_recovery,burn_detonation,proximity_timer,seek_failure_timer,movement_cooldown_timer;
    SceneObject *npc_death_fx;
    MarvelStage01LiveSpawner *source_spawner;
    bool npc_fall_in_hole_sound_played;
    bool grudge_reaction_active,burn_detonated,death_blink_started,
         rusher_first_attack,rusher_flipped,beam_starting,beam_recovering;
    float rusher_extra_speed,rusher_cooldown_factor,rusher_spawn_delay;
    int rusher_current_drop_count;
    const MarvelStage01TypedGroup *boss_group[3];int boss_group_size[3];
};
struct MarvelStage01SubtypeRuntime {
    MarvelStage01CommonRuntime *common;
    const MarvelCommonRuntimeClassOps *common_class_ops;
    MarvelStage01LiveFactoryOwner *factory;
    MarvelNativeAttackOwner *attacks;
    const MarvelStage01SubtypeOps *ops;
    MarvelStage01SubtypeActor *actors;size_t capacity;
    MarvelStage01LiveCharacterOps live_ops;
    bool configured,failed;
};
bool marvel_stage01_subtype_runtime_configure(MarvelStage01SubtypeRuntime *,MarvelStage01CommonRuntime *,
    const MarvelCommonRuntimeClassOps *,MarvelStage01LiveFactoryOwner *,MarvelNativeAttackOwner *,
    const MarvelStage01SubtypeOps *,MarvelStage01SubtypeActor *,size_t);
#endif
