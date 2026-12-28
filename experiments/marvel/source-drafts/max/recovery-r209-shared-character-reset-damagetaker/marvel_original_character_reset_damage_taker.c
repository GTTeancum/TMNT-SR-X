#include "marvel_original_character_reset_damage_taker.h"
#define CALL(o,n,...) ((o)->n && (o)->n((o)->ctx,__VA_ARGS__))
#define DC(n,...) (o->n && o->n(s->ctx,__VA_ARGS__))
static bool health(const MarvelOriginalCharacterCtorSetterOps *s,MarvelDamageStateTaker *t,const MarvelDamageStateHealthStat **out)
{return s && s->damage_state && s->damage_state->health_stat && s->damage_state->health_stat(s->ctx,t,out) && *out;}
bool marvel_original_damage_taker_get_max_hp(const MarvelOriginalDamageTakerResetOps *o,MarvelDamageStateTaker *t,int32_t *out)
{
    if (!o || !o->shared || !t || !out) return false;
    const MarvelOriginalCharacterCtorSetterOps *s=o->shared;
    const MarvelDamageStateHealthStat *h=0;unsigned method;
    if (!CALL(s,owns_taker_method,t,20133) || !health(s,t,&h) || !DC(resolve_health_max_hp_getter,h,&method) ||
        (method!=20169 && method!=11227) || !CALL(s,owns_health_method,h,method)) return false;
    if (method==20169) return CALL(s,health_max_hp_field,h,out);
    if (method==11227) return DC(player_health_get_max_hp,h,out);
    return false;
}
bool marvel_original_damage_taker_set_hp(const MarvelOriginalDamageTakerResetOps *o,MarvelDamageStateTaker *t,int32_t hp)
{
    if (!o || !o->shared || !t) return false;
    const MarvelOriginalCharacterCtorSetterOps *s=o->shared;
    const MarvelDamageStateHealthStat *h=0;unsigned method;
    if (!CALL(s,owns_taker_method,t,20130) || !health(s,t,&h) || !DC(resolve_health_hp_setter,h,&method) ||
        (method!=20166 && method!=11224) || !CALL(s,owns_health_method,h,method)) return false;
    if (method==11224) return DC(player_health_set_hp_complete,h,hp);
    if (method!=20166) return false;
    int32_t min,max;
    if (!CALL(s,health_min_hp_field,h,&min) || !CALL(s,health_max_hp_field,h,&max)) return false;
    /* Original #12377 Int32 Clamp, no damage or feedback logic. */
    if (max<min)max=min;
    return CALL(s,store_hp,h,hp<min?min:hp>max?max:hp);
}
bool marvel_original_damage_taker_reset(const MarvelOriginalDamageTakerResetOps *o,MarvelDamageStateTaker *t,bool reset_hp)
{
    if (!o || !o->shared || !t) return false;
    const MarvelOriginalCharacterCtorSetterOps *s=o->shared;
    int32_t max;
    if (!CALL(s,owns_taker_method,t,20147) || !o->min_hp || o->min_hp->common!=s ||
        !marvel_original_damage_taker_set_min_hp(o->min_hp,t,0)) return false;
    if (reset_hp && (!marvel_original_damage_taker_get_max_hp(o,t,&max) || !marvel_original_damage_taker_set_hp(o,t,max))) return false;
    return CALL(s,owns_taker_method,t,20138) && DC(set_can_be_hurt,t,true) &&
        DC(store_is_invulnerable,t,false) && DC(store_blink_accumulated_time,t,0.f);
}
bool marvel_original_character_reset_damage_continuation(const MarvelOriginalCharacterResetDamageOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    MarvelOriginalCharacterStartCall q={0};MarvelDamageStateActor *actor=0;MarvelDamageStateTaker *t=0;unsigned m;
    if (!o || !a || !a->object || !a->source_visit || !CALL(o,owns_method,a,5379) ||
        !CALL(o,completed_shadow_reset,a) || !CALL(o,attack_call,a,&q) || q.actor!=a->object || q.source_visit!=a->source_visit ||
        !o->attack || !CALL(o->attack,set_current_attack,&q,0) ||
        !CALL(o->attack,set_current_attack_damage_info,&q,0) ||
        !CALL(o,set_current_body_attack,a,0) || !CALL(o,set_current_body_attack_damage_info,a,0) ||
        !CALL(o,set_current_grab_detection_damage_info,a,0) ||
        !CALL(o,same_damage_actor,a,&actor) || !actor || !o->damage || !o->damage->shared ||
        !o->damage->shared->damage_state || !o->damage->shared->damage_state->damage_taker_field ||
        !o->damage->shared->damage_state->damage_taker_field(o->damage->shared->ctx,actor,MARVEL_DAMAGE_FIELD_CHARACTER,&t) ||
        !CALL(o,resolve_reset_hp_on_reset,a,&m) || (m!=5007 && m!=9408) ||
        !CALL(o,owns_reset_hp_on_reset,a,m) || !t) return false;
    return marvel_original_damage_taker_reset(o->damage,t,m==5007);
}
#undef DC
#undef CALL
