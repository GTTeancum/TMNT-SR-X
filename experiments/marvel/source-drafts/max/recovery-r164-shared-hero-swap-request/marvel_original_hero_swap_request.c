#include "marvel_original_hero_swap_request.h"
#include <limits.h>

#define CALL(o,name,c,...) ((o)->name && (o)->name((o)->ctx,(c),__VA_ARGS__))

static bool qualified(const MarvelOriginalHeroSwapOps *o,const MarvelOriginalPlayerEnergyCall *c)
{
    return o && c && c->actor && c->fixed_hero && c->player_info && c->source_visit &&
        o->owns_call && o->owns_call(o->ctx,c);
}
static bool player(const MarvelOriginalHeroSwapOps *o,const MarvelOriginalPlayerEnergyCall *c,MarvelOriginalEnergyRef *out)
{
    *out=0;
    return CALL(o,current_player_info,c,out) && *out && *out==c->player_info;
}
static bool limit(const MarvelOriginalHeroSwapOps *o,const MarvelOriginalPlayerEnergyCall *c,int32_t *out)
{
    MarvelOriginalEnergyRef p;
    return player(o,c,&p) && CALL(o,hero_limit,c,p,out);
}
/* Exact original signed unchecked CurrentHeroIndex+1, then fresh HeroLimit
 * remainder. Refuse unsupported arithmetic faults; no assumed roster size. */
static bool next_index(const MarvelOriginalHeroSwapOps *o,const MarvelOriginalPlayerEnergyCall *c,int32_t *out)
{
    MarvelOriginalEnergyRef p;
    int32_t index,n;
    if (!player(o,c,&p) || !CALL(o,current_hero_index,c,p,&index) || !limit(o,c,&n) ||
        !n) return false;
    uint32_t bits=(uint32_t)index+UINT32_C(1);
    int32_t advanced=bits<=(uint32_t)INT32_MAX?(int32_t)bits:(int32_t)((int64_t)bits-INT64_C(4294967296));
    if (advanced==INT32_MIN && n==-1) return false;
    *out=advanced%n;
    return true;
}
static bool heroes(const MarvelOriginalHeroSwapOps *o,const MarvelOriginalPlayerEnergyCall *c,MarvelOriginalEnergyRef *out)
{
    MarvelOriginalEnergyRef p;
    *out=0;
    return player(o,c,&p) && CALL(o,heroes,c,p,out) && *out;
}
static bool row(const MarvelOriginalHeroSwapOps *o,const MarvelOriginalPlayerEnergyCall *c,
    MarvelOriginalEnergyRef list,int32_t index,MarvelOriginalEnergyRef *out)
{
    *out=0;
    /* Callback owns checked actual original List.GetItem occurrence;
     * never use an invalid index as a native unchecked array offset. */
    return list && CALL(o,hero_at,c,list,index,out) && index>=0 && *out;
}
/* #94 GamePlayerHeroInfo.SlotUsed. Two separate original CharacterIndex
 * getter occurrences, second before actual CharacterManager singleton. */
static bool slot_used(const MarvelOriginalHeroSwapOps *o,const MarvelOriginalPlayerEnergyCall *c,
    MarvelOriginalEnergyRef hero,bool *out)
{
    int32_t index,count;
    MarvelOriginalEnergyRef manager=0,characters=0;
    if (!CALL(o,hero_character_index,c,hero,&index)) return false;
    if (index<0) {
        *out=false;
        return true;
    }
    if (!CALL(o,hero_character_index,c,hero,&index) ||
        !CALL(o,character_manager,c,&manager) || !manager ||
        !CALL(o,characters,c,manager,&characters) || !characters ||
        !CALL(o,characters_count,c,characters,&count) || count<0) return false;
    *out=index<count;
    return true;
}
/* #9756. The first actual HeroInfo.Disabled getter precedes the source
 * explicit range check. The checked List.GetItem callback must reject
 * invalid/nonowned access rather than fabricate a false readiness result. */
