#include "marvel_original_character_reset_child_fields.h"
#define CALL(o,n,...) ((o)->n && (o)->n((o)->ctx,__VA_ARGS__))
static bool own(const MarvelOriginalCharacterResetChildOps *o,const MarvelOriginalAnimatedObjectCall *a,unsigned m)
{return o && a && a->object && a->source_visit && CALL(o,owns_method,a,m);}
bool marvel_original_freezable_reset(const MarvelOriginalCharacterResetChildOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    return own(o,a,20158) && CALL(o,stop_freeze_complete,a) && CALL(o,store_freeze_ignore_timer,a,0.f) &&
        CALL(o,store_just_started_freeze,a,false);
}
bool marvel_original_pushback_reset(const MarvelOriginalCharacterResetChildOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    return own(o,a,20220) &&
        CALL(o,store_pushback_vector3_zero,a,MARVEL_PUSHBACK_DIR) &&
        CALL(o,store_pushback_vector3_zero,a,MARVEL_PUSHBACK_INITIAL_SPEED) &&
        CALL(o,clear_pushback_impulse,a) && CALL(o,store_pushback_instigator,a,0) &&
        CALL(o,store_pushback_vector3_zero,a,MARVEL_PUSHBACK_LAST_POSITION) &&
        CALL(o,store_pushback_bool,a,MARVEL_PUSHBACK_IS_MIRRORED,false) &&
        CALL(o,store_pushback_bool,a,MARVEL_PUSHBACK_CHECK_FOR_MIRROR,false) &&
        CALL(o,store_pushback_bool,a,MARVEL_PUSHBACK_WAIT_FRAME_FOR_MIRROR,false) &&
        CALL(o,store_pushback_decel_override_timer,a,0.f);
}
bool marvel_original_shakable_stop_shake(const MarvelOriginalCharacterResetChildOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    MarvelOriginalAnimatorRef owner=0;
    return own(o,a,20232) && CALL(o,store_shake_timer,a,0.f) && CALL(o,shake_owner,a,&owner) && owner &&
        CALL(o,owner_animation_offset_zero,a,owner);
}
bool marvel_original_shakable_reset(const MarvelOriginalCharacterResetChildOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    return own(o,a,20229) && marvel_original_shakable_stop_shake(o,a) &&
        CALL(o,store_shake_direction,a,0.f);
}
static bool visit(const MarvelOriginalCharacterResetChildPhaseOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalCharacterResetChild k,MarvelOriginalAnimatorRef r,unsigned method,MarvelOriginalAnimatedObjectCall *child)
{
    *child=(MarvelOriginalAnimatedObjectCall){0};
    return r && r!=a->object && CALL(o,child_visit,a,k,r,method,child) && child->object==r &&
        child->source_visit && child->source_visit!=a->source_visit;
}
bool marvel_original_character_reset_child_fields(const MarvelOriginalCharacterResetChildPhaseOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    MarvelOriginalAnimatorRef freezable=0,pushback=0,shake=0;
    MarvelOriginalAnimatedObjectCall f,p,s;MarvelOriginalCharacterStartCall q={0};
    return o && a && a->object && a->source_visit && CALL(o,owns_method,a,5379) &&
        CALL(o,completed_damage_continuation,a) &&
        CALL(o,freezable_field,a,&freezable) && visit(o,a,MARVEL_RESET_FREEZABLE,freezable,20158,&f) &&
        marvel_original_freezable_reset(o->child,&f) &&
        CALL(o,attack_call,a,&q) && q.actor==a->object && q.source_visit==a->source_visit && o->attack &&
        CALL(o->attack,pushback,&q,&pushback) && pushback!=freezable &&
        visit(o,a,MARVEL_RESET_PUSHBACK,pushback,20220,&p) && p.source_visit!=f.source_visit &&
        marvel_original_pushback_reset(o->child,&p) &&
        CALL(o,shakable_field,a,&shake) && shake!=freezable && shake!=pushback &&
        visit(o,a,MARVEL_RESET_SHAKABLE,shake,20229,&s) && s.source_visit!=f.source_visit && s.source_visit!=p.source_visit &&
        marvel_original_shakable_reset(o->child,&s);
}
#undef CALL
