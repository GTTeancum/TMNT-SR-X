#include "marvel_stage01_instanced_pool_registry_bridge.h"
static bool eq(MarvelCookedGuid a,MarvelCookedGuid b)
{ for(size_t i=0;i<16;++i)if(a.identity[i]!=b.identity[i])return false;return true; }
static bool live(const MarvelStage01InstancedPoolRegistryBridge*b)
{ return b&&b->configured&&!b->failed&&b->registry&&b->pools&&b->services; }
static void fault(void*ctx)
{ MarvelStage01InstancedPoolRegistryBridge*b=ctx;if(b){b->failed=true;b->services->fault(b->services->ctx);} }
static bool exists(void*ctx,MarvelCookedGuid id,bool*out)
{
    MarvelStage01InstancedPoolRegistryBridge*b=ctx;bool active=false,pool=false,other=false;
    if(!live(b)||!out||!marvel_stage01_source_registry_guid_exists(b->registry,id,&active)||
       !marvel_stage01_instanced_pool_guid_exists(b->pools,id,&pool)||
       !b->services->external_guid_exists(b->services->ctx,id,&other))return false;
    *out=active||pool||other;return true;
}
static bool new_guid(void*ctx,MarvelCookedGuid*out)
{ MarvelStage01InstancedPoolRegistryBridge*b=ctx;return live(b)&&marvel_source_new_guid(&b->guids,out); }
static bool read_template(void*ctx,const MarvelStage01RoomOwner*r,MarvelCookedGuid id,SceneObject**out)
{ MarvelStage01InstancedPoolRegistryBridge*b=ctx;return live(b)&&r==b->registry->room&&marvel_stage01_source_registry_read(b->registry,id,out); }
/* Original template and accepted typed source are retained during the
 * one detached allocation. Native Scene member and source dictionary
 * are observed again at each visit, allocation/GUID/source/ops remain
 * exact, and actual class resource proof is not skipped. If any mutable
 * snapshot boundary changes, use the complete ordinary source proof. */
