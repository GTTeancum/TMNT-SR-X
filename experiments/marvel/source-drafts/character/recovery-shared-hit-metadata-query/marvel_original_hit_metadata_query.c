#include "marvel_original_hit_metadata_query.h"
#include <stddef.h>
#define NS MARVEL_DAMAGE_RECORD_NOT_STARTED
#define INC MARVEL_DAMAGE_RECORD_INCOMPLETE
#define DONE MARVEL_DAMAGE_RECORD_COMPLETE
static bool event_ignore(const MarvelHitMetadataQueryOps *o,void *c,MarvelOriginalHitEvent *event,MarvelHitIgnoreMethod m,bool *out) {
    float timer; bool infinite; int32_t quantity;
    if (!event) return false;
    switch(m) {
    case MARVEL_HIT_EVENT_IGNORE: *out=true; return true;
    case MARVEL_MULTI_HIT_EVENT_IGNORE:
        if (!o->multi_hit_timer || !o->multi_hit_timer(c,event,&timer)) return false;
        if (timer>0.0f) { *out=true; return true; }
        if (!o->multi_hit_infinite || !o->multi_hit_infinite(c,event,&infinite)) return false;
        if (infinite) { *out=false; return true; }
        if (!o->multi_hit_quantity || !o->multi_hit_quantity(c,event,&quantity)) return false;
        *out=(quantity<=0); return true;
    default:return false;
    }
}
MarvelDamageRecordStatus marvel_original_hit_event_ignore(const MarvelHitMetadataQueryOps *o,void *c,MarvelOriginalHitEvent *event,MarvelHitIgnoreMethod m,bool *out) {
    bool v;
    if (!o || !event || !out || !o->qualify_hit_event || !o->qualify_hit_event(c,event,m)) return NS;
    if (!event_ignore(o,c,event,m,&v)) return INC;
    *out=v; return DONE;
}
static bool can_hit_new_victim(const MarvelHitMetadataQueryOps *o,const MarvelFreezeReadinessOps *freeze,void *c,MarvelDamageRecordActor *owner,bool *out) {
    int32_t slot; MarvelArmorCharacter *character; MarvelFreezeReadinessResult r;
    if (!owner || !o->resolve_can_hit_new_victim || !o->resolve_can_hit_new_victim(c,owner,&slot,&character)) return false;
    if (slot==MARVEL_GAME_OBJECT_CAN_HIT_NEW_VICTIM) {
        if (character) return false;
        *out=true; return true;
    }
    switch(slot) {
    case MARVEL_FREEZE_CHARACTER_CAN_HIT:case MARVEL_FREEZE_QUEEN_CAN_HIT:
    case MARVEL_FREEZE_BREAKABLE_CAN_HIT:case MARVEL_FREEZE_RUSHER_CAN_HIT:
    case MARVEL_FREEZE_TROOPER_SHIELD_CAN_HIT:break;
    default:return false;
    }
    if (!character || (const void *)character!=(const void *)owner) return false;
    r=marvel_original_character_freeze_readiness(freeze,c,character,(MarvelFreezeReadinessMethod)slot);
    if (r==MARVEL_FREEZE_UNAVAILABLE) return false;
    *out=(r==MARVEL_FREEZE_TRUE); return true;
}
MarvelDamageRecordStatus marvel_original_game_object_should_ignore_attack(const MarvelHitMetadataQueryOps *o,const MarvelAttackRecordMetadataOps *metadata,const MarvelFreezeReadinessOps *freeze,void *c,MarvelDamageRecordActor *target,MarvelDamageRecord *damage,bool *out) {
    MarvelOriginalHitHistory *history; MarvelOriginalHitEvent *event=NULL;
    MarvelDamageRecordActor *owner; MarvelHitIgnoreMethod method; int32_t attack_id; bool v,found;
    if (!o || !target || !out || !o->qualify_should_ignore || !o->qualify_should_ignore(c,target,damage)) return NS;
    if (!damage) { *out=true; return DONE; }
    if (marvel_original_damage_record_readiness(metadata,c,damage,MARVEL_ATTACK_RECORD_DAMAGE_VALID,&v)!=DONE) return INC;
    if (!v) { *out=true; return DONE; }
    if (!o->hits_processed_field || !o->hits_processed_field(c,target,&history)) return INC;
    if (!metadata->attack_id || !metadata->attack_id(c,damage,&attack_id)) return INC;
    if (!history || !o->try_get_hit_event || !o->try_get_hit_event(c,history,attack_id,&found,&event)) return INC;
    if (found) {
        if (!event || !o->resolve_hit_ignore || !o->resolve_hit_ignore(c,event,&method) || !event_ignore(o,c,event,method,&v)) return INC;
        if (v) { *out=true; return DONE; }
    } else if (event) return INC;
    if (!event) {
        if (!metadata->damage_owner || !metadata->damage_owner(c,damage,&owner)) return INC;
        if (owner) {
            if (!metadata->damage_owner(c,damage,&owner) || !owner) return INC;
            if (!can_hit_new_victim(o,freeze,c,owner,&v)) return INC;
            if (!v) { *out=true; return DONE; }
        }
    }
    *out=false; return DONE;
}
