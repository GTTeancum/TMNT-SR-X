#include "marvel_stage01_newspaper_spawn_owner.h"
#include <string.h>
#define KEY "FX\\Newspapers"
static bool eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool path(MarvelAnimationText k){return k.size==sizeof(KEY)-1&&k.data&&!memcmp(k.data,KEY,k.size);}
static bool fail(MarvelStage01NewspaperSpawnOwner*o){if(o)o->failed=true;return false;}
static bool live(const MarvelStage01NewspaperSpawnOwner*o,const Scene*s)
{
    return o&&o->prepared&&!o->failed&&o->registry&&
       marvel_stage01_source_registry_active_scene(o->registry,s);
}
static MarvelStage01NewspaperMember* member(const MarvelStage01NewspaperSpawnOwner*o,const SceneObject*b)
{
    if(!o||!b)return NULL;
    for(size_t i=0;i<MARVEL_NEWSPAPER_POOL_SIZE;i++)
        if(o->members[i].identity&&o->members[i].particle&&b==&o->members[i].particle->native.obj)
            return (MarvelStage01NewspaperMember*)o->members+i;
    return NULL;
}
static bool owns_asset(void*ctx,MarvelCookedBytes key,MarvelCookedBytes bytes,uint64_t generation)
{
    MarvelStage01NewspaperSpawnOwner*o=ctx;
    return o&&o->scene_ops&&o->scene_ops->owns_asset(o->scene_ops->ctx,key,bytes,generation);
}
static bool prepare_identity(void*ctx,MarvelParticleFXNative*p,size_t i)
{
    MarvelStage01NewspaperSpawnOwner*o=ctx;
    if(o){o->last_step=110;o->last_member=(uint32_t)i;}
    if(!o||o->failed||i>=MARVEL_NEWSPAPER_POOL_SIZE||p!=o->particles.pool+i||!p->shell_prepared||p->initialized||
       o->members[i].identity||!p->native.obj.pooled)return fail(o);
    /* Original GameObject2d ctor generates an unused transient GUID;
     * cached loose GameObjectData reader subsequently calls set_Id with
     * the actual serialized prefab ID, unconditionally. All five
     * detached source objects therefore share this template GUID.
     * Physical allocation identity is distinct, not the authored GUID. */
    o->last_step=111;
    MarvelCookedGuid constructor_guid;
    if(!marvel_source_new_guid(o->guid_owner,&constructor_guid))return fail(o);
    o->last_step=112;
    MarvelCookedGuid id=o->particles.actor.prefix.id;
    if(p->source!=&o->particles.actor||eq(id,(MarvelCookedGuid){0})||
       !o->particles.actor.complete_source.data||!o->particles.serial||*o->particles.serial==UINT64_MAX)return fail(o);
    if(!eq(p->source->prefix.id,id))return fail(o);
    o->last_step=113;
    int64_t ticks;
    if(!marvel_source_local_datetime_ticks(NULL,&ticks)||ticks<0)return fail(o);
    o->members[i]=(MarvelStage01NewspaperMember){.particle=p,.guid=id,.identity=true,.has_focus=true,
        .allocation_generation=++*o->particles.serial,.disposed_time=(uint64_t)ticks,.disposed_time_valid=true};return true;
}
static bool record_disposed(void*ctx,SceneObject*b)
{
    MarvelStage01NewspaperSpawnOwner*o=ctx;MarvelStage01NewspaperMember*m=member(o,b);int64_t ticks;
    if(!m||!b->disposed||!marvel_source_local_datetime_ticks(NULL,&ticks)||ticks<0)return fail(o);
    o->last_step=121;
    m->disposed_time=(uint64_t)ticks;m->disposed_time_valid=true;return true;
}
static bool read_disposed(void*ctx,const SceneObject*b,uint64_t*t)
{
    MarvelStage01NewspaperMember*m=member(ctx,b);
    if(!m||!m->disposed_time_valid||!b->disposed||!t)return false;
    *t=m->disposed_time;return true;
}
static bool register_pool(void*ctx,ScenePool*p,uint64_t g)
{
    MarvelStage01NewspaperSpawnOwner*o=ctx;
    if(o)o->last_step=130;
    return o&&!o->failed&&p==&o->particles.native_pool&&o->scene_ops->register_persistent_pool(o->scene_ops->ctx,p,g);
}
static bool owns_pool(void*ctx,const ScenePool*p,uint64_t g)
{
    MarvelStage01NewspaperSpawnOwner*o=ctx;
    return o&&!o->failed&&p==&o->particles.native_pool&&o->scene_ops->owns_persistent_pool(o->scene_ops->ctx,p,g);
}
static bool owns_pending(const void*ctx,const SceneObject*b,MarvelCookedGuid id)
{
    const MarvelStage01NewspaperSpawnOwner*o=ctx;MarvelStage01NewspaperMember*m=member(o,b);
    return m&&m->pending&&!m->member_id&&m->source_scene==o->registry->room->scene&&eq(m->guid,id)&&marvel_newspaper_particle_owns_member(&o->particles,m->particle);
}
static bool owns_member(const void*ctx,const SceneObject*b,MarvelCookedGuid id,MarvelSceneIdentity member_id)
{
    const MarvelStage01NewspaperSpawnOwner*o=ctx;MarvelStage01NewspaperMember*m=member(o,b);
    return m&&!m->pending&&m->member_id==member_id&&m->source_scene==o->registry->room->scene&&eq(m->guid,id)&&b->transient&&
        marvel_newspaper_particle_owns_member(&o->particles,m->particle);
}
static bool current_creator(void*ctx,const Scene*s,const BasicAnim*b,const AnimSet*anim)
{
    MarvelStage01NewspaperSpawnOwner*o=ctx;const MarvelStage01SourceRegistryRow*r=NULL;
    return live(o,s)&&b&&b->obj.initialized&&b->scene==s&&anim&&b->anim.set==anim&&
        marvel_stage01_source_registry_find_body(o->registry,&b->obj,&r)&&r&&!r->external&&r->source&&
        r->source==o->registry->room->plan->catalog->objects+332;
}
static bool qualify(void*ctx,const Scene*s,const BasicAnim*b,MarvelAnimationText k)
{
    MarvelStage01NewspaperSpawnOwner*o=ctx;
    bool ok=b&&current_creator(o,s,b,b->anim.set)&&path(k)&&o->particles.prepared&&!o->particles.failed;
    if(o&&!o->last_step)o->last_step=ok?101:100;
    return ok;
}
static bool spawn_locked(void*ctx,const MarvelLevel01BasicSpawnRequest*r,SceneObject**out)
{
    MarvelStage01NewspaperSpawnOwner*o=ctx;
    if(o)o->last_step=10;
    if(!r||!out||!current_creator(o,r->scene,r->creator,r->origin)||!path(r->path)||r->linked||
       r->animation.size||r->send_network||r->reliable||!r->persistent||r->player_partition!=-1)return fail(o);
    o->last_step=11;
    if(!o->particles.registered){
        if(!o->scene_ops->begin_pool_scope(o->scene_ops->ctx))return fail(o);
        o->last_step=12;
        bool ok=marvel_newspaper_particle_add_pool(&o->particles,(MarvelCookedBytes){(const uint8_t*)r->path.data,r->path.size},5,true);
        bool restored=o->scene_ops->end_pool_scope(o->scene_ops->ctx);
        if(!ok||!restored)return fail(o);
        o->last_step=13;
    }
    o->last_step=14;
    MarvelParticleFXNative*p=marvel_newspaper_particle_pick_disposed(&o->particles);
    if(!p)return fail(o); /* actual initial spawn fits pool5; growth requires separate source owner */
    Scene*s=r->scene;SceneObject*b=&p->native.obj;MarvelStage01NewspaperMember*m=member(o,b);
    if(!m||!m->allocation_generation||m->member_id||m->pending||m->source_scene||m->spawn_visits!=m->unspawn_visits||!b->initialized||!b->disposed||!b->pooled||b->active)return fail(o);
    o->last_step=15;
    for(int i=0;i<s->objectCount;i++)if(s->objects[i]==b)return fail(o);
    /* The first actual source Newspaper has no attached duplicate. Other
     * detached pool bodies share the prefab GUID and do not register.
     * Original attached duplicate branch requires its real Registry
     * disposition and is not inferred here. Do not mint a substitute ID. */
    o->last_step=16;
    bool collision=false;
    if(!eq(m->guid,o->particles.actor.prefix.id)||
       !marvel_stage01_source_registry_guid_exists(o->registry,m->guid,&collision)||collision)return fail(o);
    /* Actual first set_Scene before AddGameObject. Source GUID registered
     * synchronously but never represented as a fake membership incarnation. */
    o->last_step=17;
    m->source_scene=s;particleFXSetScene(&p->native,s);m->pending=true;
    if(!marvel_stage01_source_registry_register_external_pending(o->registry,m->guid,b,o,owns_pending))return fail(o);
    o->last_step=18;
    sceneAddTransient(s,b);
    MarvelSceneIdentity id=0;
    if(!marvel_scene_identity_bind(&o->registry->room->identities,b,&id)||
       !marvel_stage01_source_registry_unregister_external_pending(o->registry,m->guid,b))return fail(o);
    o->last_step=19;
    m->pending=false;m->member_id=id;
    if(!marvel_stage01_source_registry_register_external(o->registry,m->guid,b,id,o,owns_member))return fail(o);
    /* Original source setters following AddGameObject. */
    o->last_step=20;
    b->disposed=false;b->initialPos=r->position;b->startActive=true;
    m->creator=NULL;m->creator_id=0;m->creator_linked=false;m->flip_set=false;m->spawn_complete=false;m->spawn_lifecycle=false;
    /* Reached final set_Scene unregisters and registers same physical row. */
    o->last_step=21;
    if(!marvel_stage01_source_registry_unregister_external(o->registry,m->guid,b,id))return fail(o);
    particleFXSetScene(&p->native,s);
    m->has_focus=true; /* source ParisObject.Reset before AddMessageLinks */
    o->last_step=22;
    if(!marvel_stage01_source_registry_register_external(o->registry,m->guid,b,id,o,owns_member))return fail(o);
    o->last_step=23;
    if(!o->scene_ops->link_pool_message18(o->scene_ops->ctx,s,b))return fail(o);
    o->last_step=24;
    if(!marvel_newspaper_particle_reset_admitted(&o->particles,p,s,r->position))return fail(o);
    o->last_step=25;
    if(
       /* Actual inherited GameObject2d.PostReset and Load bodies are ret.
        * ParticleFX has no override; JustSpawned actually recomputes visibility. */
       !o->scene_ops->original_particle_just_spawned(o->scene_ops->ctx,s,p))return fail(o);
    o->last_step=26;
    m->spawn_lifecycle=true;*out=b;return true;
}
static bool spawn_actual(void*ctx,const MarvelLevel01BasicSpawnRequest*r,SceneObject**out)
{
    MarvelStage01NewspaperSpawnOwner*o=ctx;
    if(o)o->last_step=1;
    if(!o||o->failed||!o->scene_ops->begin_spawn_lock(o->scene_ops->ctx))return fail(o);
    bool ok=spawn_locked(ctx,r,out);
    bool unlock=o->scene_ops->end_spawn_lock(o->scene_ops->ctx);
    return (ok&&unlock)||fail(o);
}
static bool spawned(void*ctx,const MarvelLevel01BasicSpawnRequest*r,const SceneObject*b)
{
    MarvelStage01NewspaperSpawnOwner*o=ctx;MarvelStage01NewspaperMember*m=member(o,b);const MarvelStage01SourceRegistryRow*v=NULL;
    return m&&r&&m->spawn_lifecycle&&!b->disposed&&live(o,r->scene)&&
      marvel_stage01_source_registry_find_body(o->registry,b,&v)&&v&&v->member_id==m->member_id&&v->external_owner==o;
}
static bool creator(void*ctx,const MarvelLevel01BasicSpawnRequest*r,SceneObject*b)
{
    MarvelStage01NewspaperSpawnOwner*o=ctx;MarvelStage01NewspaperMember*m=member(o,b);const MarvelStage01SourceRegistryRow*v=NULL;
    if(!spawned(o,r,b)||m->creator_linked||!current_creator(o,r->scene,r->creator,r->origin)||
       !marvel_stage01_source_registry_find_body(o->registry,&r->creator->obj,&v))return fail(o);
    o->last_step=31;
    m->creator=&r->creator->obj;m->creator_id=v->member_id;m->creator_linked=true;return true;
}
static bool flip(void*ctx,SceneObject*b,bool flipped)
{
    MarvelStage01NewspaperSpawnOwner*o=ctx;MarvelStage01NewspaperMember*m=member(o,b);
    if(!m||!m->spawn_lifecycle||!m->creator_linked||m->flip_set||b->disposed)return fail(o);
    o->last_step=32;
    particleFXSetFlipped(&m->particle->native,flipped);m->flip_set=true;return true;
}
static bool on_spawned(void*ctx,const MarvelLevel01BasicSpawnRequest*r,SceneObject*b)
{
    MarvelStage01NewspaperSpawnOwner*o=ctx;MarvelStage01NewspaperMember*m=member(o,b);
    /* Base GameObject2d.OnSpawnedObject empty for actual Basic class. */
    if(!spawned(o,r,b)||!m->creator_linked||!m->flip_set||m->spawn_complete||
       m->creator!=&r->creator->obj||b->flipped!=r->flipped)return fail(o);
    o->last_step=33;
    m->spawn_complete=true;++m->spawn_visits;return true;
}
bool marvel_stage01_newspaper_spawn_prepare(MarvelStage01NewspaperSpawnOwner*o,MarvelStage01SourceRegistry*r,
    MarvelSourceNewGuidOwner*g,const MarvelStage01NewspaperSceneOps*s,MarvelRetainedAnimOwner*a,
    MarvelCookedBytes actor,MarvelCookedBytes project,uint64_t generation,uint64_t*serial)
{
    if(!o||o->prepared||!r||!r->prepared||!g||!g->guid_exists||!s||!s->owns_asset||
       !s->begin_spawn_lock||!s->end_spawn_lock||!s->begin_pool_scope||!s->end_pool_scope||!s->register_persistent_pool||!s->owns_persistent_pool||
       !s->link_pool_message18||!s->original_particle_just_spawned)return false;
    o->registry=r;o->guid_owner=g;o->scene_ops=s;
    o->particle_ops=(MarvelNewspaperParticleSourceOps){o,owns_asset,prepare_identity,record_disposed,register_pool,owns_pool,read_disposed};
    if(!marvel_newspaper_particle_prepare(&o->particles,a,&o->particle_ops,actor,project,generation,serial))return fail(o);
    o->spawn_ops=(MarvelLevel01BasicSpawnOps){.ctx=o,.current_source_actor=current_creator,.qualify_source_pool=qualify,
       .spawn_actual=spawn_actual,.owns_spawned=spawned,.set_creator=creator,.set_flip=flip,.on_spawned=on_spawned};
    o->prepared=true;return true;
}
const MarvelLevel01BasicSpawnOps*marvel_stage01_newspaper_spawn_ops(MarvelStage01NewspaperSpawnOwner*o)
{return o&&o->prepared&&!o->failed?&o->spawn_ops:NULL;}

bool marvel_stage01_newspaper_read_allocation(void*ctx,const MarvelStage01NewspaperMember*m,uint64_t*out)
{
    MarvelStage01NewspaperSpawnOwner*o=ctx;
    if(!o||!m||!m->particle||!out||!m->allocation_generation||member(o,&m->particle->native.obj)!=m||
       !marvel_newspaper_particle_owns_member(&o->particles,m->particle))return false;
    *out=m->allocation_generation;return true;
}
bool marvel_stage01_newspaper_read_remote_role(void*ctx,const MarvelStage01NewspaperMember*m,int32_t*role,bool*despawning)
{
    uint64_t actual;
    if(!role||!despawning||!marvel_stage01_newspaper_read_allocation(ctx,m,&actual)||
       m->particle->native.obj.kind!=OBJ_PARTICLEFX)return false;
    /* Actual GameObject2d getters: RemoteRole=0 and IsDespawning=false.
     * ParticleFX has no override in original Game or ParisEngine. */
    *role=0;*despawning=false;return true;
}
