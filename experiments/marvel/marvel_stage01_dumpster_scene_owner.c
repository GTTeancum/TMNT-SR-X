#include "marvel_stage01_dumpster_scene_owner.h"
#include <string.h>
#include <math.h>
#define KEY "FX\\SpawnDumpster"
#define PROJECT "Particles\\SpawnDumpster"
static bool eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool path(const MarvelStage01DumpsterSceneOwner*o,MarvelAnimationText t){return o&&o->actor_key&&t.data&&t.size==strlen(o->actor_key)&&!memcmp(t.data,o->actor_key,t.size);}
static bool fail(MarvelStage01DumpsterSceneOwner*o){if(o)o->failed=true;return false;}
static void progress(MarvelStage01DumpsterSceneOwner*o,uint32_t n){if(o&&o->progress)*o->progress=n;}
static bool live(const MarvelStage01DumpsterSceneOwner*o)
{
    if(!o||!o->prepared||o->failed||!o->room||o->room->failed||!o->registry||o->registry->room!=o->room||
       !o->common||o->common->room!=o->room||!o->global||!o->global->prepared||
       o->common->source_generation!=o->global->dictionary.source_generation)return false;
    if(o->scope)return o->scope->prepared&&!o->scope->failed&&o->room==&o->scope->proof->room&&
       o->registry==&o->scope->registry&&o->common==o->scope->common;
    return !o->registry->class_proof&&!o->common->class_only&&o->room->scene_id&&o->room->selection.original_story_handoff&&
       o->room->phase>=MARVEL_STAGE01_ROOM_STAGED&&o->room->phase<=MARVEL_STAGE01_ROOM_PUBLISHED;
}
static MarvelStage01DumpsterMember*member(const MarvelStage01DumpsterSceneOwner*o,const SceneObject*b)
{
    if(!o||!b)return NULL;
    for(size_t i=0;i<MARVEL_LOOSE_PARTICLE_POOL_SIZE;++i){MarvelStage01DumpsterMember*m=(MarvelStage01DumpsterMember*)o->members+i;
      if(m->identity&&m->particle&&b==&m->particle->native.obj)return m;}
    return NULL;
}
static bool asset(void*u,MarvelCookedBytes k,MarvelCookedBytes b,uint64_t g)
{MarvelStage01DumpsterSceneOwner*o=u;return o&&!o->failed&&o->owns_asset(o->asset_ctx,k,b,g);}
static bool prepare_id(void*u,MarvelLooseParticlePoolOwner*p,MarvelParticleFXNative*b,size_t i)
{
    MarvelStage01DumpsterSceneOwner*o=u;MarvelCookedGuid constructor_guid;
    if(!live(o)||p!=&o->pool||i>=MARVEL_LOOSE_PARTICLE_POOL_SIZE||b!=p->pool+i||b->source!=&p->actor||
       !b->shell_prepared||b->initialized||!b->native.obj.pooled||o->members[i].identity||
       eq(p->actor.prefix.id,(MarvelCookedGuid){0})||*p->serial==UINT64_MAX||
       !marvel_source_new_guid(o->guid_owner,&constructor_guid))return fail(o);
    /* Original constructor creates transient GUID; serialized loose
     * source Read overwrites it with authored template ID. Each detached
     * body has distinct durable physical allocation, not distinct Guid. */
    o->members[i]=(MarvelStage01DumpsterMember){.particle=b,.guid=p->actor.prefix.id,
      .allocation=++*p->serial,.identity=true,.has_focus=true};
    return true;
}
static bool disposed_time(void*u,MarvelLooseParticlePoolOwner*p,SceneObject*b)
{
    MarvelStage01DumpsterSceneOwner*o=u;MarvelStage01DumpsterMember*m=member(o,b);int64_t t;
    if(!live(o)||p!=&o->pool||!m||!b->disposed||!marvel_source_local_datetime_ticks(NULL,&t)||t<0)return fail(o);
    m->disposed_time=(uint64_t)t;m->disposed_time_valid=true;return true;
}
/* Nonrecursive exact independent physical/source class proof; usable
 * by original dictionary before the actual register commit. */
