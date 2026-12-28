#ifndef MARVEL_ORIGINAL_SCENE_RESET_COMPOSITION_H
#define MARVEL_ORIGINAL_SCENE_RESET_COMPOSITION_H
#include <string.h>
#include "marvel_original_scene_reset_prefix.h"
#include "marvel_original_scene_room_reset.h"
#include "marvel_original_scene_reset_settings.h"
#include "marvel_original_scene_reset_events.h"
#include "marvel_original_scene_reset_camera_tail.h"
typedef enum MarvelOriginalSceneResetCompositionPhase {
    MARVEL_ORIGINAL_RESET_PREFIX,
    MARVEL_ORIGINAL_RESET_ROOM,
    MARVEL_ORIGINAL_RESET_SETTINGS,
    MARVEL_ORIGINAL_RESET_EVENTS,
    MARVEL_ORIGINAL_RESET_AWAITING_SPAWN,
    MARVEL_ORIGINAL_RESET_CAMERA_TAIL,
    MARVEL_ORIGINAL_RESET_SOURCE_RETURNED,
    MARVEL_ORIGINAL_RESET_INCOMPLETE
} MarvelOriginalSceneResetCompositionPhase;
typedef struct MarvelOriginalSceneResetCompositionRef {
    MarvelOriginalRepresentativeRef scene,actual_reset_occurrence,actual_players_map;
    const void *actual_attempted_spawn_backing;
} MarvelOriginalSceneResetCompositionRef;
/* Not a synthetic spawn result: actual original #13172 invocation
 * IL0273–0280 into #13182, actual map and attempted backing,
 * actual returned occurrence after unconditional original cleanup. */
typedef struct MarvelOriginalSceneResetSpawnReceipt {
    MarvelOriginalRepresentativeRef scene,actual_reset_occurrence,actual_players_map,actual_spawn_occurrence;
    const void *actual_attempted_spawn_backing;
    uint32_t original_caller_method,original_callee_method,original_call_il;
    bool arg0;
    MarvelOriginalScreenVec3 arg_position;
    bool arg2,source_returned,cleanup_returned;
} MarvelOriginalSceneResetSpawnReceipt;
typedef struct MarvelOriginalSceneResetCompositionOps {
    void *ctx;
    /* Actual source occurrence/phase owner. Must prove shared retained
     * Scene/map/attempt backing and real previous source calls, not
     * merely trust the adapter's phase bookkeeping. */
    bool (*owns_phase)(void *,const MarvelOriginalSceneResetCompositionRef *,MarvelOriginalSceneResetCompositionPhase);
    bool (*owns_actual_spawn_return)(void *,const MarvelOriginalSceneResetCompositionRef *,const MarvelOriginalSceneResetSpawnReceipt *);
    const MarvelOriginalSceneResetPrefixOps *prefix;
    const MarvelOriginalSceneCacheRef *cache;
    const MarvelOriginalSceneCacheOps *cache_ops;
    const MarvelOriginalSpawnLockRef *spawn_lock;
    const MarvelOriginalSpawnLockOps *spawn_lock_ops;
    const MarvelOriginalScenePauseOps *pause;
    const MarvelOriginalSceneRoomResetOps *room;
    const MarvelOriginalGroupRepopulateOps *groups;
    const MarvelOriginalSceneResetSettingsOps *settings;
    const MarvelOriginalSceneShakeOps *shake;
    const MarvelOriginalSceneAmbientOps *ambient;
    const MarvelOriginalSceneResetEventOps *events;
    const MarvelOriginalSceneResetCameraTailOps *tail;
    const MarvelOriginalSceneUpdateCameraOps *layout;
} MarvelOriginalSceneResetCompositionOps;
typedef struct MarvelOriginalSceneResetComposition {
    MarvelOriginalSceneResetCompositionRef same;
    const MarvelOriginalSceneResetCompositionOps *ops;
    MarvelOriginalSceneResetCompositionPhase phase;
    bool begun;
} MarvelOriginalSceneResetComposition;
static inline bool msrcmp_refs_same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b)
{return a.object==b.object&&a.lifetime==b.lifetime;}
static inline bool msrcmp_ref_valid(const MarvelOriginalSceneResetCompositionRef *r)
{
    return r&&marvel_original_representative_valid(r->scene)&&marvel_original_representative_valid(r->actual_reset_occurrence)&&
        marvel_original_representative_valid(r->actual_players_map)&&r->actual_attempted_spawn_backing;
}
static inline bool msrcmp_zero_float(float v)
{const float zero=0.0f;return memcmp(&v,&zero,sizeof v)==0;}
/* Pure strict receipt validation. No source calls except actual owner
 * verification after all exact identity and source-call checks. */
