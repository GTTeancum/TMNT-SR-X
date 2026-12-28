#include "marvel_original_player_retire_reload_hook.h"
#define CALL(o,n,c,...) ((o)->n && (o)->n((o)->ctx,(c),__VA_ARGS__))
#define CALL0(o,n,c) ((o)->n && (o)->n((o)->ctx,(c)))
static bool own(const MarvelOriginalPlayerRetireOps *o,const MarvelOriginalAnimatedObjectCall *c,unsigned method)
{return o && c && c->object && c->source_visit && CALL(o,owns_method,c,method);}
static bool animator_uninit(const MarvelOriginalPlayerRetireOps *o,const MarvelOriginalAnimatedObjectCall *c,MarvelOriginalPlayerAnimatorField field)
{
    MarvelOriginalAnimatorRef a=0;MarvelOriginalAnimatorCall call={0};
    return CALL(o,player_animator_field,c,field,&a) && a &&
        CALL(o,animator_visit,c,a,16899,&call) && call.animator==a && call.source_visit &&
        marvel_original_animator_uninit(o->animator,&call);
}
bool marvel_original_attack_list_remove_reloadable_asset_user(const MarvelOriginalPlayerRetireOps *o,const MarvelOriginalAnimatedObjectCall *c)
{return own(o,c,894);} /* Original Game.exe #894 is literal ret. */
bool marvel_original_player_uninit(const MarvelOriginalPlayerRetireOps *o,const MarvelOriginalAnimatedObjectCall *c)
{
    if (!own(o,c,9593) || !CALL0(o,character_uninit,c)) return false;
    MarvelOriginalAnimatorRef damage=0,hud=0,scene=0,camera=0;
    if (!CALL(o,damage_taker,c,&damage) || !damage || !CALL(o,set_damage_taker_health_stat,c,damage,0) ||
        !animator_uninit(o,c,MARVEL_PLAYER_SPECIAL_HUD_ANIMATOR) ||
        !animator_uninit(o,c,MARVEL_PLAYER_SPAWN_ID_ANIMATOR) ||
        !animator_uninit(o,c,MARVEL_PLAYER_SWAP_OUT_FX) ||
        !animator_uninit(o,c,MARVEL_PLAYER_SWAP_IN_FX) ||
        !CALL(o,grab_reaction_hud,c,&hud)) return false;
    if (hud && (!CALL(o,grab_reaction_hud,c,&hud) || !hud ||
        !CALL(o,menu_uninit,c,hud) || !CALL(o,store_grab_reaction_hud,c,0))) return false;
    /* Original no null check on Scene2d.Active, one CurrentCamera
     * getter then nullable branch (dup), actual target is same actor. */
    return CALL(o,active_scene,c,&scene) && scene && CALL(o,current_camera,c,scene,&camera) &&
        (!camera || CALL(o,remove_camera_target,c,camera,c->object)) &&
        marvel_original_attack_list_remove_reloadable_asset_user(o,c);
}
bool marvel_original_web_player_uninit(const MarvelOriginalPlayerRetireOps *o,const MarvelOriginalAnimatedObjectCall *c)
{
    MarvelOriginalAnimatorRef rope=0;
    return own(o,c,9967) && marvel_original_player_uninit(o,c) &&
        animator_uninit(o,c,MARVEL_WEB_PULL_TIP_ANIMATOR) &&
        CALL(o,web_pull_rope_component,c,&rope) && CALL(o,remove_character_component,c,rope);
}
bool marvel_original_player_on_asset_reloaded(const MarvelOriginalPlayerRetireOps *o,const MarvelOriginalAnimatedObjectCall *c,MarvelOriginalAnimatorRef type)
{
    MarvelOriginalAnimatorRef attack=0;bool equal;
    return own(o,c,9594) && CALL(o,attack_list_type,c,&attack) && attack &&
        CALL(o,type_equality,c,type,attack,&equal) && (!equal || CALL0(o,setup_attacks_virtual,c));
}
#undef CALL
#undef CALL0