static bool hero_ready(const MarvelOriginalHeroSwapOps *o,const MarvelOriginalPlayerEnergyCall *c,
    int32_t index,bool *ready)
{
    MarvelOriginalEnergyRef cutscene=0,p,list,again,h,h2,scene=0,map=0,seat=0,target=0;
    bool yes;
    int32_t n,hp;
    *ready=false;
    if (!CALL(o,current_cutscene,c,&cutscene)) return false;
    if (cutscene) return true;
    if (!player(o,c,&p) || !CALL(o,just_swapped,c,p,&yes)) return false;
    if (yes) return true;
    if (!heroes(o,c,&list) || !row(o,c,list,index,&h) || !CALL(o,hero_disabled,c,h,&yes)) return false;
    if (yes) return true;
    if (index<0) return true;
    if (!heroes(o,c,&again) || again!=list || !CALL(o,heroes_count,c,again,&n) || n<0) return false;
    if (index>=n) return true;
    if (!heroes(o,c,&again) || again!=list || !row(o,c,again,index,&h2) || h2!=h ||
        !slot_used(o,c,h2,&yes)) return false;
    if (!yes) return true;
    if (!CALL(o,hero_hp,c,h2,&hp)) return false;
    if (hp<=0) return true;
    if (!CALL(o,active_scene,c,&scene) || !scene || !CALL(o,scene_players,c,scene,&map) || !map ||
        !player(o,c,&p) || !CALL(o,scene_player_list,c,map,p,&seat) || !seat ||
        !CALL(o,scene_player_at,c,seat,index,&target)) return false;
    if (!target) return true;
    if (!CALL(o,owns_target_body,c,target,h2,index) || !CALL(o,body_active,c,target,&yes)) return false;
    *ready=!yes;
    return true;
}
bool marvel_original_player_hero_ready_for_team_swap_or_help(const MarvelOriginalHeroSwapOps *o,
    const MarvelOriginalPlayerEnergyCall *c,int32_t index,bool *ready)
{
    if (!ready) return false;
    *ready=false;
    bool actual;
    if (!qualified(o,c) || !hero_ready(o,c,index,&actual)) return false;
    *ready=actual;
    return true;
}
/* #9586 Player.IsReleased around the retained controller ActionID.
 * Source first Controller-null test, then nullable Scene/HUD/MainHUD paused
 * test, then fresh Controller getter and genuine shared BaseController
 * IsReleased. Unlike held Player.IsTriggered, no active-player gate here. */
static bool released(const MarvelOriginalHeroSwapOps *o,const MarvelOriginalPlayerEnergyCall *c,
    const MarvelSourceReleaseController *initial,const MarvelSourceReleaseActionId *id,bool *out)
{
    const MarvelSourceReleaseController *controller=0;
    MarvelOriginalEnergyRef scene=0,hud=0;
    bool paused;
    *out=false;
    if (!CALL(o,current_controller,c,&controller)) return false;
    if (!controller) return true;
    if (controller!=initial || !CALL(o,current_scene,c,&scene)) return false;
    if (scene && !CALL(o,scene_main_hud,c,scene,&hud)) return false;
    if (hud) {
        if (!CALL(o,hud_paused,c,hud,&paused)) return false;
        if (paused) return true;
    }
    controller=0;
    if (!CALL(o,current_controller,c,&controller) || controller!=initial) return false;
    return marvel_source_controller_is_released(o->release,controller,id,out);
}
/* #9760 0092..00e4. Genuine false readiness/energy goes through next
 * actual HeroInfo SlotUsed/HP and optional authored partner-KO sound. */
