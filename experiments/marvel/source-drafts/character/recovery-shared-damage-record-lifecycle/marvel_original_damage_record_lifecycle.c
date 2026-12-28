#include "marvel_original_damage_record_lifecycle.h"
#define NS MARVEL_DAMAGE_RECORD_NOT_STARTED
#define INC MARVEL_DAMAGE_RECORD_INCOMPLETE
#define DONE MARVEL_DAMAGE_RECORD_COMPLETE
static bool qual(const MarvelDamageRecordOps *o,void *c,MarvelDamageRecord *r,MarvelDamageRecordMethod m) { return o && r && o->qualify && o->qualify(c,r,m); }
static bool actor_cast(const MarvelDamageRecordOps *o,void *c,MarvelDamageRecordActor *a,MarvelDamageRecordActorType type,MarvelDamageRecordActor **out) {
    return o->isinst_actor && o->isinst_actor(c,a,type,out) && (!*out||*out==a);
}
static bool owner_cast(const MarvelDamageRecordOps *o,void *c,MarvelDamageRecord *r,MarvelDamageRecordActorType type,MarvelDamageRecordActor **out) {
    MarvelDamageRecordActor *a;
    return o->get_owner && o->get_owner(c,r,&a) && actor_cast(o,c,a,type,out);
}
static MarvelDamageRecordStatus set_owner_type(const MarvelDamageRecordOps *o,void *c,MarvelDamageRecord *r,int32_t owner_type) { return o->set_owner_type && o->set_owner_type(c,r,owner_type)?DONE:INC; }
MarvelDamageRecordStatus marvel_original_damage_record_construct_ex(const MarvelDamageRecordOps *o,void *c,MarvelDamageRecord *r,MarvelDamageRecordActor *owner_arg) {
    MarvelDamageRecordHistory *histories[3]; MarvelDamageRecordActor *a,*projectile,*match; int i,j;
    if (!qual(o,c,r,MARVEL_DAMAGE_RECORD_EX_CTOR)) return NS;
    if (!o->set_face_instigator || !o->set_face_instigator(c,r,true)) return INC;
    if (!o->base_damage_info3d_ctor || !o->base_damage_info3d_ctor(c,r,owner_arg)) return INC;
    for(i=0;i<3;++i) {
        if (!o->new_history_list || !o->new_history_list(c,&histories[i]) || !histories[i]) return INC;
        for(j=0;j<i;++j) if(histories[i]==histories[j]) return INC;
        if (!o->set_history_list || !o->set_history_list(c,r,(MarvelDamageRecordHistoryField)i,histories[i])) return INC;
    }
    if (!o->get_owner || !o->get_owner(c,r,&a)) return INC;
    if (!a) return DONE;
    if (!owner_cast(o,c,r,MARVEL_DAMAGE_ACTOR_PLAYER,&match)) return INC;
    if (match) return set_owner_type(o,c,r,1);
    if (!owner_cast(o,c,r,MARVEL_DAMAGE_ACTOR_ENEMY,&match)) return INC;
    if (match) return set_owner_type(o,c,r,2);
    if (!owner_cast(o,c,r,MARVEL_DAMAGE_ACTOR_PROJECTILE,&projectile)) return INC;
    if (!projectile) return DONE;
    if (!o->projectile_owner || !o->projectile_owner(c,projectile,&a) || !actor_cast(o,c,a,MARVEL_DAMAGE_ACTOR_PLAYER,&match)) return INC;
    if (match) return set_owner_type(o,c,r,3);
    if (!o->projectile_owner(c,projectile,&a) || !actor_cast(o,c,a,MARVEL_DAMAGE_ACTOR_ENEMY,&match)) return INC;
    if (match) return set_owner_type(o,c,r,4);
    return DONE;
}
MarvelDamageRecordStatus marvel_original_damage_record_reset(const MarvelDamageRecordOps *o,void *c,MarvelDamageRecord *r,MarvelDamageRecordMethod m) {
    MarvelDamageRecordHistory *h; int i;
    if (!qual(o,c,r,m)) return NS;
    if (m==MARVEL_DAMAGE_RECORD_BASE_RESET) return DONE;
    if (m!=MARVEL_DAMAGE_RECORD_EX_RESET) return NS;
    if (!o->set_has_hit || !o->set_has_hit(c,r,false)) return INC;
    for(i=0;i<3;++i) {
        if (!o->get_history_list || !o->get_history_list(c,r,(MarvelDamageRecordHistoryField)i,&h) || !h) return INC;
        if (!o->clear_history_list || !o->clear_history_list(c,h)) return INC;
    }
    return DONE;
}
MarvelDamageRecordStatus marvel_original_damage_record_clone(const MarvelDamageRecordOps *o,void *c,MarvelDamageRecord *r,MarvelDamageRecordMethod m,MarvelDamageRecord **out) {
    MarvelDamageRecord *copy,*typed;
    if (!out || !qual(o,c,r,m)) return NS;
    if (m!=MARVEL_DAMAGE_RECORD_EX_CLONE && m!=MARVEL_DAMAGE_RECORD_TYPE_CLONE && m!=MARVEL_DAMAGE_RECORD_BASE_CLONE) return NS;
    if (!o->memberwise_clone || !o->memberwise_clone(c,r,&copy) || !copy || copy==r) return INC;
    if (!o->cast_clone || !o->cast_clone(c,copy,m,&typed) || typed!=copy) return INC;
    *out=typed; return DONE;
}
MarvelDamageRecordStatus marvel_original_damage_record_attack_name(const MarvelDamageRecordOps *o,void *c,MarvelDamageRecord *r,const MarvelDamageRecordString **out) {
    const MarvelDamageRecordAttack *attack; const MarvelDamageRecordString *name=0;
    if (!out || !qual(o,c,r,MARVEL_DAMAGE_RECORD_EX_ATTACK_NAME)) return NS;
    if (!o->get_attack || !o->get_attack(c,r,&attack)) return INC;
    if (attack && (!o->attack_name || !o->attack_name(c,attack,&name))) return INC;
    if (!name && (!o->source_empty_string || !o->source_empty_string(c,&name) || !name)) return INC;
    *out=name; return DONE;
}
MarvelDamageRecordStatus marvel_original_damage_record_can_force_immediate(const MarvelDamageRecordOps *o,void *c,MarvelDamageRecord *r,bool *out) {
    if (!out || !qual(o,c,r,MARVEL_DAMAGE_RECORD_EX_CAN_FORCE)) return NS;
    *out=false; return DONE;
}
