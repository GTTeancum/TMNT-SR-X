#include "marvel_stage01_actor_particle_sources.h"
static bool owns_child(void*u,const MarvelParticleFXNative*p,MarvelSceneIdentity m,uint64_t a)
{
    MarvelStage01ActorParticleSources*o=u;
    return o&&o->prepared&&marvel_stage01_actor_particle_child(o->cube,p,m,a);
}
static bool pool_class(void*u,const ScenePool*p,uint64_t g)
{
    MarvelStage01ActorParticleSources*o=u;
    return o&&o->prepared&&
       ((p==&o->dumpster->pool.native_pool&&marvel_stage01_actor_particle_pool_class(o->dumpster,p,g))||
        (p==&o->cube->pool.native_pool&&marvel_stage01_actor_particle_pool_class(o->cube,p,g))||
        (o->ordinary&&p==&o->ordinary->pool.native_pool&&o->ordinary_pool_class&&o->ordinary_pool_class(o->ordinary,p,g)));
}
bool marvel_stage01_actor_particle_sources_guid(void*u,MarvelCookedGuid id,bool*out)
{
    MarvelStage01ActorParticleSources*o=u;bool first=false,second=false,ordinary=false;
    if(!o||!o->prepared||!out||!marvel_stage01_dumpster_scene_guid(o->dumpster,id,&first)||!marvel_stage01_dumpster_scene_guid(o->cube,id,&second))return false;
    if(o->ordinary&&(!o->ordinary_guid_exists||!o->ordinary_guid_exists(o->ordinary,id,&ordinary)))return false;
    *out=first||second||ordinary;return true;
}
bool marvel_stage01_actor_particle_sources_attach_ordinary(MarvelStage01ActorParticleSources*o,MarvelStage01OrdinaryFXSceneOwner*fx,
    bool(*pool)(void*,const ScenePool*,uint64_t),bool(*guid)(void*,MarvelCookedGuid,bool*))
{
    if(!o||!o->prepared||!o->dumpster||!o->cube||o->ordinary||!fx||!fx->prepared||fx->failed||
       !fx->scope||fx->scope!=o->dumpster->scope||fx->scope!=o->cube->scope||
       fx->global!=o->dumpster->global||fx->global!=o->cube->global||
       fx->guid_owner!=o->dumpster->guid_owner||!fx->pool.prepared||fx->pool.failed||fx->pool.registered||fx->delivered||
       pool!=marvel_stage01_ordinary_fx_pool_class||guid!=marvel_stage01_ordinary_fx_guid_exists)return false;
    /* Existing same authoritative global dictionary callback multiplexes
       this actual source class. No new global registration before actual
       authored frame3 CubePickupSparks Spawn. */
    o->ordinary=fx;o->ordinary_pool_class=pool;o->ordinary_guid_exists=guid;return true;
}
bool marvel_stage01_actor_particle_sources_prepare(MarvelStage01ActorParticleSources*o,MarvelStage01DumpsterSceneOwner*d,MarvelStage01DumpsterSceneOwner*c,
    MarvelStage01ClassLocalScope*s,MarvelOriginalGlobalPoolRuntime*g,MarvelSourceNewGuidOwner*guid,MarvelParticleRuntimeOwner*p,MarvelRetainedAnimOwner*extra,
    MarvelCookedBytes da,MarvelCookedBytes dp,MarvelCookedBytes ca,MarvelCookedBytes cp,uint64_t*serial,void*assets,
    bool(*owns)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t))
{
    if(!o||o->prepared||!d||!c||!s||!s->prepared||!extra||!extra->accepted_manifest||
       !marvel_particle_child_links_prepare(&o->links,&s->common->common,&s->registry,o->link_rows,MARVEL_LOOSE_PARTICLE_POOL_SIZE,o,owns_child)||
       !marvel_stage01_actor_particle_scene_prepare(d,s,g,guid,p,NULL,NULL,false,da,dp,serial,assets,owns)||
       !marvel_stage01_actor_particle_scene_prepare(c,s,g,guid,p,extra,&o->links,true,ca,cp,serial,assets,owns))return false;
    o->dumpster=d;o->cube=c;o->prepared=true;
    return marvel_original_global_pool_runtime_attach_loose_particles(g,o,pool_class,marvel_stage01_actor_particle_sources_guid);
}
static MarvelStage01DumpsterSceneOwner*route(MarvelStage01ActorParticleSources*o,const MarvelStage01CommonRuntimeActor*a)
{
    if(!o||!o->prepared||!a||!a->eager||!a->eager->source)return NULL;
    switch(a->eager->source->type){
    case MARVEL_COOKED_STAGE_BREAKABLE:return o->dumpster;
    case MARVEL_COOKED_STAGE_CUBE_BREAKABLE:return o->cube;
    default:return NULL;}
}
bool marvel_stage01_actor_particle_sources_can(void*u,const MarvelStage01CommonRuntimeActor*a,const Animator*n,const AnimSet*s,uint32_t k,int32_t t,const char*m)
{MarvelStage01DumpsterSceneOwner*o=route(u,a);return o&&marvel_stage01_dumpster_animation_can(o,a,n,s,k,t,m);}
bool marvel_stage01_actor_particle_sources_deliver(void*u,MarvelStage01CommonRuntimeActor*a,const Animator*n,const AnimSet*s,uint32_t k,int32_t t,const char*m)
{MarvelStage01DumpsterSceneOwner*o=route(u,a);return o&&marvel_stage01_dumpster_animation_deliver(o,a,n,s,k,t,m);}
bool marvel_stage01_actor_particle_sources_verify_initial(const MarvelStage01ActorParticleSources*o,size_t*members,size_t*links)
{
    /* Actual hidden CubeBreakable entry is frame0; source Spark effect
     * resides frame4. Its genuine typed project/resource/link owner must
     * be ready but source pool is not allocated prematurely. */
    return o&&o->prepared&&o->cube&&o->cube->prepared&&!o->cube->failed&&o->cube->pool.prepared&&!o->cube->pool.failed&&
       !o->cube->pool.registered&&!o->cube->delivered&&!o->links.count&&
       (!o->ordinary||(o->ordinary->prepared&&!o->ordinary->failed&&o->ordinary->pool.prepared&&!o->ordinary->pool.failed&&!o->ordinary->pool.registered&&!o->ordinary->delivered))&&
       marvel_stage01_dumpster_scene_verify(o->dumpster,members,links);
}

