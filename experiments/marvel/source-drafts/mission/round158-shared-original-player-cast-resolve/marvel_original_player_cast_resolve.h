#ifndef MARVEL_ORIGINAL_PLAYER_CAST_RESOLVE_H
#define MARVEL_ORIGINAL_PLAYER_CAST_RESOLVE_H
#include <stdbool.h>
#include <stdint.h>

/* The same actual PlayerCast instance and retained incarnation; these
 * references describe canonical source object identity, not a native
 * slot index or guessed roster ordinal. A pair (NULL,0) is genuine null. */
typedef struct MarvelOriginalPlayerCastRef {
    const void *cast;
    uint64_t lifetime;
} MarvelOriginalPlayerCastRef;
typedef struct MarvelOriginalCastGameObjectRef {
    const void *object;
    uint64_t lifetime;
} MarvelOriginalCastGameObjectRef;
typedef struct MarvelOriginalCastIPlayerRef {
    const void *object;
    uint64_t lifetime;
} MarvelOriginalCastIPlayerRef;
typedef struct MarvelOriginalPlayerCastResolveOps {
    void *ctx;
    bool (*owns_actual_cast)(void *,const MarvelOriginalPlayerCastRef *);
    /* Actual virtual BasicGameObjectCutsceneCast.FindGameObject #19679
     * for this PlayerCast. No fallback or auto-created PlayerInfo. */
    bool (*find_game_object)(void *,const MarvelOriginalPlayerCastRef *,MarvelOriginalCastGameObjectRef *);
    /* Original BasicGameObjectCutsceneCast.SetGameObject #19655. May
     * receive null; owns real derived component/animation/backing writes. */
    bool (*set_game_object)(void *,const MarvelOriginalPlayerCastRef *,MarvelOriginalCastGameObjectRef);
    /* Actual retained Player property, not newly looked-up GameObject. */
    bool (*get_player)(void *,const MarvelOriginalPlayerCastRef *,MarvelOriginalCastIPlayerRef *);
    /* Reread actual _gameObject after the original base setter and old
     * Player property read; do not substitute earlier lookup output. */
    bool (*read_game_object_backing)(void *,const MarvelOriginalPlayerCastRef *,MarvelOriginalCastGameObjectRef *);
    /* Original isinst IPlayer: successful null input or non-IPlayer
     * yields genuine null; unavailable/error is false. Nonnull output
     * identifies exactly the same canonical source object/lifetime. */
    bool (*as_iplayer)(void *,MarvelOriginalCastGameObjectRef,MarvelOriginalCastIPlayerRef *);
    /* Original PlayerCast.set_Player #19676, including reached property
     * notifications; store null as well as a real IPlayer reference. */
    bool (*set_player)(void *,const MarvelOriginalPlayerCastRef *,MarvelOriginalCastIPlayerRef);
} MarvelOriginalPlayerCastResolveOps;
typedef enum MarvelOriginalPlayerCastResolveVisit {
    MARVEL_ORIGINAL_PLAYERCAST_UNAVAILABLE,
    MARVEL_ORIGINAL_PLAYERCAST_INCOMPLETE,
    MARVEL_ORIGINAL_PLAYERCAST_RETURNED
} MarvelOriginalPlayerCastResolveVisit;
typedef struct MarvelOriginalPlayerCastResolveOwner {
    MarvelOriginalPlayerCastRef actual;
    const MarvelOriginalPlayerCastResolveOps *ops;
    bool bound,failed;
} MarvelOriginalPlayerCastResolveOwner;
typedef struct MarvelOriginalPlayerCastResolveResult {
    MarvelOriginalCastIPlayerRef previous_player,new_player;
    /* Original method bool: PREVIOUS Player was nonnull, not new binding. */
    bool original_return;
} MarvelOriginalPlayerCastResolveResult;
static inline bool marvel_original_player_cast_same(const MarvelOriginalPlayerCastRef *a,
    const MarvelOriginalPlayerCastRef *b)
{
    return a&&b&&a->cast&&a->lifetime&&a->cast==b->cast&&a->lifetime==b->lifetime;
}
static inline bool marvel_original_cast_object_valid(MarvelOriginalCastGameObjectRef r)
{return (r.object!=0)==(r.lifetime!=0);}
static inline bool marvel_original_cast_player_valid(MarvelOriginalCastIPlayerRef r)
{return (r.object!=0)==(r.lifetime!=0);}
static inline bool marvel_original_player_cast_resolve_current(const MarvelOriginalPlayerCastResolveOwner *o)
{
    const MarvelOriginalPlayerCastResolveOps *p=o?o->ops:0;
    return o&&o->bound&&!o->failed&&p&&p->owns_actual_cast&&p->find_game_object&&p->set_game_object&&
        p->get_player&&p->read_game_object_backing&&p->as_iplayer&&p->set_player&&
        p->owns_actual_cast(p->ctx,&o->actual);
}
static inline bool marvel_original_player_cast_resolve_bind(MarvelOriginalPlayerCastResolveOwner *o,
    const MarvelOriginalPlayerCastRef *ref,const MarvelOriginalPlayerCastResolveOps *p)
{
    if(!o||o->bound||o->failed||!marvel_original_player_cast_same(ref,ref)||
       !p||!p->owns_actual_cast||!p->find_game_object||!p->set_game_object||!p->get_player||
       !p->read_game_object_backing||!p->as_iplayer||!p->set_player||!p->owns_actual_cast(p->ctx,ref))return false;
    *o=(MarvelOriginalPlayerCastResolveOwner){.actual=*ref,.ops=p,.bound=true};return true;
}
static inline MarvelOriginalPlayerCastResolveVisit marvel_original_player_cast_resolve_incomplete(MarvelOriginalPlayerCastResolveOwner *o)
{
    o->failed=true;return MARVEL_ORIGINAL_PLAYERCAST_INCOMPLETE;
}
/* Exact PlayerCast.ResolvePlayer #19683, independent of SpawnPlayer or
 * PlayerInfo lookup at the caller. The old Player may be a retained
 * nonnull reference even if no longer current; don't turn it into null
 * or require it to be the newly resolved GameObject. */
