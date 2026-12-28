#ifndef MARVEL_ORIGINAL_PLAYER_CONSTRUCTOR_PREFIX_H
#define MARVEL_ORIGINAL_PLAYER_CONSTRUCTOR_PREFIX_H
#include "marvel_original_animation_constructors.h"

/* Original Player constructor #9581 [0000,00f4), before parent
 * Character ctor. Shared class field identifiers are actual source
 * fields, not supplied authored hero IDs. */
typedef enum MarvelOriginalPlayerCtorRefField {
    MARVEL_CTOR_SPRINT,MARVEL_CTOR_HERO_SWAP_TRAIL,MARVEL_CTOR_SPAWN_ID_ANIMATOR,
    MARVEL_CTOR_SWAP_IN_FX,MARVEL_CTOR_SWAP_OUT_FX,MARVEL_CTOR_GROUND_IMPACT_TARGETS,
    MARVEL_CTOR_TEAM_WAITING_IDS,MARVEL_CTOR_TEAM_ACTIVATED_IDS,MARVEL_CTOR_FLY_DOUBLE_TAP,
    MARVEL_CTOR_ATTACKS,MARVEL_CTOR_POWER_ATTACKS,MARVEL_CTOR_PARRY_ATTACKS
} MarvelOriginalPlayerCtorRefField;
typedef enum MarvelOriginalPlayerCtorZeroField {
    MARVEL_CTOR_INITIAL_INPUT_DIR,MARVEL_CTOR_ROOM_EXIT_TARGET,
    MARVEL_CTOR_SWAP_FX_OFFSET,MARVEL_CTOR_CLIMB_OUT_POS
} MarvelOriginalPlayerCtorZeroField;
typedef struct MarvelOriginalPlayerCtorPrefixOps {
    void *ctx;
    const MarvelOriginalAnimatorConstructorOps *animator; /* R186 */
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*reserve_sprint)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    /* Complete actual #9827 PlayerSprint ctor calls Object::.ctor only. */
    bool (*sprint_object_ctor)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*store_ref_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalPlayerCtorRefField,MarvelOriginalAnimatorRef);
    /* Actual framework Vector2.Zero or Vector3.Zero getter/store pair,
     * typed field proof (climb-out is Vector3). */
    bool (*store_zero_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalPlayerCtorZeroField);
    bool (*store_cutscene_collisions_enabled)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
    bool (*store_next_state)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t);
    bool (*store_last_show_player_id_time)(void *,const MarvelOriginalAnimatedObjectCall *,float);
    bool (*store_state_before_deactivated)(void *,const MarvelOriginalAnimatedObjectCall *,uint8_t);
    /* Actual #2348 Trail constructor including actual child MotionTrail
     * source ownership; complete external child ctor, not allocation
     * stub or render/FX activity here. */
    bool (*new_trail)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t,float,int32_t,MarvelOriginalAnimatorRef *);
    bool (*reserve_animator)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalPlayerCtorRefField,unsigned,MarvelOriginalAnimatorCall *);
    bool (*engine_settings)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*max_players)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,int32_t *);
    /* Exactly typed List<GameObject2d>, List<Byte>(capacity), or
     * List<PlayerAttackStats> constructors according to source field.
     * Capacity flag distinguishes source parameterless overload. */
    bool (*new_typed_list)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalPlayerCtorRefField,bool,int32_t,MarvelOriginalAnimatorRef *);
    bool (*player_jump_literal)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*new_double_tap_track_action)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
} MarvelOriginalPlayerCtorPrefixOps;
bool marvel_original_player_constructor_prefix(const MarvelOriginalPlayerCtorPrefixOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
