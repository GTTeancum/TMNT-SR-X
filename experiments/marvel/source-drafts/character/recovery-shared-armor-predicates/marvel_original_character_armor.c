#include "marvel_original_character_armor.h"
#define U MARVEL_ARMOR_UNAVAILABLE
#define F MARVEL_ARMOR_FALSE
#define T MARVEL_ARMOR_TRUE
static MarvelArmorResult can(const MarvelArmorOps *o, void *c, MarvelArmorCharacter *a) {
    int32_t phase; bool player;
    if (!o->current_attack_phase || !o->current_attack_phase(c,a,&phase)) return U;
    if (phase!=3) return T;
    if (!o->isinst_player || !o->isinst_player(c,a,&player)) return U;
    return player?F:T;
}
static MarvelArmorResult character(const MarvelArmorOps *o, void *c, MarvelArmorCharacter *a) {
    bool attack_armor=false, flags, active=false;
    int32_t hp;
    const MarvelArmorAttackStats *attack;
    MarvelArmorResult r=can(o,c,a);
    if (r==U) return U;
    if (r==T) {
        if (!o->current_attack || !o->current_attack(c,a,&attack)) return U;
        if (attack && (!o->attack_is_armor || !o->attack_is_armor(c,attack,&attack_armor))) return U;
    }
    if (!o->permanent_armor || !o->permanent_armor(c,a,&flags)) return U;
    if (!flags) {
        if (!o->has_armor || !o->has_armor(c,a,&flags)) return U;
        if (!flags && (!o->has_armor_no_ko || !o->has_armor_no_ko(c,a,&flags))) return U;
    }
    if (!o->virtual_reinforced_armor_hp || !o->virtual_reinforced_armor_hp(c,a,&hp)) return U;
    if ((flags||attack_armor) && (!o->attack_armor_active || !o->attack_armor_active(c,a,&active))) return U;
    return active||hp>0?T:F;
}
static MarvelArmorResult enemy(const MarvelArmorOps *o, void *c, MarvelArmorCharacter *a) {
    bool v; MarvelArmorResult r=character(o,c,a);
    if (r!=F) return r;
    if (!o->virtual_grudge_available || !o->virtual_grudge_available(c,a,&v)) return U;
    if (v) return T;
    if (!o->virtual_block_counter_available || !o->virtual_block_counter_available(c,a,&v)) return U;
    return v?T:F;
}
static MarvelArmorResult player(const MarvelArmorOps *o, void *c, MarvelArmorCharacter *a) {
    bool v; MarvelArmorResult r=character(o,c,a);
    if (r!=F) return r;
    if (!o->virtual_is_active_player || !o->virtual_is_active_player(c,a,&v)) return U;
    return v?F:T;
}
static MarvelArmorResult venom_boss(const MarvelArmorOps *o, void *c, MarvelArmorCharacter *a) {
    bool v;
    if (!o->fsm_is_in_state || !o->fsm_is_in_state(c,a,6,&v)) return U;
    return v?T:enemy(o,c,a);
}
static MarvelArmorResult taskmaster(const MarvelArmorOps *o, void *c, MarvelArmorCharacter *a) {
    bool v; float timer;
    if (!o->taskmaster_has_dropped_shield || !o->taskmaster_has_dropped_shield(c,a,&v)) return U;
    if (v) {
        if (!o->taskmaster_recover_shield_armor_timer || !o->taskmaster_recover_shield_armor_timer(c,a,&timer)) return U;
        if (timer<=0.0f) return T;
    }
    if (!o->fsm_is_in_state || !o->fsm_is_in_state(c,a,33,&v)) return U;
    return v?T:enemy(o,c,a);
}
MarvelArmorResult marvel_original_character_armor(const MarvelArmorOps *o, void *c, MarvelArmorCharacter *a, MarvelArmorMethod m) {
    if (!o || !a || !o->qualify || !o->qualify(c,a,m)) return U;
    switch(m) {
    case MARVEL_ARMOR_CHARACTER_CAN: return can(o,c,a);
    case MARVEL_ARMOR_CHARACTER_CURRENT: return character(o,c,a);
    case MARVEL_ARMOR_ENEMY_CURRENT: return enemy(o,c,a);
    case MARVEL_ARMOR_PLAYER_CURRENT: return player(o,c,a);
    case MARVEL_ARMOR_VENOM_BOSS_CURRENT: return venom_boss(o,c,a);
    case MARVEL_ARMOR_TASKMASTER_CURRENT: return taskmaster(o,c,a);
    default: return U;
    }
}
