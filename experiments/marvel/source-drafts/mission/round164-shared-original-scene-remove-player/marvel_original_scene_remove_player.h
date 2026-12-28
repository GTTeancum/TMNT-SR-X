#ifndef MARVEL_ORIGINAL_SCENE_REMOVE_PLAYER_H
#define MARVEL_ORIGINAL_SCENE_REMOVE_PLAYER_H
#include "marvel_original_scene_get_player.h"

/* Actual Scene2d._players dictionary identity is the same backing used
 * by R160 GetPlayer, not a parallel roster map. */
typedef struct MarvelOriginalRemovePlayerOps {
    void *ctx;
    bool (*owns_scene)(void *,const MarvelOriginalScenePlayersRef *);
    bool (*contains_key)(void *,const MarvelOriginalScenePlayersRef *,bool *);
    bool (*get_item)(void *,const MarvelOriginalScenePlayersRef *,MarvelOriginalRepresentativeRef *);
    bool (*get_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*move_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*cast_game_object)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_current_camera)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*camera_remove_target)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*set_active)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*cast_player)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*removed)(void *,MarvelOriginalRepresentativeRef);
    bool (*dispose)(void *,MarvelOriginalRepresentativeRef);
    bool (*clear_list)(void *,MarvelOriginalRepresentativeRef);
    bool (*remove_key)(void *,const MarvelOriginalScenePlayersRef *,bool *);
} MarvelOriginalRemovePlayerOps;
#define MRP_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_scene(o->ctx,&r))
/* Original #13184. The ContainsKey-false branch still calls actual
 * Remove and returns its result. Existing key branch clears the *fresh*
 * dictionary Item after enumeration, then ignores Remove's bool. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_remove_player(
    const MarvelOriginalScenePlayersRef *ref,const MarvelOriginalRemovePlayerOps *o,bool *out)
{
    if(!ref||!o||!out||!o->owns_scene||!marvel_original_representative_valid(ref->scene)||
       !marvel_original_representative_valid(ref->dictionary)||
       !marvel_original_representative_valid(ref->player_info)||!o->owns_scene(o->ctx,ref))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    const MarvelOriginalScenePlayersRef r=*ref;
    bool found,removed_key;
    if(!MRP_CALL(contains_key,&r,&found))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!found){
        if(!MRP_CALL(remove_key,&r,&removed_key))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        *out=removed_key;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    }
    MarvelOriginalRepresentativeRef list={0},enumerator={0};
    if(!MRP_CALL(get_item,&r,&list)||!marvel_original_representative_valid(list)||
       !MRP_CALL(get_enumerator,list,&enumerator)||!marvel_original_representative_valid(enumerator))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    bool complete=false;
    for(;;){
        bool more;MarvelOriginalRepresentativeRef source={0},object={0},camera={0},player={0};
        if(!MRP_CALL(move_next,enumerator,&more))break;
        if(!more){complete=true;break;}
        /* CLR castclass permits a null reference. Preserve call order:
         * get_CurrentCamera even if the cast result is null, and if
         * camera exists actual RemoveTarget(null) is still invoked. */
        if(!MRP_CALL(get_current,enumerator,&source)||!marvel_original_representative_nullable(source)||
           !MRP_CALL(cast_game_object,source,&object)||!marvel_original_representative_nullable(object)||
           !MRP_CALL(get_current_camera,r.scene,&camera)||!marvel_original_representative_nullable(camera))break;
        if(camera.object&&!MRP_CALL(camera_remove_target,camera,object))break;
        /* Null source object cannot receive virtual set_Active. */
        if(!marvel_original_representative_valid(object)||!MRP_CALL(set_active,object,false)||
           !MRP_CALL(cast_player,object,&player)||!marvel_original_representative_valid(player)||
           !MRP_CALL(removed,player))break;
    }
    if(!o->owns_scene(o->ctx,&r)||!MRP_CALL(dispose,enumerator)||!complete)
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    list=(MarvelOriginalRepresentativeRef){0};
    if(!MRP_CALL(get_item,&r,&list)||!marvel_original_representative_valid(list)||
       !MRP_CALL(clear_list,list)||!MRP_CALL(remove_key,&r,&removed_key))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=true;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MRP_CALL
/* Original #13185 HasPlayer calls GetPlayer and compares returned
 * actual reference with null. No dictionary ContainsKey substitution. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_has_player(
    const MarvelOriginalScenePlayersRef *r,const MarvelOriginalScenePlayersOps *o,bool *out)
{
    if(!out)return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef player={0};
    MarvelOriginalRepresentativeResult result=marvel_original_scene_get_player(r,o,&player);
    if(result==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED)*out=player.object!=NULL;
    return result;
}
#endif
