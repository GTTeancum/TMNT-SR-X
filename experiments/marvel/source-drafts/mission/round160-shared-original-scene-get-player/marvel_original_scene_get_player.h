#ifndef MARVEL_ORIGINAL_SCENE_GET_PLAYER_H
#define MARVEL_ORIGINAL_SCENE_GET_PLAYER_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct MarvelOriginalRepresentativeRef {
    const void *object;
    uint64_t lifetime;
} MarvelOriginalRepresentativeRef;
typedef struct MarvelOriginalScenePlayersRef {
    MarvelOriginalRepresentativeRef scene;
    MarvelOriginalRepresentativeRef dictionary;
    MarvelOriginalRepresentativeRef player_info;
} MarvelOriginalScenePlayersRef;
typedef enum MarvelOriginalRepresentativeResult {
    MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE,
    MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE,
    MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED
} MarvelOriginalRepresentativeResult;

typedef struct MarvelOriginalScenePlayersOps {
    void *ctx;
    /* Authority only: not a source getter. Does not substitute dictionary
     * keys, lists, IPlayer instances or virtual GameObject references. */
    bool (*owns_scene)(void *,const MarvelOriginalScenePlayersRef *);
    bool (*owns_list)(void *,const MarvelOriginalScenePlayersRef *,MarvelOriginalRepresentativeRef);
    bool (*try_get_value)(void *,const MarvelOriginalScenePlayersRef *,bool *,MarvelOriginalRepresentativeRef *);
    /* Actual List.Find internal indexed step: inspect current backing
     * extent and fetch its element at index, or return end=true.
     * No sorting, snapshots, skipping null entries, new players or
     * separate public Count call before each original predicate. */
    bool (*find_step)(void *,MarvelOriginalRepresentativeRef,size_t,bool *,MarvelOriginalRepresentativeRef *);
    bool (*is_active_player_object)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_game_object)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*owns_game_object)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*game_object_active)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_count)(void *,MarvelOriginalRepresentativeRef,size_t *);
    bool (*get_item)(void *,MarvelOriginalRepresentativeRef,size_t,MarvelOriginalRepresentativeRef *);
} MarvelOriginalScenePlayersOps;

static inline bool marvel_original_representative_valid(MarvelOriginalRepresentativeRef r)
{
    return r.object&&r.lifetime;
}
static inline bool marvel_original_representative_nullable(MarvelOriginalRepresentativeRef r)
{
    return marvel_original_representative_valid(r)||(!r.object&&!r.lifetime);
}
static inline bool marvel_original_scene_players_list_owned(
    const MarvelOriginalScenePlayersOps *o,const MarvelOriginalScenePlayersRef *r,
    MarvelOriginalRepresentativeRef list)
{
    return o->owns_scene(o->ctx,r)&&o->owns_list&&o->owns_list(o->ctx,r,list);
}
/* Source #13186 List.Find #13264 then fresh List.Find #13265. Original
 * null entry or null GameObject dereference is not a skipped false
 * predicate; report incomplete without publishing a representative. */
static inline bool marvel_original_scene_players_find(
    const MarvelOriginalScenePlayersOps *o,const MarvelOriginalScenePlayersRef *r,
    MarvelOriginalRepresentativeRef list,bool raw,MarvelOriginalRepresentativeRef *match)
{
    if(!o->find_step)return false;
    for(size_t i=0;;++i){
        bool end;MarvelOriginalRepresentativeRef player={0};
        if(!marvel_original_scene_players_list_owned(o,r,list)||
           !o->find_step(o->ctx,list,i,&end,&player)||
           !marvel_original_scene_players_list_owned(o,r,list))return false;
        if(end){*match=(MarvelOriginalRepresentativeRef){0};return true;}
        if(!marvel_original_representative_valid(player))return false;
        bool active;
        if(!raw){
            if(!o->is_active_player_object||!o->is_active_player_object(o->ctx,player,&active)||
               !marvel_original_scene_players_list_owned(o,r,list))return false;
        }else{
            MarvelOriginalRepresentativeRef game_object={0};
            if(!o->get_game_object||!o->get_game_object(o->ctx,player,&game_object)||
               !marvel_original_scene_players_list_owned(o,r,list)||
               !marvel_original_representative_valid(game_object)||!o->owns_game_object||
               !o->owns_game_object(o->ctx,player,game_object)||!o->game_object_active||
               !o->game_object_active(o->ctx,game_object,&active)||
               !marvel_original_scene_players_list_owned(o,r,list)||
               !o->owns_game_object(o->ctx,player,game_object))return false;
        }
        if(active){*match=player;return true;}
        if(i==SIZE_MAX)return false;
    }
}

/* Shared original method, no seat indexing. Each invocation runs from
 * the passed PlayerInfo and actual retained Scene dictionary. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_get_player(
    const MarvelOriginalScenePlayersRef *ref,const MarvelOriginalScenePlayersOps *o,
    MarvelOriginalRepresentativeRef *out)
{
    if(!ref||!o||!o->owns_scene||!out||!marvel_original_representative_valid(ref->scene)||
       !marvel_original_representative_nullable(ref->player_info)||
       !o->owns_scene(o->ctx,ref))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    const MarvelOriginalScenePlayersRef r=*ref;
    MarvelOriginalRepresentativeRef list={0},match={0};
    if(!r.player_info.object){*out=match;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    if(!marvel_original_representative_valid(r.dictionary)||!o->try_get_value)
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    bool found;
    if(!o->try_get_value(o->ctx,&r,&found,&list)||!o->owns_scene(o->ctx,&r))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!found){*out=match;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    if(!marvel_original_representative_valid(list)||
       !marvel_original_scene_players_find(o,&r,list,false,&match))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(match.object){*out=match;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    if(!marvel_original_scene_players_find(o,&r,list,true,&match))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(match.object){*out=match;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    size_t count;
    if(!o->get_count||!marvel_original_scene_players_list_owned(o,&r,list)||
       !o->get_count(o->ctx,list,&count)||!marvel_original_scene_players_list_owned(o,&r,list))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(count){
        if(!o->get_item||!o->get_item(o->ctx,list,0,&match)||
           !marvel_original_scene_players_list_owned(o,&r,list)||
           !marvel_original_representative_nullable(match))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    *out=match;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#endif