bool marvel_stage01_actor_particle_pool_class(void*u,const ScenePool*p,uint64_t g)
{
    MarvelStage01DumpsterSceneOwner*o=u;
    if(!live(o)||p!=&o->pool.native_pool||g!=o->pool.pool_generation||!g||p->key!=o->pool.actor_key||
       strcmp(p->key,o->actor_key)||p->count!=MARVEL_LOOSE_PARTICLE_POOL_SIZE||p->objects!=o->pool.members||p->sceneObject!=-1||p->ownsObjects)return false;
    for(size_t i=0;i<MARVEL_LOOSE_PARTICLE_POOL_SIZE;++i){
      const MarvelStage01DumpsterMember*m=o->members+i;const MarvelParticleFXNative*n=o->pool.pool+i;
      if(!m->identity||!m->allocation||!m->disposed_time_valid||m->particle!=n||
         p->objects[i]!=&n->native.obj||!marvel_loose_particle_pool_owns_member(&o->pool,n))return false;
      for(size_t k=0;k<i;++k)if(m->allocation==o->members[k].allocation||m->particle==o->members[k].particle)return false;
    }
    return true;
}
static bool register_pool(void*u,MarvelLooseParticlePoolOwner*o,ScenePool*p,uint64_t g,bool persistent)
{
    MarvelStage01DumpsterSceneOwner*s=u;
    return live(s)&&o==&s->pool&&persistent&&marvel_stage01_actor_particle_pool_class(s,p,g)&&
       marvel_original_global_pool_runtime_register_mode(s->global,p,g,true);
}
static bool owns_pool(void*u,const MarvelLooseParticlePoolOwner*o,const ScenePool*p,uint64_t g,bool persistent)
{
    MarvelStage01DumpsterSceneOwner*s=u;
    return live(s)&&o==&s->pool&&persistent&&marvel_stage01_actor_particle_pool_class(s,p,g)&&marvel_original_global_pool_runtime_owns(s->global,p,g);
}
static bool read_time(void*u,const MarvelLooseParticlePoolOwner*p,const SceneObject*b,uint64_t*t)
{
    MarvelStage01DumpsterSceneOwner*o=u;MarvelStage01DumpsterMember*m=member(o,b);
    if(!live(o)||p!=&o->pool||!t||!m||!b->disposed||!m->disposed_time_valid)return false;*t=m->disposed_time;return true;
}
bool marvel_stage01_dumpster_scene_guid(void*u,MarvelCookedGuid id,bool*out)
{
    MarvelStage01DumpsterSceneOwner*o=u;
    if(!live(o)||!out)return false;*out=false;
    for(size_t i=0;i<MARVEL_LOOSE_PARTICLE_POOL_SIZE;++i){
      const MarvelStage01DumpsterMember*m=o->members+i;
      if(!m->identity){if(m->particle||m->allocation||m->member||m->pending)return false;continue;}
      if(m->particle!=o->pool.pool+i||m->particle->source!=&o->pool.actor||!m->particle->shell_prepared||!m->allocation)return false;
      if(eq(m->guid,id))*out=true;
    }
    return true;
}
static bool detached(const void*u,const SceneObject*b,MarvelCookedGuid id,uint64_t allocation)
{
    const MarvelStage01DumpsterSceneOwner*o=u;MarvelStage01DumpsterMember*m=member(o,b);
    return live(o)&&m&&m->allocation==allocation&&eq(m->guid,id)&&(!m->spawn_visits?eq(id,o->pool.actor.prefix.id):m->spawn_visits==m->unspawn_visits)&&!m->member&&!m->pending&&
       b->disposed&&!b->active&&marvel_loose_particle_pool_owns_member(&o->pool,m->particle);
}
static bool pending(const void*u,const SceneObject*b,MarvelCookedGuid id)
{
    const MarvelStage01DumpsterSceneOwner*o=u;MarvelStage01DumpsterMember*m=member(o,b);
    return live(o)&&m&&m->pending&&!m->member&&eq(m->guid,id)&&marvel_loose_particle_pool_owns_member(&o->pool,m->particle);
}
static bool owns_member(const void*u,const SceneObject*b,MarvelCookedGuid id,MarvelSceneIdentity incarnation)
{
    const MarvelStage01DumpsterSceneOwner*o=u;MarvelStage01DumpsterMember*m=member(o,b);
    return live(o)&&m&&!m->pending&&m->member==incarnation&&eq(m->guid,id)&&b->transient&&
        marvel_loose_particle_pool_owns_member(&o->pool,m->particle);
}
static bool read_scene(const void*u,const SceneObject*b,const Scene**out)
{
    const MarvelStage01DumpsterSceneOwner*o=u;MarvelStage01DumpsterMember*m=member(o,b);
    if(!live(o)||!m||!out)return false;
    const ParticleFX*p=&m->particle->native;
    if(!m->particle->instances_released){
        if(p->systemCount!=1||p->systems[0].scene!=m->source_scene)return false;
    }else if(p->systemCount)return false;
    *out=m->source_scene;return true;
}
static bool set_scene(void*u,SceneObject*b,Scene*s)
{
    MarvelStage01DumpsterSceneOwner*o=u;MarvelStage01DumpsterMember*m=member(o,b);
    if(!live(o)||!m||(s&&s!=o->room->scene))return false;m->source_scene=s;particleFXSetScene(&m->particle->native,s);return true;
}
static bool owns_admitted(void*u,const MarvelLooseParticlePoolOwner*p,const MarvelParticleFXNative*b,const Scene*s)
{
    const MarvelStage01DumpsterSceneOwner*o=u;MarvelStage01DumpsterMember*m=b?member(o,&b->native.obj):NULL;
    return live(o)&&m&&p==&o->pool&&s==o->room->scene&&m->attachment.refreshed&&marvel_stage01_loose_scene_live(&m->attachment);
}
static bool receiver_owns(void*u,const SceneObject*b,MarvelSceneIdentity id,uint64_t alloc)
{
    MarvelStage01DumpsterSceneOwner*o=u;MarvelStage01DumpsterMember*m=member(o,b);
    return live(o)&&m&&m->member==id&&m->allocation==alloc&&m->attachment.refreshed&&marvel_stage01_loose_scene_live(&m->attachment);
}
static bool receiver_focus(void*u,const SceneObject*b,bool*out)
{MarvelStage01DumpsterSceneOwner*o=u;MarvelStage01DumpsterMember*m=member(o,b);if(!out||!m||!receiver_owns(o,b,m->member,m->allocation))return false;*out=m->has_focus;return true;}
static bool receiver_process(void*u,SceneObject*b,SceneObject*sender,int32_t id,const void*payload)
{
    (void)sender;(void)payload;MarvelStage01DumpsterSceneOwner*o=u;MarvelStage01DumpsterMember*m=member(o,b);
    /* Source inherited ParticleFX RemoteRole=0, IsDespawning=false;
     * original GameObject2d.ProcessMessage18 has no action for role0. */
    return id==18&&m&&m->linked18&&b->kind==OBJ_PARTICLEFX&&!b->disposed&&receiver_owns(o,b,m->member,m->allocation);
}
static bool link18(MarvelStage01DumpsterSceneOwner*o,MarvelStage01DumpsterMember*m)
{
    SceneObject*b=&m->particle->native.obj;
    if(m->linked18||b->disposed||!m->has_focus||!receiver_owns(o,b,m->member,m->allocation))return false;
    m->receiver=(MarvelProductExternalReceiver){.ctx=o,.body=b,.member=m->member,.allocation=m->allocation,.room_generation=o->room->room_generation,
       .owns=receiver_owns,.has_focus=receiver_focus,.process=receiver_process};
    m->linked18=marvel_stage01_product_common_link_external(o->common,&m->receiver,18);
    return m->linked18;
}
static bool source_ordinal(const MarvelStage01DumpsterSceneOwner*o,const MarvelStage01TypedActor*a,size_t*out)
{
    if(!live(o)||!a||!out||a->type!=(o->cube_sparks?MARVEL_COOKED_STAGE_CUBE_BREAKABLE:MARVEL_COOKED_STAGE_BREAKABLE))return false;
    const MarvelStage01TypedCatalog*c=o->room->plan->catalog;
    for(size_t i=0;i<c->object_count;++i)if(a==c->objects+i){if(o->cube_sparks?i==357:(i==188||i==240||i==242||i==260)){*out=i;return true;}return false;}
    return false;
}
static bool owns_subject(void*u,const MarvelOriginalActorSpawnSubject*s,const Animator*a,const AnimSet*origin)
{
    MarvelStage01DumpsterSceneOwner*o=u;size_t ordinal;
    if(!live(o)||!s||s->scope!=o->scope||s->room!=o->room||s->registry!=o->registry||s->common!=o->common||!source_ordinal(o,s->source,&ordinal)||!s->creator||s->creator->kind!=OBJ_BREAKABLE||
       !s->animated||a!=s->animated->animator||!origin||a->set!=origin)return false;
    MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_actor(&o->common->common,(Character*)s->creator);
    return e&&e->common&&e->common->animated.object==s->creator&&&e->common->animated==s->animated&&e->allocation_generation==s->allocation&&
       e->eager&&e->eager->source==s->source&&
       e->source_generation==s->native_source_generation&&e->source_generation==o->room->room_generation&&
       s->source_generation==o->common->source_generation&&
       s->source_generation==o->global->dictionary.source_generation;
}
static bool prepared_resources(MarvelStage01DumpsterSceneOwner*o)
{
    MarvelLooseParticlePoolOwner*p=&o->pool;
    if(o->cube_sparks)progress(o,2002);
    if(!p->prepared||p->failed||!p->project.exact_decoded||!p->project_ops.owns_source(p->project_ops.ctx,&p->project))return false;
    /* Source read-only actual retained material lookup for every accepted
     * original project pattern, including disabled. Do NOT run actual
     * ParticleSystem.Init/LoadAnimations or construct pool prematurely. */
    for(size_t i=0;i<(size_t)p->project.project.particlePatternCount;++i){
      MarvelCookedBytes k=p->project.pattern_source[i].animation_path;
      if(!k.size)continue;
      MarvelParticleNativeResource r;
      if(o->cube_sparks)progress(o,2100+(uint32_t)i*2);
      if(!p->project_ops.load_original_animator(p->project_ops.ctx,&p->project,i,k,&r))return false;
      if(o->cube_sparks)progress(o,2101+(uint32_t)i*2);
      if(!p->project_ops.owns_animator(p->project_ops.ctx,&p->project,i,k,&r))return false;
    }
    return true;
}
static bool qualify(void*u,const MarvelOriginalActorSpawnSubject*s,MarvelAnimationText key)
{
    MarvelStage01DumpsterSceneOwner*o=u;size_t ordinal;
    if(o&&o->cube_sparks)progress(o,2001);
    bool ok=live(o)&&s&&s->scope==o->scope&&s->room==o->room&&s->registry==o->registry&&s->common==o->common&&source_ordinal(o,s->source,&ordinal)&&path(o,key)&&
       prepared_resources(o)&&(!o->pool.registered||marvel_loose_particle_pool_owns(&o->pool));
    if(ok&&o->cube_sparks)progress(o,2003);
    return ok;
}
static bool same_request(MarvelStage01DumpsterSceneOwner*o,const MarvelOriginalActorSpawnRequest*r,size_t*ord)
{
    const MarvelStage01SourceRegistryRow*v=NULL;
    if(!live(o)||!r||!r->creator||r->creator->kind!=OBJ_BREAKABLE)return false;
    const MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_actor(&o->common->common,(Character*)r->creator);
    return e&&e->eager&&e->eager->source==r->source&&e->allocation_generation==r->creator_allocation&&
       e->source_generation==r->creator_native_source_generation&&e->source_generation==o->room->room_generation&&
       e->common&&r->animator==e->common->animated.animator&&
       r->scene==o->room->scene&&path(o,r->path)&&source_ordinal(o,r->source,ord)&&
       r->source_generation==o->pool.generation&&r->source_generation==o->common->source_generation&&
       marvel_stage01_source_registry_find_body(o->registry,r->creator,&v)&&v&&v->source==r->source&&v->member_id==r->creator_member&&
       r->linked==o->cube_sparks&&!r->animation.size&&!r->send_network&&!r->reliable&&r->persistent&&r->player_partition==-1&&
       r->requested_anchor.size==(o->cube_sparks?6u:5u)&&!memcmp(r->requested_anchor.data,o->cube_sparks?"Sparks":"Spawn",r->requested_anchor.size)&&r->flip_setting==MARVEL_SPAWN_PARENT&&
       r->animator&&r->origin==r->animator->set&&r->current_frame==animatorFrame(r->animator)&&
       isfinite(r->position.x)&&isfinite(r->position.y)&&isfinite(r->position.z);
}
static bool spawn_locked(MarvelStage01DumpsterSceneOwner*o,const MarvelOriginalActorSpawnRequest*r,SceneObject**out)
{
    size_t ord;if(!out||!same_request(o,r,&ord))return fail(o);progress(o,10);
    for(size_t i=0;i<MARVEL_LOOSE_PARTICLE_POOL_SIZE;++i)if(o->members[i].lifecycle&&o->members[i].source_ordinal==ord)return fail(o);
    if(!o->pool.registered){
      if(!marvel_stage01_product_common_pool_begin(o->common,true,&o->add_scope))return fail(o);progress(o,11);
      bool added=marvel_loose_particle_pool_add(&o->pool,(MarvelCookedBytes){(const uint8_t*)r->path.data,r->path.size},5,true);
      bool restored=marvel_stage01_product_common_pool_end(o->common,&o->add_scope);
      if(!added||!restored)return fail(o);
    }
    progress(o,12);MarvelParticleFXNative*p=marvel_loose_particle_pool_pick_disposed(&o->pool);
    MarvelStage01DumpsterMember*m=p?member(o,&p->native.obj):NULL;
    if(!m||m->lifecycle||m->member||m->pending||m->attachment.registry)return fail(o);
    SceneObject*b=&p->native.obj;
    m->attach_body=(MarvelStage01LooseSceneBody){o,b,&m->guid,&m->member,&m->pending,m->allocation,detached,pending,owns_member,set_scene,read_scene};
    progress(o,13);
    if(!marvel_stage01_loose_scene_attach(&m->attachment,o->registry,o->guid_owner,&m->attach_body))return fail(o);
    if(m->attachment.rebased_active_collision){++o->collisions;++o->total_collisions;}
    progress(o,14);b->disposed=false;b->initialPos=r->position;b->startActive=true;m->creator=NULL;m->creator_member=0;m->source_ordinal=ord;
    if(!marvel_stage01_loose_scene_refresh(&m->attachment))return fail(o);
    progress(o,15);m->has_focus=true;
    if(!link18(o,m)||!marvel_loose_particle_pool_reset_admitted(&o->pool,p,r->scene,r->position))return fail(o);
    progress(o,16);
    /* Actual ParticleFX inherited source PostReset and Load empty;
     * source JustSpawned computes exact default empty VisibilityZone. */
    if(!marvel_stage01_product_common_default_visibility(o->common,&m->receiver,o->camera_owner,
          o->visible_rect,&m->audible))return fail(o);
    m->visible_proved=true;m->lifecycle=true;*out=b;return true;
}
static bool spawn(void*u,const MarvelOriginalActorSpawnRequest*r,SceneObject**out)
{
    MarvelStage01DumpsterSceneOwner*o=u;
    if(!live(o)||!marvel_original_global_pool_runtime_begin(o->global))return fail(o);
    bool ok=spawn_locked(o,r,out),end=marvel_original_global_pool_runtime_end(o->global);return (ok&&end)||fail(o);
}
static bool spawned(void*u,const MarvelOriginalActorSpawnRequest*r,const SceneObject*b)
{
    MarvelStage01DumpsterSceneOwner*o=u;MarvelStage01DumpsterMember*m=member(o,b);size_t ord;
    return m&&m->lifecycle&&m->visible_proved&&!b->disposed&&same_request(o,r,&ord)&&ord==m->source_ordinal&&
        marvel_stage01_loose_scene_live(&m->attachment);
}
static bool set_creator(void*u,const MarvelOriginalActorSpawnRequest*r,SceneObject*b)
{
    MarvelStage01DumpsterSceneOwner*o=u;MarvelStage01DumpsterMember*m=member(o,b);
    if(!spawned(o,r,b)||m->creator_set)return fail(o);m->creator=r->creator;m->creator_member=r->creator_member;m->creator_set=true;return true;
}
static bool flip(void*u,SceneObject*b,bool value)
{
    MarvelStage01DumpsterSceneOwner*o=u;MarvelStage01DumpsterMember*m=member(o,b);
    if(!m||!m->lifecycle||!m->creator_set||m->flip_set||b->disposed)return fail(o);
    particleFXSetFlipped(&m->particle->native,value);m->flip_set=true;return true;
}
bool marvel_stage01_actor_particle_child(void*u,const MarvelParticleFXNative*p,MarvelSceneIdentity id,uint64_t allocation)
{
    MarvelStage01DumpsterSceneOwner*o=u;MarvelStage01DumpsterMember*m=p?member(o,&p->native.obj):NULL;
    return m&&m->particle==p&&receiver_owns(o,&p->native.obj,id,allocation);
}
static bool set_link_type(void*u,SceneObject*b,int type)
{
    MarvelStage01DumpsterSceneOwner*o=u;MarvelStage01DumpsterMember*m=member(o,b);
    if(!live(o)||!o->cube_sparks||!m||!m->creator_set||m->link_type_set||type!=0||b->disposed)return fail(o);
    m->particle->native.linkType=type;m->link_type_set=true;return true;
}
static bool set_link_offset(void*u,SceneObject*b,Vec3 offset)
{
    MarvelStage01DumpsterSceneOwner*o=u;MarvelStage01DumpsterMember*m=member(o,b);
    if(!live(o)||!o->cube_sparks||!m||!m->link_type_set||m->link_offset_set||!isfinite(offset.x)||!isfinite(offset.y)||!isfinite(offset.z))return fail(o);
    m->particle->native.linkAttachmentOffset=offset;m->link_offset_set=true;return true;
}
static bool set_link(void*u,SceneObject*b,SceneObject*parent)
{
    MarvelStage01DumpsterSceneOwner*o=u;MarvelStage01DumpsterMember*m=member(o,b);Vec3 previous;
    if(!live(o)||!o->cube_sparks||!o->child_links||!m||!m->link_offset_set||m->source_linked||parent!=m->creator||parent->kind!=OBJ_BREAKABLE)return fail(o);
    MarvelStage01CommonRuntimeActor*a=marvel_stage01_common_runtime_actor(&o->common->common,(Character*)parent);
    if(!a||!a->eager||a->eager->source!=o->room->plan->catalog->objects+357||
       !marvel_particle_child_link_set(o->child_links,a,m->particle,m->member,m->allocation,m->particle->native.linkType,
         m->particle->native.linkAttachmentOffset,&previous))return fail(o);
    m->source_linked=true;return true;
}
static bool on_spawned(void*u,const MarvelOriginalActorSpawnRequest*r,SceneObject*b)
{
    MarvelStage01DumpsterSceneOwner*o=u;MarvelStage01DumpsterMember*m=member(o,b);
    if(!spawned(o,r,b)||!m->creator_set||m->creator!=r->creator||!m->flip_set||b->flipped!=r->flipped||m->complete||m->source_linked!=o->cube_sparks)return fail(o);
    /* Exact GameObject2d.OnSpawnedObject inherited empty by Breakable. */
    m->complete=true;++m->spawn_visits;++o->delivered;++o->total_delivered;progress(o,20u+(uint32_t)o->delivered);return true;
}
static bool prepare(MarvelStage01DumpsterSceneOwner*o,MarvelStage01ClassLocalScope*s,MarvelStage01RoomOwner*r,
    MarvelStage01SourceRegistry*reg,MarvelStage01ProductCommonOwner*common,void*camera,bool(*visible)(void*,const Scene*,Rect,bool*),
    MarvelOriginalGlobalPoolRuntime*g,MarvelSourceNewGuidOwner*guid,MarvelParticleRuntimeOwner*particles,MarvelRetainedAnimOwner*extra,
    MarvelParticleChildLinks*child_links,bool cube,MarvelCookedBytes actor,MarvelCookedBytes project,uint64_t*serial,
    void*assets,bool(*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t))
{
    if(!o||o->prepared||!r||!reg||reg->room!=r||!common||common->room!=r||!camera||!visible||!g||!g->prepared||!guid||!particles||!serial||!assets||!owns_asset||
       g->particle!=particles||g->dictionary.source_generation!=common->source_generation||
       (cube&&(!extra||!child_links||!child_links->prepared)))return false;
    if(s){if(!s->prepared||s->failed||r!=&s->proof->room||reg!=&s->registry||common!=s->common)return false;}
    else if(reg->class_proof||common->class_only||r->phase!=MARVEL_STAGE01_ROOM_STAGED||!r->scene_id||!r->selection.original_story_handoff)return false;
    o->scope=s;o->room=r;o->registry=reg;o->common=common;o->camera_owner=camera;o->visible_rect=visible;
    o->global=g;o->guid_owner=guid;o->asset_ctx=assets;o->owns_asset=owns_asset;o->cube_sparks=cube;o->child_links=child_links;
    o->actor_key=cube?"FX\\CosmicCubeSparks":KEY;o->project_key=cube?"Particles\\CosmicCubeSparks":PROJECT;
    o->pool_ops=(MarvelLooseParticlePoolSourceOps){o,asset,prepare_id,disposed_time,register_pool,owns_pool,read_time,owns_admitted};
    if(!marvel_loose_particle_pool_prepare(&o->pool,particles,cube?extra:NULL,&o->pool_ops,
       (MarvelCookedBytes){(const uint8_t*)o->actor_key,strlen(o->actor_key)},actor,
       (MarvelCookedBytes){(const uint8_t*)o->project_key,strlen(o->project_key)},project,common->source_generation,serial))return fail(o);
    o->spawn_ops=(MarvelOriginalActorSpawnOps){.ctx=o,.owns_subject=owns_subject,.qualify_source_pool=qualify,.spawn_actual=spawn,
       .owns_spawned=spawned,.set_creator=set_creator,.set_flip=flip,.on_spawned=on_spawned,
       .set_link_type=cube?set_link_type:NULL,.set_link_offset=cube?set_link_offset:NULL,.set_link=cube?set_link:NULL};
    o->reset_pass=1;o->prepared=true;return live(o)||fail(o);
}
bool marvel_stage01_actor_particle_scene_prepare(MarvelStage01DumpsterSceneOwner*o,MarvelStage01ClassLocalScope*s,
    MarvelOriginalGlobalPoolRuntime*g,MarvelSourceNewGuidOwner*guid,MarvelParticleRuntimeOwner*p,MarvelRetainedAnimOwner*extra,
    MarvelParticleChildLinks*links,bool cube,MarvelCookedBytes actor,MarvelCookedBytes project,uint64_t*serial,void*assets,
    bool(*owns)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t))
{return s&&prepare(o,s,&s->proof->room,&s->registry,s->common,s,marvel_stage01_class_local_scope_visible_rect,g,guid,p,extra,links,cube,actor,project,serial,assets,owns);}
bool marvel_stage01_actor_particle_scene_prepare_product(MarvelStage01DumpsterSceneOwner*o,MarvelStage01RoomOwner*r,
    MarvelStage01SourceRegistry*reg,MarvelStage01ProductCommonOwner*common,void*camera,bool(*visible)(void*,const Scene*,Rect,bool*),
    MarvelOriginalGlobalPoolRuntime*g,MarvelSourceNewGuidOwner*guid,MarvelParticleRuntimeOwner*p,MarvelRetainedAnimOwner*extra,
    MarvelParticleChildLinks*links,bool cube,MarvelCookedBytes actor,MarvelCookedBytes project,uint64_t*serial,void*assets,
    bool(*owns)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t))
{return prepare(o,NULL,r,reg,common,camera,visible,g,guid,p,extra,links,cube,actor,project,serial,assets,owns);}
bool marvel_stage01_dumpster_scene_prepare(MarvelStage01DumpsterSceneOwner*o,MarvelStage01ClassLocalScope*s,
    MarvelOriginalGlobalPoolRuntime*g,MarvelSourceNewGuidOwner*guid,MarvelParticleRuntimeOwner*particles,
    MarvelCookedBytes actor,MarvelCookedBytes project,uint64_t*serial,void*assets,bool(*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t))
{
    return marvel_stage01_actor_particle_scene_prepare(o,s,g,guid,particles,NULL,NULL,false,actor,project,serial,assets,owns_asset)&&
       (marvel_original_global_pool_runtime_attach_loose_particles(g,o,marvel_stage01_actor_particle_pool_class,marvel_stage01_dumpster_scene_guid)||fail(o));
}
bool marvel_stage01_dumpster_animation_can(void*u,const MarvelStage01CommonRuntimeActor*a,const Animator*n,const AnimSet*s,uint32_t k,int32_t t,const char*msg)
{
    MarvelStage01DumpsterSceneOwner*o=u;MarvelOriginalActorSpawnSubject subject;
    if(o&&o->cube_sparks)progress(o,2000);
    if(!live(o)){if(o&&o->cube_sparks)progress(o,2006);return false;}
    if(!(o->scope?marvel_original_actor_spawn_character_subject_observed(o->scope,a,&subject,o->cube_sparks?o->progress:NULL):
        marvel_original_actor_spawn_character_subject_product(o->room,o->registry,o->common,a,&subject)))return false;
    if(o->cube_sparks)progress(o,2004);
    bool ok=marvel_original_actor_spawn_qualify(&o->spawn_ops,&subject,n,s,k,t,msg);
    if(ok&&o->cube_sparks)progress(o,2005);return ok;
}
bool marvel_stage01_dumpster_animation_deliver(void*u,MarvelStage01CommonRuntimeActor*a,const Animator*n,const AnimSet*s,uint32_t k,int32_t t,const char*msg)
{
    MarvelStage01DumpsterSceneOwner*o=u;MarvelOriginalActorSpawnSubject subject;SceneObject*b=NULL;
    return (live(o)&&(o->scope?marvel_original_actor_spawn_character_subject(o->scope,a,&subject):
        marvel_original_actor_spawn_character_subject_product(o->room,o->registry,o->common,a,&subject))&&
        marvel_original_actor_spawn_deliver(&o->spawn_ops,&subject,n,s,k,t,msg,&b)&&b)||fail(o);
}
bool marvel_stage01_dumpster_scene_verify(const MarvelStage01DumpsterSceneOwner*o,size_t*members,size_t*links)
{
    if(!live(o)||o->cube_sparks||!members||!links||o->delivered!=4||(o->reset_pass==1&&o->collisions!=3)||!marvel_loose_particle_pool_owns(&o->pool))return false;
    size_t count=0,linked=0,original=0,detached=0,rebased=0;
    bool seen[4]={0};const size_t ords[]={188,240,242,260};
    for(size_t i=0;i<MARVEL_LOOSE_PARTICLE_POOL_SIZE;++i){
      const MarvelStage01DumpsterMember*m=o->members+i;const SceneObject*b=&m->particle->native.obj;
      if(!m->identity||!m->allocation||!m->disposed_time_valid||!marvel_loose_particle_pool_owns_member(&o->pool,m->particle))return false;
      if(!m->complete){if(!b->disposed||b->active||m->member||m->pending||m->lifecycle||m->source_scene||m->spawn_visits!=m->unspawn_visits||(!m->spawn_visits&&!eq(m->guid,o->pool.actor.prefix.id)))return false;++detached;continue;}
      size_t j=0;while(j<4&&ords[j]!=m->source_ordinal)++j;if(j==4||seen[j])return false;seen[j]=true;
      const MarvelStage01SourceRegistryRow*v=NULL;MarvelLooseParticleFrameObservation frame;
      if(!m->linked18||!m->visible_proved||!m->creator_set||!m->flip_set||!m->creator||!m->creator_member||
         !m->attachment.refreshed||!marvel_stage01_loose_scene_live(&m->attachment)||
         !marvel_stage01_source_registry_find_body(o->registry,m->creator,&v)||!v||v->member_id!=m->creator_member||
         v->source!=o->room->plan->catalog->objects+m->source_ordinal||
         !marvel_loose_particle_pool_frame_read(&o->pool,m->particle,o->room->scene,&frame)||
         !frame.pending_start||frame.source_fault||frame.emitters||frame.particles||!frame.active)return false;
      if(eq(m->guid,o->pool.actor.prefix.id))++original;
      if(m->attachment.rebased_active_collision)++rebased;
      if(m->spawn_visits!=m->unspawn_visits+1)return false;
      ++count;
      for(size_t k=0;k<o->common->link_count;++k){const MarvelProductCommonLink*l=o->common->links+k;
        if(l->message==18&&!l->actor&&l->external.body==b&&l->external.ctx==o&&l->external.member==m->member&&l->external.allocation==m->allocation)++linked;}
    }
    if(count!=4||linked!=4||rebased!=o->collisions||detached!=1||(o->reset_pass==1&&original!=1)||original>1)return false;
    *members=count;*links=linked;return true;
}

