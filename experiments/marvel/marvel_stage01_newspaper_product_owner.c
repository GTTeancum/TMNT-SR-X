#include "marvel_stage01_newspaper_product_owner.h"
#include <string.h>
#include <limits.h>
static bool fail(MarvelStage01NewspaperProductOwner*o){if(o)o->failed=true;return false;}
static bool asset(void*ctx,MarvelCookedBytes key,MarvelCookedBytes bytes,uint64_t gen)
{MarvelStage01NewspaperProductOwner*o=ctx;return o&&!o->failed&&o->owns_asset(o->asset_ctx,key,bytes,gen);}
static bool lock(void*ctx)
{MarvelStage01NewspaperProductOwner*o=ctx;return o&&!o->failed&&marvel_original_global_pool_runtime_begin(o->pools);}
static bool unlock(void*ctx)
{MarvelStage01NewspaperProductOwner*o=ctx;return o&&marvel_original_global_pool_runtime_end(o->pools);}
static bool begin_add(void*ctx)
{MarvelStage01NewspaperProductOwner*o=ctx;return o&&!o->failed&&marvel_stage01_product_common_pool_begin(o->common,true,&o->add_scope);}
static bool end_add(void*ctx)
{MarvelStage01NewspaperProductOwner*o=ctx;return o&&marvel_stage01_product_common_pool_end(o->common,&o->add_scope);}
static bool register_pool(void*ctx,ScenePool*p,uint64_t generation)
{MarvelStage01NewspaperProductOwner*o=ctx;return o&&!o->failed&&marvel_original_global_pool_runtime_register(o->pools,p,generation);}
static bool owns_pool(void*ctx,const ScenePool*p,uint64_t generation)
{MarvelStage01NewspaperProductOwner*o=ctx;return o&&!o->failed&&marvel_original_global_pool_runtime_owns(o->pools,p,generation);}
static bool message18(void*ctx,Scene*s,SceneObject*b)
{MarvelStage01NewspaperProductOwner*o=ctx;return o&&!o->failed&&marvel_level01_newspaper_link_message18(&o->receiver,s,b);}
static bool just_spawned(void*ctx,Scene*s,MarvelParticleFXNative*p)
{MarvelStage01NewspaperProductOwner*o=ctx;return o&&!o->failed&&marvel_level01_newspaper_just_spawned(&o->receiver,s,p);}
static bool source_despawn(void*ctx,MarvelStage01NewspaperMember*m)
{
    MarvelStage01NewspaperSpawnOwner*s=ctx;int32_t role;bool despawning;
    if(!s||!m||!m->particle||!marvel_stage01_newspaper_read_remote_role(s,m,&role,&despawning)||role||despawning||
       !s->registry||!s->registry->room||!marvel_stage01_source_registry_active_scene(s->registry,s->registry->room->scene))return false;
    /* Actual inherited source GameObject2d.Despawn: set_Active(false)
     * invalidates the active collision manager first; NotifyDespawn then
     * checks Role==1. Exact original ParticleFX inherits Role=0 so no send. */
    SceneObject*b=&m->particle->native.obj;sceneInvalidate(s->registry->room->scene,b);b->active=false;return true;
}
bool marvel_stage01_newspaper_product_prepare(MarvelStage01NewspaperProductOwner*o,MarvelStage01SourceRegistry*r,
    MarvelStage01ProductCommonOwner*c,MarvelOriginalGlobalPoolRuntime*p,MarvelSourceNewGuidOwner*g,
    MarvelRetainedAnimOwner*a,MarvelCookedBytes actor,MarvelCookedBytes project,uint64_t generation,uint64_t*serial,
    void*asset_ctx,bool(*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t),
    void*camera_owner,bool(*visible)(void*,const Scene*,Rect,bool*))
{
    if(!o||o->prepared||!r||!r->prepared||!c||!c->prepared||c->failed||c->room!=r->room||
       !p||!p->prepared||p->dictionary.source_generation!=generation||c->source_generation!=generation||
       !asset_ctx||!owns_asset||!camera_owner||!visible)return false;
    o->common=c;o->pools=p;o->asset_ctx=asset_ctx;o->owns_asset=owns_asset;
    o->scene_ops=(MarvelStage01NewspaperSceneOps){.ctx=o,.owns_asset=asset,.begin_spawn_lock=lock,.end_spawn_lock=unlock,
        .begin_pool_scope=begin_add,.end_pool_scope=end_add,.register_persistent_pool=register_pool,
        .owns_persistent_pool=owns_pool,.link_pool_message18=message18,.original_particle_just_spawned=just_spawned};
    if(!marvel_stage01_newspaper_spawn_prepare(&o->spawn,r,g,&o->scene_ops,a,actor,project,generation,serial)||
       !marvel_original_global_pool_runtime_attach_newspapers(p,&o->spawn.particles)||
       !marvel_original_global_pool_runtime_adopt_current(p))return fail(o);
    o->receiver_ops=(MarvelLevel01NewspaperReceiverOps){.ctx=&o->spawn,
        .read_actual_member_allocation=marvel_stage01_newspaper_read_allocation,
        .read_actual_remote_role=marvel_stage01_newspaper_read_remote_role,.despawn_actual=source_despawn,
        .camera_owner=camera_owner,.actual_scene_visible_rect=visible};
    if(!marvel_level01_newspaper_receiver_prepare(&o->receiver,&o->spawn,c,&o->receiver_ops))return fail(o);
    o->prepared=true;return true;
}
const MarvelLevel01BasicSpawnOps*marvel_stage01_newspaper_product_spawn_ops(MarvelStage01NewspaperProductOwner*o)
{return o&&o->prepared&&!o->failed?marvel_stage01_newspaper_spawn_ops(&o->spawn):NULL;}
static void observed(volatile uint32_t*progress,size_t i,uint32_t step)
{if(progress)*progress=0x81000000u|((uint32_t)i<<8)|step;}
bool marvel_stage01_newspaper_product_verify_spawn_observed(const MarvelStage01NewspaperProductOwner*o,size_t*out,volatile uint32_t*progress)
{
    observed(progress,0xff,1);
    if(!o||!o->prepared||o->failed||o->spawn.failed||o->receiver.failed||!out)return false;
    observed(progress,0xff,2);
    if(!marvel_newspaper_particle_owns_pool(&o->spawn.particles))return false;
    size_t count=0,detached=0;
    for(size_t i=0;i<MARVEL_NEWSPAPER_POOL_SIZE;++i){
        const MarvelStage01NewspaperMember*m=o->spawn.members+i;
        observed(progress,i,1);
        if(!m->particle||!m->allocation_generation||!m->identity||!m->disposed_time_valid||
            memcmp(m->guid.identity,o->spawn.particles.actor.prefix.id.identity,16))return false;
        observed(progress,i,2);
        if(!marvel_newspaper_particle_owns_member(&o->spawn.particles,m->particle))return false;
        observed(progress,i,3);
        for(size_t j=0;j<i;++j)if(o->spawn.members[j].allocation_generation==m->allocation_generation)return false;
        const SceneObject*b=&m->particle->native.obj;
        if(m->spawn_complete){
            const MarvelStage01SourceRegistryRow*r=NULL,*creator=NULL;
            bool visible=false,audible=false;
            observed(progress,i,4);
            if(!m->member_id||m->pending||m->source_scene!=o->spawn.registry->room->scene||m->spawn_visits!=m->unspawn_visits+1||!m->spawn_lifecycle||!m->has_focus||!m->creator_linked||!m->flip_set)return false;
            observed(progress,i,5);
            if(!m->creator||!m->creator_id||b->disposed||!b->active||!b->transient||!b->pooled)return false;
            observed(progress,i,6);
            if(!marvel_stage01_source_registry_find_body(o->spawn.registry,b,&r)||r->member_id!=m->member_id||
               memcmp(r->id.identity,o->spawn.particles.actor.prefix.id.identity,16))return false;
            observed(progress,i,7);
            if(!marvel_stage01_source_registry_find_body(o->spawn.registry,m->creator,&creator)||creator->member_id!=m->creator_id||
               creator->source!=o->spawn.registry->room->plan->catalog->objects+332)return false;
            observed(progress,i,8);
            if(b->pos.x!=1318.f||b->pos.y!=770.1f||b->pos.z!=0||b->flipped)return false;
            observed(progress,i,9);
            if(!marvel_level01_newspaper_source_visibility((MarvelLevel01NewspaperReceiverBridge*)&o->receiver,b,&visible,&audible))return false;
            observed(progress,i,10);
            if(m->particle->native.systemCount!=1||!m->particle->native.systems[0].marvelStartPending||
               m->particle->native.systems[0].emitterCount||m->particle->native.systems[0].particleCount)return false;
            ++count;
        }else{
            observed(progress,i,11);
            if(m->pending||m->member_id||b->active||!b->disposed||m->source_scene||m->spawn_visits!=m->unspawn_visits||m->creator_linked||m->spawn_lifecycle)return false;
            ++detached;
        }
    }
    observed(progress,0xfe,(uint32_t)count);
    if(count!=1||detached!=4)return false;
    *out=count;return true;
}
bool marvel_stage01_newspaper_product_verify_spawn(const MarvelStage01NewspaperProductOwner*o,size_t*out)
{return marvel_stage01_newspaper_product_verify_spawn_observed(o,out,NULL);}

