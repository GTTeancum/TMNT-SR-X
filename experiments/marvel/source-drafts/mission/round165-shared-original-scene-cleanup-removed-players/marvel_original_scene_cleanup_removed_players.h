#ifndef MARVEL_ORIGINAL_SCENE_CLEANUP_REMOVED_PLAYERS_H
#define MARVEL_ORIGINAL_SCENE_CLEANUP_REMOVED_PLAYERS_H
#include "marvel_original_scene_remove_player.h"

typedef struct MarvelOriginalCleanupPlayersRef {
    MarvelOriginalRepresentativeRef scene,dictionary;
    const void *can_cleanup_backing;
} MarvelOriginalCleanupPlayersRef;
/* Actual returned KeyValuePair value. pair_value is a provider's
 * token for the copied enumerator Current, not a dictionary key or
 * another lookup; both Key reads must use that same value. */
typedef struct MarvelOriginalCleanupPlayersOps {
    void *ctx;
    bool (*owns)(void *,const MarvelOriginalCleanupPlayersRef *);
    bool (*can_cleanup)(void *,const MarvelOriginalCleanupPlayersRef *,bool *);
    bool (*new_removed_list)(void *,MarvelOriginalRepresentativeRef *);
    bool (*dictionary_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*dictionary_move_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*dictionary_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*pair_get_key)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_players)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*players_contains)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool *);
    bool (*removed_list_add)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*dictionary_dispose)(void *,MarvelOriginalRepresentativeRef);
    bool (*removed_list_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*removed_list_move_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*removed_list_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*removed_list_dispose)(void *,MarvelOriginalRepresentativeRef);
    /* Source ownership mapping only; not a substitute RemovePlayer.
     * Bind exact same Scene dictionary and current removed-list key. */
    bool (*bind_remove_player)(void *,const MarvelOriginalCleanupPlayersRef *,MarvelOriginalRepresentativeRef,
        MarvelOriginalScenePlayersRef *,const MarvelOriginalRemovePlayerOps **);
} MarvelOriginalCleanupPlayersOps;
static inline bool marvel_original_cleanup_players_same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b)
{return a.object==b.object&&a.lifetime==b.lifetime;}
static inline bool marvel_original_cleanup_players_owns(const MarvelOriginalCleanupPlayersRef *r,const MarvelOriginalCleanupPlayersOps *o)
{return r&&o&&o->owns&&marvel_original_representative_valid(r->scene)&&marvel_original_representative_valid(r->dictionary)&&
    r->can_cleanup_backing&&o->owns(o->ctx,r);}
#define MCP_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&marvel_original_cleanup_players_owns(r,o))
/* #13183: gate, construct temporary list, collect absent keys while
 * dictionary enumerator is alive, dispose, then remove in collected
 * order under fresh list enumerator. No map mutation in first pass. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_cleanup_removed_players(
    const MarvelOriginalCleanupPlayersRef *r,const MarvelOriginalCleanupPlayersOps *o)
{
    if(!marvel_original_cleanup_players_owns(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    bool enabled;
    if(!MCP_CALL(can_cleanup,r,&enabled))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!enabled)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    MarvelOriginalRepresentativeRef list={0},enumerator={0};
    if(!MCP_CALL(new_removed_list,&list)||!marvel_original_representative_valid(list)||
       !MCP_CALL(dictionary_enumerator,r->dictionary,&enumerator)||!marvel_original_representative_valid(enumerator))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    bool complete=false;
    for(;;){
        bool more,contains;
        MarvelOriginalRepresentativeRef pair={0},manager={0},players={0},key={0};
        if(!MCP_CALL(dictionary_move_next,enumerator,&more))break;
        if(!more){complete=true;break;}
        if(!MCP_CALL(dictionary_current,enumerator,&pair)||!marvel_original_representative_valid(pair)||
           !MCP_CALL(get_manager,&manager)||!marvel_original_representative_valid(manager)||
           !MCP_CALL(get_players,manager,&players)||!marvel_original_representative_valid(players)||
           !MCP_CALL(pair_get_key,pair,&key)||!marvel_original_representative_nullable(key)||
           !MCP_CALL(players_contains,players,key,&contains))break;
        if(!contains){
            if(!MCP_CALL(pair_get_key,pair,&key)||!marvel_original_representative_nullable(key)||
               !MCP_CALL(removed_list_add,list,key))break;
        }
    }
    if(!marvel_original_cleanup_players_owns(r,o)||!MCP_CALL(dictionary_dispose,enumerator)||!complete)
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    enumerator=(MarvelOriginalRepresentativeRef){0};
    if(!MCP_CALL(removed_list_enumerator,list,&enumerator)||!marvel_original_representative_valid(enumerator))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    complete=false;
    for(;;){
        bool more,ignored;
        MarvelOriginalRepresentativeRef key={0};
        if(!MCP_CALL(removed_list_move_next,enumerator,&more))break;
        if(!more){complete=true;break;}
        MarvelOriginalScenePlayersRef binding={0};
        const MarvelOriginalRemovePlayerOps *provider=NULL;
        if(!MCP_CALL(removed_list_current,enumerator,&key)||!marvel_original_representative_nullable(key)||
           !MCP_CALL(bind_remove_player,r,key,&binding,&provider)||
           !marvel_original_cleanup_players_same(binding.scene,r->scene)||
           !marvel_original_cleanup_players_same(binding.dictionary,r->dictionary)||
           !marvel_original_cleanup_players_same(binding.player_info,key)||
           marvel_original_scene_remove_player(&binding,provider,&ignored)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
           !marvel_original_cleanup_players_owns(r,o))break;
    }
    if(!marvel_original_cleanup_players_owns(r,o)||!MCP_CALL(removed_list_dispose,enumerator)||!complete)
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MCP_CALL
#endif
