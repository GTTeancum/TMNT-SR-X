#include "marvel_original_character_status_eligibility.h"
#define U MARVEL_STATUS_ELIGIBILITY_UNAVAILABLE
#define F MARVEL_STATUS_ELIGIBILITY_FALSE
#define T MARVEL_STATUS_ELIGIBILITY_TRUE
static MarvelStatusEligibilityResult character_sonic(const MarvelStatusEligibilityOps *o, void *c, MarvelStatusCharacter *a) {
    bool v;
    if (!o->is_ko || !o->is_ko(c,a,&v)) return U;
    return v?F:T;
}
static MarvelStatusEligibilityResult character_cosmic(const MarvelStatusEligibilityOps *o, void *c, MarvelStatusCharacter *a) {
    bool v;
    MarvelStatusEligibilityResult r=character_sonic(o,c,a);
    if (r!=T) return r;
    if (!o->virtual_can_be_hurt || !o->virtual_can_be_hurt(c,a,&v)) return U;
    return v?T:F;
}
static MarvelStatusEligibilityResult enemy_sonic(const MarvelStatusEligibilityOps *o, void *c, MarvelStatusCharacter *a) {
    bool v; uint32_t flags;
    MarvelStatusEligibilityResult r=character_sonic(o,c,a);
    if (r!=T) return r;
    if (!o->virtual_is_currently_armored || !o->virtual_is_currently_armored(c,a,&v)) return U;
    if (v) return F;
    if (!o->enemy_elemental_resistance || !o->enemy_elemental_resistance(c,a,&flags)) return U;
    return (flags&8u)?F:T;
}
static MarvelStatusEligibilityResult enemy_cosmic(const MarvelStatusEligibilityOps *o, void *c, MarvelStatusCharacter *a) {
    uint32_t flags;
    MarvelStatusEligibilityResult r=character_cosmic(o,c,a);
    if (r!=T) return r;
    if (!o->enemy_elemental_resistance || !o->enemy_elemental_resistance(c,a,&flags)) return U;
    return (flags&16u)?F:T;
}
static MarvelStatusEligibilityResult boss_sonic(const MarvelStatusEligibilityOps *o, void *c, MarvelStatusCharacter *a) {
    int32_t hp;
    MarvelStatusEligibilityResult r=enemy_sonic(o,c,a);
    if (r!=T) return r;
    if (!o->virtual_reinforced_armor_hp || !o->virtual_reinforced_armor_hp(c,a,&hp)) return U;
    return hp>0?F:T;
}
static MarvelStatusEligibilityResult character_update(const MarvelStatusEligibilityOps *o, void *c, MarvelStatusCharacter *a, const MarvelStatusEffect *e) {
    int32_t discarded;
    MarvelStatusEligibilityResult r=character_sonic(o,c,a);
    if (r!=T) return r;
    if (!e || !o->virtual_status_effect_type || !o->virtual_status_effect_type(c,e,&discarded)) return U;
    return T;
}
static MarvelStatusEligibilityResult player_update(const MarvelStatusEligibilityOps *o, void *c, MarvelStatusCharacter *a, const MarvelStatusEffect *e) {
    bool v;
    if (!o->player_fsm_is_in_state || !o->player_fsm_is_in_state(c,a,1,&v)) return U;
    if (v) return F;
    return character_update(o,c,a,e);
}
MarvelStatusEligibilityResult marvel_original_character_status_eligibility(const MarvelStatusEligibilityOps *o, void *c, MarvelStatusCharacter *a, MarvelStatusEligibilityMethod m, const MarvelStatusEffect *e) {
    if (!o || !a || !o->qualify || !o->qualify(c,a,m)) return U;
    switch(m) {
    case MARVEL_STATUS_CHARACTER_SONIC: return character_sonic(o,c,a);
    case MARVEL_STATUS_CHARACTER_COSMIC: return character_cosmic(o,c,a);
    case MARVEL_STATUS_ENEMY_SONIC: return enemy_sonic(o,c,a);
    case MARVEL_STATUS_ENEMY_COSMIC: return enemy_cosmic(o,c,a);
    case MARVEL_STATUS_BOSS_SONIC: return boss_sonic(o,c,a);
    case MARVEL_STATUS_CHARACTER_UPDATE: return character_update(o,c,a,e);
    case MARVEL_STATUS_PLAYER_UPDATE: return player_update(o,c,a,e);
    default: return U;
    }
}