static bool failed_swap_feedback(const MarvelOriginalHeroSwapOps *o,const MarvelOriginalPlayerEnergyCall *c)
{
    MarvelOriginalEnergyRef list,h,audio=0,ci=0,sound=0;
    int32_t index,hp;
    bool used;
    if (!heroes(o,c,&list) || !next_index(o,c,&index) || !row(o,c,list,index,&h) ||
        !slot_used(o,c,h,&used)) return false;
    if (!used) return true;
    if (!CALL(o,hero_hp,c,h,&hp)) return false;
    if (hp>0) return true;
    return o->energy && CALL(o->energy,audio_manager,c,&audio) && audio &&
        CALL(o->energy,current_character,c,&ci) && ci && ci==c->character_info &&
        CALL(o,hero_swap_partner_ko_sound,c,ci,&sound) &&
        CALL(o->energy,play_sound,c,audio,sound,-1);
}
bool marvel_original_player_check_hero_swap(const MarvelOriginalHeroSwapOps *o,
    const MarvelOriginalPlayerEnergyCall *c,MarvelOriginalHeroSwapResult *result)
{
    if (!result) return false;
    *result=(MarvelOriginalHeroSwapResult){MARVEL_ORIGINAL_SWAP_UNAVAILABLE,MARVEL_ORIGINAL_ENERGY_UNAVAILABLE};
    int32_t n,index,cost;
    float buffered;
    if (!qualified(o,c) || !limit(o,c,&n)) return false;
    if (n<=1) {
        result->status=MARVEL_ORIGINAL_SWAP_NOT_REQUESTED;
        return true;
    }
    if (!CALL(o,read_back_buffer,c,5,&buffered)) return false;
    if (!(buffered>0.f)) { /* #9648 IsBackBufferActive(5,false) */
        result->status=MARVEL_ORIGINAL_SWAP_NOT_REQUESTED;
        return true;
    }
    const MarvelSourceReleaseController *controller=0;
    const MarvelSourceReleaseActionId *id=0;
    bool yes;
    if (!CALL(o,current_controller,c,&controller) || !controller ||
        !CALL(o,team_swap_action,c,controller,&id) || !released(o,c,controller,id,&yes)) return false;
    if (!yes) {
        result->status=MARVEL_ORIGINAL_SWAP_NOT_REQUESTED;
        return true;
    }
    if (!CALL(o,clear_back_buffer,c,5) || !next_index(o,c,&index) || !hero_ready(o,c,index,&yes)) return false;
    if (!yes) {
        if (!failed_swap_feedback(o,c)) return false;
        result->status=MARVEL_ORIGINAL_SWAP_NOT_READY;
        return true;
    }
    MarvelOriginalEnergyRef settings=0;
    MarvelOriginalPlayerEnergyResult energy;
    if (!o->energy || !CALL(o->energy,game_settings,c,&settings) || !settings ||
        !CALL(o,hero_swap_energy_cost,c,settings,&cost) ||
        !marvel_original_player_try_consume_energy(o->energy,c,cost,false,&energy)) return false;
    switch (energy) {
    case MARVEL_ORIGINAL_ENERGY_NO_AUTHORITY:
    case MARVEL_ORIGINAL_ENERGY_DROPPING_IN:
    case MARVEL_ORIGINAL_ENERGY_INSUFFICIENT:
        if (!failed_swap_feedback(o,c)) return false;
        result->status=MARVEL_ORIGINAL_SWAP_ENERGY_REFUSED;
        result->energy=energy;
        return true;
    case MARVEL_ORIGINAL_ENERGY_INFINITE:
    case MARVEL_ORIGINAL_ENERGY_CONSUMED:
        /* Original reads index/limit again after successful resource
         * mutation. Actual source SwitchHero(index,true,0), not KO or
         * a cached earlier target/index or direct roster write. */
        if (!next_index(o,c,&index) || !CALL(o,switch_hero,c,index,true,0)) return false;
        result->status=MARVEL_ORIGINAL_SWAP_SWITCHED;
        result->energy=energy;
        return true;
    default:return false;
    }
}

#undef CALL
