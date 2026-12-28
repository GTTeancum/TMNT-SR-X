#include "marvel_original_player_energy.h"
#include <limits.h>
#include <math.h>

#define CALL(o, name, c, ...) ((o)->name && (o)->name((o)->ctx,(c),__VA_ARGS__))

/* Only the original fixed HeroInfo/PlayerInfo identity of this actor is
 * allowed. No selected-index lookup after a HeroSwap. */
static bool qualified(const MarvelOriginalPlayerEnergyOps *o,const MarvelOriginalPlayerEnergyCall *c)
{
    return o && c && c->actor && c->fixed_hero && c->player_info && c->source_visit &&
        o->owns_call && o->owns_call(o->ctx,c);
}
static bool hero(const MarvelOriginalPlayerEnergyOps *o,const MarvelOriginalPlayerEnergyCall *c,MarvelOriginalEnergyRef *h)
{
    *h=0;
    return CALL(o,current_hero,c,h) && *h && *h==c->fixed_hero;
}
static bool player(const MarvelOriginalPlayerEnergyOps *o,const MarvelOriginalPlayerEnergyCall *c,MarvelOriginalEnergyRef *p)
{
    *p=0;
    return CALL(o,current_player_info,c,p) && *p && *p==c->player_info;
}
static bool character(const MarvelOriginalPlayerEnergyOps *o,const MarvelOriginalPlayerEnergyCall *c,MarvelOriginalEnergyRef *ci)
{
    *ci=0;
    return CALL(o,current_character,c,ci) && *ci==c->character_info;
}
/* #9453 HasInfiniteEnergy: actual status type3 first, otherwise cheat36. */
static bool infinite(const MarvelOriginalPlayerEnergyOps *o,const MarvelOriginalPlayerEnergyCall *c,bool *yes)
{
    MarvelOriginalEnergyRef list=0,cheats=0;
    if (!CALL(o,status_effect_list,c,&list) || !list ||
        !CALL(o,has_status_effect,c,list,3,yes)) return false;
    if (*yes) return true;
    return CALL(o,cheat_manager,c,&cheats) && cheats && CALL(o,cheat_is_active,c,cheats,36,yes);
}
static bool old_school(const MarvelOriginalPlayerEnergyOps *o,const MarvelOriginalPlayerEnergyCall *c,bool *active)
{
    MarvelOriginalEnergyRef cfg=0;
    return CALL(o,custom_game_config,c,&cfg) && cfg && CALL(o,custom_is_active,c,cfg,4,active);
}
static bool super_cost(const MarvelOriginalPlayerEnergyOps *o,const MarvelOriginalPlayerEnergyCall *c,int32_t *cost)
{
    MarvelOriginalEnergyRef settings=0;
    return CALL(o,game_settings,c,&settings) && settings && CALL(o,old_school_super_cost,c,settings,cost);
}
/* Source conv.r4, multiply by actual single-precision factor, conv.i4
 * (truncate toward zero). Refuse nonfinite/out-of-range values rather than
 * introduce undefined C conversions for an unsupported source value. */
static bool scaled_cost(const MarvelOriginalPlayerEnergyOps *o,const MarvelOriginalPlayerEnergyCall *c,
    int32_t cost,int32_t *out)
{
    MarvelOriginalEnergyRef h;
    float factor;
    volatile float converted=(float)cost;
    if (!hero(o,c,&h) || !CALL(o,hero_energy_factor,c,h,&factor) || !isfinite(factor)) return false;
    volatile float scaled=converted*factor;
    if (!isfinite(scaled) || (double)scaled < (double)INT32_MIN ||
        (double)scaled >= (double)INT32_MAX+1.0) return false;
    *out=(int32_t)scaled;
    return true;
}
/* #9721; preserve the two actual HeroInfo getter occurrences in the
 * ordinary branch, and short-circuit infinite-energy when enough. */
static bool has_energy_required(const MarvelOriginalPlayerEnergyOps *o,const MarvelOriginalPlayerEnergyCall *c,
    int32_t cost,bool old_school_allowed,bool *required)
{
    bool old=false;
    MarvelOriginalEnergyRef h;
    int32_t available,needed;
    if (old_school_allowed && !old_school(o,c,&old)) return false;
    if (old) {
        if (!hero(o,c,&h) || !CALL(o,hero_hp,c,h,&available) || !super_cost(o,c,&needed)) return false;
        *required=available>needed; /* strictly greater, not >= */
        return true;
    }
    if (!hero(o,c,&h) || !CALL(o,hero_energy,c,h,&available) || !scaled_cost(o,c,cost,&needed)) return false;
    if (available>=needed) {
        *required=true;
        return true;
    }
    return infinite(o,c,required);
}
bool marvel_original_player_has_energy_required(const MarvelOriginalPlayerEnergyOps *o,
    const MarvelOriginalPlayerEnergyCall *c,int32_t cost,bool old_school_allowed,bool *required)
{
    if (!required) return false;
    *required=false;
    bool actual=false;
    if (!qualified(o,c) || !has_energy_required(o,c,cost,old_school_allowed,&actual)) return false;
    *required=actual;
    return true;
}
/* Original unchecked int32 sub then Math.Max(result,0), without
 * signed-overflow UB. The actual HeroInfo setter owns further clamping. */
