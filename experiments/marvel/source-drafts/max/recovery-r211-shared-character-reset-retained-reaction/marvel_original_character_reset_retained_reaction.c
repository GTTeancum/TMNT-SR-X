#include "marvel_original_character_reset_retained_reaction.h"
#define CALL(o,n,...) ((o)->n && (o)->n((o)->ctx,__VA_ARGS__))
static bool own(const MarvelOriginalCharacterReactionSetterOps *o,const MarvelOriginalAnimatedObjectCall *a,unsigned m)
{return o && a && a->object && a->source_visit && CALL(o,owns_method,a,m);}
static bool attack_call(const MarvelOriginalCharacterReactionSetterOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalCharacterStartCall *q)
{return CALL(o,attack_call,a,q)&&q->actor==a->object&&q->source_visit==a->source_visit;}
bool marvel_original_character_set_reinforced_armor_hp(const MarvelOriginalCharacterReactionSetterOps *o,const MarvelOriginalAnimatedObjectCall *a,int32_t hp)
{
    int32_t max;
    if (!own(o,a,5011) || !CALL(o,reinforced_armor_max_hp,a,&max)) return false;
    /* Original #12377 signed Clamp(HP,0,actual MaxHP). */
    if (max<0)max=0;
    return CALL(o,store_reinforced_armor_hp,a,hp<0?0:hp>max?max:hp);
}
bool marvel_original_boss_set_reinforced_armor_hp(const MarvelOriginalCharacterReactionSetterOps *o,const MarvelOriginalAnimatedObjectCall *a,int32_t hp)
{
    int32_t current;
    if (!own(o,a,7604) || !CALL(o,virtual_reinforced_armor_hp,a,&current)) return false;
    /* Source compares supplied HP before base clamp; retain true flag
     * effect even if later clamp gives same HP. No packet/message send. */
    if (hp!=current && !CALL(o,set_send_update_boss_hp_message,a,true)) return false;
    return marvel_original_character_set_reinforced_armor_hp(o,a,hp);
}
bool marvel_original_character_virtual_set_reinforced_armor_hp(const MarvelOriginalCharacterReactionSetterOps *o,const MarvelOriginalAnimatedObjectCall *a,int32_t hp)
{
    unsigned m;
    if (!o || !a || !a->object || !a->source_visit || !CALL(o,resolve_reinforced_armor_setter,a,&m)) return false;
    if (m==5011) return marvel_original_character_set_reinforced_armor_hp(o,a,hp);
    if (m==7604) return marvel_original_boss_set_reinforced_armor_hp(o,a,hp);
    return false;
}
bool marvel_original_game_object_can_replicate(const MarvelOriginalCharacterReactionSetterOps *o,const MarvelOriginalAnimatedObjectCall *a,bool *out)
{
    int32_t role;
    if (!out || !own(o,a,9376) || !CALL(o,virtual_role,a,&role)) return false;
    *out=role==1;return true;
}
bool marvel_original_character_set_last_attacker(const MarvelOriginalCharacterReactionSetterOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalAnimatorRef attacker)
{
    MarvelOriginalCharacterStartCall q={0};MarvelOriginalCharacterStartRef replication=0;bool r;
    return own(o,a,5272) && CALL(o,store_last_attacker,a,attacker) &&
        attack_call(o,a,&q) && o->shared && CALL(o->shared,replication,&q,&replication) &&
        marvel_original_game_object_can_replicate(o,a,&r) && replication &&
        CALL(o,store_replicate_last_attacker,a,replication,r);
}
bool marvel_original_character_reset_retained_reaction(const MarvelOriginalCharacterResetReactionOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    MarvelOriginalCharacterStartCall q={0};
    if (!o || !a || !a->object || !a->source_visit || !CALL(o,owns_method,a,5379) ||
        !CALL(o,completed_child_resets,a) || !o->setters || !o->setters->shared || !attack_call(o->setters,a,&q)) return false;
    const MarvelOriginalCharacterStartAttackOps *s=o->setters->shared;
    return CALL(s,set_current_attack_phase,&q,0) &&
        CALL(o,store_hit_result,a,MARVEL_RESET_PENDING_HIT_RESULT,0) &&
        CALL(o,store_hit_result,a,MARVEL_RESET_CURRENT_HIT_RESULT,0) &&
        CALL(o,store_hit_result,a,MARVEL_RESET_INSTANTANEOUS_HIT_RESULT,0) &&
        CALL(o,set_has_started_hit_reaction,a,false) && CALL(o,store_is_knockdown_hit_paused,a,false) &&
        CALL(o,clear_nullable_knockdown_impulse,a,MARVEL_RESET_CUSTOM_KNOCKDOWN_HORIZONTAL) &&
        CALL(o,clear_nullable_knockdown_impulse,a,MARVEL_RESET_CUSTOM_KNOCKDOWN_VERTICAL) &&
        CALL(o,store_knockdown_post_recovery_ignore_timer,a,0.f) && CALL(o,store_has_bounced,a,false) &&
        CALL(o,set_can_do_damage,a,true) && CALL(o,set_has_armor,a,false) &&
        CALL(o,set_reinforced_armor_max_hp,a,0) && marvel_original_character_virtual_set_reinforced_armor_hp(o->setters,a,0) &&
        CALL(o,set_reinforced_armor_repair_threshold,a,0) && CALL(o,set_reinforced_armor_repair_counter,a,0) &&
        CALL(o,set_reinforced_armor_repair_time_limit,a,0.f) && CALL(o,set_reinforced_armor_repair_timer,a,0.f) &&
        CALL(s,set_attack_armor_active,&q,true) && CALL(o,set_is_turning_around,a,false) &&
        CALL(s,set_alternate_counter,&q,0) && marvel_original_character_set_last_attacker(o->setters,a,0);
}
#undef CALL
