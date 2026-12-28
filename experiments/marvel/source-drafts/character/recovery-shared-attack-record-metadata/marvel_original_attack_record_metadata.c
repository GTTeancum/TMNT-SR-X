#include "marvel_original_attack_record_metadata.h"
#include <stddef.h>
#define NS MARVEL_DAMAGE_RECORD_NOT_STARTED
#define INC MARVEL_DAMAGE_RECORD_INCOMPLETE
#define DONE MARVEL_DAMAGE_RECORD_COMPLETE
static bool qual(const MarvelAttackRecordMetadataOps *o,void *c,MarvelAttackRecordMetadata *r,MarvelAttackRecordMethod m) { return o && r && o->qualify_result && o->qualify_result(c,r,m); }
MarvelDamageRecordStatus marvel_original_attack_record_construct(const MarvelAttackRecordMetadataOps *o,void *c,MarvelAttackRecordMetadata *r,MarvelAttackRecordMethod m,MarvelDamageRecordActor *victim,MarvelDamageRecord *info,int32_t result) {
    if (!qual(o,c,r,m)) return NS;
    switch(m) {
    case MARVEL_ATTACK_RECORD_BASE_CTOR_DEFAULT:
    case MARVEL_ATTACK_RECORD_EX_CTOR: result=1; break;
    case MARVEL_ATTACK_RECORD_BASE_CTOR_EXPLICIT: break;
    default: return NS;
    }
    if (!o->object_ctor || !o->object_ctor(c,r)) return INC;
    if (!o->set_victim || !o->set_victim(c,r,victim)) return INC;
    if (!o->set_result || !o->set_result(c,r,result)) return INC;
    if (!o->set_damage_info || !o->set_damage_info(c,r,info)) return INC;
    return DONE;
}
MarvelDamageRecordStatus marvel_original_attack_record_did_damage(const MarvelAttackRecordMetadataOps *o,void *c,MarvelAttackRecordMetadata *r,MarvelAttackRecordMethod m,bool *out) {
    int32_t kind; bool v;
    if (!out || !qual(o,c,r,m)) return NS;
    if (m!=MARVEL_ATTACK_RECORD_BASE_DID_DAMAGE && m!=MARVEL_ATTACK_RECORD_EX_DID_DAMAGE) return NS;
    if (!o->get_result || !o->get_result(c,r,&kind)) return INC;
    v=(kind==0);
    if (!v && m==MARVEL_ATTACK_RECORD_EX_DID_DAMAGE) {
        if (!o->get_result(c,r,&kind)) return INC;
        v=(kind==2);
        if (!v) {
            if (!o->get_result(c,r,&kind)) return INC;
            v=(kind==3);
        }
    }
    *out=v; return DONE;
}
MarvelDamageRecordStatus marvel_original_attack_record_damage_info_ex(const MarvelAttackRecordMetadataOps *o,void *c,MarvelAttackRecordMetadata *r,MarvelDamageRecord **out) {
    MarvelDamageRecord *info,*typed;
    if (!out || !qual(o,c,r,MARVEL_ATTACK_RECORD_EX_DAMAGE_INFO)) return NS;
    if (!o->get_damage_info || !o->get_damage_info(c,r,&info)) return INC;
    if (!o->as_damage_info_ex || !o->as_damage_info_ex(c,info,&typed) || (typed && typed!=info)) return INC;
    *out=typed; return DONE;
}
MarvelDamageRecordStatus marvel_original_attack_record_instigator(const MarvelAttackRecordMetadataOps *o,void *c,MarvelAttackRecordMetadata *r,MarvelDamageRecordActor **out) {
    MarvelDamageRecord *info; MarvelDamageRecordActor *owner=NULL;
    if (!out || !qual(o,c,r,MARVEL_ATTACK_RECORD_BASE_INSTIGATOR)) return NS;
    if (!o->get_damage_info || !o->get_damage_info(c,r,&info)) return INC;
    if (info) {
        if (!o->get_damage_info(c,r,&info) || !info || !o->damage_owner || !o->damage_owner(c,info,&owner)) return INC;
    }
    *out=owner; return DONE;
}
MarvelDamageRecordStatus marvel_original_attack_record_result_name(const MarvelAttackRecordMetadataOps *o,void *c,MarvelAttackRecordMetadata *r,MarvelAttackRecordMethod m,int32_t kind,const MarvelDamageRecordString **out) {
    const MarvelDamageRecordString *s;
    if (!out || !qual(o,c,r,m)) return NS;
    if (m!=MARVEL_ATTACK_RECORD_BASE_GET_NAME && m!=MARVEL_ATTACK_RECORD_EX_GET_NAME) return NS;
    if (m==MARVEL_ATTACK_RECORD_EX_GET_NAME && kind>=2 && kind<10) {
        if (!o->enum_result_name || !o->enum_result_name(c,true,kind,&s)) return INC;
    } else if (kind<2) {
        if (!o->enum_result_name || !o->enum_result_name(c,false,kind,&s)) return INC;
    } else {
        if (!o->source_undefined_string || !o->source_undefined_string(c,&s) || !s) return INC;
    }
    *out=s; return DONE;
}
MarvelDamageRecordStatus marvel_original_damage_record_readiness(const MarvelAttackRecordMetadataOps *o,void *c,MarvelDamageRecord *r,MarvelAttackRecordMethod m,bool *out) {
    int32_t id; bool v;
    if (!o || !r || !out || !o->qualify_damage || !o->qualify_damage(c,r,m)) return NS;
    if (m!=MARVEL_ATTACK_RECORD_DAMAGE_VALID && m!=MARVEL_ATTACK_RECORD_DAMAGE_MULTI_INFINITE) return NS;
    if (!o->attack_id || !o->attack_id(c,r,&id)) return INC;
    if (m==MARVEL_ATTACK_RECORD_DAMAGE_VALID) v=(id!=0);
    else {
        v=(id==INT32_MIN);
        if (!v) {
            if (!o->attack_id(c,r,&id)) return INC;
            v=(id==INT32_MIN+1);
        }
    }
    *out=v; return DONE;
}
