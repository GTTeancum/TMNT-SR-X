#include "marvel_product_character_worker_service.h"
#include "marvel_product_source_singletons.h"
#include <limits.h>
#include <stdlib.h>
#include <string.h>
static bool same_guid(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool live(MarvelProductCharacterWorkerService*s)
{return s&&s->prepared&&s->external&&s->runtime.prepared&&!s->runtime.failed&&s->runtime.session==&s->session&&s->runtime.common==&s->common&&s->runtime.pools&&s->precontext.common==&s->common;}
static const MarvelProductCommonHooks*external(MarvelProductCharacterWorkerService*s){return live(s)?s->external->lifecycle:NULL;}
static bool read_flags(void*u,MarvelProductEngineFlags*f)
{
 MarvelProductCharacterWorkerService*s=u;
 if(!live(s))return false;
 if(!s->common.prepared||s->common.pre_context)return marvel_product_common_precontext_read_flags(&s->precontext,f);
 const MarvelProductCommonHooks*h=external(s);
 /* Postboot owns current source Context/Loading separately, but original
  * volatile UseGlobalContentManager remains this very same field. */
 return h&&h->read_engine_flags&&h->read_engine_flags(h->ctx,f)&&
    f->use_global_content==(SDL_AtomicGet(&s->precontext.context->use_global_content)!=0);
}
static bool pre_flags(void*u,MarvelProductEngineFlags*f){MarvelProductCharacterWorkerService*s=u;return live(s)&&marvel_product_common_precontext_read_flags(&s->precontext,f);}
static bool global(void*u,MarvelCookedBytes e,MarvelCookedBytes g,uint64_t gen){MarvelProductCharacterWorkerService*s=u;return live(s)&&marvel_product_common_precontext_owns_globals(&s->precontext,e,g,gen);}
static bool worker(void*u){MarvelProductCharacterWorkerService*s=u;return live(s)&&marvel_product_common_precontext_owns_worker(&s->precontext);}
static bool front(void*u,uint64_t id){MarvelProductCharacterWorkerService*s=u;return live(s)&&marvel_product_common_precontext_owns_frontend(&s->precontext,id);}
static bool use_global(void*u,bool v){MarvelProductCharacterWorkerService*s=u;return live(s)&&marvel_product_common_precontext_set_global(&s->precontext,v);}
static bool read_collision(void*u,bool*out){MarvelProductCharacterWorkerService*s=u;return live(s)&&marvel_product_common_precontext_read_collision(&s->precontext,out);}
static bool set_collision(void*u,bool value){MarvelProductCharacterWorkerService*s=u;return live(s)&&marvel_product_common_precontext_set_collision(&s->precontext,value);}
#define HOOK(name,signature,call) static bool name signature {MarvelProductCharacterWorkerService*s=u;const MarvelProductCommonHooks*h=external(s);return h&&h->name&&h->name call;}
HOOK(animation_can,(void*u,const MarvelStage01CommonRuntimeActor*e,const Animator*a,const AnimSet*x,uint32_t k,int32_t t,const char*d),(h->ctx,e,a,x,k,t,d))
HOOK(animation_deliver,(void*u,MarvelStage01CommonRuntimeActor*e,const Animator*a,const AnimSet*x,uint32_t k,int32_t t,const char*d),(h->ctx,e,a,x,k,t,d))
HOOK(animation_sound_qualify,(void*u,const MarvelStage01CommonRuntimeActor*e,const Animator*a,const AnimSet*x,const char*d),(h->ctx,e,a,x,d))
HOOK(clear_source_parent_child,(void*u,MarvelStage01CommonRuntimeActor*e,SceneObject*b),(h->ctx,e,b))
HOOK(sender_scene,(void*u,const SceneObject*b,const Scene**out),(h->ctx,b,out))
HOOK(class_message,(void*u,MarvelStage01CommonRuntimeActor*e,SceneObject*b,int32_t id,const void*v),(h->ctx,e,b,id,v))
HOOK(owns_complete_common_channel,(void*u,int32_t id),(h->ctx,id))
HOOK(message_context,(void*u,SceneObject*b,int32_t id,const void*v),(h->ctx,b,id,v))
HOOK(message_game_info,(void*u,SceneObject*b,int32_t id,const void*v),(h->ctx,b,id,v))
HOOK(message_achievement,(void*u,SceneObject*b,int32_t id,const void*v),(h->ctx,b,id,v))
#undef HOOK
static void fault(void*u,const char*why){MarvelProductCharacterWorkerService*s=u;if(s&&s->external&&s->external->fault)s->external->fault(s->external->ctx,why);}
static void actor_fault(void*u,const SceneObject*b,const char*why)
{
 MarvelProductCharacterWorkerService*s=u;const MarvelProductCommonHooks*h=s&&s->external?s->external->lifecycle:NULL;
 if(h&&h->fault)h->fault(h->ctx,b,why);else fault(u,why);
}
static MarvelStage01DetachedBody *difficulty_subject(MarvelProductCharacterWorkerService*s)
{
 if(!live(s)||!s->session.catalog_only||!s->session.body_owners_ready||
    !s->session.content_scope||!s->session.pools.preload_source_scope||
    !s->session.pools.preload_source_scope->entered||s->session.pools.preload_source_scope->global_restored||
    !marvel_product_character_preload_runtime_owns_current(&s->runtime)||
    !marvel_product_collision_flags_owns_pool_scope(s->precontext.collision)||
    !s->common.prepared||!s->common.pre_context||s->common.active||s->common.room)return NULL;
 MarvelStage01DetachedBody*found=NULL;
 MarvelSourceHeroRuntime*r=&s->session.runtime;
 for(size_t i=0;i<s->session.bodies.capacity;++i){
    MarvelStage01DetachedBody*b=s->session.bodies.allocations[i];
    if(!b||b->phase!=MARVEL_NATIVE_BODY_INITIALIZING)continue;
    MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);
    /* Player.Init has allocated the real initial-component instance and
       reached ring difficulty, before h->body is assigned. No other
       detached class or current Gameplay source getter is admitted. */
    if(found||b->owner!=&s->session.bodies||!e||!e->allocated||e->registered||e->pending||
       b->player.c.scene||b->player_info||!b->common.initialized||!b->hero_components||
       b->hero_components->initialized||b->hero_components->body)return NULL;
    found=b;
 }
 return found;
}
bool marvel_product_character_worker_service_owns_difficulty_read(MarvelProductCharacterWorkerService*s)
{
 return s&&s->difficulty_body&&difficulty_subject(s)==s->difficulty_body;
}
static bool difficulty(void*u,int32_t*out)
{
 MarvelProductCharacterWorkerService*s=u;unsigned x;
 if(!s||!out||s->difficulty_body)return false;
 MarvelStage01DetachedBody*b=difficulty_subject(s);if(!b)return false;
 s->difficulty_body=b;
 bool ok=marvel_product_source_game_info_difficulty(s->runtime.globals->source_singletons,&x)&&
       x<=INT32_MAX&&marvel_product_character_worker_service_owns_difficulty_read(s);
 s->difficulty_body=NULL;
 if(ok)*out=(int32_t)x;return ok;
}
static bool own_ordinary_guid(MarvelProductCharacterWorkerService*s,const MarvelOriginalGlobalPoolEntry*e,MarvelCookedGuid id,bool*handled,bool*out)
{
 MarvelAttackFXRuntime*a=s->runtime.pools->ordinary;if(!a||a->registered_count>MARVEL_ATTACK_FX_ASSET_COUNT)return false;
 for(size_t i=0;i<a->registered_count;i++){
    const MarvelStage01AttackFXPool*p=a->registered[i];if(!p)return false;
    if(&p->native_pool!=e->actual_pool)continue;
    if(*handled||e->generation!=p->pool_generation||e->generation!=a->registered_generation[i]||!p->resource.input||
       p->allocated_count<1||p->allocated_count>16||!p->bodies||!p->members||p->native_pool.objects!=p->members||
       p->native_pool.count!=p->allocated_count||!e->persistent)return false;
    for(size_t j=0;j<(size_t)p->allocated_count;j++){
       const MarvelAttackFXRuntimeBody*x=&a->body[i][j];
       if(!x->source_bound||!x->input.allocation_generation||x->resource!=&p->resource||x->fx!=p->bodies+j||
          p->members[j]!=&x->fx->obj||x->input.source_descriptor!=p->resource.input||
          !same_guid(x->input.prefix.id,p->resource.input->prefix.id))return false;
       if(a->identity_ops&&(!x->source_identity_ready||!x->source_allocation||x->source_allocation!=x->input.allocation_generation||
          !x->ctor_time_recorded||!x->ctor_disposed_recorded||!x->disposed_time_recorded||!same_guid(x->authored_guid,x->input.prefix.id)||same_guid(x->constructor_guid,(MarvelCookedGuid){0})))return false;
       if(same_guid(x->input.prefix.id,id))*out=true;
    }
    *handled=true;
 }
 return true;
}
/* Read-only actual physical/source identity proof inside the same
 * real dictionary lock. GUID collision scan does not reinitialize or
 * requalify texture backing/particle playback for 80 distinct bodies on
 * every constructor; those separate owners already register live pools. */
