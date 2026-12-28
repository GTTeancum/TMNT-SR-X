#ifndef MARVEL_ORIGINAL_DAMAGE_STATE_H
#define MARVEL_ORIGINAL_DAMAGE_STATE_H
#include <stdbool.h>
#include <stdint.h>
typedef struct MarvelDamageStateActor MarvelDamageStateActor;
typedef struct MarvelDamageStateTaker MarvelDamageStateTaker;
typedef struct MarvelDamageStateHealthStat MarvelDamageStateHealthStat;
typedef enum MarvelDamageStateResult { MARVEL_DAMAGE_STATE_UNAVAILABLE=-1, MARVEL_DAMAGE_STATE_FALSE=0, MARVEL_DAMAGE_STATE_TRUE=1 } MarvelDamageStateResult;
typedef enum MarvelDamageStateTakerMethod {
    MARVEL_DAMAGE_TAKER_DEAD=20136,
    MARVEL_DAMAGE_TAKER_CAN_BE_HURT=20137,
    MARVEL_DAMAGE_TAKER_INVULNERABLE=20143,
    MARVEL_DAMAGE_TAKER_INVULNERABLE_BY_TIMER=20145
} MarvelDamageStateTakerMethod;
typedef enum MarvelDamageStateActorMethod {
    MARVEL_DAMAGE_CHARACTER_DEAD=5324, MARVEL_DAMAGE_CHARACTER_KO=5325,
    MARVEL_DAMAGE_CHARACTER_INVULNERABLE=5328, MARVEL_DAMAGE_CHARACTER_CAN_BE_HURT=5329,
    MARVEL_DAMAGE_HAZARD_DEAD=4492, MARVEL_DAMAGE_HAZARD_INVULNERABLE=4495,
    MARVEL_DAMAGE_HAZARD_CAN_BE_HURT=4500,
    MARVEL_DAMAGE_STATUE_DEAD=4561, MARVEL_DAMAGE_STATUE_CAN_BE_HURT=4562,
    MARVEL_DAMAGE_STATUE_INVULNERABLE=4566,
    MARVEL_DAMAGE_BREAKABLE_CAN_BE_HURT=4934, MARVEL_DAMAGE_PLAYER_CAN_BE_HURT=9448
} MarvelDamageStateActorMethod;
typedef enum MarvelDamageStateFieldOwner {
    MARVEL_DAMAGE_FIELD_CHARACTER, MARVEL_DAMAGE_FIELD_HAZARD, MARVEL_DAMAGE_FIELD_STATUE
} MarvelDamageStateFieldOwner;
typedef struct MarvelDamageStateOps {
    bool (*qualify_actor)(void *, MarvelDamageStateActor *, MarvelDamageStateActorMethod);
    bool (*qualify_taker)(void *, MarvelDamageStateTaker *, MarvelDamageStateTakerMethod);
    bool (*damage_taker_field)(void *, MarvelDamageStateActor *, MarvelDamageStateFieldOwner, MarvelDamageStateTaker **);
    bool (*health_stat)(void *, MarvelDamageStateTaker *, const MarvelDamageStateHealthStat **);
    bool (*virtual_health_hp)(void *, const MarvelDamageStateHealthStat *, int32_t *);
    bool (*can_be_hurt_field)(void *, MarvelDamageStateTaker *, bool *);
    bool (*invulnerable_field)(void *, MarvelDamageStateTaker *, bool *);
    bool (*invulnerability_timer_field)(void *, MarvelDamageStateTaker *, float *);
    bool (*virtual_visible_on_screen)(void *, MarvelDamageStateActor *, bool *);
    bool (*statue_fsm_is_in_state)(void *, MarvelDamageStateActor *, int32_t, bool *);
} MarvelDamageStateOps;
MarvelDamageStateResult marvel_original_damage_taker_state(const MarvelDamageStateOps *, void *, MarvelDamageStateTaker *, MarvelDamageStateTakerMethod);
MarvelDamageStateResult marvel_original_damage_actor_state(const MarvelDamageStateOps *, void *, MarvelDamageStateActor *, MarvelDamageStateActorMethod);
#endif
