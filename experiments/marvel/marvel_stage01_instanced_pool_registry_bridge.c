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
static bool owns_clone(void*ctx,const MarvelStage01InstancedBody*v,const MarvelStage01LiveCharacter*a)
{ MarvelStage01InstancedPoolRegistryBridge*b=ctx;return live(b)&&marvel_stage01_source_registry_owns_clone_source(b->registry,v,a); }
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
    b->configured=true;return true;
}
