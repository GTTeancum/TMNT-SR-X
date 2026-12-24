#include "marvel_stage01_collision_reset_owner.h"

static bool fail(MarvelStage01CollisionResetOwner *o)
{ if(o)o->failed=true; return false; }
static bool live(const MarvelStage01CollisionResetOwner *o)
{
    if(!o||!o->prepared||o->failed||!o->runtime||!o->runtime->prepared||o->runtime->failed||
       !o->runtime->room||o->runtime->room->scene!=o->scene||
       o->runtime->room->room_generation!=o->room_generation||!o->scene||!o->scene->map)return false;
    const MarvelSourceCollisionCache *b=o->runtime->collision_cache;
    const MarvelSourceGameObjectCollisionCache *g=o->runtime->gameobject_collision_cache;
    return b&&b->prepared&&!b->failed&&!b->updating&&b->active_scene==o->scene&&b->scene_generation==o->room_generation&&
        g&&g->prepared&&!g->failed&&!g->updating&&g->scene==o->scene&&g->room_generation==o->room_generation&&g->bodies==b&&
        b->reset_visits==o->last.visit&&g->reset_visits==o->last.visit;
}
bool marvel_stage01_collision_reset_prepare(MarvelStage01CollisionResetOwner*o,MarvelStage01CommonRuntime*r,
 Scene*s,uint64_t gen,const MarvelSourceCollisionFrameOps*f,void*ctx,bool(*owns)(void*,const Scene*,uint64_t,uint64_t))
{
    if(!o||o->prepared||!r||!s||!gen||!f||!owns||!r->collision_cache||!r->gameobject_collision_cache||
       r->collision_cache->reset_visits||r->gameobject_collision_cache->reset_visits)return false;
    *o=(MarvelStage01CollisionResetOwner){.runtime=r,.scene=s,.room_generation=gen,.frame=f,.source_ctx=ctx,.owns_reached_reset=owns,.prepared=true};
    return live(o)||fail(o);
}
bool marvel_stage01_collision_reset_visit(MarvelStage01CollisionResetOwner*o,Scene*s,uint64_t gen,uint64_t visit,
 MarvelStage01CollisionResetReceipt*out)
{
    MarvelCommonContext source;
    if(!live(o)||o->in_visit||!out||s!=o->scene||gen!=o->room_generation||!visit||o->last.visit==UINT64_MAX||
       visit!=o->last.visit+1||!o->owns_reached_reset(o->source_ctx,s,gen,visit)||!o->runtime->ops||
       !o->runtime->ops->read_context||!o->runtime->ops->read_context(o->runtime->ops->ctx,&source)||
       source.active_scene!=s||source.room_generation!=gen)return fail(o);
    MarvelSourceCollisionCache *b=o->runtime->collision_cache;
    MarvelSourceGameObjectCollisionCache *g=o->runtime->gameobject_collision_cache;
    MarvelStage01CollisionResetReceipt v={.visit=visit,.room_generation=gen,.editor=source.editor,
        .body_updates_before=b->update_visits,.pending_rigid_before=b->invalidated.count,.pending_objects_before=g->invalidated.count};
    uint64_t original_attack_updates=g->update_visits;
    if(!source.editor&&b->update_visits==UINT64_MAX)return fail(o);
    o->in_visit=true;
    /* Original exact Reset clears active/type and attack/defender/enemy/friendly
     * lists and timing; pending logical invalidations AND need_test remain.
     * Outside Editor, UpdateBodiesCache consumes only actual pending rigid
     * refs, then TestBodyCollisions. Collision callbacks may genuinely add
     * more pending logical/rigid refs, so never force them empty. */
    bool ok=marvel_source_collision_frame_reset(o->runtime,s,gen,o->frame);
    o->in_visit=false;
    if(!ok||b->reset_visits!=visit||g->reset_visits!=visit||
       b->update_visits!=v.body_updates_before+(!source.editor?1u:0u)||
       g->update_visits!=original_attack_updates||
       !o->owns_reached_reset(o->source_ctx,s,gen,visit))return fail(o);
    v.pending_rigid_after=b->invalidated.count;v.pending_objects_after=g->invalidated.count;v.body_updates_after=b->update_visits;
    v.active=b->active.count;v.need_test=b->need_test.count;
    for(unsigned i=0;i<MARVEL_SOURCE_COLLISION_TYPE_BITS;++i)v.type[i]=b->type[i].count;
    /* Counters describe actual reached test only; Editor branch intentionally
     * did not call TestBodyCollisions this visit. */
    if(!source.editor){v.tests=b->body_collision_tests;v.contacts=b->body_collision_count;}
    v.completed=true;if(visit==1)o->first=v;o->last=v;*out=v;return live(o)||fail(o);
}
