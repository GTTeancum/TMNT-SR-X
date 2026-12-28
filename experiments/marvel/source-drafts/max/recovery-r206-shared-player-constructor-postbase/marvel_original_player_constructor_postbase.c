#include "marvel_original_player_constructor_postbase.h"
#define CALL(o,n,...) ((o)->n && (o)->n((o)->ctx,__VA_ARGS__))
bool marvel_original_health_stat_set_max_hp(const MarvelOriginalCharacterCtorSetterOps *o,const MarvelDamageStateHealthStat *h,int32_t value)
{
    int32_t hp,min,max;
    if (!o || !h || !CALL(o,owns_health_method,h,20170) ||
        !CALL(o,store_max_hp,h,value<0?0:value) ||
        !CALL(o,health_hp_field,h,&hp) || !CALL(o,health_min_hp_field,h,&min) ||
        !CALL(o,health_max_hp_field,h,&max)) return false;
    /* Original #12377 Int32 Clamp: max<min collapses upper bound to
     * min; source reads max after its store, not the supplied value. */
    if (max<min)max=min;
    const int32_t clamped=hp<min?min:hp>max?max:hp;
    return CALL(o,store_hp,h,clamped);
}
bool marvel_original_damage_taker_set_max_hp(const MarvelOriginalCharacterCtorSetterOps *o,MarvelDamageStateTaker *t,int32_t value)
{
    const MarvelDamageStateHealthStat *h=0;
    unsigned method;
    if (!o || !t || !CALL(o,owns_taker_method,t,20134) || !o->damage_state ||
        !o->damage_state->health_stat || !o->damage_state->health_stat(o->ctx,t,&h) || !h ||
        !CALL(o,resolve_health_max_hp_method,h,&method)) return false;
    if (method==20170) return marvel_original_health_stat_set_max_hp(o,h,value);
    if (method==11228) return CALL(o,owns_health_method,h,11228) && CALL(o,player_health_stat_set_max_hp,h,value);
    return false;
}
bool marvel_original_character_set_max_hp(const MarvelOriginalCharacterCtorSetterOps *o,MarvelDamageStateActor *a,int32_t value)
{
    MarvelDamageStateTaker *t=0;
    return o && a && CALL(o,owns_actor_method,a,5317) && o->damage_state && o->damage_state->damage_taker_field &&
        o->damage_state->damage_taker_field(o->ctx,a,MARVEL_DAMAGE_FIELD_CHARACTER,&t) && t &&
        marvel_original_damage_taker_set_max_hp(o,t,value);
}
bool marvel_original_character_set_shake_on_hurt(const MarvelOriginalCharacterCtorSetterOps *o,MarvelDamageStateActor *a,bool value)
{return o && a && CALL(o,owns_actor_method,a,4997) && CALL(o,store_shake_on_hurt,a,value);}
bool marvel_original_character_set_can_grab(const MarvelOriginalCharacterCtorSetterOps *o,MarvelDamageStateActor *a,bool value)
{return o && a && CALL(o,owns_actor_method,a,5170) && CALL(o,store_can_grab,a,value);}
bool marvel_original_player_constructor_postbase(const MarvelOriginalPlayerCtorPostbaseOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    MarvelOriginalAnimatorRef settings=0;MarvelDamageStateActor *character=0;int32_t max;
    return o && a && a->object && a->source_visit && CALL(o,owns_method,a,9581) &&
        CALL(o,completed_character_base,a) &&
        CALL(o,same_character_actor,a,&character) && character &&
        CALL(o,game_settings,a,&settings) && settings && CALL(o,starting_max_hp,a,settings,&max) &&
        marvel_original_character_set_max_hp(o->setters,character,max) &&
        marvel_original_character_set_shake_on_hurt(o->setters,character,false) &&
        marvel_original_character_set_can_grab(o->setters,character,true);
}
#undef CALL
