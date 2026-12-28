#include "marvel_original_character_status_end.h"
#define NS MARVEL_STATUS_LIST_NOT_STARTED
#define INC MARVEL_STATUS_LIST_INCOMPLETE
#define DONE MARVEL_STATUS_LIST_COMPLETE
static bool fx_live(const MarvelStatusEndOps *o,void *c,MarvelOriginalStatusOwner *a,MarvelStatusEndFXField f,MarvelStatusEndFX **x) {
    return o->fx_field && o->fx_field(c,a,f,x) && *x;
}
static bool fx_end(const MarvelStatusEndOps *o,void *c,MarvelOriginalStatusOwner *a,MarvelStatusEndFXField f) {
    MarvelStatusEndFX *x; MarvelStatusEndAnimator *anim; bool active,has_end;
    if (!o->fx_field || !o->fx_field(c,a,f,&x)) return false;
    if (!x) return true;
    if (!fx_live(o,c,a,f,&x) || !o->fx_active || !o->fx_active(c,x,&active)) return false;
    if (active) {
        has_end=(f==MARVEL_STATUS_END_COSMIC_FX);
        if (f==MARVEL_STATUS_END_SLOWED_FX) {
            if (!fx_live(o,c,a,f,&x) || !o->fx_animator || !o->fx_animator(c,x,&anim) || !anim) return false;
            if (!o->has_animation || !o->has_animation(c,anim,"End",&has_end)) return false;
        }
        if (has_end) {
            if (!fx_live(o,c,a,f,&x) || !o->play_animation || !o->play_animation(c,x,"End",false,1.0f)) return false;
            if (!fx_live(o,c,a,f,&x) || !o->override_die_on_finish || !o->override_die_on_finish(c,x,true,true)) return false;
        } else {
            if (!fx_live(o,c,a,f,&x) || !o->stop_fx || !o->stop_fx(c,x)) return false;
        }
    }
    return o->clear_fx_field && o->clear_fx_field(c,a,f);
}
static bool end_slow_flash(const MarvelStatusEndOps *o,void *c,MarvelOriginalStatusOwner *a) {
    MarvelStatusEndFlashRef *f,*slow; bool active;
    if (!o->flash_property || !o->flash_property(c,a,&f) || !f || !o->flash_active || !o->flash_active(c,f,&active)) return false;
    if (!active) return true;
    if (!o->flash_property(c,a,&f) || !o->slow_flash_field || !o->slow_flash_field(c,a,&slow)) return false;
    if (f!=slow) return true;
    return o->flash_property(c,a,&f) && f && o->stop_flash && o->stop_flash(c,f);
}
static bool clear_retained(const MarvelStatusEndOps *o,void *c,MarvelOriginalStatusOwner *a,MarvelStatusEndRetainedField f) {
    return o->clear_retained_field && o->clear_retained_field(c,a,f);
}
static bool base_end(const MarvelStatusEndOps *o,void *c,MarvelOriginalStatusOwner *a,MarvelOriginalStatusRow *r) {
    int32_t t; MarvelStatusEndAnimator *anim;
    if (!o->type || !o->type(c,r,&t)) return false;
    switch(t) {
    case 0:
        return fx_end(o,c,a,MARVEL_STATUS_END_SLOWED_FX) && end_slow_flash(o,c,a);
    case 1:
        return fx_end(o,c,a,MARVEL_STATUS_END_BURNING_FX) && clear_retained(o,c,a,MARVEL_STATUS_END_BURN_INSTIGATOR) && clear_retained(o,c,a,MARVEL_STATUS_END_RESIDUAL_BURN);
    case 4:
        if (!fx_end(o,c,a,MARVEL_STATUS_END_COSMIC_FX) || !o->set_animation_offset_zero || !o->set_animation_offset_zero(c,a)) return false;
        if (!o->character_animator || !o->character_animator(c,a,&anim) || !anim || !o->set_animator_color_white || !o->set_animator_color_white(c,anim)) return false;
        return clear_retained(o,c,a,MARVEL_STATUS_END_RESIDUAL_COSMIC);
    default: return true;
    }
}
static bool enemy_end(const MarvelStatusEndOps *o,void *c,MarvelOriginalStatusOwner *a,MarvelOriginalStatusRow *r) {
    int32_t t; MarvelStatusEndFlashRef *f,*anim,*burn;
    if (!o->type || !o->type(c,r,&t)) return false;
    if (t==1) {
        if (!o->enemy_flash_field || !o->enemy_flash_field(c,a,&f) || !f || !o->flash_animation || !o->flash_animation(c,f,&anim)) return false;
        if (!o->enemy_burning_flash_field || !o->enemy_burning_flash_field(c,a,&burn)) return false;
        if (anim==burn && (!o->virtual_stop_tinted_flash_effect || !o->virtual_stop_tinted_flash_effect(c,a))) return false;
    }
    return base_end(o,c,a,r);
}
static bool player_end(const MarvelStatusEndOps *o,void *c,MarvelOriginalStatusOwner *a,MarvelOriginalStatusRow *r) {
    int32_t t; MarvelStatusEndAudioManager *m; const MarvelStatusEndCharacterInfo *info; const MarvelStatusEndSoundID *id;
    if (!o->type || !o->type(c,r,&t)) return false;
    if (t==3) {
        if (!o->audio_singleton || !o->audio_singleton(c,&m)) return false;
        if (!o->current_character_info || !o->current_character_info(c,a,&info) || !info) return false;
        if (!o->infinite_energy_end_sound || !o->infinite_energy_end_sound(c,info,&id)) return false;
        if (!m || !o->play_sound || !o->play_sound(c,m,id,-1)) return false;
    }
    return base_end(o,c,a,r);
}
MarvelStatusListResult marvel_original_character_status_end(const MarvelStatusEndOps *o,void *c,MarvelOriginalStatusOwner *a,MarvelOriginalStatusRow *r,MarvelStatusEndMethod m) {
    bool ok;
    if (!o || !a || !r || !o->qualify || !o->qualify(c,a,r,m)) return NS;
    switch(m) {
    case MARVEL_STATUS_END_CHARACTER: ok=base_end(o,c,a,r); break;
    case MARVEL_STATUS_END_ENEMY: ok=enemy_end(o,c,a,r); break;
    case MARVEL_STATUS_END_PLAYER: ok=player_end(o,c,a,r); break;
    default: return NS;
    }
    return ok?DONE:INC;
}
