#include "marvel_original_player_init_tail.h"
#include <stddef.h>
#define CALL(o,n,...) ((o)->n && (o)->n((o)->ctx,__VA_ARGS__))
bool marvel_original_attack_list_add_reloadable_asset_user(const MarvelOriginalPlayerInitTailOps *o,const MarvelOriginalAnimatedObjectCall *a)
{return o && a && a->object && a->source_visit && CALL(o,owns_method,a,893);}
static bool ordinary(const MarvelOriginalPlayerInitTailOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    MarvelOriginalAnimatorRef manager=0,trail=0,anim=0,data=0,path=0,hud=0,menu=0,name=0,obj=0,button=0,list=0,row=0,typed=0;
    MarvelOriginalAnimatorCall aq={0};MOAttackLookupCall lq={0};bool indexed;
    if (!CALL(o,hero_swap_trail,a,&trail) || !CALL(o,animator,a,&anim) || !anim ||
        !CALL(o,animator_visit,a,anim,&aq) || aq.animator!=anim || !aq.source_visit ||
        !o->animator_query || !CALL(o->animator_query,animation_data,&aq,&data) || !data ||
        !CALL(o,has_indexed_shader,a,data,&indexed) || !trail || !CALL(o,trail_init,a,trail,indexed)) return false;
    /* Fresh actual ContextManager source getter; original load method
     * type GameMenu, flags true,false. */
    if (!CALL(o,context_manager,a,&manager) || !manager ||
        !CALL(o,literal,a,MARVEL_PLAYER_GRAB_REACTION_MENU,&path) || !path ||
        !CALL(o,load_game_menu,a,manager,path,true,false,&hud) || !CALL(o,store_grab_hud,a,hud) ||
        !CALL(o,grab_hud,a,&menu) || menu!=hud ||
        !CALL(o,literal,a,MARVEL_PLAYER_GRAB_REACTION_BUTTON,&name) || !name || !menu ||
        !CALL(o,get_menu_object_by_name,a,menu,name,&obj) ||
        !CALL(o,cast_menu_text_control,a,obj,&button) || button!=obj ||
        !CALL(o,store_grab_button,a,button) ||
        !CALL(o,grab_hud,a,&menu) || menu!=hud || !menu || !CALL(o,menu_init_complete,a,menu) ||
        !CALL(o,grab_hud,a,&menu) || menu!=hud || !menu || !CALL(o,menu_reset_complete,a,menu)) return false;
    return CALL(o,attack_list,a,&list) && list &&
        CALL(o,literal,a,MARVEL_PLAYER_THROWN_ON_OTHERS_ATTACK,&name) && name &&
        CALL(o,attack_lookup_visit,a,list,&lq) && lq.list==list && lq.source_visit &&
        marvel_original_attack_list_get_attack(o->attack_lookup,&lq,name,&row) &&
        CALL(o,cast_player_attack_stats,a,row,&typed) && typed==row &&
        CALL(o,store_thrown_attack,a,typed);
}
bool marvel_original_player_init_tail(const MarvelOriginalPlayerInitTailOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    MOJumpActor *player=NULL;MOCombatRing *r=NULL;
    const MORingConstructorOccurrence *q=NULL;
    MarvelOriginalAnimatorRef manager=0;bool editor;
    if (!o || !a || !a->object || !a->source_visit || !CALL(o,owns_method,a,9592) ||
        !CALL(o,completed_flash_definitions,a) || !CALL(o,same_player,a,&player) || !player ||
        !CALL(o,new_combat_ring,a,&r) || !r || !o->ring ||
        !CALL(o,claim_ring_constructor,a,r,player,o->ring,&q) || !q ||
        !marvel_original_combat_ring_constructor(o->ring,r,q,player) || !CALL(o,store_combat_ring,a,r) ||
        !CALL(o,context_manager,a,&manager) || !manager || !CALL(o,editor_mode,a,manager,&editor)) return false;
    if (!editor && !ordinary(o,a)) return false;
    return marvel_original_attack_list_add_reloadable_asset_user(o,a);
}
#undef CALL
