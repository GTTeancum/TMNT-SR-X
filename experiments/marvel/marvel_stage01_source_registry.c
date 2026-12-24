#include "marvel_stage01_source_registry.h"
#include <string.h>
#include <math.h>
static bool eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool zero(MarvelCookedGuid a){return eq(a,(MarvelCookedGuid){0});}
static bool fail(MarvelStage01SourceRegistry *r){if(r)r->failed=true;return false;}
static bool live(const MarvelStage01SourceRegistry*r)
{
    if(!r||!r->prepared||r->failed||!r->room||r->room->failed||!r->room->scene||
       r->room->scene->nativeMembership!=&r->room->membership||r->room->membership.fault)return false;
    if(r->class_proof){
        const MarvelStage01ClassAdmissionProof*p=r->class_proof;const Scene*scene=NULL;uint64_t generation=0;
        return p->prepared&&!p->failed&&r->room==&p->room&&r->room->phase==MARVEL_STAGE01_ROOM_CLASS_PROOF&&
           !r->room->scene_id&&!r->room->scene->started&&r->room->scene->attacks==&p->attacks->list&&
           marvel_native_attack_owner_still_live(p->attacks)&&r->read_class_active_scene&&
           r->read_class_active_scene(r->class_ctx,p,&scene,&generation)&&scene==r->room->scene&&generation==r->room->room_generation;
    }
    if(!r->room->scene_id||r->room->phase<MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||
       r->room->phase>MARVEL_STAGE01_ROOM_PUBLISHED||!r->room->ops||!r->room->ops->read_active_scene)return false;
    MarvelStage01Id id=0;
    return r->room->ops->read_active_scene(r->room->ops->ctx,&id)&&id==r->room->scene_id;
}
bool marvel_stage01_source_registry_active_scene(const MarvelStage01SourceRegistry*r,const Scene*s)
{return live(r)&&s==r->room->scene;}
static MarvelStage01SourceRegistryRow *find(const MarvelStage01SourceRegistry*r,MarvelCookedGuid id)
{
    for(size_t i=0;i<r->count;++i)if(eq(r->rows[i].id,id))return r->rows+i;
    return NULL;
}
/* Source-authenticated native row ordinal: exact retained TLVL allocation,
 * non-interior aligned native record, no inferred actor index. */
static bool class_row_index(const MarvelStage01SourceRegistry*r,const MarvelStage01SourceRegistryRow*v,size_t*out)
{
    if(!r||!r->class_proof||!r->class_proof->profile.header||!v||!v->native_row||!out)return false;
    const LvlObject*base=(const LvlObject*)((const uint8_t*)r->class_proof->profile.header+r->class_proof->profile.header->objectsOffset);
    const uintptr_t lo=(uintptr_t)base,x=(uintptr_t)v->native_row;
    if(x<lo||x-lo>=412u*sizeof(*base)||(x-lo)%sizeof(*base))return false;
    *out=(size_t)((x-lo)/sizeof(*base));return true;
}
static bool class_member_at(const MarvelStage01SourceRegistry*r,const MarvelStage01SourceRegistryRow*v,
    const SceneObject*actual,size_t i)
{
    if(!r||!r->class_proof||!v||!actual||i>=412||v->body!=actual||
       !v->registration_generation||v->registration_generation!=r->generation||
       v->texture||v->pending||v->external||v->pooled||!v->member_id)return false;
    const MarvelStage01ActorJoin*j=r->room->plan->joins+i;
    const LvlObject*exact=(const LvlObject*)((const uint8_t*)r->class_proof->profile.header+r->class_proof->profile.header->objectsOffset)+i;
    if(j->source_ordinal>=r->room->plan->catalog->object_count||
       v->source!=r->room->plan->catalog->objects+j->source_ordinal||!eq(j->source_guid,v->id)||
       r->room->storage.receipts[i].actor_id!=v->member_id)return false;
    return v->native_row==exact&&r->class_proof->receipts[i].admitted_row==exact&&
       r->class_proof->receipts[i].actor_id==v->member_id&&
       actual->kind==j->native_kind&&!actual->pooled&&!actual->transient&&actual->name&&
       marvel_cooked_string_equals(v->source->common.name,actual->name)&&exact->startActive==v->source->common.starts_active&&
       exact->pos[0]==v->source->common.x&&exact->pos[1]==v->source->common.y&&exact->pos[2]==v->source->common.z&&
       actual->startActive==v->source_start_active&&
       actual->initialPos.x==v->source_initial_position.x&&actual->initialPos.y==v->source_initial_position.y&&
       actual->initialPos.z==v->source_initial_position.z;
}
/* Product rows derive source identity from independent immutable paired
 * RoomOwner storage, and mutable source setters from this registry. No
 * class-proofs or inferred native pointer offsets from a different Level. */
