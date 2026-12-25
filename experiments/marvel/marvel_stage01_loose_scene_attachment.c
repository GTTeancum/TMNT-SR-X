#include "marvel_stage01_loose_scene_attachment.h"
#include <string.h>
#include <limits.h>
static bool eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool fail(MarvelStage01LooseSceneAttachment*a){if(a)a->failed=true;return false;}
static bool current(const MarvelStage01LooseSceneAttachment*a,const Scene**scene)
{
    const MarvelStage01LooseSceneBody*b=a?a->body:NULL;
    if(!a||a->failed||!a->registry||!b||!b->body||!b->owner||!b->allocation||a->allocation!=b->allocation||
       !b->source_id||!b->member_id||!b->pending||!b->owns_detached||!b->owns_pending||!b->owns_member||
       !b->set_scene||!b->read_scene||!a->registry->room||!scene)return false;
    *scene=a->registry->room->scene;
    return marvel_stage01_source_registry_active_scene(a->registry,*scene);
}
static bool scene_set(MarvelStage01LooseSceneAttachment*a,Scene*s)
{
    const MarvelStage01LooseSceneBody*b=a->body;const Scene*actual=NULL;
    if(!b->set_scene(b->owner,b->body,s)||!b->read_scene(b->owner,b->body,&actual)||actual!=s)return false;
    ++a->source_scene_sets;return true;
}
bool marvel_stage01_loose_scene_attach(MarvelStage01LooseSceneAttachment*a,MarvelStage01SourceRegistry*r,
    MarvelSourceNewGuidOwner*g,const MarvelStage01LooseSceneBody*b)
{
    if(!a||a->registry||a->failed||!r||!g||!b)return false;
    a->registry=r;a->body=b;a->allocation=b->allocation;
    const Scene*s0=NULL,*previous=NULL;
    if(!current(a,&s0)||!b->body->pooled||!b->body->disposed||!b->body->initialized||b->body->active||
       *b->member_id||*b->pending||eq(*b->source_id,(MarvelCookedGuid){0})||
       !b->read_scene(b->owner,b->body,&previous)||previous||
       !b->owns_detached(b->owner,b->body,*b->source_id,b->allocation))return fail(a);
    Scene*s=(Scene*)s0;
    if(s->objectCount>=SCENE_MAX_OBJECTS)return fail(a);
    for(int i=0;i<s->objectCount;++i)if(s->objects[i]==b->body)return fail(a);
    for(size_t i=0;i<r->count;++i)if(r->rows[i].body==b->body)return fail(a);
    a->serialized_id=*b->source_id;
    SceneObject*existing=NULL;
    /* Only actual source registry meaning; omitted authored positive
     * reference refuses, never treated as absent. */
    if(!marvel_stage01_source_registry_read(r,a->serialized_id,&existing))return fail(a);
    if(existing){
      const MarvelStage01SourceRegistryRow*v=NULL;
      if(existing==b->body||existing->disposed||!marvel_stage01_source_registry_find_body(r,existing,&v)||!v||
         !v->member_id||v->pending||!eq(v->id,a->serialized_id))return fail(a);
      a->collision_body=existing;a->collision_member=v->member_id;
    }
    /* Source #9556 setter assigns Scene then invokes GameObject2d.Register.
     * Source registry #17882 on non-disposed other returns fresh Guid,
     * DOES NOT TryAdd; otherwise inserts original ID synchronously. */
    if(!scene_set(a,s))return fail(a);
    if(existing){
      MarvelCookedGuid id;
      bool occupied=true;
      if(!marvel_source_new_guid(g,&id)||eq(id,a->serialized_id)||eq(id,(MarvelCookedGuid){0})||
         !marvel_stage01_source_registry_guid_exists(r,id,&occupied)||occupied)return fail(a);
      *b->source_id=id;a->rebased_active_collision=true;
      /* Source registration of generated ID is genuinely deferred until
       * the next setter. No counterfeit pending membership or dict row. */
    }else{
      *b->pending=true;
      if(!marvel_stage01_source_registry_register_external_pending(r,*b->source_id,b->body,b->owner,b->owns_pending))return fail(a);
      a->first_pending=true;
    }
    a->registered_id=*b->source_id;
    const int old=s->objectCount,old_level=s->levelCount;
    sceneAddTransient(s,b->body);
    MarvelSceneIdentity id=0;
    if(s->objectCount!=old+1||s->levelCount!=old_level||s->objects[old]!=b->body||
       !b->body->transient||!marvel_scene_identity_bind(&r->room->identities,b->body,&id)||!id)return fail(a);
    /* Actual AddGameObject setter calls Unregister(false). Original
     * TryRemove on generated-but-not-inserted key genuinely does nothing. */
    if(a->first_pending){
      if(!marvel_stage01_source_registry_unregister_external_pending(r,*b->source_id,b->body))return fail(a);
    }else{
      bool occupied=true;
      if(!marvel_stage01_source_registry_guid_exists(r,*b->source_id,&occupied)||occupied)return fail(a);
    }
    *b->pending=false;*b->member_id=id;
    if(!scene_set(a,s)||!marvel_stage01_source_registry_register_external(r,*b->source_id,b->body,id,b->owner,b->owns_member))return fail(a);
    a->appended=true;
    return marvel_stage01_loose_scene_live(a)||fail(a);
}
bool marvel_stage01_loose_scene_live(const MarvelStage01LooseSceneAttachment*a)
{
    const Scene*s=NULL,*actual=NULL;const MarvelStage01SourceRegistryRow*v=NULL;const MarvelStage01LooseSceneBody*b=a?a->body:NULL;
    if(!current(a,&s)||!a->appended||a->source_scene_sets!=(a->refreshed?3u:2u)||*b->pending||!*b->member_id||
       !eq(*b->source_id,a->registered_id)||!b->read_scene(b->owner,b->body,&actual)||actual!=s||
       !marvel_stage01_source_registry_find_body(a->registry,b->body,&v)||!v||!v->external||v->pending||
       v->member_id!=*b->member_id||v->external_owner!=b->owner||!eq(v->id,a->registered_id))return false;
    if(a->rebased_active_collision){
      SceneObject*original=NULL;const MarvelStage01SourceRegistryRow*receipt=NULL;
      if(a->first_pending||eq(a->serialized_id,a->registered_id)||!a->collision_body||!a->collision_member||
         !marvel_stage01_source_registry_read(a->registry,a->serialized_id,&original)||original!=a->collision_body||
         !marvel_stage01_source_registry_find_body(a->registry,original,&receipt)||!receipt||
         receipt->member_id!=a->collision_member)return false;
    }else if(!a->first_pending||!eq(a->serialized_id,a->registered_id)||a->collision_body||a->collision_member)return false;
    return true;
}
/* Actual SpawnObject final set_Scene follows Disposed=false and source
 * InitialPosition/StartActive/Creator reset; only this setter is owned
 * here. Caller must run actual virtual Reset/PostReset/Load/JustSpawned. */
