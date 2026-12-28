#include "marvel_original_status_visual.h"
#include "marvel_source_input_action_value.h"
#define NS MARVEL_STATUS_LIST_NOT_STARTED
#define INC MARVEL_STATUS_LIST_INCOMPLETE
#define DONE MARVEL_STATUS_LIST_COMPLETE
static float channel(uint8_t a,uint8_t b,float t) {
    volatile double weighted=((double)b-(double)a)*(double)t;
    float linear=(float)(weighted+(double)a);
    return linear/255.0f;
}
MarvelStatusListResult marvel_original_update_cosmic_hold_animation(const MarvelStatusVisualOps *o,void *c,MarvelOriginalStatusOwner *a) {
    float timer,sine,factor,r,g,b,alpha; double d; volatile float scaled;
    MarvelStatusEndAnimator *anim; MarvelStatusVisualColor white,black,color;
    if (!o || !a || !o->qualify || !o->qualify(c,a,MARVEL_STATUS_VISUAL_COSMIC_ANIMATION)) return NS;
    if (!o->local_timer_field || !o->local_timer_field(c,a,&timer)) return INC;
    if (!o->system_math_sin || !o->system_math_sin(c,(double)(timer*3.0f),&d)) return INC;
    sine=(float)d;
    if (!o->local_timer_field(c,a,&timer)) return INC;
    scaled=sine*marvel_source_paris_clamp_single(timer/0.3f,0.0f,1.0f);
    scaled=scaled*0.25f;
    factor=scaled+0.25f;
    if (!o->character_animator || !o->character_animator(c,a,&anim)) return INC;
    if (!o->color_white || !o->color_white(c,&white)) return INC;
    if (!o->color_black || !o->color_black(c,&black)) return INC;
    r=channel(white.r,black.r,factor); g=channel(white.g,black.g,factor);
    b=channel(white.b,black.b,factor); alpha=channel(white.a,black.a,factor);
    if (!o->color_construct || !o->color_construct(c,r,g,b,alpha,&color)) return INC;
    if (!anim || !o->set_anim_color || !o->set_anim_color(c,anim,color)) return INC;
    return DONE;
}
MarvelStatusListResult marvel_original_on_burning_started(const MarvelStatusVisualOps *o,void *c,MarvelOriginalStatusOwner *a,MarvelStatusVisualMethod m,bool knockdown) {
    float timer=0.0f;
    if (!o || !a || !o->qualify || !o->qualify(c,a,m)) return NS;
    switch(m) {
    case MARVEL_STATUS_VISUAL_CHARACTER_BURN_STARTED: return DONE;
    case MARVEL_STATUS_VISUAL_ENEMY_BURN_STARTED:
        if (!knockdown && (!o->burn_detonation_time || !o->burn_detonation_time(c,a,&timer))) return INC;
        if (!o->set_burn_auto_detonation_timer || !o->set_burn_auto_detonation_timer(c,a,timer)) return INC;
        return DONE;
    default: return NS;
    }
}