/* BasicAnimatedGameObject.Reset #17857 calls Animator.Reset #16900
 * (messages disabled around retained clip), then CurrentAnimationID setter
 * #16854. Same ID returns at 0xac..0xb3; frame setter #16871 does not
 * fire messages. After original Scene.Reset unspawns the first Newspaper,
 * repeating the already-selected same clip creates no second Newspaper.
 * Require the actual original single birth/Unspawn and all five actual
 * retained physical pool bodies; never manufacture a second source event. */
bool marvel_stage01_newspaper_product_verify_repeat_detached(const MarvelStage01NewspaperProductOwner*o,volatile uint32_t*progress)
{
    observed(progress,0xff,0x21);
    if(!o||!o->prepared||o->failed||o->spawn.failed||o->receiver.failed||
       !marvel_newspaper_particle_owns_pool(&o->spawn.particles))return false;
    size_t births=0,unspawns=0;
    for(size_t i=0;i<MARVEL_NEWSPAPER_POOL_SIZE;++i){
        const MarvelStage01NewspaperMember*m=o->spawn.members+i;
        observed(progress,i,0x21);
        if(!m->particle||!m->allocation_generation||!m->identity||!m->disposed_time_valid||
           memcmp(m->guid.identity,o->spawn.particles.actor.prefix.id.identity,16)||
           !marvel_newspaper_particle_owns_member(&o->spawn.particles,m->particle))return false;
        for(size_t j=0;j<i;++j)if(o->spawn.members[j].allocation_generation==m->allocation_generation)return false;
        const SceneObject*b=&m->particle->native.obj;
        observed(progress,i,0x22);
        if(m->spawn_complete||m->pending||m->member_id||b->active||!b->disposed||
           b->index!=(m->spawn_visits?-1:0)||
           m->source_scene||m->spawn_visits!=m->unspawn_visits||m->creator_linked||m->spawn_lifecycle||
           m->creator||m->creator_id||m->flip_set||o->receiver.linked_valid[i]||o->receiver.visibility_valid[i]||
           !m->particle->instances_released||m->particle->native.systemCount)return false;
        /* Original native shell initialization zeroes the carrier index;
         * never-added detached members remain 0. Actual sceneRemoveObject
         * writes -1 for the single withdrawn member. The integer alone
         * does not establish membership: examine the actual physical list
         * and source registry independently for all five real allocations. */
        observed(progress,i,0x23);
        const Scene*scene=o->spawn.registry->room->scene;
        const MarvelStage01SourceRegistryRow*registered=NULL;
        if(!scene||marvel_stage01_source_registry_find_body(o->spawn.registry,b,&registered))return false;
        for(int k=0;k<scene->objectCount;++k)if(scene->objects[k]==b)return false;
        births+=m->spawn_visits;unspawns+=m->unspawn_visits;
    }
    observed(progress,0xfe,0x21);
    return births==1&&unspawns==1;
}