static bool begin_clone(void*ctx,const MarvelStage01InstancedBody*v,const MarvelStage01LiveCharacter*a)
{
    MarvelStage01InstancedPoolRegistryBridge*b=ctx;
    const MarvelStage01SourceRegistryRow*r=NULL;uint64_t life=0;
    if(!live(b)||b->clone_init.active||!b->registry->class_proof||!v||!a||!v->actor||v->initialized||
       !marvel_stage01_source_registry_owns_clone_source(b->registry,v,a)||
       !marvel_stage01_source_registry_find_body(b->registry,&a->native.common.obj,&r)||
       !r||r->source!=a->source||!r->member_id)return false;
    Scene*s=b->registry->room->scene;SceneNativeMembership*m=s?s->nativeMembership:NULL;
    if(!m||!m->serial||a->native.common.obj.index<0||a->native.common.obj.index>=s->objectCount||
       !sceneNativeMembershipRead(m,s,&a->native.common.obj,&life)||!life)return false;
    b->clone_init=(MarvelStage01CloneInitProof){.body=v,.source=a,.source_row=r,.membership=m,.scene=s,
        .registry_generation=b->registry->generation,.native_serial=*m->serial,.incarnation=life,
        .allocation=v->allocation_generation,.source_member=r->member_id,.registry_count=b->registry->count,
        .native_index=(size_t)a->native.common.obj.index,.native_count=m->count,.active=true,.fast=true};
    return true;
}
static bool fast_clone(MarvelStage01InstancedPoolRegistryBridge*b,const MarvelStage01InstancedBody*v,const MarvelStage01LiveCharacter*a)
{
    const MarvelStage01CloneInitProof*p=&b->clone_init;const MarvelStage01SourceRegistry*r=b->registry;
    const Scene*s=p->scene;const SceneNativeMembership*m=p->membership;
    if(!p->active||!p->fast||p->body!=v||p->source!=a||!v||!a||!v->actor||!v->pool||!v->prepared||
       !v->allocation_generation||v->allocation_generation!=p->allocation||v->initialized||
       v->pool->template_actor!=a||v->admission_registered||v->live_id||a->pool_allocated||!a->admitted||a->failed||
       a->scene!=s||a->room!=r->room||a->source!=p->source_row->source||a->native_row!=p->source_row->native_row||
       !a->join||!eq(a->join->source_guid,p->source_row->id)||!eq(v->pool->template_guid,p->source_row->id)||
       !marvel_stage01_source_registry_active_scene(r,s)||r->generation!=p->registry_generation||
       r->count!=p->registry_count||p->source_row<r->rows||p->source_row>=r->rows+r->count||
       p->source_row->registration_generation!=r->generation||p->source_row->member_id!=p->source_member||
       p->source_row->body!=&a->native.common.obj||p->source_row->texture||p->source_row->external||
       p->source_row->pooled||p->source_row->pending||s->nativeMembership!=m||m->fault||m->scene!=s||
       !m->serial||*m->serial!=p->native_serial||m->count!=p->native_count||m->count!=(unsigned)s->objectCount||
       p->native_index>=m->count||s->objects[p->native_index]!=&a->native.common.obj||
       m->rows[p->native_index].body!=&a->native.common.obj||m->rows[p->native_index].incarnation!=p->incarnation||
       a->native.common.obj.index!=(int)p->native_index||a->native.common.obj.kind!=a->join->native_kind||
       a->native.common.obj.startActive!=p->source_row->source_start_active||
       a->native.common.obj.initialPos.x!=p->source_row->source_initial_position.x||
       a->native.common.obj.initialPos.y!=p->source_row->source_initial_position.y||
       a->native.common.obj.initialPos.z!=p->source_row->source_initial_position.z||
       a->base.character!=&a->native.common||a->base.input!=&a->input||!a->base.bound||
       (!a->ops||!a->ops->owns_actual))return false;
    const MarvelSceneIdentityOwner*io=&r->room->identities;
    const uint32_t slot=(uint32_t)p->source_member;
    if(!slot||!io->slots||slot>io->capacity||io->scene!=s||io->ctx!=m||io->read_lifetime!=sceneNativeMembershipRead)return false;
    const MarvelSceneIdentitySlot*x=io->slots+slot-1;
    const MarvelCookedBytes scene=r->room->plan->catalog->accepted_scene;
    const uintptr_t base=(uintptr_t)scene.data,tail=(uintptr_t)a->source->accepted_tail.bytes.data;
    return x->id==p->source_member&&x->body==&a->native.common.obj&&x->owner_lifetime==p->incarnation&&
       scene.data&&tail>=base&&tail-base<=scene.size&&a->source->accepted_tail.bytes.size<=scene.size-(tail-base)&&
       a->source->accepted_tail.at<=a->source->accepted_tail.bytes.size&&eq(a->source->common.id,v->pool->template_guid)&&
       (!v->actor->source||v->actor->source==a->source)&&a->ops->owns_actual(a->ops->ctx,a);
}
static bool owns_clone(void*ctx,const MarvelStage01InstancedBody*v,const MarvelStage01LiveCharacter*a)
{
    MarvelStage01InstancedPoolRegistryBridge*b=ctx;
    if(!live(b))return false;
    if(b->clone_init.active&&b->clone_init.body==v){
        if(fast_clone(b,v,a))return true;
        b->clone_init.fast=false; /* actual changed boundary: do full per-visit proof */
    }
    return marvel_stage01_source_registry_owns_clone_source(b->registry,v,a);
}
static bool end_clone(void*ctx,const MarvelStage01InstancedBody*v,const MarvelStage01LiveCharacter*a)
{
    MarvelStage01InstancedPoolRegistryBridge*b=ctx;
    if(!live(b)||!b->clone_init.active||b->clone_init.body!=v||b->clone_init.source!=a||!v||!v->actor||
       !v->actor->native.common.obj.initialized||!v->actor->native.common.obj.disposed||v->actor->native.common.obj.active||
       !marvel_stage01_source_registry_owns_clone_source(b->registry,v,a))return false;
    b->clone_init=(MarvelStage01CloneInitProof){0};return true;
}
static void cancel_clone(void*ctx)
{
    MarvelStage01InstancedPoolRegistryBridge*b=ctx;
    if(b)b->clone_init=(MarvelStage01CloneInitProof){0};
}
static bool set_disposed(void*ctx,MarvelStage01InstancedBody*v,bool disposed)
{
    MarvelStage01InstancedPoolRegistryBridge*b=ctx;
    if(!live(b)||!v||!v->actor||!marvel_stage01_live_character_pool_matches(v->actor))return false;
    /* Original GameObject2d.Disposed setter records actual local DateTime.Now
     * when source enters disposed. Selection reads stored tick, not now. */
    if(disposed&&!marvel_source_local_datetime_ticks(NULL,&v->disposed_time))return false;
    v->actor->native.common.obj.disposed=disposed;return true;
}
static bool disposed_time(void*ctx,const SceneObject*m,int64_t*out)
{
    MarvelStage01InstancedPoolRegistryBridge*b=ctx;
    if(!live(b)||!m||!out||!m->disposed)return false;
    for(size_t i=0;i<b->pools->count;++i)for(size_t j=0;j<b->pools->rows[i].count;++j){
        MarvelStage01InstancedBody*v=b->pools->rows[i].bodies[j];
        if(v&&v->actor&&m==&v->actor->native.common.obj&&v->disposed_time){
            *out=v->disposed_time;return true;}}
    return false;
}
static bool owns_pending(const void*ctx,const SceneObject*m,MarvelCookedGuid id)
{
    const MarvelStage01InstancedBody*v=ctx;
    return v&&v->actor&&v->prepared&&v->initialized&&v->allocation_generation&&eq(v->id,id)&&
        &v->actor->native.common.obj==m&&m->pooled&&v->actor->pool_allocated;
}
static bool pending(void*ctx,MarvelStage01InstancedBody*v,Scene*s)
{
    MarvelStage01InstancedPoolRegistryBridge*b=ctx;
    return live(b)&&s==b->registry->room->scene&&marvel_stage01_source_registry_register_external_pending(
        b->registry,v->id,&v->actor->native.common.obj,v,owns_pending);
}
static bool reg(void*ctx,MarvelStage01InstancedBody*v,Scene*s,MarvelSceneIdentity id)
{
    MarvelStage01InstancedPoolRegistryBridge*b=ctx;
    return live(b)&&marvel_stage01_source_registry_unregister_external_pending(b->registry,v->id,&v->actor->native.common.obj)&&
        marvel_stage01_source_registry_register_clone(b->registry,v,s,id);
}
static bool unreg(void*ctx,MarvelStage01InstancedBody*v,Scene*s,MarvelSceneIdentity id)
{
    MarvelStage01InstancedPoolRegistryBridge*b=ctx;return live(b)&&marvel_stage01_source_registry_unregister_clone(b->registry,v,s,id);
}
static bool rebind(void*ctx,MarvelStage01InstancedBody*v,Scene*s,MarvelSceneIdentity id)
{
    MarvelStage01InstancedPoolRegistryBridge*b=ctx;
    return unreg(ctx,v,s,id)&&marvel_stage01_source_registry_register_clone(b->registry,v,s,id);
}
static bool begin(void*ctx,const char*key,bool persistent)
{ MarvelStage01InstancedPoolRegistryBridge*b=ctx;return live(b)&&!persistent&&b->services->begin_source_add_pool(b->services->ctx,key,false); }
static bool finish(void*ctx,const char*key,const ScenePool*p)
{ MarvelStage01InstancedPoolRegistryBridge*b=ctx;return live(b)&&b->services->finish_source_add_pool(b->services->ctx,key,p); }
static bool owns(void*ctx,const char*key,const ScenePool*p,bool persistent)
{ MarvelStage01InstancedPoolRegistryBridge*b=ctx;return live(b)&&!persistent&&b->services->owns_source_pool(b->services->ctx,key,p,false); }
static bool load(void*ctx,MarvelStage01InstancedBody*v)
{ MarvelStage01InstancedPoolRegistryBridge*b=ctx;return live(b)&&b->services->load_and_just_spawned(b->services->ctx,v); }
static bool retire(void*ctx,MarvelStage01InstancedBody*v)
{ MarvelStage01InstancedPoolRegistryBridge*b=ctx;return b&&b->configured&&b->services->retire_source_clone(b->services->ctx,v); }
bool marvel_stage01_instanced_pool_registry_bridge_prepare(MarvelStage01InstancedPoolRegistryBridge*b,
    MarvelStage01SourceRegistry*r,MarvelStage01InstancedPoolOwner*p,const MarvelStage01InstancedPoolServices*s,
    uint64_t session,uint64_t*serial)
{
    if(!b||b->configured||!r||!p||!s||!s->ctx||!s->external_guid_exists||!s->begin_source_add_pool||
       !s->finish_source_add_pool||!s->owns_source_pool||!s->load_and_just_spawned||!s->retire_source_clone||!s->fault||!session||!serial)return false;
    b->registry=r;b->pools=p;b->services=s;
    b->guids=(MarvelSourceNewGuidOwner){.source_session=session,.durable_serial=serial,.ctx=b,.guid_exists=exists};
    b->ops=(MarvelStage01InstancedPoolOps){.ctx=b,.read_active_template=read_template,.new_original_guid=new_guid,
        .read_disposed_transition_time=disposed_time,.owns_clone_source=owns_clone,.set_disposed=set_disposed,
        .register_pending=pending,.register_spawned=reg,.rebind_spawned=rebind,.unregister_spawned=unreg,
        .load_and_just_spawned=load,.begin_add_pool=begin,.finish_add_pool=finish,.owns_registered_pool=owns,.retire_clone=retire,.fault=fault};
    if(r->class_proof){
        b->ops.begin_clone_init_proof=begin_clone;b->ops.end_clone_init_proof=end_clone;
        b->ops.cancel_clone_init_proof=cancel_clone;
    }
    b->configured=true;return true;
}