bool marvel_stage01_loose_scene_refresh(MarvelStage01LooseSceneAttachment*a)
{
    const Scene*s=NULL;
    if(!marvel_stage01_loose_scene_live(a)||a->refreshed||!current(a,&s)||a->body->body->disposed)return fail(a);
    const MarvelStage01LooseSceneBody*b=a->body;
    if(!marvel_stage01_source_registry_unregister_external(a->registry,*b->source_id,b->body,*b->member_id)||
       !scene_set(a,(Scene*)s)||!marvel_stage01_source_registry_register_external(a->registry,*b->source_id,b->body,*b->member_id,b->owner,b->owns_member))return fail(a);
    a->refreshed=true;
    return marvel_stage01_loose_scene_live(a)||fail(a);
}

bool marvel_stage01_loose_scene_rebind_current(MarvelStage01LooseSceneAttachment*a)
{
    const Scene*s=NULL,*actual=NULL;const MarvelStage01LooseSceneBody*b=a?a->body:NULL;SceneObject*found=NULL;
    if(!current(a,&s)||!a->appended||!a->refreshed||a->source_scene_sets!=3||a->repeat_scene_sets==UINT_MAX||
       *b->pending||!*b->member_id||!eq(*b->source_id,a->registered_id)||
       !b->read_scene(b->owner,b->body,&actual)||actual!=s||
       !marvel_scene_identity_resolve(&a->registry->room->identities,*b->member_id,&found)||found!=b->body)return fail(a);
    bool occupied=true;
    if(!marvel_stage01_source_registry_guid_exists(a->registry,*b->source_id,&occupied)||occupied||
       !b->set_scene(b->owner,b->body,(Scene*)s)||!b->read_scene(b->owner,b->body,&actual)||actual!=s)return fail(a);
    ++a->repeat_scene_sets;return true;
}

bool marvel_stage01_loose_scene_unspawn(MarvelStage01LooseSceneAttachment*a,const MarvelStage01LooseSceneUnspawnOps*ops)
{
    if(!a||!ops||!ops->ctx||!ops->set_inactive||!ops->unlink_messages||!ops->clear_creator||!ops->record_disposed_time||
       !a->refreshed||!marvel_stage01_loose_scene_live(a))return fail(a);
    const MarvelStage01LooseSceneBody*b=a->body;
    const Scene*s=NULL,*actual=NULL;SceneObject*again=NULL;
    if(!current(a,&s)||!b||!b->body->pooled||!b->body->transient||b->body->disposed||*b->pending||!*b->member_id)return fail(a);
    const MarvelSceneIdentity id=*b->member_id;
    if(!ops->set_inactive(ops->ctx,b->body)||b->body->active)return fail(a);
    b->body->disposed=true;
    if(!ops->unlink_messages(ops->ctx,b->body)||
       !marvel_stage01_source_registry_unregister_external(a->registry,*b->source_id,b->body,id)||
       !b->set_scene(b->owner,b->body,NULL)||!b->read_scene(b->owner,b->body,&actual)||actual||
       !ops->clear_creator(ops->ctx,b->body)||!ops->record_disposed_time(ops->ctx,b->body)||
       !b->set_scene(b->owner,b->body,NULL)||!b->read_scene(b->owner,b->body,&actual)||actual)return fail(a);
    sceneRemoveObject((Scene*)s,b->body);
    if(b->body->index!=-1||b->body->active||!b->body->disposed||
       marvel_scene_identity_resolve(&a->registry->room->identities,id,&again))return fail(a);
    *b->member_id=0;*b->pending=false;
    /* Source template/physical allocation and current serialized GUID
       survive. The previous one-admission receipt must not be reused. */
    memset(a,0,sizeof *a);return true;
}