static inline MarvelOriginalPlayerCastResolveVisit marvel_original_player_cast_resolve(
    MarvelOriginalPlayerCastResolveOwner *o,const MarvelOriginalPlayerCastRef *ref,
    MarvelOriginalPlayerCastResolveResult *out)
{
    if(!o||!out||!marvel_original_player_cast_same(&o->actual,ref)||
       !marvel_original_player_cast_resolve_current(o))return MARVEL_ORIGINAL_PLAYERCAST_UNAVAILABLE;
    const MarvelOriginalPlayerCastResolveOps *p=o->ops;
    MarvelOriginalCastGameObjectRef found={0},current={0};
    MarvelOriginalPlayerCastResolveResult result={0};
    if(!p->find_game_object(p->ctx,&o->actual,&found)||!marvel_original_cast_object_valid(found)||
       !marvel_original_player_cast_resolve_current(o)||
       !p->set_game_object(p->ctx,&o->actual,found)||!marvel_original_player_cast_resolve_current(o)||
       !p->get_player(p->ctx,&o->actual,&result.previous_player)||!marvel_original_cast_player_valid(result.previous_player)||
       !marvel_original_player_cast_resolve_current(o)||
       !p->read_game_object_backing(p->ctx,&o->actual,&current)||!marvel_original_cast_object_valid(current)||
       !marvel_original_player_cast_resolve_current(o)||
       !p->as_iplayer(p->ctx,current,&result.new_player)||!marvel_original_cast_player_valid(result.new_player)||
       (result.new_player.object&&(result.new_player.object!=current.object||result.new_player.lifetime!=current.lifetime))||
       !marvel_original_player_cast_resolve_current(o)||
       !p->set_player(p->ctx,&o->actual,result.new_player)||!marvel_original_player_cast_resolve_current(o))
        return marvel_original_player_cast_resolve_incomplete(o);
    result.original_return=result.previous_player.object!=0;
    *out=result;return MARVEL_ORIGINAL_PLAYERCAST_RETURNED;
}
#endif