static int32_t subtract_floor(int32_t available,int32_t cost)
{
    uint32_t bits=(uint32_t)available-(uint32_t)cost;
    return bits<=(uint32_t)INT32_MAX ? (int32_t)bits:0;
}
/* #9722 008b..00fc: optional actual depleted sound, optional actual
 * controller rumble, then actual message40 with fresh extra info. */
static bool insufficient_feedback(const MarvelOriginalPlayerEnergyOps *o,const MarvelOriginalPlayerEnergyCall *c)
{
    MarvelOriginalEnergyRef ci, audio=0,sound=0,p,controller=0,system=0,extra=0;
    bool playing;
    if (!character(o,c,&ci)) return false;
    if (ci) {
        if (!CALL(o,audio_manager,c,&audio) || !audio ||
            !character(o,c,&ci) || !CALL(o,depleted_sound,c,ci,&sound) ||
            !CALL(o,sound_is_playing,c,audio,sound,&playing)) return false;
        if (!playing) {
            audio=0;sound=0;
            if (!CALL(o,audio_manager,c,&audio) || !audio ||
                !character(o,c,&ci) || !CALL(o,depleted_sound,c,ci,&sound) ||
                !CALL(o,play_sound,c,audio,sound,-1)) return false;
        }
    }
    if (!player(o,c,&p) || !CALL(o,player_controller,c,p,&controller)) return false;
    if (controller && !CALL(o,rumble,c,controller,0,0.3f)) return false;
    return CALL(o,message_system,c,&system) && system &&
        CALL(o,new_player_message_extra_info,c,&extra) && extra &&
        player(o,c,&p) && CALL(o,set_message_player_info,c,extra,p) &&
        CALL(o,send_message,c,system,0,40,extra,false,false);
}
bool marvel_original_player_try_consume_energy(const MarvelOriginalPlayerEnergyOps *o,
    const MarvelOriginalPlayerEnergyCall *c,int32_t cost,bool old_school_allowed,MarvelOriginalPlayerEnergyResult *result)
{
    if (!result) return false;
    *result=MARVEL_ORIGINAL_ENERGY_UNAVAILABLE;
    bool yes,old=false;
    if (!qualified(o,c) || !CALL(o,authority,c,&yes)) return false;
    if (!yes) {
        *result=MARVEL_ORIGINAL_ENERGY_NO_AUTHORITY;
        return true;
    }
    if (!CALL(o,spawn_dropping_in,c,&yes)) return false;
    if (yes) {
        *result=MARVEL_ORIGINAL_ENERGY_DROPPING_IN;
        return true;
    }
    if (!has_energy_required(o,c,cost,old_school_allowed,&yes)) return false;
    if (!yes) {
        if (!insufficient_feedback(o,c)) return false;
        *result=MARVEL_ORIGINAL_ENERGY_INSUFFICIENT;
        return true;
    }
    /* Original repeats #9453 after the requirement succeeds, including
     * when #9721 itself used that getter on the low-energy branch. */
    if (!infinite(o,c,&yes)) return false;
    if (yes) {
        *result=MARVEL_ORIGINAL_ENERGY_INFINITE;
        return true;
    }
    if (old_school_allowed && !old_school(o,c,&old)) return false;
    MarvelOriginalEnergyRef target,h;
    int32_t available,needed;
    /* The source evaluates the property setter receiver first, then its
     * value expression (second CurrentHeroInfo and actual resource getter). */
    if (!hero(o,c,&target) || !hero(o,c,&h)) return false;
    if (old) {
        if (!CALL(o,hero_hp,c,h,&available) || !super_cost(o,c,&needed) ||
            !CALL(o,set_hero_hp,c,target,subtract_floor(available,needed))) return false;
        *result=MARVEL_ORIGINAL_ENERGY_HP_CONSUMED;
    } else {
        if (!CALL(o,hero_energy,c,h,&available) || !scaled_cost(o,c,cost,&needed) ||
            !CALL(o,set_hero_energy,c,target,subtract_floor(available,needed))) return false;
        *result=MARVEL_ORIGINAL_ENERGY_CONSUMED;
    }
    return true;
}

#undef CALL
