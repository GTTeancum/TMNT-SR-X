#ifndef MARVEL_STAGE01_NATIVE_FIRST_LIVE_H
#define MARVEL_STAGE01_NATIVE_FIRST_LIVE_H
#include "marvel_stage01_character_info.h"
#include "marvel_native_attack_owner.h"
#include "marvel_stage01_first_live_settings.h"
#include "player.h"
typedef struct MarvelStage01DetachedBody MarvelStage01DetachedBody;
typedef struct MarvelSourceDirection { float x,y; } MarvelSourceDirection;

enum { MARVEL_STAGE01_NATIVE_ATTACK_LIST_CAPACITY=32 };
typedef enum MarvelStage01PlayerAttackSlot {
    MARVEL_SOURCE_FINISHER, MARVEL_SOURCE_SWING, MARVEL_SOURCE_SWING_CHARGED,
    MARVEL_SOURCE_AIR, MARVEL_SOURCE_TACKLE, MARVEL_SOURCE_DODGE_TACKLE,
    MARVEL_SOURCE_SPECIAL, MARVEL_SOURCE_SPRINT_PASSIVE,
    MARVEL_SOURCE_WEB_CAPTURED, MARVEL_SOURCE_WEB_GRAZED,
    MARVEL_SOURCE_SWINGING_KICK, MARVEL_SOURCE_WEB_DELIVERED,
    MARVEL_SOURCE_ATTACK_SLOT_COUNT
} MarvelStage01PlayerAttackSlot;
typedef struct MarvelStage01PlayerAttackBank {
    const AttackStats *standard[MARVEL_STAGE01_NATIVE_ATTACK_LIST_CAPACITY];
    const AttackStats *power[MARVEL_STAGE01_NATIVE_ATTACK_LIST_CAPACITY];
    const AttackStats *parry[MARVEL_STAGE01_NATIVE_ATTACK_LIST_CAPACITY];
    const AttackStats *nova_force[MARVEL_STAGE01_NATIVE_ATTACK_LIST_CAPACITY];
    size_t standard_count,power_count,parry_count,nova_force_count;
    const AttackStats *slot[MARVEL_SOURCE_ATTACK_SLOT_COUNT];
    const MarvelStage01CharacterInfo *character;
    bool complete;
} MarvelStage01PlayerAttackBank;
typedef struct MarvelStage01FixedHealth {
    uint64_t participant,hero_info;
    unsigned fixed_index;
    int32_t min_hp; /* PlayerHealthStat backing field, source ctor default */
    bool installed;
} MarvelStage01FixedHealth;

typedef enum MarvelStage01InputPredicate {
    MARVEL_PLAYER_SWAP, MARVEL_PLAYER_DODGE_BLOCK_PARRY, MARVEL_PLAYER_RISE,
    MARVEL_PLAYER_LAUNCH, MARVEL_PLAYER_JUMP, MARVEL_PLAYER_ATTACK,
    MARVEL_PLAYER_POWER_ATTACK, MARVEL_PLAYER_SPECIAL_ATTACK, MARVEL_PLAYER_HEAVY_ATTACK,
    MARVEL_PLAYER_HEAVY_HELD, MARVEL_PLAYER_FROZEN, MARVEL_PLAYER_ON_GROUND,
    MARVEL_PLAYER_KO, MARVEL_PLAYER_FLYING, MARVEL_PLAYER_SPRINT_FAILED,
    MARVEL_PLAYER_SPRINT_PASSIVE_ACTIVE, MARVEL_PLAYER_SPRINT_ROOM_EXIT,
    MARVEL_PLAYER_SPRINT_ROOM_EXIT_STOP, MARVEL_PLAYER_SPRINT_DURATION_STOP,
    MARVEL_PLAYER_SPRINT_ANALOG_FLICK
} MarvelStage01InputPredicate;
typedef enum MarvelStage01LocomotionVisit {
    MARVEL_PLAYER_MOVEMENT_REVERSAL, MARVEL_PLAYER_DODGE,
    MARVEL_PLAYER_TRY_STANDARD_ATTACK,
    MARVEL_PLAYER_CHECK_HEAVY, MARVEL_PLAYER_SELECT_MOVEMENT_STATE,
    MARVEL_PLAYER_SPRINT_START, MARVEL_PLAYER_SPRINT_UPDATE,
    MARVEL_PLAYER_DO_SPRINT_CHECK, MARVEL_PLAYER_TRY_HEAVY_SWING,
    MARVEL_PLAYER_KILL, MARVEL_PLAYER_START_SPRINT_PASSIVE,
    MARVEL_PLAYER_UPDATE_SPRINT_PASSIVE, MARVEL_PLAYER_END_SPRINT_PASSIVE,
    MARVEL_PLAYER_TRY_TACKLE, MARVEL_PLAYER_SPRINT_RESET,
    MARVEL_PLAYER_UPDATE_FLYING, MARVEL_PLAYER_WEB_LAND_RESET
} MarvelStage01LocomotionVisit;

