#ifndef MARVEL_ORIGINAL_CUTSCENE_LOCK_READINESS_H
#define MARVEL_ORIGINAL_CUTSCENE_LOCK_READINESS_H
#include "marvel_original_scene_get_player.h"

/* Actual original #13154 enumerator scope. References identify the
 * retained roster collection and source enumerator, not seat indices. */
typedef struct MarvelOriginalCutsceneRoster {
    MarvelOriginalRepresentativeRef manager,players,enumerator;
} MarvelOriginalCutsceneRoster;
typedef struct MarvelOriginalCutsceneLockOps {
    void *ctx;
    bool (*owns_occurrence)(void *);
    bool (*owns_roster)(void *,const MarvelOriginalCutsceneRoster *);
    bool (*get_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_players)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*move_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*is_ready_for_starting_cutscene)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_active_scene)(void *,MarvelOriginalRepresentativeRef *);
    /* Authority mapping only. Provide exact same actual scene and current
     * PlayerInfo, real retained dictionary and R160 callback provider.
     * Must not perform an alternate GetPlayer, extra source getter or
     * substitute another Scene/PlayerInfo. */
    bool (*bind_get_player)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,
        MarvelOriginalScenePlayersRef *,const MarvelOriginalScenePlayersOps **);
    bool (*is_ready_for_cutscene_lock)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*dispose)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalCutsceneLockOps;
static inline bool marvel_original_cutscene_ref_same(
    MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b)
{return a.object==b.object&&a.lifetime==b.lifetime;}

static inline bool marvel_original_cutscene_roster_owned(
    const MarvelOriginalCutsceneLockOps *o,const MarvelOriginalCutsceneRoster *r)
{return o->owns_occurrence(o->ctx)&&o->owns_roster(o->ctx,r);}

/* Exact #13154. The source receiver's readiness field is not read here;
 * the actual global Active Scene is freshly read for each roster entry.
 * No source return is published until the enumerator finally completes. */
static inline MarvelOriginalRepresentativeResult marvel_original_cutscene_lock_ready(
    const MarvelOriginalCutsceneLockOps *o,bool *out)
{
    if(!o||!out||!o->owns_occurrence||!o->owns_roster||!o->get_manager||
       !o->get_players||!o->get_enumerator||!o->move_next||!o->dispose||
       !o->owns_occurrence(o->ctx))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalCutsceneRoster r={0};
    if(!o->get_manager(o->ctx,&r.manager)||!marvel_original_representative_valid(r.manager)||
       !marvel_original_cutscene_roster_owned(o,&r)||
       !o->get_players(o->ctx,r.manager,&r.players)||!marvel_original_representative_valid(r.players)||
       !marvel_original_cutscene_roster_owned(o,&r)||
       !o->get_enumerator(o->ctx,r.players,&r.enumerator)||
       !marvel_original_representative_valid(r.enumerator))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    bool any=false,result=false,complete=false;
    for(;;){
        bool more,ready;
        MarvelOriginalRepresentativeRef info={0},scene={0},player={0};
        if(!marvel_original_cutscene_roster_owned(o,&r)||
           !o->move_next(o->ctx,r.enumerator,&more)||!marvel_original_cutscene_roster_owned(o,&r))break;
        if(!more){result=any;complete=true;break;}
        if(!o->get_current||!o->get_current(o->ctx,r.enumerator,&info)||
           !marvel_original_representative_valid(info)||!marvel_original_cutscene_roster_owned(o,&r)||
           !o->is_ready_for_starting_cutscene||!o->is_ready_for_starting_cutscene(o->ctx,info,&ready)||
           !marvel_original_cutscene_roster_owned(o,&r))break;
        if(ready)any=true;
        if(!o->get_active_scene||!o->get_active_scene(o->ctx,&scene)||
           !marvel_original_representative_valid(scene)||!marvel_original_cutscene_roster_owned(o,&r))break;
        MarvelOriginalScenePlayersRef binding={0};
        const MarvelOriginalScenePlayersOps *provider=NULL;
        if(!o->bind_get_player||!o->bind_get_player(o->ctx,scene,info,&binding,&provider)||
           !marvel_original_cutscene_ref_same(binding.scene,scene)||
           !marvel_original_cutscene_ref_same(binding.player_info,info)||
           !marvel_original_cutscene_roster_owned(o,&r)||
           marvel_original_scene_get_player(&binding,provider,&player)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
           !marvel_original_cutscene_roster_owned(o,&r))break;
        if(player.object){
            if(!o->is_ready_for_cutscene_lock||!o->is_ready_for_cutscene_lock(o->ctx,player,&ready)||
               !marvel_original_cutscene_roster_owned(o,&r))break;
            if(!ready){result=false;complete=true;break;}
        }
    }
    /* Original finally: even early false must dispose. Incomplete
     * entered callback paths release the acquired enumerator only while
     * actual authority is still valid; no stale-provider access. */
    if(!marvel_original_cutscene_roster_owned(o,&r)||!o->dispose(o->ctx,r.enumerator)||
       !marvel_original_cutscene_roster_owned(o,&r)||!complete)
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=result;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#endif
