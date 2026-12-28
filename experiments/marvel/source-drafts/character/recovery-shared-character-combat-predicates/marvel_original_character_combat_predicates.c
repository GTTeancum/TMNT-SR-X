#include "marvel_original_character_combat_predicates.h"
#define U MARVEL_GRAB_UNAVAILABLE
#define F MARVEL_GRAB_FALSE
#define T MARVEL_GRAB_TRUE
MarvelGrabResult marvel_original_character_static_combat_predicate(const MarvelCombatPredicateOps *o,const MarvelGrabOps *shared,void *c,MarvelCombatObject *obj,MarvelCombatPredicateMethod m) {
    MarvelArmorCharacter *character; bool v=true;
    if (!o || !o->qualify_static || !o->qualify_static(c,obj,m)) return U;
    if (m!=MARVEL_COMBAT_STATIC_CAN_GRAB && m!=MARVEL_COMBAT_STATIC_CAN_BE_GRABBED && m!=MARVEL_COMBAT_STATIC_CAN_BE_KNOCKDOWN) return U;
    if (!o->isinst_character || !o->isinst_character(c,obj,&character)) return U;
    if (character) {
        switch(m) {
        case MARVEL_COMBAT_STATIC_CAN_GRAB:
            if (!shared || !shared->can_grab || !shared->can_grab(c,character,&v)) return U;
            break;
        case MARVEL_COMBAT_STATIC_CAN_BE_GRABBED:
            if (!shared || !shared->can_be_grabbed || !shared->can_be_grabbed(c,character,&v)) return U;
            break;
        case MARVEL_COMBAT_STATIC_CAN_BE_KNOCKDOWN:
            if (!o->can_knockdown || !o->can_knockdown(c,character,&v)) return U;
            break;
        default:return U;
        }
    }
    if (!v) return F;
    if (!o->isinst_breakable || !o->isinst_breakable(c,obj,&v)) return U;
    return v?F:T;
}
static MarvelGrabResult enemy_ko_damage(const MarvelCombatPredicateOps *o,void *c,MarvelArmorCharacter *a) {
    const MarvelCombatAttackIdentifier *id; bool empty;
    if (!o->death_explosion_attack || !o->death_explosion_attack(c,a,&id) || !id) return U;
    if (!o->attack_identifier_is_empty || !o->attack_identifier_is_empty(c,id,&empty)) return U;
    return empty?F:T;
}
static MarvelGrabResult current_damage(const MarvelCombatPredicateOps *o,const MarvelGrabOps *shared,void *c,MarvelArmorCharacter *a) {
    bool v; MarvelCombatPredicateMethod method; MarvelGrabResult r;
    if (!shared || !shared->virtual_in_ko || !shared->virtual_in_ko(c,a,&v)) return U;
    if (!v) {
        if (!shared->is_dead || !shared->is_dead(c,a,&v)) return U;
        if (!v) return T;
    }
    if (!o->resolve_virtual_damage_during_ko || !o->resolve_virtual_damage_during_ko(c,a,&method)) return U;
    switch(method) {
    case MARVEL_COMBAT_CHARACTER_DAMAGE_DURING_KO:r=F;break;
    case MARVEL_COMBAT_ENEMY_DAMAGE_DURING_KO:r=enemy_ko_damage(o,c,a);break;
    default:return U;
    }
    if (r!=F) return r;
    if (!o->is_thrown_by_opponent || !o->is_thrown_by_opponent(c,a,&v)) return U;
    return v?T:F;
}
MarvelGrabResult marvel_original_character_damage_readiness(const MarvelCombatPredicateOps *o,const MarvelGrabOps *shared,void *c,MarvelArmorCharacter *a,MarvelCombatPredicateMethod m) {
    bool v;
    if (!o || !a || !o->qualify_actor || !o->qualify_actor(c,a,m)) return U;
    switch(m) {
    case MARVEL_COMBAT_CHARACTER_DAMAGE_DURING_KO:return F;
    case MARVEL_COMBAT_ENEMY_DAMAGE_DURING_KO:
    case MARVEL_COMBAT_ENEMY_CAN_EXPLODE_ON_DEATH:return enemy_ko_damage(o,c,a);
    case MARVEL_COMBAT_CHARACTER_CURRENT_DAMAGE:return current_damage(o,shared,c,a);
    case MARVEL_COMBAT_BREAKABLE_CURRENT_DAMAGE:return T;
    case MARVEL_COMBAT_MASTER_MOLD_HAND_CURRENT_DAMAGE:
        if (!o->is_hand_attacking || !o->is_hand_attacking(c,a,&v)) return U;
        return v?T:F;
    default:return U;
    }
}