static bool product_row_index(const MarvelStage01SourceRegistry*r,const MarvelStage01SourceRegistryRow*v,size_t*out)
{
    if(!r||r->class_proof||!r->room||!r->room->plan||!r->room->plan->admission||!v||!v->native_row||!out)return false;
    const LvlHeader*h=r->room->plan->admission->admitted;
    if(!h||r->room->plan->join_count!=412)return false;
    const LvlObject*base=(const LvlObject*)((const uint8_t*)h+h->objectsOffset);
    const uintptr_t lo=(uintptr_t)base,x=(uintptr_t)v->native_row;
    if(x<lo||x-lo>=412u*sizeof(*base)||(x-lo)%sizeof(*base))return false;
    *out=(size_t)((x-lo)/sizeof(*base));return true;
}
static bool product_member_at(const MarvelStage01SourceRegistry*r,const MarvelStage01SourceRegistryRow*v,const SceneObject*actual,size_t i)
{
    if(!r||r->class_proof||!v||!actual||i>=r->room->receipt_count||v->body!=actual||
       !v->registration_generation||v->registration_generation!=r->generation||v->texture||v->pending||v->external||v->pooled||!v->member_id)return false;
    const MarvelStage01ActorJoin*j=r->room->plan->joins+i;
    const LvlHeader*h=r->room->plan->admission->admitted;
    const LvlObject*row=(const LvlObject*)((const uint8_t*)h+h->objectsOffset)+i;
    const MarvelStage01ActorReceipt*k=r->room->storage.receipts+i;
    return j->source_ordinal<r->room->plan->catalog->object_count&&v->source==r->room->plan->catalog->objects+j->source_ordinal&&
       eq(j->source_guid,v->id)&&k->actor_id==v->member_id&&k->admitted_row==row&&v->native_row==row&&
       actual->kind==j->native_kind&&!actual->pooled&&!actual->transient&&actual->name&&
       marvel_cooked_string_equals(v->source->common.name,actual->name)&&row->startActive==v->source->common.starts_active&&
       row->pos[0]==v->source->common.x&&row->pos[1]==v->source->common.y&&row->pos[2]==v->source->common.z&&
       actual->startActive==v->source_start_active&&actual->initialPos.x==v->source_initial_position.x&&
       actual->initialPos.y==v->source_initial_position.y&&actual->initialPos.z==v->source_initial_position.z;
}
static bool member(const MarvelStage01SourceRegistry*r,const MarvelStage01SourceRegistryRow*v)
{
    if(!v||!v->registration_generation||v->registration_generation!=r->generation||v->texture||v->pending||!v->body||!v->member_id)return false;
    SceneObject*actual=NULL;
    if(!marvel_scene_identity_resolve(&r->room->identities,v->member_id,&actual)||actual!=v->body)return false;
    if(v->external)return v->external_owner&&v->owns_external&&v->owns_external(v->external_owner,actual,v->id,v->member_id);
    if(v->pooled)return actual->pooled&&actual->transient;
    if(r->class_proof){size_t i;return class_row_index(r,v,&i)&&class_member_at(r,v,actual,i);}
    size_t i;
    return product_row_index(r,v,&i)&&product_member_at(r,v,actual,i)&&
        marvel_stage01_room_verify_actor_join(r->room,r->room->scene,i,v->native_row,actual);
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
bool marvel_stage01_source_registry_prepare_class(MarvelStage01SourceRegistry*r,MarvelStage01ClassAdmissionProof*p,
    MarvelStage01SourceRegistryRow*rows,size_t cap,uint64_t*serial,void*tex,
    bool(*owns_texture)(void*,const MarvelStage01RoomOwner*,size_t,const MarvelStage01TypedActor*),
    void*ctx,bool(*active)(void*,const MarvelStage01ClassAdmissionProof*,const Scene**,uint64_t*))
{
    if(!p||!p->prepared||p->failed||p->room.phase!=MARVEL_STAGE01_ROOM_CLASS_PROOF||p->room.scene_id||!ctx||!active||
       !marvel_stage01_source_registry_prepare(r,&p->room,rows,cap,serial,tex,owns_texture))return false;
    r->class_proof=p;r->class_ctx=ctx;r->read_class_active_scene=active;return true;
}
bool marvel_stage01_source_registry_rebuild_authored(MarvelStage01SourceRegistry*r)
{
    if(!live(r)||!r->room->plan||!r->room->plan->catalog||(!r->class_proof&&r->room->receipt_count!=412)||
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
        MarvelStage01SourceRegistryRow v={.id=a->common.id,.source=a,.texture=a->is_texture,.registration_generation=r->generation,
           .source_start_active=a->common.starts_active,.source_initial_position={a->common.x,a->common.y,a->common.z}};
        if(a->is_texture){
            if(!r->owns_static_texture(r->texture_ctx,r->room,i,a))return fail(r);
        }else{
            bool found=false;
            size_t count=r->class_proof?412:r->room->receipt_count;
            for(size_t j=0;j<count;++j){
                const MarvelStage01ActorJoin*k=r->room->plan->joins+j;
                if(k->source_ordinal!=i)continue;
                if(found||!eq(k->source_guid,v.id))return fail(r);
                const MarvelStage01ActorReceipt*receipt=r->room->storage.receipts+j;
                if(r->class_proof&&!receipt->actor_id){if(receipt->admitted_row)return fail(r);break;}
                v.native_row=receipt->admitted_row;v.member_id=receipt->actor_id;
                if(!v.member_id||!marvel_scene_identity_resolve(&r->room->identities,v.member_id,&v.body)||!member(r,&v))return fail(r);
                found=true;
            }
            if(!found){if(r->class_proof)continue;return fail(r);}
        }
        r->rows[r->count++]=v;
    }
    return (r->class_proof?marvel_stage01_source_registry_class_ready(r):marvel_stage01_source_registry_ready(r))||fail(r);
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
/* One fresh whole native membership proof per synchronous product read.
 * This verifies the same independent lifetime tokens without repeated
 * per-actor whole-scene scans, and never caches across actor/frame. */
bool marvel_stage01_source_registry_ready(const MarvelStage01SourceRegistry*r)
{
    if(!live(r)||r->class_proof||r->count<417||r->count>r->capacity||!r->generation||r->room->receipt_count!=412)return false;
    const MarvelStage01TypedCatalog*c=r->room->plan->catalog;Scene*s=r->room->scene;SceneNativeMembership*m=s->nativeMembership;
    const MarvelSceneIdentityOwner*o=&r->room->identities;
    if(!c||c->object_count!=417||!m||m->fault||!m->serial||m->count!=(unsigned)s->objectCount||
       s->objectCount<412||s->objectCount>SCENE_MAX_OBJECTS||o->scene!=s||o->ctx!=m||o->read_lifetime!=sceneNativeMembershipRead)return false;
    SceneObject*first=s->objects[0];uint64_t life=0;
    if(!first||!sceneNativeMembershipRead(m,s,first,&life)||!life)return false;
    const size_t registry_count=r->count;const unsigned count=m->count;
    const uint64_t serial=*m->serial,generation=r->generation;
    bool authored[412]={0},textures[417]={0};size_t authored_n=0,texture_n=0,dynamic_n=0;
    for(size_t k=0;k<registry_count;++k){
        const MarvelStage01SourceRegistryRow*v=r->rows+k;
        if(v->registration_generation!=generation||zero(v->id)||v->pending)return false;
        if(v->external||v->pooled){if(!member(r,v))return false;++dynamic_n;continue;}
        if(v->texture){
            const uintptr_t base=(uintptr_t)c->objects,x=(uintptr_t)v->source;
            if(!v->source||x<base||x-base>=c->object_count*sizeof(*c->objects)||(x-base)%sizeof(*c->objects))return false;
            size_t j=(size_t)((x-base)/sizeof(*c->objects));
            if(textures[j]||!v->source->is_texture||v->body||v->member_id||!eq(v->id,v->source->common.id)||
               !r->owns_static_texture(r->texture_ctx,r->room,j,v->source))return false;
            textures[j]=true;++texture_n;continue;
        }
        size_t e;const SceneObject*b=v->body;const uint32_t slot=(uint32_t)v->member_id;
        if(!product_row_index(r,v,&e)||authored[e]||!b||!slot||!o->slots||slot>o->capacity||
           b->index<0||(unsigned)b->index>=m->count||s->objects[b->index]!=b||m->rows[b->index].body!=b||
           !product_member_at(r,v,b,e))return false;
        const MarvelSceneIdentitySlot*x=o->slots+slot-1;
        if(x->id!=v->member_id||x->body!=b||!x->owner_lifetime||x->owner_lifetime!=m->rows[b->index].incarnation)return false;
        authored[e]=true;++authored_n;
    }
    for(size_t i=0;i<c->object_count;++i)if(c->objects[i].is_texture!=textures[i])return false;
    uint64_t final=0;
    return authored_n==412&&texture_n==5&&authored_n+texture_n+dynamic_n==registry_count&&
       live(r)&&r->generation==generation&&r->count==registry_count&&s->nativeMembership==m&&m->count==count&&
       m->serial&&*m->serial==serial&&sceneNativeMembershipRead(m,s,first,&final)&&life==final;
}

/* Validate one exact native membership snapshot, then each authored slot
 * against that same native authority in one synchronous read. No retained
 * positive cache; dynamic/external owner callbacks keep complete individual
 * proof; full native membership is checked again after those callbacks. */
static bool class_native_slot(const MarvelStage01SourceRegistry*r,const MarvelStage01SourceRegistryRow*v,
    size_t native_index,size_t emitted)
{
    const Scene*s=r->room->scene;const SceneNativeMembership*m=s->nativeMembership;
    const MarvelSceneIdentityOwner*o=&r->room->identities;
    const uint32_t slot=(uint32_t)v->member_id;
    if(!m||m->fault||m->scene!=s||o->scene!=s||o->ctx!=m||o->read_lifetime!=sceneNativeMembershipRead||
       !slot||!o->slots||slot>o->capacity||native_index>=m->count||
       native_index>=(size_t)s->objectCount||s->objects[native_index]!=v->body||m->rows[native_index].body!=v->body)
        return false;
    const MarvelSceneIdentitySlot*x=o->slots+slot-1;
    return x->id==v->member_id&&x->body==v->body&&x->owner_lifetime&&
        x->owner_lifetime==m->rows[native_index].incarnation&&v->body->index==(int)native_index&&
        class_member_at(r,v,v->body,emitted);
}
bool marvel_stage01_source_registry_class_ready(const MarvelStage01SourceRegistry*r)
{
    if(!live(r)||!r->class_proof||!r->generation||r->count>r->capacity)return false;
    const MarvelStage01ClassAdmissionProof*p=r->class_proof;
    const Scene*s=r->room->scene;SceneNativeMembership*m=s->nativeMembership;
    const MarvelStage01TypedCatalog*c=p->plan.catalog;
    if(!c||c->object_count!=417||!m||!m->serial||m->count!=(unsigned)s->objectCount||
       s->objectCount<=0||s->objectCount>SCENE_MAX_OBJECTS)return false;
    /* Exact actual native membership check (includes every live native
     * member) before any direct native slot read. First row is real. */
    SceneObject*first=s->objects[0];uint64_t first_life=0;
    if(!first||!sceneNativeMembershipRead(m,s,first,&first_life)||!first_life)return false;
    const unsigned count=m->count;const uint64_t serial=*m->serial;
    const uint64_t generation=r->generation;const size_t registry_count=r->count;
    const MarvelStage01SourceRegistryRow*by_emitted[412]={0};
    bool texture_seen[417]={0};size_t dynamic=0,texture_count=0;
    for(size_t k=0;k<registry_count;++k){
        const MarvelStage01SourceRegistryRow*v=r->rows+k;
        if(v->registration_generation!=generation||zero(v->id))return false;
        if(v->external||v->pooled){++dynamic;continue;}
        if(v->texture){
            const uintptr_t base=(uintptr_t)c->objects,x=(uintptr_t)v->source;
            if(!v->source||x<base||x-base>=c->object_count*sizeof(*c->objects)||(x-base)%sizeof(*c->objects))return false;
            const size_t i=(size_t)((x-base)/sizeof(*c->objects));
            if(texture_seen[i]||!v->source->is_texture||v->body||v->member_id||v->pending||
               !eq(v->id,v->source->common.id)||!r->owns_static_texture(r->texture_ctx,r->room,i,v->source))return false;
            texture_seen[i]=true;++texture_count;continue;
        }
        size_t i;
        if(!class_row_index(r,v,&i)||by_emitted[i])return false;
        by_emitted[i]=v;
    }
    size_t actual=0;
    for(size_t i=0;i<412;++i){
        const MarvelStage01SourceRegistryRow*v=by_emitted[i];
        if(!p->receipts[i].actor_id){if(v)return false;continue;}
        if(!v||v->member_id!=p->receipts[i].actor_id)return false;
        /* Local authored list is native source construction order.
         * If authentic native ordering differs, use ordinary full
         * lifetime resolution, not an inferred or guessed index. */
        if(!(class_native_slot(r,v,actual,i)||member(r,v)))return false;
        ++actual;
    }
    for(size_t i=0;i<c->object_count;++i)
        if(c->objects[i].is_texture!=texture_seen[i])return false;
    for(size_t i=0;i<registry_count;++i)if(r->rows[i].external||r->rows[i].pooled)
        if(!member(r,r->rows+i))return false;
    uint64_t final_life=0;
    return actual==p->constructed&&texture_count==5&&r->count==actual+texture_count+dynamic&&
       r->generation==generation&&r->count==registry_count&&s->nativeMembership==m&&
       m->count==count&&m->serial&&*m->serial==serial&&
       sceneNativeMembershipRead(m,s,first,&final_life)&&final_life==first_life;
}

static MarvelStage01SourceRegistryRow*mutable_authored(MarvelStage01SourceRegistry*r,SceneObject*b)
{
    const MarvelStage01SourceRegistryRow*v=NULL;
    if(!marvel_stage01_source_registry_find_body(r,b,&v)||!v||v->external||v->pooled||v->texture||v->pending||!v->source)return NULL;
    return (MarvelStage01SourceRegistryRow*)v;
}
bool marvel_stage01_source_registry_set_start_active(MarvelStage01SourceRegistry*r,SceneObject*b,bool flag)
{
    MarvelStage01SourceRegistryRow*v=mutable_authored(r,b);
    if(!v||!b->initialized)return false;
    b->startActive=flag;v->source_start_active=flag;
    return member(r,v);
}
bool marvel_stage01_source_registry_set_initial_position(MarvelStage01SourceRegistry*r,SceneObject*b,Vec3 pos)
{
    MarvelStage01SourceRegistryRow*v=mutable_authored(r,b);
    if(!v||!b->initialized||!isfinite(pos.x)||!isfinite(pos.y)||!isfinite(pos.z))return false;
    b->initialPos=pos;v->source_initial_position=pos;
    return member(r,v);
}
