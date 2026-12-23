#include "marvel_stage01_source_registry.h"
#include <string.h>
static bool eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool zero(MarvelCookedGuid a){return eq(a,(MarvelCookedGuid){0});}
static bool fail(MarvelStage01SourceRegistry *r){if(r)r->failed=true;return false;}
static bool live(const MarvelStage01SourceRegistry*r)
{
    if(!r||!r->prepared||r->failed||!r->room||r->room->failed||!r->room->scene||!r->room->scene_id||
       r->room->phase<MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||r->room->phase>MARVEL_STAGE01_ROOM_PUBLISHED||
       r->room->scene->nativeMembership!=&r->room->membership||r->room->membership.fault||
       !r->room->ops||!r->room->ops->read_active_scene)return false;
    MarvelStage01Id id=0;
    return r->room->ops->read_active_scene(r->room->ops->ctx,&id)&&id==r->room->scene_id;
}
static MarvelStage01SourceRegistryRow *find(const MarvelStage01SourceRegistry*r,MarvelCookedGuid id)
{
    for(size_t i=0;i<r->count;++i)if(eq(r->rows[i].id,id))return r->rows+i;
    return NULL;
}
static bool member(const MarvelStage01SourceRegistry*r,const MarvelStage01SourceRegistryRow*v)
{
    if(!v||!v->registration_generation||v->registration_generation!=r->generation||v->texture||v->pending||!v->body||!v->member_id)return false;
    SceneObject*actual=NULL;
    if(!marvel_scene_identity_resolve(&r->room->identities,v->member_id,&actual)||actual!=v->body)return false;
    if(v->external)return v->external_owner&&v->owns_external&&v->owns_external(v->external_owner,actual,v->id,v->member_id);
    if(v->pooled)return actual->pooled&&actual->transient;
    for(size_t i=0;i<r->room->receipt_count;++i)if(r->room->storage.receipts[i].actor_id==v->member_id){
        const MarvelStage01ActorJoin*j=r->room->plan->joins+i;
        return v->source==r->room->plan->catalog->objects+j->source_ordinal&&eq(j->source_guid,v->id)&&
            marvel_stage01_room_verify_actor_join(r->room,r->room->scene,i,v->native_row,actual);
    }
    return false;
}
bool marvel_stage01_source_registry_prepare(MarvelStage01SourceRegistry*r,MarvelStage01RoomOwner*room,
    MarvelStage01SourceRegistryRow*rows,size_t cap,uint64_t*serial,void*ctx,
    bool(*owns_texture)(void*,const MarvelStage01RoomOwner*,size_t,const MarvelStage01TypedActor*))
{
    if(!r||r->prepared||!room||!rows||cap<417||!serial||!ctx||!owns_texture)return false;
    for(size_t i=0;i<cap;++i)if(!zero(rows[i].id)||rows[i].body||rows[i].registration_generation)return false;
    r->room=room;r->rows=rows;r->capacity=cap;r->serial=serial;r->texture_ctx=ctx;r->owns_static_texture=owns_texture;
    r->prepared=true;return true;
}
bool marvel_stage01_source_registry_rebuild_authored(MarvelStage01SourceRegistry*r)
{
    if(!live(r)||!r->room->plan||!r->room->plan->catalog||r->room->receipt_count!=412||
       *r->serial==UINT64_MAX)return fail(r);
    /* First-room source reset only; subsequent gameplay reset must first
     * process genuine surviving transient/member registry entries. */
    for(size_t i=0;i<r->count;++i)if(r->rows[i].pooled||r->rows[i].external)return fail(r);
    memset(r->rows,0,r->count*sizeof *r->rows);r->count=0;r->generation=++*r->serial;
    const MarvelStage01TypedCatalog*c=r->room->plan->catalog;
    if(c->object_count!=417||r->capacity<c->object_count)return fail(r);
    for(size_t i=0;i<c->object_count;++i){
        const MarvelStage01TypedActor*a=c->objects+i;
        if(zero(a->common.id)||find(r,a->common.id))return fail(r);
        MarvelStage01SourceRegistryRow v={.id=a->common.id,.source=a,.texture=a->is_texture,.registration_generation=r->generation};
        if(a->is_texture){
            if(!r->owns_static_texture(r->texture_ctx,r->room,i,a))return fail(r);
        }else{
            bool found=false;
            for(size_t j=0;j<r->room->receipt_count;++j){
                const MarvelStage01ActorJoin*k=r->room->plan->joins+j;
                if(k->source_ordinal!=i)continue;
                if(found||!eq(k->source_guid,v.id))return fail(r);
                const MarvelStage01ActorReceipt*receipt=r->room->storage.receipts+j;
                v.native_row=receipt->admitted_row;v.member_id=receipt->actor_id;
                if(!v.member_id||!marvel_scene_identity_resolve(&r->room->identities,v.member_id,&v.body)||!member(r,&v))return fail(r);
                found=true;
            }
            if(!found)return fail(r);
        }
        r->rows[r->count++]=v;
    }
    return marvel_stage01_source_registry_ready(r)||fail(r);
}
bool marvel_stage01_source_registry_read(const MarvelStage01SourceRegistry*r,MarvelCookedGuid id,SceneObject**out)
{
    if(!live(r)||!r->generation||!out)return false;
    if(zero(id)){*out=NULL;return true;}
    const MarvelStage01SourceRegistryRow*v=find(r,id);
    if(!v){
        if(marvel_stage01_typed_actor(r->room->plan->catalog,id))return false;
        *out=NULL;return true; /* genuine absent source/runtime registry key */
    }
    if(!member(r,v))return false; /* Texture source owns a different native carrier */
    *out=v->body;return true;
}
bool marvel_stage01_source_registry_find_body(const MarvelStage01SourceRegistry*r,const SceneObject*body,
    const MarvelStage01SourceRegistryRow**out)
{
    if(!live(r)||!body||!out)return false;
    for(size_t i=0;i<r->count;++i)if(r->rows[i].body==body){
        if(!member(r,r->rows+i))return false;
        *out=r->rows+i;return true;}
    return false;
}
bool marvel_stage01_source_registry_owns_clone_source(const MarvelStage01SourceRegistry*r,
    const MarvelStage01InstancedBody*b,const MarvelStage01LiveCharacter*template_actor)
{
    if(!live(r)||!b||!b->prepared||!b->actor||!b->pool||!b->allocation_generation||
       !template_actor||!template_actor->join||!template_actor->source||b->pool->template_actor!=template_actor)return false;
    SceneObject*actual=NULL;
    if(!marvel_stage01_source_registry_read(r,b->pool->template_guid,&actual)||actual!=&template_actor->native.common.obj||
       !marvel_stage01_live_character_matches(template_actor,actual))return false;
    const MarvelStage01TypedActor*a=template_actor->source;
    const MarvelCookedBytes scene=r->room->plan->catalog->accepted_scene;
    const uintptr_t base=(uintptr_t)scene.data,tail=(uintptr_t)a->accepted_tail.bytes.data;
    return scene.data&&tail>=base&&tail-base<=scene.size&&a->accepted_tail.bytes.size<=scene.size-(tail-base)&&
        a->accepted_tail.at<=a->accepted_tail.bytes.size&&eq(a->common.id,b->pool->template_guid)&&
        (!b->actor->source||b->actor->source==a); /* constructor pins exact source before native Init */
}
bool marvel_stage01_source_registry_register_clone(MarvelStage01SourceRegistry*r,MarvelStage01InstancedBody*b,
    Scene*s,MarvelSceneIdentity id)
{
    if(!live(r)||s!=r->room->scene||!b||!b->actor||!b->pool||!id||zero(b->id)||find(r,b->id)||
       r->count>=r->capacity||!marvel_stage01_source_registry_owns_clone_source(r,b,b->pool->template_actor))return fail(r);
    MarvelStage01SourceRegistryRow v={.id=b->id,.source=b->actor->source,.native_row=b->actor->native_row,
        .body=&b->actor->native.common.obj,.member_id=id,.registration_generation=r->generation,.pooled=true};
    if(!member(r,&v))return fail(r);
    r->rows[r->count++]=v;return true;
}
bool marvel_stage01_source_registry_unregister_clone(MarvelStage01SourceRegistry*r,MarvelStage01InstancedBody*b,
    Scene*s,MarvelSceneIdentity id)
{
    if(!live(r)||s!=r->room->scene||!b||!b->actor||!id)return fail(r);
    MarvelStage01SourceRegistryRow*v=find(r,b->id);
    if(!v||!v->pooled||v->body!=&b->actor->native.common.obj||v->member_id!=id||!member(r,v))return fail(r);
    size_t i=(size_t)(v-r->rows);memmove(v,v+1,(r->count-i-1)*sizeof *v);--r->count;r->rows[r->count]=(MarvelStage01SourceRegistryRow){0};
    return true;
}
bool marvel_stage01_source_registry_register_external_pending(MarvelStage01SourceRegistry*r,MarvelCookedGuid id,SceneObject*body,
    const void*owner,bool(*owns)(const void*,const SceneObject*,MarvelCookedGuid))
{
    if(!live(r)||zero(id)||find(r,id)||!body||!owner||!owns||r->count>=r->capacity||
       marvel_stage01_typed_actor(r->room->plan->catalog,id)||!owns(owner,body,id))return fail(r);
    r->rows[r->count++]=(MarvelStage01SourceRegistryRow){.id=id,.body=body,.registration_generation=r->generation,
        .external_owner=owner,.owns_pending=owns,.external=true,.pending=true};
    return true;
}
bool marvel_stage01_source_registry_resolve_pending(const MarvelStage01SourceRegistry*r,MarvelCookedGuid id,const void*owner,SceneObject**out)
{
    if(!live(r)||!owner||!out)return false;
    const MarvelStage01SourceRegistryRow*v=find(r,id);
    if(!v||!v->pending||v->member_id||v->external_owner!=owner||!v->owns_pending||
       !v->owns_pending(owner,v->body,id))return false;
    *out=v->body;return true;
}
bool marvel_stage01_source_registry_unregister_external_pending(MarvelStage01SourceRegistry*r,MarvelCookedGuid id,SceneObject*body)
{
    if(!live(r)||zero(id)||!body)return fail(r);
    MarvelStage01SourceRegistryRow*v=find(r,id);
    if(!v||!v->pending||!v->external||v->member_id||v->body!=body||!v->owns_pending||
       !v->owns_pending(v->external_owner,body,id))return fail(r);
    size_t i=(size_t)(v-r->rows);memmove(v,v+1,(r->count-i-1)*sizeof *v);--r->count;r->rows[r->count]=(MarvelStage01SourceRegistryRow){0};
    return true;
}
bool marvel_stage01_source_registry_register_external(MarvelStage01SourceRegistry*r,MarvelCookedGuid id,SceneObject*body,
    MarvelSceneIdentity member_id,const void*owner,bool(*owns)(const void*,const SceneObject*,MarvelCookedGuid,MarvelSceneIdentity))
{
    if(!live(r)||zero(id)||find(r,id)||!body||!member_id||!owner||!owns||r->count>=r->capacity||
       marvel_stage01_typed_actor(r->room->plan->catalog,id))return fail(r);
    MarvelStage01SourceRegistryRow v={.id=id,.body=body,.member_id=member_id,.registration_generation=r->generation,
        .external_owner=owner,.owns_external=owns,.external=true};
    if(!member(r,&v))return fail(r);
    r->rows[r->count++]=v;return true;
}
bool marvel_stage01_source_registry_unregister_external(MarvelStage01SourceRegistry*r,MarvelCookedGuid id,SceneObject*body,MarvelSceneIdentity member_id)
{
    if(!live(r)||zero(id)||!body||!member_id)return fail(r);
    MarvelStage01SourceRegistryRow*v=find(r,id);
    if(!v||!v->external||v->body!=body||v->member_id!=member_id||!member(r,v))return fail(r);
    size_t i=(size_t)(v-r->rows);memmove(v,v+1,(r->count-i-1)*sizeof *v);--r->count;r->rows[r->count]=(MarvelStage01SourceRegistryRow){0};return true;
}
bool marvel_stage01_source_registry_guid_exists(const MarvelStage01SourceRegistry*r,MarvelCookedGuid id,bool*out)
{
    if(!live(r)||!out)return false;
    *out=zero(id)||find(r,id)||marvel_stage01_typed_actor(r->room->plan->catalog,id);
    return true;
}
bool marvel_stage01_source_registry_ready(const MarvelStage01SourceRegistry*r)
{
    if(!live(r)||r->count<417||!r->generation)return false;
    const MarvelStage01TypedCatalog*c=r->room->plan->catalog;
    for(size_t i=0;i<c->object_count;++i){
        const MarvelStage01TypedActor*a=c->objects+i;const MarvelStage01SourceRegistryRow*v=find(r,a->common.id);
        if(!v||v->source!=a||v->registration_generation!=r->generation||v->texture!=a->is_texture||v->pooled)return false;
        if(v->texture){if(v->body||v->member_id||!r->owns_static_texture(r->texture_ctx,r->room,i,a))return false;}
        else if(!member(r,v))return false;
    }
    return true;
}
