#ifndef MARVEL_ORIGINAL_SCENE_ROOM_RESET_H
#define MARVEL_ORIGINAL_SCENE_ROOM_RESET_H
#include "marvel_original_scene_repopulate_groups.h"
typedef struct MarvelOriginalPlayfieldResetOps {
    void *ctx;
    bool (*owns_playfield)(void *,MarvelOriginalRepresentativeRef);
    bool (*set_freeze_tile_animations)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*set_hide_overlay_layer)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*get_layer_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*virtual_layer_reset)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalPlayfieldResetOps;
#define MPR_CALL(op,...) (p->op&&p->op(p->ctx,__VA_ARGS__)&&p->owns_playfield(p->ctx,playfield))
#define MRR_VALID(r) marvel_original_representative_valid(r)
/* Original #16536 shared Playfield.Reset. Fresh actual list Count and
 * Item each source occurrence; original virtual Layer.Reset only. */
static inline MarvelOriginalRepresentativeResult marvel_original_playfield_reset(
    MarvelOriginalRepresentativeRef playfield,const MarvelOriginalPlayfieldResetOps *p)
{
    if(!p||!p->owns_playfield||!MRR_VALID(playfield)||!p->owns_playfield(p->ctx,playfield))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    if(!MPR_CALL(set_freeze_tile_animations,playfield,false)||!MPR_CALL(set_hide_overlay_layer,playfield,false))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    for(int32_t i=0;;++i){
        MarvelOriginalRepresentativeRef list={0},layer={0};int32_t count;
        if(!MPR_CALL(get_layer_list,playfield,&list)||!MRR_VALID(list)||!MPR_CALL(get_count,list,&count)||count<0)
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(i>=count)break;
        if(!MPR_CALL(get_layer_list,playfield,&list)||!MRR_VALID(list)||!MPR_CALL(get_item,list,i,&layer)||
           !MRR_VALID(layer)||!MPR_CALL(virtual_layer_reset,layer))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MPR_CALL
typedef struct MarvelOriginalDamageDisplayResetOps {
    void *ctx;
    bool (*owns_display)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_display_items_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_array_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*clear_item_list)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalDamageDisplayResetOps;
#define MDR_CALL(op,...) (d->op&&d->op(d->ctx,__VA_ARGS__)&&d->owns_display(d->ctx,display))
/* Actual #18709 fixed source array indices 0..3, no reallocation or
 * invented authored display entities. */
static inline MarvelOriginalRepresentativeResult marvel_original_damage_display_reset(
    MarvelOriginalRepresentativeRef display,const MarvelOriginalDamageDisplayResetOps *d)
{
    if(!d||!d->owns_display||!MRR_VALID(display)||!d->owns_display(d->ctx,display))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    for(int32_t i=0;i<4;++i){
        MarvelOriginalRepresentativeRef array={0},list={0};
        if(!MDR_CALL(get_display_items_field,display,&array)||!MRR_VALID(array)||!MDR_CALL(get_array_item,array,i,&list)||
           !MRR_VALID(list)||!MDR_CALL(clear_item_list,list))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MDR_CALL
typedef struct MarvelOriginalSceneRoomResetRef {
    MarvelOriginalRepresentativeRef scene,actual_reset_occurrence;
} MarvelOriginalSceneRoomResetRef;
typedef struct MarvelOriginalSceneRoomResetOps {
    void *ctx;
    bool (*owns_room_reset)(void *,const MarvelOriginalSceneRoomResetRef *);
    bool (*get_hud)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*virtual_hud_reset)(void *,MarvelOriginalRepresentativeRef);
    bool (*set_hide_hud)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*set_allow_spawning_over_pits)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*get_should_reset)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_player_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_players)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*players_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*players_move_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*players_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*players_dispose)(void *,MarvelOriginalRepresentativeRef);
    bool (*virtual_player_start_game)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_playfield)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*bind_playfield_reset)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalPlayfieldResetOps **);
    bool (*get_damage_display)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*bind_damage_reset)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalDamageDisplayResetOps **);
    bool (*get_collision_manager)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    /* Actual original #13534 body required; no inferred cache or physics. */
    bool (*collision_manager_reset)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_context_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_current_context)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    /* Original #13178 actual source event call, no actual audio here. */
    bool (*play_music)(void *,MarvelOriginalRepresentativeRef,bool);
} MarvelOriginalSceneRoomResetOps;
static inline bool mrr_owned(const MarvelOriginalSceneRoomResetRef *r,const MarvelOriginalSceneRoomResetOps *o)
{return r&&o&&o->owns_room_reset&&MRR_VALID(r->scene)&&MRR_VALID(r->actual_reset_occurrence)&&o->owns_room_reset(o->ctx,r);}
#define MRR_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&mrr_owned(r,o))
static inline bool mrr_start_games(const MarvelOriginalSceneRoomResetRef *r,const MarvelOriginalSceneRoomResetOps *o)
{
    MarvelOriginalRepresentativeRef manager={0},players={0},en={0},player={0};
    if(!MRR_CALL(get_player_manager,&manager)||!MRR_VALID(manager)||!MRR_CALL(get_players,manager,&players)||!MRR_VALID(players)||
       !MRR_CALL(players_enumerator,players,&en)||!MRR_VALID(en))return false;
    bool done=false,more;
    for(;;){
        if(!MRR_CALL(players_move_next,en,&more))break;
        if(!more){done=true;break;}
        if(!MRR_CALL(players_current,en,&player)||!MRR_VALID(player)||!MRR_CALL(virtual_player_start_game,player))break;
    }
    bool disposed=MRR_CALL(players_dispose,en);return done&&disposed;
}
/* Original Scene2d.Reset #13172 IL0132–01d1, after actual registry /
 * object ownership restoration and before next original fields. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_room_reset(
    const MarvelOriginalSceneRoomResetRef *r,const MarvelOriginalSceneRoomResetOps *o,const MarvelOriginalGroupRepopulateOps *groups)
{
    if(!mrr_owned(r,o)||!groups||groups->ctx!=o->ctx||!groups->owns_scene||!groups->owns_scene(groups->ctx,r->scene))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef hud={0},playfield={0},display={0},collision={0},context_manager={0},context={0};bool should_reset;
    if(marvel_original_scene_repopulate_groups(r->scene,groups)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!mrr_owned(r,o)||
       !MRR_CALL(get_hud,r->scene,&hud)||!marvel_original_representative_nullable(hud)||
       (hud.object&&!MRR_CALL(virtual_hud_reset,hud))||!MRR_CALL(set_hide_hud,r->scene,false)||
       !MRR_CALL(set_allow_spawning_over_pits,r->scene,false)||!MRR_CALL(get_should_reset,r->scene,&should_reset))
        goto incomplete;
    if(should_reset&&!mrr_start_games(r,o))goto incomplete;
    if(!MRR_CALL(get_playfield,r->scene,&playfield)||!marvel_original_representative_nullable(playfield))goto incomplete;
    if(playfield.object){
        const MarvelOriginalPlayfieldResetOps *p=NULL;
        if(!MRR_CALL(bind_playfield_reset,playfield,&p)||!p||
           marvel_original_playfield_reset(playfield,p)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!mrr_owned(r,o))goto incomplete;
    }
    const MarvelOriginalDamageDisplayResetOps *d=NULL;
    if(!MRR_CALL(get_damage_display,r->scene,&display)||!MRR_VALID(display)||!MRR_CALL(bind_damage_reset,display,&d)||!d||
       marvel_original_damage_display_reset(display,d)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!mrr_owned(r,o)||
       !MRR_CALL(get_collision_manager,r->scene,&collision)||!MRR_VALID(collision)||!MRR_CALL(collision_manager_reset,collision)||
       !MRR_CALL(get_context_manager,&context_manager)||!MRR_VALID(context_manager)||
       !MRR_CALL(get_current_context,context_manager,&context)||!marvel_original_representative_nullable(context))
        goto incomplete;
    if(context.object==r->scene.object){
        if(context.lifetime!=r->scene.lifetime||!MRR_CALL(play_music,r->scene,false))goto incomplete;
    }
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
incomplete:return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MRR_CALL
#undef MRR_VALID
#endif
