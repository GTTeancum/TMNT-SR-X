#include "marvel_original_attack_sounds.h"
#include <stddef.h>
#define NS MARVEL_ATTACK_SOUND_NOT_STARTED
#define INC MARVEL_ATTACK_SOUND_INCOMPLETE
#define DONE MARVEL_ATTACK_SOUND_COMPLETE
static bool play(const MarvelAttackSoundOps *o, void *c, MarvelAttackSoundOwner owner, MarvelAttackSoundReceiver *receiver, MarvelAttackSoundKind kind) {
    MarvelAttackSoundAudioManager *manager;
    const MarvelAttackSoundID *id;
    if (!o->audio_singleton || !o->audio_singleton(c,&manager)) return false;
    if (!o->sound_id || !o->sound_id(c,owner,receiver,kind,&id)) return false;
    return manager && o->play_sound && o->play_sound(c,manager,id,-1);
}
static MarvelAttackSoundStatus run(const MarvelAttackSoundOps *o, void *c, MarvelAttackSoundOwner owner, MarvelAttackSoundReceiver *receiver, const MarvelAttackSoundResult *result, int32_t process_type) {
    bool dying, v, hurt_played=false, hurt_kind;
    int32_t kind, damage;
    const MarvelAttackSoundDamageInfo *info;
    const MarvelAttackSoundDamageInfoEx *ex;
    const MarvelAttackSoundDamageType *type;
    (void)process_type;
    if (!o || !receiver || !result || !o->qualify || !o->qualify(c,owner,receiver,result)) return NS;
    if (!o->victim_just_died || !o->victim_just_died(c,result,&dying)) return INC;
    if (!dying) {
        if (!o->virtual_can_die || !o->virtual_can_die(c,owner,receiver,&v)) return INC;
        if (!v) {
            if (!o->did_damage || !o->did_damage(c,result,&dying)) return INC;
        }
    }
    if (!o->is_dead || !o->is_dead(c,owner,receiver,&v)) return INC;
    if (!v || dying) {
        if (!o->result_kind || !o->result_kind(c,result,&kind)) return INC;
        hurt_kind=(kind==0);
        if (!hurt_kind) {
            if (!o->result_kind(c,result,&kind)) return INC;
            hurt_kind=(kind==3);
        }
        if (hurt_kind) {
            if (!o->damage_done || !o->damage_done(c,result,&damage)) return INC;
            if (damage>0) {
                if (!play(o,c,owner,receiver,MARVEL_ATTACK_SOUND_HURT)) return INC;
                hurt_played=true;
            }
        }
        if (!hurt_played && owner==MARVEL_ATTACK_SOUND_CHARACTER) {
            if (!o->result_kind(c,result,&kind)) return INC;
            if (kind==2 && !play(o,c,owner,receiver,MARVEL_ATTACK_SOUND_KNOCKDOWN)) return INC;
        }
    }
    if (!o->is_dead(c,owner,receiver,&v)) return INC;
    if (v && dying && !play(o,c,owner,receiver,MARVEL_ATTACK_SOUND_DEATH)) return INC;
    if (owner==MARVEL_ATTACK_SOUND_CHARACTER) {
        if (!o->character_is_ko || !o->character_is_ko(c,receiver,&v)) return INC;
    } else {
        if (!o->is_dead(c,owner,receiver,&v)) return INC;
    }
    if (!v || dying) return DONE;
    if (!o->result_kind || !o->result_kind(c,result,&kind)) return INC;
    if (kind==1) return DONE;
    if (!o->damage_info || !o->damage_info(c,result,&info)) return INC;
    if (!o->as_damage_info_ex || !o->as_damage_info_ex(c,info,&ex)) return INC;
    if (!ex) return DONE;
    if (!o->damage_type || !o->damage_type(c,ex,&type) || !type) return INC;
    if (!o->can_ko || !o->can_ko(c,type,&v)) return INC;
    if (v && !play(o,c,owner,receiver,MARVEL_ATTACK_SOUND_HURT)) return INC;
    return DONE;
}
MarvelAttackSoundStatus marvel_original_character_play_processed_attack_sounds(const MarvelAttackSoundOps *o, void *c, MarvelAttackSoundReceiver *r, const MarvelAttackSoundResult *a, int32_t p) {
    return run(o,c,MARVEL_ATTACK_SOUND_CHARACTER,r,a,p);
}
MarvelAttackSoundStatus marvel_original_destroyable_hazard_play_processed_attack_sounds(const MarvelAttackSoundOps *o, void *c, MarvelAttackSoundReceiver *r, const MarvelAttackSoundResult *a, int32_t p) {
    return run(o,c,MARVEL_ATTACK_SOUND_DESTROYABLE_HAZARD,r,a,p);
}