bool marvel_stage01_newspaper_product_retire_local(MarvelStage01NewspaperProductOwner*o)
{
    size_t spawned=0;
    if(!o||!o->common||!o->common->class_local_scene||!o->spawn.registry->class_proof||
       !marvel_stage01_newspaper_product_verify_spawn(o,&spawned)||spawned!=1||
       !marvel_original_global_pool_runtime_begin(o->pools))return false;
    bool ok=true;
    for(size_t i=0;i<MARVEL_NEWSPAPER_POOL_SIZE&&ok;++i){
        MarvelStage01NewspaperMember*m=o->spawn.members+i;
        if(!m->member_id)continue;
        SceneObject*b=&m->particle->native.obj;
        ok=marvel_stage01_newspaper_product_unspawn(o,b);
    }
    if(ok)ok=marvel_original_global_pool_remove(&o->pools->dictionary,&o->spawn.particles.native_pool,o->spawn.particles.pool_generation);
    if(ok){o->spawn.particles.registered=false;o->pools->newspapers=NULL;ok=marvel_newspaper_particle_release_detached(&o->spawn.particles);}
    bool ended=marvel_original_global_pool_runtime_end(o->pools);
    if(!ok||!ended)return fail(o);
    o->prepared=false;return true;
}

bool marvel_stage01_newspaper_product_rebind_current(MarvelStage01NewspaperProductOwner*o,const MarvelStage01SourceRegistryRow*v)
{
    if(!o||!o->prepared||o->failed||!v||v->external_owner!=&o->spawn||!v->external||v->pending||!v->member_id)return false;
    Scene*s=o->spawn.registry->room->scene;SceneObject*body=NULL;bool occupied=true;
    if(!marvel_stage01_source_registry_active_scene(o->spawn.registry,s)||
       !marvel_scene_identity_resolve(&o->spawn.registry->room->identities,v->member_id,&body)||body!=v->body||
       !marvel_stage01_source_registry_guid_exists(o->spawn.registry,v->id,&occupied)||occupied)return false;
    for(size_t i=0;i<MARVEL_NEWSPAPER_POOL_SIZE;++i){
        MarvelStage01NewspaperMember*m=o->spawn.members+i;
        if(!m->particle||body!=&m->particle->native.obj)continue;
        if(m->member_id!=v->member_id||m->source_scene!=s||m->repeat_scene_sets==UINT_MAX||!m->spawn_complete||
           memcmp(m->guid.identity,v->id.identity,16)||!marvel_newspaper_particle_owns_member(&o->spawn.particles,m->particle))return false;
        particleFXSetScene(&m->particle->native,s);++m->repeat_scene_sets;return true;
    }
    return false;
}
bool marvel_stage01_newspaper_product_unspawn(MarvelStage01NewspaperProductOwner*o,SceneObject*b)
{
    if(!o||!o->prepared||o->failed||!b||b->disposed||!marvel_original_global_pool_runtime_begin(o->pools))return false;
    Scene*s=o->spawn.registry->room->scene;bool ok=false;
    for(size_t i=0;i<MARVEL_NEWSPAPER_POOL_SIZE;++i){
        MarvelStage01NewspaperMember*m=o->spawn.members+i;
        if(!m->particle||b!=&m->particle->native.obj)continue;
        MarvelSceneIdentity id=m->member_id;int64_t ticks;SceneObject*again=NULL;
        if(!id||m->source_scene!=s||!m->spawn_complete||m->pending||m->spawn_visits!=m->unspawn_visits+1||
           !marvel_newspaper_particle_owns_member(&o->spawn.particles,m->particle))break;
        sceneInvalidate(s,b);b->active=false;b->disposed=true;
        if(!marvel_level01_newspaper_unlink(&o->receiver,b)||
           !marvel_stage01_source_registry_unregister_external(o->spawn.registry,m->guid,b,id))break;
        m->source_scene=NULL;particleFXSetScene(&m->particle->native,NULL);
        m->creator=NULL;m->creator_id=0;m->creator_linked=false;
        if(!marvel_source_local_datetime_ticks(NULL,&ticks)||ticks<0)break;
        m->disposed_time=(uint64_t)ticks;m->disposed_time_valid=true;
        if(!marvel_particle_fx_native_dispose_instances(m->particle))break;
        particleFXSetScene(&m->particle->native,NULL); /* explicit base setter after virtual Disposed */
        sceneRemoveObject(s,b);
        if(b->index!=-1||b->active||!b->disposed||marvel_scene_identity_resolve(&o->spawn.registry->room->identities,id,&again))break;
        m->member_id=0;m->spawn_complete=false;m->spawn_lifecycle=false;m->flip_set=false;++m->unspawn_visits;
        ok=marvel_newspaper_particle_owns_member(&o->spawn.particles,m->particle);break;
    }
    bool ended=marvel_original_global_pool_runtime_end(o->pools);
    return (ok&&ended)||fail(o);
}
