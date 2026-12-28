#include "marvel_original_attack_box_record_selector.h"
#include <stddef.h>
#define NS MARVEL_DAMAGE_RECORD_NOT_STARTED
#define INC MARVEL_DAMAGE_RECORD_INCOMPLETE
#define DONE MARVEL_DAMAGE_RECORD_COMPLETE
static bool field(const MarvelAttackBoxSelectorOps *o,void *c,MarvelArmorCharacter *a,MarvelAttackBoxRecordField f,MarvelDamageRecord **out) {
    return o->damage_info_field && o->damage_info_field(c,a,f,out);
}
static bool character_select(const MarvelAttackBoxSelectorOps *o,const MarvelCombatPredicateOps *combat,const MarvelGrabOps *shared,void *c,MarvelArmorCharacter *a,int32_t index,MarvelDamageRecord **out) {
    bool v; MarvelCombatPredicateMethod m; MarvelGrabResult ready; MarvelOriginalAnimatorRef box; int32_t type;
    if (!o->can_do_damage || !o->can_do_damage(c,a,&v)) return false;
    if (!v) { *out=NULL; return true; }
    if (!o->resolve_virtual_current_damage || !o->resolve_virtual_current_damage(c,a,&m)) return false;
    switch(m) {
    case MARVEL_COMBAT_CHARACTER_CURRENT_DAMAGE:
    case MARVEL_COMBAT_BREAKABLE_CURRENT_DAMAGE:
    case MARVEL_COMBAT_MASTER_MOLD_HAND_CURRENT_DAMAGE:break;
    default:return false;
    }
    ready=marvel_original_character_damage_readiness(combat,shared,c,a,m);
    if (ready==MARVEL_GRAB_UNAVAILABLE) return false;
    if (ready==MARVEL_GRAB_FALSE) { *out=NULL; return true; }
    if (!o->virtual_attack_box_info || !o->virtual_attack_box_info(c,a,index,&box) || !box) return false;
    if (!o->box_type || !o->box_type(c,box,&type)) return false;
    if (type==8) return field(o,c,a,MARVEL_ATTACK_BOX_RECORD_BODY,out);
    if (type==16) return field(o,c,a,MARVEL_ATTACK_BOX_RECORD_GRAB_DETECTION,out);
    return field(o,c,a,MARVEL_ATTACK_BOX_RECORD_ATTACK,out);
}
MarvelDamageRecordStatus marvel_original_character_attack_box_damage_info(const MarvelAttackBoxSelectorOps *o,const MarvelCombatPredicateOps *combat,const MarvelGrabOps *shared,void *c,MarvelArmorCharacter *a,MarvelAttackBoxSelectorMethod m,int32_t index,MarvelDamageRecord **out) {
    MarvelDamageRecord *r; bool v;
    if (!o || !a || !out || !o->qualify || !o->qualify(c,a,m,index)) return NS;
    if (m==MARVEL_ATTACK_BOX_ENEMY_SELECTOR) {
        if (!shared || !shared->virtual_in_ko || !shared->virtual_in_ko(c,a,&v)) return INC;
        if (v) {
            if (!o->enemy_death_attack_uses_body_box || !o->enemy_death_attack_uses_body_box(c,a,&v)) return INC;
            if (v) {
                if (!field(o,c,a,MARVEL_ATTACK_BOX_RECORD_BODY,&r)) return INC;
                *out=r; return DONE;
            }
        }
    } else if (m!=MARVEL_ATTACK_BOX_CHARACTER_SELECTOR) return NS;
    if (!character_select(o,combat,shared,c,a,index,&r)) return INC;
    *out=r; return DONE;
}
