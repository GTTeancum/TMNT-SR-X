#include "marvel_stage01_logical_invalidation_owner.h"
#include <stdint.h>
static bool fail(MarvelStage01LogicalInvalidationOwner*o)
{
    if(o)o->failed=true;
    return false;
}
static bool context(MarvelStage01LogicalInvalidationOwner*o,const Scene*s,MarvelCommonContext*c)
{
    return o&&o->prepared&&!o->failed&&o->common&&o->registry&&o->registry->prepared&&!o->registry->failed&&
        o->registry->room==o->common->room&&o->registry->room->scene==s&&
        o->room_generation==o->registry->room->room_generation&&s&&s->nativeMembership&&
        s->nativeMembership->originalInvalidationOps==&o->native&&!s->nativeMembership->fault&&
        o->common->common.gameobject_collision_cache==&o->cache&&
        marvel_stage01_product_common_read_context(o->common,c)&&
        c->active_scene==s&&c->room_generation==o->room_generation&&
        marvel_stage01_source_registry_active_scene(o->registry,s);
}
static bool native_invalidate(void*ctx,Scene*s,SceneObject*b,bool*suppress)
{
    MarvelStage01LogicalInvalidationOwner*o=ctx;
    MarvelCommonContext c;
    if(!suppress||!b||!context(o,s,&c)||o->physical_visits==UINT64_MAX)return fail(o);
    *suppress=c.collision_invalidation_disabled;
    if(!marvel_source_gameobject_invalidate_physical(&o->cache,b,*suppress))return fail(o);
    ++o->physical_visits;
    return true;
}
static bool prepare(MarvelStage01LogicalInvalidationOwner*o,
    MarvelStage01ProductCommonOwner*c,MarvelStage01SourceRegistry*r,const MarvelSourceGameObjectCacheOps*ops,size_t cap,bool reset_only)
{
    if(!o||o->prepared||!c||!c->prepared||c->failed||!r||!r->prepared||r->failed||
       r->room!=c->room||c->common.room!=c->room||!r->room||!r->room->scene||
       (reset_only&&(!c->class_only||!c->class_local_scene||!r->class_proof))||
       c->common.gameobject_collision_cache||!r->room->scene->nativeMembership||
       r->room->scene->nativeMembership->count||r->room->scene->objectCount||
       r->room->scene->nativeMembership->fault||r->room->scene->nativeMembership->originalInvalidationOps)return false;
    *o=(MarvelStage01LogicalInvalidationOwner){.common=c,.registry=r,
        .native={o,native_invalidate},.room_generation=r->room->room_generation};
    bool ok=reset_only?marvel_source_gameobject_collision_prepare_reset_only(&o->cache,r,ops,cap):
        marvel_source_gameobject_collision_prepare(&o->cache,r,ops,cap);
    if(!ok)return fail(o);
    if(!marvel_stage01_common_runtime_attach_gameobject_cache(&c->common,&o->cache)){
        marvel_source_gameobject_collision_release(&o->cache);
        return fail(o);
    }
    /* All native install preconditions were verified on this single source
     * game-thread before attaching the cache. Sticky failure prevents use. */
    if(!sceneInstallOriginalInvalidationOps(r->room->scene,&o->native))return fail(o);
    o->prepared=true;
    return true;
}
bool marvel_stage01_logical_invalidation_prepare(MarvelStage01LogicalInvalidationOwner*o,
    MarvelStage01ProductCommonOwner*c,MarvelStage01SourceRegistry*r,const MarvelSourceGameObjectCacheOps*ops,size_t cap)
{return prepare(o,c,r,ops,cap,false);}
bool marvel_stage01_logical_invalidation_prepare_reset_only(MarvelStage01LogicalInvalidationOwner*o,
    MarvelStage01ProductCommonOwner*c,MarvelStage01SourceRegistry*r,const MarvelSourceGameObjectCacheOps*ops,size_t cap)
{return prepare(o,c,r,ops,cap,true);}
bool marvel_stage01_logical_invalidation_texture_original(MarvelStage01LogicalInvalidationOwner*o,size_t ordinal)
{
    MarvelCommonContext c;
    if(!o||!o->registry||!o->registry->room||
       !context(o,o->registry->room->scene,&c)||o->texture_visits==UINT64_MAX||
       !marvel_source_gameobject_invalidate_texture(&o->cache,ordinal,c.collision_invalidation_disabled))return fail(o);
    ++o->texture_visits;
    return true;
}
bool marvel_stage01_logical_invalidation_texture(void*ctx,const MarvelStage01ClassLocalScope*s,size_t ordinal)
{
    MarvelStage01LogicalInvalidationOwner*o=ctx;
    if(!o||!s||!s->prepared||s->failed||!s->reset_active||
       s->common!=o->common||&s->registry!=o->registry)return fail(o);
    return marvel_stage01_logical_invalidation_texture_original(o,ordinal);
}
bool marvel_stage01_logical_invalidation_reset_lists(MarvelStage01LogicalInvalidationOwner*o)
{
    MarvelCommonContext c;
    if(!o||!o->registry||!o->registry->room||!context(o,o->registry->room->scene,&c)||
       !marvel_source_gameobject_collision_reset_lists(&o->cache))return fail(o);
    return true;
}

bool marvel_stage01_logical_invalidation_release(MarvelStage01LogicalInvalidationOwner*o,Scene*s)
{
    if(!o||!o->prepared||!s||o->cache.scene!=s||!o->common||
       o->common->common.gameobject_collision_cache!=&o->cache||
       !sceneUninstallOriginalInvalidationOps(s,&o->native))return false;
    o->common->common.gameobject_collision_cache=NULL;
    marvel_source_gameobject_collision_release(&o->cache);
    o->prepared=false;
    return true;
}