bool marvel_stage01_actor_particle_sources_prepare_product(MarvelStage01ActorParticleSources*o,MarvelStage01DumpsterSceneOwner*d,MarvelStage01DumpsterSceneOwner*c,
    MarvelStage01RoomOwner*r,MarvelStage01SourceRegistry*reg,MarvelStage01ProductCommonOwner*common,void*camera,bool(*visible)(void*,const Scene*,Rect,bool*),
    MarvelOriginalGlobalPoolRuntime*g,MarvelSourceNewGuidOwner*guid,MarvelParticleRuntimeOwner*p,MarvelRetainedAnimOwner*extra,
    MarvelCookedBytes da,MarvelCookedBytes dp,MarvelCookedBytes ca,MarvelCookedBytes cp,uint64_t*serial,void*assets,
    bool(*owns)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t))
{
    if(!o||o->prepared||!d||!c||!r||!reg||!common||!extra||!extra->accepted_manifest||
       !marvel_particle_child_links_prepare(&o->links,&common->common,reg,o->link_rows,MARVEL_LOOSE_PARTICLE_POOL_SIZE,o,owns_child)||
       !marvel_stage01_actor_particle_scene_prepare_product(d,r,reg,common,camera,visible,g,guid,p,NULL,NULL,false,da,dp,serial,assets,owns)||
       !marvel_stage01_actor_particle_scene_prepare_product(c,r,reg,common,camera,visible,g,guid,p,extra,&o->links,true,ca,cp,serial,assets,owns))return false;
    o->dumpster=d;o->cube=c;o->prepared=true;return marvel_original_global_pool_runtime_attach_loose_particles(g,o,pool_class,marvel_stage01_actor_particle_sources_guid);
}
bool marvel_stage01_actor_particle_sources_allocation(void*u,const SceneObject*b,uint64_t*out,bool*found)
{
    MarvelStage01ActorParticleSources*o=u;
    if(!o||!o->prepared||!out||!found||!marvel_stage01_actor_particle_read_allocation(o->dumpster,b,out,found)||
        !marvel_stage01_actor_particle_read_allocation(o->cube,b,out,found))return false;
    if(o->ordinary){
        for(size_t i=0;i<MARVEL_LOOSE_FX_POOL_SIZE;++i){
            const MarvelStage01OrdinaryFXMember*m=o->ordinary->members+i;
            if(!m->fx||&m->fx->native.obj!=b)continue;
            if(*found||!m->identity||!m->allocation||!marvel_loose_fx_pool_owns_member(&o->ordinary->pool,m->fx))return false;
            *found=true;*out=m->allocation;break;
        }
    }
    return true;
}
bool marvel_stage01_actor_particle_sources_read_body(void*u,const SceneObject*b,const MarvelParticleFXNative**out)
{
    MarvelStage01ActorParticleSources*o=u;if(!o||!o->prepared||!out)return false;
    const MarvelParticleFXNative *p=NULL,*q=NULL;
    bool a=marvel_stage01_actor_particle_read_body(o->dumpster,b,&p),c=marvel_stage01_actor_particle_read_body(o->cube,b,&q);
    if(a==c)return false;*out=a?p:q;return true;
}
