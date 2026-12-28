#include "marvel_original_switch_hero.h"

#define CALL(o,name,c,...) ((o)->name && (o)->name((o)->ctx,(c),__VA_ARGS__))

static bool qualified(const MarvelOriginalSwitchHeroOps *o,const MarvelOriginalPlayerEnergyCall *c)
{
    return o && o->swap && c && c->actor && c->fixed_hero && c->player_info && c->source_visit &&
        o->swap->owns_call && o->swap->owns_call(o->swap->ctx,c);
}
static bool player(const MarvelOriginalSwitchHeroOps *o,const MarvelOriginalPlayerEnergyCall *c,MarvelOriginalEnergyRef *out)
{
    *out=0;
    return CALL(o->swap,current_player_info,c,out) && *out && *out==c->player_info;
}
/* #9434 source nonnull GrabInstigator test and second read/cast;
 * otherwise actual retained _teamSwapTarget. Do not merge the getters. */
static bool team_swap_target(const MarvelOriginalSwitchHeroOps *o,const MarvelOriginalPlayerEnergyCall *c,MarvelOriginalEnergyRef *out)
{
    MarvelOriginalEnergyRef grab=0;
    if (!CALL(o,grab_instigator,c,&grab)) return false;
    if (!grab) return CALL(o,retained_team_swap_target,c,out);
    grab=0;
    if (!CALL(o,grab_instigator,c,&grab)) return false;
    return CALL(o,cast_enemy,c,grab,out) && *out==grab;
}
/* #9758 null, Position.Z below -10, then actual visibility. Original
 * bge.un allows unordered comparison to reach visibility, not failure. */
static bool validate_target(const MarvelOriginalSwitchHeroOps *o,const MarvelOriginalPlayerEnergyCall *c,
    MarvelOriginalEnergyRef target,MarvelOriginalEnergyRef *out)
{
    *out=0;
    if (!target) return true;
    float z;
    bool visible;
    if (!CALL(o,target_position_z,c,target,&z)) return false;
    if (z < -10.f) return true;
    if (!CALL(o,target_visible,c,target,&visible)) return false;
    if (visible) *out=target;
    return true;
}
bool marvel_original_player_get_team_swap_target(const MarvelOriginalSwitchHeroOps *o,
    const MarvelOriginalPlayerEnergyCall *c,MarvelOriginalEnergyRef *out)
{
    if (!out) return false;
    *out=0;
    MarvelOriginalEnergyRef actual=0;
    if (!qualified(o,c) || !team_swap_target(o,c,&actual)) return false;
    *out=actual;
    return true;
}
bool marvel_original_player_validate_team_swap_target(const MarvelOriginalSwitchHeroOps *o,
    const MarvelOriginalPlayerEnergyCall *c,MarvelOriginalEnergyRef target,MarvelOriginalEnergyRef *out)
{
    if (!out) return false;
    *out=0;
    return qualified(o,c) && validate_target(o,c,target,out);
}
/* #9759 004c..0072: two separate actual AudioManager singleton reads;
 * outgoing CharacterInfo retained on old body despite selected index. */
static bool exit_sounds(const MarvelOriginalSwitchHeroOps *o,const MarvelOriginalPlayerEnergyCall *c)
{
    const MarvelOriginalPlayerEnergyOps *audio=o->swap->energy;
    MarvelOriginalEnergyRef manager=0,ci=0,sound=0,settings=0;
    if (!audio || !CALL(audio,audio_manager,c,&manager) || !manager ||
        !CALL(audio,current_character,c,&ci) || !ci || ci!=c->character_info ||
        !CALL(o,hero_swap_exit_sound,c,ci,&sound) ||
        !CALL(audio,play_sound,c,manager,sound,-1)) return false;
    manager=0;sound=0;
    return CALL(audio,audio_manager,c,&manager) && manager &&
        CALL(o,menu_settings,c,&settings) && settings &&
        CALL(o,player_hero_swap_sound,c,settings,&sound) && CALL(audio,play_sound,c,manager,sound,-1);
}
bool marvel_original_player_switch_hero(const MarvelOriginalSwitchHeroOps *o,
    const MarvelOriginalPlayerEnergyCall *c,int32_t index,bool play_exit_sounds,int32_t team_help)
{
    MarvelOriginalEnergyRef enemy=0,validated=0,p,scene=0,map=0,seat=0,target=0,hud=0;
    if (!qualified(o,c) || !team_swap_target(o,c,&enemy) || !validate_target(o,c,enemy,&validated)) return false;
    /* Source setters occur before target dictionary lookup. The source
     * lease must continue to identify the old fixed body fields. */
    if (!player(o,c,&p) || !CALL(o,set_current_hero_index,c,p,index) ||
        !player(o,c,&p) || !CALL(o,set_just_swapped,c,p,true) ||
        !CALL(o->swap,active_scene,c,&scene) || !scene ||
        !CALL(o->swap,scene_players,c,scene,&map) || !map ||
        !player(o,c,&p) || !CALL(o->swap,scene_player_list,c,map,p,&seat) || !seat ||
        !CALL(o->swap,scene_player_at,c,seat,index,&target)) return false;
    /* The actual source can receive a genuinely null Player dictionary
     * value. Skip target activation/sounds, but do not skip HUD/role tail. */
    if (target) {
        if (!CALL(o,owns_activation_target,c,target,p,index)) return false;
        if (play_exit_sounds && !exit_sounds(o,c)) return false;
        if (!CALL(o,activate,c,target,c->actor,validated,team_help)) return false;
    }
    scene=0;
    if (!CALL(o->swap,current_scene,c,&scene)) return false;
    if (scene && !CALL(o->swap,scene_main_hud,c,scene,&hud)) return false;
    if (hud && (!player(o,c,&p) || !CALL(o,hud_on_player_switch_hero,c,hud,p))) return false;
    int32_t role;
    if (!CALL(o,remote_role,c,&role)) return false;
    if (role==4) {
        MarvelOriginalEnergyRef extra=0;
        if (!CALL(o,new_int_network_extra,c,index,&extra) || !extra ||
            !CALL(o,send_actor_message,c,c->actor,c->actor,77,extra,true,true)) return false;
    }
    return true;
}

#undef CALL
