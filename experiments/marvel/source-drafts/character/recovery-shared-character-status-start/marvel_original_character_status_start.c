#include "marvel_original_character_status_start.h"
#define NS MARVEL_STATUS_LIST_NOT_STARTED
#define INC MARVEL_STATUS_LIST_INCOMPLETE
#define DONE MARVEL_STATUS_LIST_COMPLETE
static bool fx_live(const MarvelStatusEndOps *o,void *c,MarvelOriginalStatusOwner *a,MarvelStatusEndFXField f,MarvelStatusEndFX **x) { return o->fx_field && o->fx_field(c,a,f,x) && *x; }
static MarvelStatusStartVector3 vadd(MarvelStatusStartVector3 a,MarvelStatusStartVector3 b) { return (MarvelStatusStartVector3){a.x+b.x,a.y+b.y,a.z+b.z}; }
static bool slow_animation(const MarvelStatusEndOps *o,const MarvelStatusStartOps *s,void *c,MarvelOriginalStatusOwner *a,MarvelStatusEndFXField f) {
    MarvelStatusEndFX *receiver,*x; const MarvelStatusStartAnimationID *id; const MarvelStatusStartString *name; bool empty;
    if (!o->fx_field || !o->fx_field(c,a,f,&receiver)) return false;
    if (!fx_live(o,c,a,f,&x) || !s->start_animation || !s->start_animation(c,x,&id) || !id) return false;
    if (!s->animation_id_empty || !s->animation_id_empty(c,id,&empty)) return false;
    if (empty) return receiver && o->play_animation && o->play_animation(c,receiver,"Start",false,1.0f);
    if (!fx_live(o,c,a,f,&x) || !s->start_animation(c,x,&id) || !id || !s->animation_id_value || !s->animation_id_value(c,id,&name)) return false;
    return receiver && s->play_animation_source_id && s->play_animation_source_id(c,receiver,name,false,1.0f);
}
static bool start_fx(const MarvelStatusEndOps *o,const MarvelStatusStartOps *s,void *c,MarvelOriginalStatusOwner *a,MarvelStatusEndFXField f) {
    MarvelStatusEndFX *x; const MarvelStatusStartString *path; MarvelStatusStartVector3 offset,pos;
    MarvelStatusStartPool *pool; MarvelStatusStartObject *obj; bool active,empty,right;
    if (!o->fx_field || !o->fx_field(c,a,f,&x)) return false;
    if (x) {
        if (!fx_live(o,c,a,f,&x) || !o->fx_active || !o->fx_active(c,x,&active)) return false;
        if (active && (!fx_live(o,c,a,f,&x) || !s->despawn || !s->despawn(c,x))) return false;
        if (!o->clear_fx_field || !o->clear_fx_field(c,a,f)) return false;
    }
    if (!s->path_field || !s->path_field(c,a,f,&path) || !s->string_is_null_or_empty || !s->string_is_null_or_empty(c,path,&empty)) return false;
    if (empty) return true;
    if (!s->virtual_link_offset || !s->virtual_link_offset(c,a,&offset) || !s->virtual_facing_right || !s->virtual_facing_right(c,a,&right)) return false;
    if (!right) offset.x=-offset.x;
    offset=vadd(offset,(MarvelStatusStartVector3){0.0f,0.003f,0.0f});
    if (!s->pool_singleton || !s->pool_singleton(c,&pool)) return false;
    if (!s->path_field(c,a,f,&path) || !s->virtual_position || !s->virtual_position(c,a,&pos)) return false;
    pos=vadd(pos,offset);
    if (!pool || !s->spawn_object || !s->spawn_object(c,pool,path,pos,false,false,true,-1,&obj)) return false;
    if (!s->cast_fx || !s->cast_fx(c,obj,&x) || !s->publish_fx_field || !s->publish_fx_field(c,a,f,x)) return false;
    if (!fx_live(o,c,a,f,&x) || !s->set_link_offset || !s->set_link_offset(c,x,offset)) return false;
    if (!fx_live(o,c,a,f,&x) || !s->set_link || !s->set_link(c,x,a)) return false;
    if (!fx_live(o,c,a,f,&x) || !s->set_die_on_player_null || !s->set_die_on_player_null(c,x,f!=MARVEL_STATUS_END_BURNING_FX)) return false;
    if (f==MARVEL_STATUS_END_SLOWED_FX) {
        if (!slow_animation(o,s,c,a,f)) return false;
    } else {
        if (!fx_live(o,c,a,f,&x) || !o->play_animation || !o->play_animation(c,x,f==MARVEL_STATUS_END_BURNING_FX?"Active":"Start",false,1.0f)) return false;
    }
    return fx_live(o,c,a,f,&x) && o->override_die_on_finish && o->override_die_on_finish(c,x,true,false);
}
static bool base_start(const MarvelStatusEndOps *o,const MarvelStatusStartOps *s,void *c,MarvelOriginalStatusOwner *a,MarvelOriginalStatusRow *r) {
    int32_t t;
    if (!o->type || !o->type(c,r,&t)) return false;
    switch(t) {
    case 0: return start_fx(o,s,c,a,MARVEL_STATUS_END_SLOWED_FX);
    case 1: return start_fx(o,s,c,a,MARVEL_STATUS_END_BURNING_FX);
    case 4:
        if (!start_fx(o,s,c,a,MARVEL_STATUS_END_COSMIC_FX)) return false;
        if (!s->set_cosmic_damage_timer || !s->set_cosmic_damage_timer(c,a,0.0f)) return false;
        return s->set_cosmic_additional_hits && s->set_cosmic_additional_hits(c,a,0);
    default: return true;
    }
}
static bool enemy_start(const MarvelStatusEndOps *o,const MarvelStatusStartOps *s,void *c,MarvelOriginalStatusOwner *a,MarvelOriginalStatusRow *r) {
    int32_t t; MarvelStatusEndFlashRef *f;
    if (!o->type || !o->type(c,r,&t)) return false;
    if (t==1 && (!o->enemy_burning_flash_field || !o->enemy_burning_flash_field(c,a,&f) || !s->virtual_start_tinted_flash_effect || !s->virtual_start_tinted_flash_effect(c,a,f,2))) return false;
    return base_start(o,s,c,a,r);
}
static bool player_start(const MarvelStatusEndOps *o,const MarvelStatusStartOps *s,void *c,MarvelOriginalStatusOwner *a,MarvelOriginalStatusRow *r) {
    int32_t t; MarvelStatusEndAudioManager *m; const MarvelStatusEndCharacterInfo *info; const MarvelStatusEndSoundID *id;
    if (!o->type || !o->type(c,r,&t)) return false;
    if (t==3) {
        if (!o->audio_singleton || !o->audio_singleton(c,&m)) return false;
        if (!o->current_character_info || !o->current_character_info(c,a,&info) || !info) return false;
        if (!s->infinite_energy_start_sound || !s->infinite_energy_start_sound(c,info,&id)) return false;
        if (!m || !o->play_sound || !o->play_sound(c,m,id,-1)) return false;
    }
    return base_start(o,s,c,a,r);
}
MarvelStatusListResult marvel_original_character_status_start(const MarvelStatusEndOps *o,const MarvelStatusStartOps *s,void *c,MarvelOriginalStatusOwner *a,MarvelOriginalStatusRow *r,MarvelStatusStartMethod m) {
    bool ok;
    if (!o || !s || !a || (m!=MARVEL_STATUS_START_SHOW_SLOW&&!r) || (m==MARVEL_STATUS_START_SHOW_SLOW&&r) || !s->qualify || !s->qualify(c,a,r,m)) return NS;
    switch(m) {
    case MARVEL_STATUS_START_SHOW_SLOW: ok=start_fx(o,s,c,a,MARVEL_STATUS_END_SLOWED_FX); break;
    case MARVEL_STATUS_START_CHARACTER: ok=base_start(o,s,c,a,r); break;
    case MARVEL_STATUS_START_ENEMY: ok=enemy_start(o,s,c,a,r); break;
    case MARVEL_STATUS_START_PLAYER: ok=player_start(o,s,c,a,r); break;
    default: return NS;
    }
    return ok?DONE:INC;
}