bool marvel_stage01_actor_particle_read_allocation(const MarvelStage01DumpsterSceneOwner*o,const SceneObject*b,uint64_t*out,bool*found)
{
    if(!live(o)||!b||!out||!found)return false;
    MarvelStage01DumpsterMember*m=member(o,b);if(!m)return true;
    if(*found||!m->identity||!m->allocation||!m->particle||!marvel_loose_particle_pool_owns_member(&o->pool,m->particle))return false;
    *found=true;*out=m->allocation;return true;
}
bool marvel_stage01_actor_particle_read_body(const MarvelStage01DumpsterSceneOwner*o,const SceneObject*b,const MarvelParticleFXNative**out)
{
    if(!live(o)||!b||!out)return false;
    MarvelStage01DumpsterMember*m=member(o,b);
    if(!m||!m->complete||!m->member||!marvel_stage01_loose_scene_live(&m->attachment)||!marvel_loose_particle_pool_owns_member(&o->pool,m->particle))return false;
    *out=m->particle;return true;
}

bool marvel_stage01_dumpster_scene_rebind_current(MarvelStage01DumpsterSceneOwner*o,const MarvelStage01SourceRegistryRow*v)
{
    MarvelStage01DumpsterMember*m=v?member(o,v->body):NULL;
    return live(o)&&m&&v->external_owner==o&&v->member_id==m->member&&eq(v->id,m->guid)&&m->complete&&
       marvel_stage01_loose_scene_rebind_current(&m->attachment);
}
bool marvel_stage01_dumpster_scene_unspawn(MarvelStage01DumpsterSceneOwner*o,SceneObject*b)
{
    MarvelStage01DumpsterMember*m=member(o,b);
    if(!live(o)||!m||!m->complete||!m->member||m->pending||!m->linked18||m->source_linked||
       b->disposed||m->spawn_visits!=m->unspawn_visits+1||!marvel_stage01_loose_scene_live(&m->attachment)||
       !marvel_original_global_pool_runtime_begin(o->global))return fail(o);
    Scene*s=o->room->scene;const MarvelSceneIdentity id=m->member;int64_t ticks;SceneObject*again=NULL;
    /* Actual GameObject2d.Unspawn: Active setter first (invalidation),
       virtual ParticleFX.Disposed setter, base Scene null again, then
       original layer removes the non-saveable physical occurrence. */
    sceneInvalidate(s,b);b->active=false;b->disposed=true;
    bool ok=marvel_stage01_product_common_unlink_external(o->common,&m->receiver)&&
       marvel_stage01_source_registry_unregister_external(o->registry,m->guid,b,id)&&set_scene(o,b,NULL);
    if(ok){m->creator=NULL;m->creator_member=0;m->creator_set=false;
      ok=marvel_source_local_datetime_ticks(NULL,&ticks)&&ticks>=0;}
    if(ok){m->disposed_time=(uint64_t)ticks;m->disposed_time_valid=true;
      ok=marvel_particle_fx_native_dispose_instances(m->particle)&&set_scene(o,b,NULL);}
    if(ok){sceneRemoveObject(s,b);
      ok=b->index==-1&&!b->active&&b->disposed&&!marvel_scene_identity_resolve(&o->room->identities,id,&again);}
    if(ok){
        m->member=0;m->pending=false;m->lifecycle=false;m->complete=false;m->linked18=false;m->visible_proved=false;m->flip_set=false;
        m->link_type_set=m->link_offset_set=false;m->audible=false;m->source_ordinal=SIZE_MAX;
        memset(&m->attachment,0,sizeof m->attachment);memset(&m->attach_body,0,sizeof m->attach_body);memset(&m->receiver,0,sizeof m->receiver);
        ++m->unspawn_visits;++o->unspawn_visits;
    }
    bool ended=marvel_original_global_pool_runtime_end(o->global);
    return (ok&&ended&&marvel_loose_particle_pool_owns_member(&o->pool,m->particle))||fail(o);
}
bool marvel_stage01_dumpster_scene_begin_repeat(MarvelStage01DumpsterSceneOwner*o)
{
    if(!live(o)||o->cube_sparks||o->reset_pass!=1||o->delivered!=4||o->unspawn_visits!=4||
       !marvel_loose_particle_pool_owns(&o->pool))return false;
    for(size_t i=0;i<MARVEL_LOOSE_PARTICLE_POOL_SIZE;++i){
        const MarvelStage01DumpsterMember*m=o->members+i;
        if(!m->identity||m->member||m->pending||m->lifecycle||m->complete||m->source_scene||
           m->spawn_visits!=m->unspawn_visits||!m->particle->instances_released)return false;
    }
    o->delivered=o->collisions=0;o->reset_pass=2;return true;
}