static inline bool marvel_original_scene_reset_spawn_receipt_qualifies(
    const MarvelOriginalSceneResetCompositionRef *r,const MarvelOriginalSceneResetCompositionOps *o,const MarvelOriginalSceneResetSpawnReceipt *s)
{
    return msrcmp_ref_valid(r)&&o&&o->owns_phase&&o->owns_actual_spawn_return&&s&&
        msrcmp_refs_same(s->scene,r->scene)&&msrcmp_refs_same(s->actual_reset_occurrence,r->actual_reset_occurrence)&&
        msrcmp_refs_same(s->actual_players_map,r->actual_players_map)&&s->actual_attempted_spawn_backing==r->actual_attempted_spawn_backing&&
        marvel_original_representative_valid(s->actual_spawn_occurrence)&&!msrcmp_refs_same(s->actual_spawn_occurrence,r->actual_reset_occurrence)&&
        s->original_caller_method==13172u&&
        s->original_callee_method==13182u&&s->original_call_il==0x027bu&&s->arg0&&!s->arg2&&
        msrcmp_zero_float(s->arg_position.x)&&msrcmp_zero_float(s->arg_position.y)&&msrcmp_zero_float(s->arg_position.z)&&
        s->source_returned&&s->cleanup_returned&&
        o->owns_phase(o->ctx,r,MARVEL_ORIGINAL_RESET_AWAITING_SPAWN)&&
        o->owns_actual_spawn_return(o->ctx,r,s);
}
static inline bool msrcmp_contexts(const MarvelOriginalSceneResetCompositionRef *r,const MarvelOriginalSceneResetCompositionOps *o)
{
    return msrcmp_ref_valid(r)&&o&&o->owns_phase&&o->owns_actual_spawn_return&&
        o->prefix&&o->prefix->ctx==o->ctx&&o->cache&&msrcmp_refs_same(o->cache->scene,r->scene)&&
        o->cache_ops&&o->cache_ops->ctx==o->ctx&&o->spawn_lock&&o->spawn_lock->scene==r->scene.object&&
        o->spawn_lock->scene_lifetime==r->scene.lifetime&&o->spawn_lock_ops&&o->spawn_lock_ops->ctx==o->ctx&&
        o->pause&&o->pause->ctx==o->ctx&&o->room&&o->room->ctx==o->ctx&&o->groups&&o->groups->ctx==o->ctx&&
        o->settings&&o->settings->ctx==o->ctx&&o->shake&&o->shake->ctx==o->ctx&&o->ambient&&o->ambient->ctx==o->ctx&&
        o->events&&o->events->ctx==o->ctx&&o->tail&&o->tail->ctx==o->ctx&&o->layout&&o->layout->ctx==o->ctx;
}
static inline bool msrcmp_advance(MarvelOriginalSceneResetComposition *c,MarvelOriginalSceneResetCompositionPhase next)
{
    if(!c->ops->owns_phase(c->ops->ctx,&c->same,next)){c->phase=MARVEL_ORIGINAL_RESET_INCOMPLETE;return false;}
    c->phase=next;return true;
}
/* Optional source composition only. Caller supplies original same
 * occurrence owner. Does not invoke or substitute SpawnPlayers. */
static inline MarvelOriginalSceneResetCompositionPhase marvel_original_scene_reset_before_spawn(
    MarvelOriginalSceneResetComposition *c,const MarvelOriginalSceneResetCompositionRef *r,const MarvelOriginalSceneResetCompositionOps *o)
{
    if(!c||c->begun||!msrcmp_contexts(r,o)||!o->owns_phase(o->ctx,r,MARVEL_ORIGINAL_RESET_PREFIX))
        return MARVEL_ORIGINAL_RESET_INCOMPLETE;
    c->same=*r;c->ops=o;c->begun=true;c->phase=MARVEL_ORIGINAL_RESET_PREFIX;
    MarvelOriginalSceneResetPrefixRef prefix={c->same.scene,c->same.actual_reset_occurrence};
    if(marvel_original_scene_reset_prefix(&prefix,o->prefix,o->cache,o->cache_ops,o->spawn_lock,o->spawn_lock_ops,o->pause)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
        !msrcmp_advance(c,MARVEL_ORIGINAL_RESET_ROOM))goto incomplete;
    MarvelOriginalSceneRoomResetRef room={c->same.scene,c->same.actual_reset_occurrence};
    if(marvel_original_scene_room_reset(&room,o->room,o->groups)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
        !msrcmp_advance(c,MARVEL_ORIGINAL_RESET_SETTINGS))goto incomplete;
    MarvelOriginalSceneResetSettingsRef settings={c->same.scene,c->same.actual_reset_occurrence};
    if(marvel_original_scene_reset_settings(&settings,o->settings,o->shake,o->ambient)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
        !msrcmp_advance(c,MARVEL_ORIGINAL_RESET_EVENTS))goto incomplete;
    MarvelOriginalSceneResetEventRef events={c->same.scene,c->same.actual_reset_occurrence};
    if(marvel_original_scene_reset_events(&events,o->events)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
        !msrcmp_advance(c,MARVEL_ORIGINAL_RESET_AWAITING_SPAWN))goto incomplete;
    return c->phase;
incomplete:c->phase=MARVEL_ORIGINAL_RESET_INCOMPLETE;return c->phase;
}
/* Only after genuine external original #13182 occurrence returned.
 * Existing R131/R132 selected-scene source root remains unbound; no
 * fabricated successful return or source invocation from this code. */
static inline MarvelOriginalSceneResetCompositionPhase marvel_original_scene_reset_after_actual_spawn(
    MarvelOriginalSceneResetComposition *c,const MarvelOriginalSceneResetSpawnReceipt *receipt)
{
    if(!c||!c->begun||c->phase!=MARVEL_ORIGINAL_RESET_AWAITING_SPAWN||!msrcmp_contexts(&c->same,c->ops)||
       !marvel_original_scene_reset_spawn_receipt_qualifies(&c->same,c->ops,receipt))
        return MARVEL_ORIGINAL_RESET_INCOMPLETE;
    if(!msrcmp_advance(c,MARVEL_ORIGINAL_RESET_CAMERA_TAIL))return c->phase;
    MarvelOriginalSceneResetCameraTailRef tail={c->same.scene,c->same.actual_reset_occurrence};
    if(marvel_original_scene_reset_camera_tail(&tail,c->ops->tail,c->ops->layout)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !msrcmp_advance(c,MARVEL_ORIGINAL_RESET_SOURCE_RETURNED)){
        c->phase=MARVEL_ORIGINAL_RESET_INCOMPLETE;return c->phase;
    }
    return c->phase;
}
#endif