typedef struct MarvelStage01NativeFirstLiveOps {
    void *ctx;
    const MarvelStage01CharacterInfoOwner *character_owner;
    /* Actual original detached class Init precedes PlayerManager ctor.
     * A canonical source CharacterManager/BodyOwner lease may qualify only
     * detached dispatch; selected CharacterInfo remains unavailable. */
    bool (*owns_detached_catalog)(void*);
    /* Actual current globally retained CharacterInfo of exact fixed HeroInfo. */
    bool (*read_character_info)(void *,MarvelStage01DetachedBody *,const MarvelStage01CharacterInfo **);
    /* Exact retained native emitter mount and global source catalog. Attack
     * lookup executes actual reached GetAttack and Init before returning. */
    bool (*read_attack_owner)(void *,MarvelStage01DetachedBody *,const MarvelNativeAttackOwner **);
    /* Reached fixed HeroInfo source lookup/getter/setter operations. */
    bool (*read_fixed_hero)(void *,uint64_t participant,unsigned fixed_index,uint64_t *hero_info);
    bool (*read_hero_hp)(void *,uint64_t hero_info,int32_t *);
    bool (*read_hero_max_hp)(void *,uint64_t hero_info,int32_t *);
    bool (*write_hero_hp)(void *,uint64_t hero_info,int32_t);
    bool (*write_hero_max_hp)(void *,uint64_t hero_info,int32_t);
    bool (*read_stage_present)(void *,bool *);
    bool (*read_stage_prologue)(void *,bool *);
    /* Actual DamageTaker reference replacement and continued ownership. */
    bool (*install_damage_taker_health)(void *,MarvelStage01DetachedBody *,MarvelStage01FixedHealth *);
    bool (*owns_damage_taker_health)(void *,MarvelStage01DetachedBody *,const MarvelStage01FixedHealth *);
    bool (*read_camera_horizontal_direction)(void *,MarvelStage01DetachedBody *,int32_t *);
    const MarvelStage01FirstLiveSettings *settings;
    bool (*owns_original_settings)(void *,MarvelStage01DetachedBody *,const MarvelStage01FirstLiveSettings *);
    bool (*set_flipped)(void *,MarvelStage01DetachedBody *,bool);
    bool (*read_status_slow)(void *,MarvelStage01DetachedBody *,bool *);
    bool (*show_slow_effect)(void *,MarvelStage01DetachedBody *);
    bool (*stop_hero_swap_trail)(void *,MarvelStage01DetachedBody *);
    bool (*read_current_hero_index)(void *,MarvelStage01DetachedBody *,unsigned *);
    /* False return is unavailable; result false is actual original false. */
    bool (*predicate)(void *,MarvelStage01DetachedBody *,MarvelStage01InputPredicate,bool *);
    bool (*visit)(void *,MarvelStage01DetachedBody *,MarvelStage01LocomotionVisit,
        float dt,bool argument,MarvelSourceDirection direction,bool *result);
    bool (*read_direction)(void *,MarvelStage01DetachedBody *,MarvelSourceDirection *);
    /* Source FlyingHelper.UpdateFlyingMovementSpeeds only, called with
     * actual reached acceleration/direction predicate/dt. Grounded
     * HandleMovement source writes live native field directly. */
    bool (*update_flying_movement)(void *,MarvelStage01DetachedBody *,float accel,bool moving,float dt);
    bool (*read_sprint_direction)(void *,MarvelStage01DetachedBody *,float *);
    bool (*read_movement_factor)(void *,MarvelStage01DetachedBody *,float *);
    /* Actual detached source Player.Init PlayerThrownOnOthers getter only.
     * True source global published singleton may still be inside Load.Init.
     * Selected source/gameplay lookups continue strict complete Init proof. */
    bool (*read_reached_init_named_attack)(void*,MarvelStage01DetachedBody*,MarvelCookedBytes,const AttackStats**);
} MarvelStage01NativeFirstLiveOps;

bool marvel_stage01_first_live_setup_attacks(MarvelStage01DetachedBody *);
bool marvel_stage01_first_live_named_attack(MarvelStage01DetachedBody *,MarvelCookedBytes,const AttackStats **);
bool marvel_stage01_first_live_install_health(MarvelStage01DetachedBody *,uint64_t,unsigned);
bool marvel_stage01_first_live_health_read(MarvelStage01DetachedBody *,int32_t *,int32_t *);
bool marvel_stage01_first_live_health_set_hp(MarvelStage01DetachedBody *,int32_t);
bool marvel_stage01_first_live_health_set_max_hp(MarvelStage01DetachedBody *,int32_t);
bool marvel_stage01_first_live_health_reset_stat(MarvelStage01DetachedBody *,bool reset_hp);
/* Original first activation: Activate(null,null,0), not alternate swaps. */
bool marvel_stage01_first_live_activate(MarvelStage01DetachedBody *);
bool marvel_stage01_first_live_play_animation(MarvelStage01DetachedBody *,const char *,bool,float);
bool marvel_stage01_first_live_dispatch_ready(const MarvelStage01NativeFirstLiveOps *);
bool marvel_stage01_first_live_state(MarvelStage01DetachedBody *,Scene *,unsigned,int,float);
const char *marvel_stage01_first_live_idle_anim(const Character *);
bool marvel_stage01_first_live_is_ko(const Character *);
bool marvel_stage01_first_live_is_knockdown(const Character *);
bool marvel_stage01_first_live_is_hurt(const Character *);
#endif
