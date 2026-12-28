#include "marvel_original_freeze_readiness.h"
#define U MARVEL_FREEZE_UNAVAILABLE
#define F MARVEL_FREEZE_FALSE
#define T MARVEL_FREEZE_TRUE
static MarvelFreezeReadinessResult is_frozen(const MarvelFreezeReadinessOps *o,void *c,MarvelOriginalFreezable *f) {
    float timer;
    if (!f || !o->freeze_timer_field || !o->freeze_timer_field(c,f,&timer)) return U;
    return timer>0.0f?T:F;
}
static MarvelFreezeReadinessResult just_started(const MarvelFreezeReadinessOps *o,void *c,MarvelOriginalFreezable *f) {
    bool v;
    if (!f || !o->just_started_field || !o->just_started_field(c,f,&v)) return U;
    return v?T:F;
}
MarvelFreezeReadinessResult marvel_original_freezable_readiness(const MarvelFreezeReadinessOps *o,void *c,MarvelOriginalFreezable *f,MarvelFreezeReadinessMethod m) {
    if (!o || !f || !o->qualify_freezable || !o->qualify_freezable(c,f,m)) return U;
    switch(m) {
    case MARVEL_FREEZABLE_IS_FROZEN:return is_frozen(o,c,f);
    case MARVEL_FREEZABLE_JUST_STARTED:return just_started(o,c,f);
    default:return U;
    }
}
static MarvelFreezeReadinessResult character_frozen(const MarvelFreezeReadinessOps *o,void *c,MarvelArmorCharacter *a) {
    MarvelOriginalFreezable *f;
    if (!o->freezable_field || !o->freezable_field(c,a,&f)) return U;
    return is_frozen(o,c,f);
}
static MarvelFreezeReadinessResult character_can_hit(const MarvelFreezeReadinessOps *o,void *c,MarvelArmorCharacter *a) {
    MarvelOriginalFreezable *f; MarvelFreezeReadinessResult r=character_frozen(o,c,a);
    if (r==U) return U;
    if (r==F) return T;
    if (!o->freezable_field(c,a,&f)) return U;
    return just_started(o,c,f);
}
static MarvelFreezeReadinessResult ko_creator_can_hit(const MarvelFreezeReadinessOps *o,void *c,MarvelArmorCharacter *a,MarvelFreezeReadinessMethod m) {
    bool v; const MarvelFreezeDamageCreatorReference *ref;
    MarvelFreezeReadinessResult r=character_can_hit(o,c,a);
    if (r!=F) return r;
    if (!o->damage_creator_on_ko_field || !o->damage_creator_on_ko_field(c,a,m,&ref)) return U;
    if (!ref) return F;
    if (!o->character_is_ko || !o->character_is_ko(c,a,&v)) return U;
    return v?T:F;
}
MarvelFreezeReadinessResult marvel_original_character_freeze_readiness(const MarvelFreezeReadinessOps *o,void *c,MarvelArmorCharacter *a,MarvelFreezeReadinessMethod m) {
    MarvelFreezeReadinessResult r; bool v; uint32_t flags;
    if (!o || !a || !o->qualify_actor || !o->qualify_actor(c,a,m)) return U;
    switch(m) {
    case MARVEL_FREEZE_CHARACTER_IS_FROZEN:return character_frozen(o,c,a);
    case MARVEL_FREEZE_CHARACTER_CAN_HIT:return character_can_hit(o,c,a);
    case MARVEL_FREEZE_QUEEN_CAN_HIT:
        r=character_can_hit(o,c,a); if (r!=F) return r;
        if (!o->queen_is_red || !o->queen_is_red(c,a,&v)) return U;
        return v?T:F;
    case MARVEL_FREEZE_BREAKABLE_CAN_HIT:return T;
    case MARVEL_FREEZE_RUSHER_CAN_HIT:
    case MARVEL_FREEZE_TROOPER_SHIELD_CAN_HIT:return ko_creator_can_hit(o,c,a,m);
    case MARVEL_FREEZE_CHARACTER_WEAK_FIRE:return F;
    case MARVEL_FREEZE_ENEMY_WEAK_FIRE:
        if (!o->enemy_elemental_weakness || !o->enemy_elemental_weakness(c,a,&flags)) return U;
        return (flags&4u)?T:F;
    default:return U;
    }
}
