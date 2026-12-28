#include "marvel_original_damage_state.h"
#define U MARVEL_DAMAGE_STATE_UNAVAILABLE
#define F MARVEL_DAMAGE_STATE_FALSE
#define T MARVEL_DAMAGE_STATE_TRUE
static MarvelDamageStateResult taker_query(const MarvelDamageStateOps *o, void *c, MarvelDamageStateTaker *t, MarvelDamageStateTakerMethod m) {
    const MarvelDamageStateHealthStat *h;
    int32_t hp;
    bool v;
    float timer;
    if (!t) return U;
    switch(m) {
    case MARVEL_DAMAGE_TAKER_DEAD:
        if (!o->health_stat || !o->health_stat(c,t,&h) || !h) return U;
        if (!o->virtual_health_hp || !o->virtual_health_hp(c,h,&hp)) return U;
        return hp>0?F:T;
    case MARVEL_DAMAGE_TAKER_CAN_BE_HURT:
        if (!o->can_be_hurt_field || !o->can_be_hurt_field(c,t,&v)) return U;
        return v?T:F;
    case MARVEL_DAMAGE_TAKER_INVULNERABLE:
        if (!o->invulnerable_field || !o->invulnerable_field(c,t,&v)) return U;
        return v?T:F;
    case MARVEL_DAMAGE_TAKER_INVULNERABLE_BY_TIMER:
        if (!o->invulnerability_timer_field || !o->invulnerability_timer_field(c,t,&timer)) return U;
        return timer>0.0f?T:F;
    default: return U;
    }
}
static MarvelDamageStateResult actor_taker(const MarvelDamageStateOps *o, void *c, MarvelDamageStateActor *a, MarvelDamageStateFieldOwner owner, MarvelDamageStateTakerMethod m) {
    MarvelDamageStateTaker *t;
    if (!o->damage_taker_field || !o->damage_taker_field(c,a,owner,&t)) return U;
    return taker_query(o,c,t,m);
}
MarvelDamageStateResult marvel_original_damage_taker_state(const MarvelDamageStateOps *o, void *c, MarvelDamageStateTaker *t, MarvelDamageStateTakerMethod m) {
    if (!o || !t || !o->qualify_taker || !o->qualify_taker(c,t,m)) return U;
    return taker_query(o,c,t,m);
}
MarvelDamageStateResult marvel_original_damage_actor_state(const MarvelDamageStateOps *o, void *c, MarvelDamageStateActor *a, MarvelDamageStateActorMethod m) {
    MarvelDamageStateResult r; bool v;
    if (!o || !a || !o->qualify_actor || !o->qualify_actor(c,a,m)) return U;
    switch(m) {
    case MARVEL_DAMAGE_CHARACTER_DEAD:
    case MARVEL_DAMAGE_CHARACTER_KO:
        return actor_taker(o,c,a,MARVEL_DAMAGE_FIELD_CHARACTER,MARVEL_DAMAGE_TAKER_DEAD);
    case MARVEL_DAMAGE_CHARACTER_INVULNERABLE:
        return actor_taker(o,c,a,MARVEL_DAMAGE_FIELD_CHARACTER,MARVEL_DAMAGE_TAKER_INVULNERABLE);
    case MARVEL_DAMAGE_CHARACTER_CAN_BE_HURT:
    case MARVEL_DAMAGE_PLAYER_CAN_BE_HURT:
        return actor_taker(o,c,a,MARVEL_DAMAGE_FIELD_CHARACTER,MARVEL_DAMAGE_TAKER_CAN_BE_HURT);
    case MARVEL_DAMAGE_BREAKABLE_CAN_BE_HURT:
        r=actor_taker(o,c,a,MARVEL_DAMAGE_FIELD_CHARACTER,MARVEL_DAMAGE_TAKER_CAN_BE_HURT);
        if (r!=T) return r;
        if (!o->virtual_visible_on_screen || !o->virtual_visible_on_screen(c,a,&v)) return U;
        return v?T:F;
    case MARVEL_DAMAGE_HAZARD_DEAD:
        return actor_taker(o,c,a,MARVEL_DAMAGE_FIELD_HAZARD,MARVEL_DAMAGE_TAKER_DEAD);
    case MARVEL_DAMAGE_HAZARD_INVULNERABLE:
        return actor_taker(o,c,a,MARVEL_DAMAGE_FIELD_HAZARD,MARVEL_DAMAGE_TAKER_INVULNERABLE);
    case MARVEL_DAMAGE_HAZARD_CAN_BE_HURT:
        return actor_taker(o,c,a,MARVEL_DAMAGE_FIELD_HAZARD,MARVEL_DAMAGE_TAKER_CAN_BE_HURT);
    case MARVEL_DAMAGE_STATUE_DEAD:
        return actor_taker(o,c,a,MARVEL_DAMAGE_FIELD_STATUE,MARVEL_DAMAGE_TAKER_DEAD);
    case MARVEL_DAMAGE_STATUE_CAN_BE_HURT:
        return actor_taker(o,c,a,MARVEL_DAMAGE_FIELD_STATUE,MARVEL_DAMAGE_TAKER_CAN_BE_HURT);
    case MARVEL_DAMAGE_STATUE_INVULNERABLE:
        if (!o->statue_fsm_is_in_state || !o->statue_fsm_is_in_state(c,a,2,&v)) return U;
        if (v) return T;
        if (!o->statue_fsm_is_in_state(c,a,3,&v)) return U;
        return v?T:F;
    default: return U;
    }
}