static bool hit_pool_guid(const MarvelGameInfoHitOwner*o,size_t i,const MarvelOriginalGlobalPoolEntry*e,MarvelCookedGuid id,bool*out)
{
 const MarvelLooseParticlePoolOwner*p=o->pool+i;
 if(!p->prepared||!p->registered||p->failed||p->pool_generation!=e->generation||
    p->native_pool.count!=MARVEL_GLOBAL_HIT_PARTICLE_POOL_SIZE||p->configured_count!=MARVEL_GLOBAL_HIT_PARTICLE_POOL_SIZE||
    !p->pool||!p->members||p->native_pool.objects!=p->members||p->native_pool.key!=p->actor_key||
    p->generation!=o->generation||!e->persistent)return false;
 for(size_t j=0;j<MARVEL_GLOBAL_HIT_PARTICLE_POOL_SIZE;j++){
    const MarvelGameInfoHitMember*m=o->member[i]+j;const MarvelParticleFXNative*b=p->pool+j;
    if(!m->prepared||!m->allocation||!m->disposed_recorded||m->particle!=b||b->source!=&p->actor||
       p->members[j]!=&b->native.obj||!b->native.obj.pooled||!b->native.obj.initialized||
       !same_guid(m->authored_guid,p->actor.prefix.id))return false;
    for(size_t k=0;k<j;k++)if(m->allocation==o->member[i][k].allocation)return false;
    if(same_guid(m->authored_guid,id))*out=true;
 }
 return true;
}
static bool fallen_pool_guid(const MarvelFallenHeroPoolOwner*o,const MarvelOriginalGlobalPoolEntry*e,MarvelCookedGuid id,bool*out)
{
 if(!o->prepared||!o->registered||o->failed||!e->persistent||e->generation!=o->pool_generation||
    o->pool.objects!=o->members||o->pool.count!=MARVEL_FALLEN_HERO_POOL_SIZE||o->count!=MARVEL_FALLEN_HERO_POOL_SIZE)return false;
 for(size_t i=0;i<o->count;i++){
    const MarvelFallenHeroBody*b=o->bodies+i;
    if(!b->allocated||!b->allocation||b->owner!=o||!b->original_init||!b->obj.initialized||
       o->members[i]!=&b->obj||!same_guid(b->guid,o->source.prefix.id))return false;
    for(size_t j=0;j<i;j++)if(b->allocation==o->bodies[j].allocation)return false;
    if(same_guid(b->guid,id))*out=true;
 }
 return true;
}
static bool guid_peer(void*u,MarvelCookedGuid id,bool*out)
{
 MarvelProductCharacterWorkerService*s=u;
 if(!live(s)||!out||!marvel_original_global_pool_runtime_begin(s->runtime.pools))return false;
 MarvelOriginalGlobalPoolRuntime*g=s->runtime.pools;
 bool ok=true,found=false,hit=false;
 /* All normal source constructors share this reader, not just Hero or
  * Rocket. Include their real current detached allocations alongside
  * registered slots; a source GUID constructor in FX/Hit/Fallen must
  * not skip those domains merely because this callback lives here. */
 if(s->session.pools.prepared){ok=marvel_source_hero_pool_own_guid_exists(&s->session.pools,id,&hit);found|=hit;}
 if(ok&&s->session.rocket.prepared){ok=marvel_rocket_particle_owner_guid_exists(&s->session.rocket,id,&hit);found|=hit;}
 if(ok&&s->hits&&s->hits->prepared){ok=marvel_gameinfo_hit_owner_guid_exists(s->hits,id,&hit);found|=hit;}
 if(ok&&s->fallen&&s->fallen->prepared)for(size_t j=0;j<MARVEL_FALLEN_HERO_POOL_SIZE;j++){
    const MarvelFallenHeroBody*b=s->fallen->bodies+j;if(!b->allocated)continue;
    if(b->owner!=s->fallen||!b->allocation){ok=false;break;}found|=same_guid(b->guid,id);
 }
 /* An ordinary source pool may be constructing before dictionary
  * registration. Earlier real members already received original
  * serialized GUID or still retain ctor GUID during their setter. */
 MarvelAttackFXRuntime*a=g->ordinary;
 if(ok&&a&&a->identity_ops&&a->pools.count<MARVEL_ATTACK_FX_ASSET_COUNT){
    size_t i=a->pools.count;const MarvelStage01AttackFXPool*b=a->pools.pools+i;
    if(b->bodies){
       if(b->allocated_count<1||b->allocated_count>16){ok=false;}
       for(int j=0;ok&&j<b->allocated_count;j++){
          const MarvelAttackFXRuntimeBody*x=&a->body[i][j];if(!x->source_allocation)continue;
          if(!x->ctor_time_recorded||same_guid(x->constructor_guid,(MarvelCookedGuid){0})){ok=false;break;}
          found|=same_guid(x->source_identity_ready?x->authored_guid:x->constructor_guid,id);
       }
    }
 }
 for(size_t i=0;i<g->dictionary.count&&ok;i++){
    const MarvelOriginalGlobalPoolEntry*e=g->dictionary.entries+i;bool handled=false,hit=false;
    if(!e->actual_pool||!e->exact_key||!e->generation){ok=false;break;}
    ok=own_ordinary_guid(s,e,id,&handled,&hit);
    if(!ok)break;found|=hit;
    /* True other known source owners. Use actual stable member registry,
     * not scene-native ordinals, and never collapse same serialized GUID
     * for multiple pooled source instances. */
    if(s->hits&&s->hits->prepared)for(size_t j=0;j<4;j++)if(e->actual_pool==&s->hits->pool[j].native_pool){
        if(handled||s->hits->global!=g||!hit_pool_guid(s->hits,j,e,id,&hit)){ok=false;break;}handled=true;found|=hit;
    }
    if(!ok)break;
    if(s->fallen&&s->fallen->prepared&&e->actual_pool==&s->fallen->pool){
       if(handled||s->fallen->global!=g||!fallen_pool_guid(s->fallen,e,id,&hit)){ok=false;break;}handled=true;found|=hit;
    }
    MarvelParticleRuntimeOwner*p=g->particle;
    if(p&&e->actual_pool==&p->registered_pool){
       if(handled||!p->prepared||!p->has_spawn_bin||p->registered_pool.count!=5||p->pool_generation!=e->generation){ok=false;break;}
       for(size_t j=0;j<5;j++)if(!p->source_allocations[j]||p->members[j]!=&p->pool[j].native.obj||
          p->pool[j].source!=&p->spawn_bin||!marvel_particle_fx_native_is_live(p->pool+j)){ok=false;break;}
       if(!ok)break;handled=true;found|=same_guid(p->spawn_bin.prefix.id,id);
    }
    /* Exact registered slots already covered by direct current owner
     * scans above. Preserve dictionary domain discrimination and avoid
     * recursive full native resource requalification here. */
    if(s->session.pools.prepared)for(size_t j=0;j<s->session.pools.slot_capacity;j++)
       if(e->actual_pool==&s->session.pools.slots[j].pool){if(handled){ok=false;break;}handled=true;}
    if(!ok)break;
    if(s->rocket_bound)for(size_t j=0;j<2;j++)if(e->actual_pool==&s->session.rocket.pool[j].native_pool){if(handled){ok=false;break;}handled=true;}
    if(!ok)break;
    if(!handled){
       if(!s->external->guid_other_pool||!s->external->guid_other_pool(s->external->ctx,e->actual_pool,e->generation,id,&hit)){ok=false;break;}
       found|=hit;
    }
 }
 if(ok&&s->common.active){bool hit=false;ok=s->external->guid_current_scene&&s->external->guid_current_scene(s->external->ctx,s->common.active,id,&hit);found|=hit;}
 bool released=marvel_original_global_pool_runtime_end(g);
 if(!ok||!released)return false;*out=found;return true;
}
static bool attach_rocket(void*u,MarvelOriginalGlobalPoolRuntime*g,MarvelRocketParticleOwner*p)
{
 MarvelProductCharacterWorkerService*s=u;
 if(!live(s)||s->rocket_bound||g!=s->runtime.pools||p!=&s->session.rocket||!p->prepared||p->failed||p->global!=g)return false;
 /* Actual same global dictionary class route. This source visit
  * occurs under its real original lock before Rocket.Init.AddPool8. */
 if((s->external->rocket_identity&&!marvel_rocket_particle_owner_bind_identity(p,s->external->rocket_identity))||
    !marvel_original_global_pool_runtime_attach_rockets(g,s,marvel_product_character_worker_service_owns_rocket_pool))return false;
 s->rocket_bound=true;return true;
}
bool marvel_product_character_worker_service_owns_rocket_pool(void*u,const ScenePool*p,uint64_t g)
{MarvelProductCharacterWorkerService*s=u;return live(s)&&s->rocket_bound&&marvel_rocket_particle_owner_class(&s->session.rocket,p,g);}
static bool draw(void*u,const MarvelStage01BodyInput*b,const AnimSet*a,unsigned v,unsigned c)
{MarvelProductCharacterWorkerService*s=u;return live(s)&&s->external->owns_reached_draw&&s->external->owns_reached_draw(s->external->ctx,b,a,v,c);}
static bool admitted(void*u,const MarvelLooseParticlePoolOwner*p,const MarvelParticleFXNative*b,const Scene*x)
{MarvelProductCharacterWorkerService*s=u;return live(s)&&s->external->owns_admitted_rocket&&s->external->owns_admitted_rocket(s->external->ctx,p,b,x);}
static bool body_resources(void*u)
{
 MarvelProductCharacterWorkerService*s=u;MarvelProductEngineFlags f={0};bool disabled=false;
 /* Actual first Hero AddPool scope: independent backing qualification
  * happens on exact decoded BodyInput below, not before its source key
  * is reached. This verifies real shared settings/flags and ownership. */
 return live(s)&&s->common.prepared&&s->common.pre_context&&
    marvel_product_common_precontext_owns_worker(&s->precontext)&&
    marvel_product_collision_flags_owns_pool_scope(s->precontext.collision)&&
    marvel_stage01_product_common_read_disable_invalidation(&s->common,&disabled)&&disabled&&
    marvel_product_common_precontext_read_flags(&s->precontext,&f)&&f.use_global_content&&
    marvel_attack_fx_runtime_published_attack_owner(s->runtime.pools->ordinary)!=NULL&&
    (!s->external->prepare_actual_body_resources||s->external->prepare_actual_body_resources(s->external->ctx));
}
static bool unlink_global(void*u,MarvelStage01DetachedBody*b,bool ctor)
{
 MarvelProductCharacterWorkerService*s=u;
 return live(s)&&s->external->unlink_global_original_messages&&s->external->unlink_global_original_messages(s->external->ctx,b,ctor);
}
bool marvel_product_character_worker_service_prepare(MarvelProductCharacterWorkerService*s,const MarvelProductCharacterWorkerExternal*o,
   MarvelProductGlobalServices*g,MarvelProductBootWorkerOwner*w,MarvelStage01NativeBootRuntime*b,MarvelProductContextState*c,
   MarvelProductCollisionFlagOwner*f,MarvelProductLocalNetwork*n,MarvelProductBootRenderer*r,MarvelProductPreloadLeaves*l,
   MarvelOriginalGlobalPoolRuntime*p,MarvelGameInfoHitOwner*h,MarvelFallenHeroPoolOwner*fallen)
{
 if(!s||s->prepared||!o||!o->lifecycle||!o->fault||!o->unlink_global_original_messages||!g||!w||!b||!c||!f||!n||!r||!l||!p||
    p!=f->pools||!h||!fallen||l->ready||w->prepared)return false;
 /* Stable source-native storage for the exact 60 persistent hero bodies,
  * 224 authored Level01 Characters and 100 original Boss instanced
  * clones. Physical actors are NOT constructed here. Source link reserve
  * is a native implementation capacity, not a source message/count claim. */
 const size_t hero=60,capacity=60+224+100,links=8192;
 s->common_rows=calloc(capacity,sizeof *s->common_rows);s->links=calloc(links,sizeof *s->links);
 if(!s->common_rows||!s->links){free(s->common_rows);free(s->links);s->common_rows=NULL;s->links=NULL;return false;}
 s->external=o;s->hits=h;s->fallen=fallen;s->common_capacity=capacity;s->link_capacity=links;s->prepared=true;
 if(!marvel_product_common_precontext_prepare(&s->precontext,g,w,b,c,f,n,&s->common))return false;
 s->hooks=(MarvelProductCommonHooks){.ctx=s,.read_engine_flags=read_flags,.set_use_global_content=use_global,
    .owns_precontext_globals=global,.owns_precontext_worker=worker,.owns_precontext_frontend=front,.animation_can=animation_can,
    .animation_deliver=animation_deliver,.animation_sound_qualify=animation_sound_qualify,.clear_source_parent_child=clear_source_parent_child,
    .sender_scene=sender_scene,.class_message=class_message,.owns_complete_common_channel=owns_complete_common_channel,
    .message_context=message_context,.message_game_info=message_game_info,.message_achievement=message_achievement,.fault=actor_fault,
    .read_precontext_engine_flags=pre_flags,.read_collision_invalidation=read_collision,.set_collision_invalidation=set_collision};
 s->ops=(MarvelProductCharacterPreloadRuntimeOps){.ctx=s,.read_original_game_info_difficulty=difficulty,.guid_exists_other_global=guid_peer,
    .attach_actual_rocket_owner=attach_rocket,.owns_reached_draw=draw,.owns_admitted_rocket=admitted,.prepare_actual_body_resources=body_resources,.unlink_global_original_messages=unlink_global,.fault=fault};
 return marvel_product_character_preload_runtime_prepare(&s->runtime,&s->ops,g,w,r,l,&s->common,&s->hooks,p,&s->session,
    s->common_rows,capacity,s->links,links,hero);
}
bool marvel_product_character_worker_service_setup(void*u,MarvelProductCharacterSetup*p)
{MarvelProductCharacterWorkerService*s=u;return live(s)&&marvel_product_character_preload_runtime_setup(&s->runtime,p);}
bool marvel_product_character_worker_service_complete(void*u,MarvelProductCharacterSetup*p,uint64_t*out)
{MarvelProductCharacterWorkerService*s=u;return live(s)&&marvel_product_character_preload_runtime_complete(&s->runtime,p,out);}
bool marvel_product_character_worker_service_owns_complete(void*u,const MarvelProductCharacterSetup*p,uint64_t id)
{MarvelProductCharacterWorkerService*s=u;return live(s)&&marvel_product_character_preload_runtime_owns_completed(&s->runtime,p,id);}
bool marvel_product_character_worker_service_attach_players(MarvelProductCharacterWorkerService*s)
{return live(s)&&marvel_product_character_attach_initial_players(&s->runtime,s->external->ctx,s->external->owns_initial_unselected_player);}

bool marvel_product_character_worker_service_guid_peer(void*u,MarvelCookedGuid id,bool*out)
{
 /* Same complete actual root identity peer scan for loose FX, Hit,
  * Fallen, Hero and Rocket constructors. The underlying read brackets
  * all registered and current in-flight identities with one source lock. */
 return guid_peer(u,id,out);
}
