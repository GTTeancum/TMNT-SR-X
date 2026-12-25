#include "marvel_product_native_preload_bindings.h"
#include "marvel_source_sha256.h"
#include "data.h"
#include <string.h>
#include <stdlib.h>
#include <SDL_cpuinfo.h>
static const uint8_t fx_sha[32]={0x8e,0xe7,0x24,0xd6,0xda,0x6c,0x6f,0x05,0x28,0xb5,0x4e,0xbc,0x83,0xd0,0x77,0x73,0xdb,0x9c,0x32,0x2e,0xdd,0x4d,0xee,0xb3,0x05,0x37,0xa0,0xe7,0xb5,0x9c,0xdc,0x47};
static const uint8_t reflection_sha[32]={0x23,0xe9,0xdc,0xc8,0xbe,0x47,0x3d,0x75,0xd8,0x71,0x0f,0xbc,0x5f,0x4a,0xdd,0x1f,0xbf,0xe3,0x6b,0x87,0x47,0x24,0xcb,0x50,0x7b,0x6b,0x86,0x80,0x83,0x17,0x5b,0x00};
static bool read_native(const char*k,size_t exact,const uint8_t digest[32],MarvelCookedBytes*out){
 size_t n=0;uint8_t got[32];void*b=dataReadFile(k,&n);
 if(!b||n!=exact){free(b);return false;}
 marvel_source_sha256(b,n,got);if(memcmp(got,digest,32)){free(b);return false;}
 *out=(MarvelCookedBytes){b,n};return true;
}
static bool span(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&a.size&&a.data==b.data&&a.size==b.size;}
static bool equiv(MarvelCookedBytes a,MarvelCookedBytes b){
 if(!a.data||!b.data||a.size!=b.size||!a.size)return false;
 for(size_t i=0;i<a.size;i++)if((a.data[i]=='\\'?'/':a.data[i])!=(b.data[i]=='\\'?'/':b.data[i]))return false;
 return true;
}
static MarvelCookedBytes key(const char*s){return(MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool live(MarvelProductNativePreloadBindings*p){
 return p&&p->prepared&&!SDL_AtomicGet(&p->failed)&&p->generation&&p->process&&p->process->prepared&&!p->process->failed&&
   p->process->globals&&p->process->globals->constructed&&!p->process->globals->failed&&p->process->generation==p->generation&&
   p->disc&&p->disc->global_active&&p->disc->process==p->process&&p->disc->generation==p->generation&&p->provider&&p->provider->globals==p->process->globals&&
   p->messages&&p->messages->prepared&&p->messages->globals==p->process->globals&&p->messages->generation==p->generation&&
   p->process->source&&p->process->source->owns_application(p->process->source->ctx,p->generation,p->process->boot);
}
static bool role(MarvelProductNativePreloadBindings*p,MarvelOriginalPreloadRole r){
 return live(p)&&p->assembly.workers&&marvel_product_boot_worker_owner_current_role(p->assembly.workers,r);
}
static void fault(void*u,const char*why){
 MarvelProductNativePreloadBindings*p=u;
 if(!p)return;
 const char*reason=why?why:"actual native source preloader fault";
 if(SDL_AtomicCAS(&p->first_fault_claimed,0,1)){
   size_t i=0;while(i+1<sizeof p->first_fault_text&&reason[i]){p->first_fault_text[i]=reason[i];++i;}
   p->first_fault_text[i]=0;
   atomic_store_explicit(&p->first_fault,p->first_fault_text,memory_order_release);
 }
 SDL_AtomicSet(&p->failed,1);
 if(p->future&&p->future->fault)p->future->fault(p->future->ctx,why);
}
static void body_fault(void*u,const SceneObject*b,const char*why){(void)b;fault(u,why);}
static bool context(void*u,uint64_t id,uint64_t gen){
 MarvelProductNativePreloadBindings*p=u;uint64_t real=0;bool load=false,save=false;
 return live(p)&&id&&gen==p->generation&&marvel_product_process_context_read(p->process,&real,&load,&save)&&
    real==id&&id==p->process->source_context_state.manager&&load&&save&&
    marvel_product_context_state_owns_boot(&p->process->source_context_state,p->process->boot,p->process->globals);
}
/* Exact actual original Game.exe TypeDef / InterfaceImpl / Preload MethodDef
 * census generated and checked by verify_original_preload_types.py.
 * Original ContextManager #20046 scans complete Game assembly in this
 * order, Activator.CreateInstance IPreloadable implementors. Native
 * worker owner creates one authentic SDL worker for each role. */
static const struct {uint32_t type,impl,preload;MarvelOriginalPreloadRole role;} inventory_rows[4]={
 {31,3,204,MARVEL_PRELOAD_GAME_INFO},{95,8,909,MARVEL_PRELOAD_ATTACK_LIST},
 {106,11,1115,MARVEL_PRELOAD_CHARACTER_MANAGER},{368,52,8545,MARVEL_PRELOAD_SPAWN_SEQUENCE_LIST}};
static bool inventory(void*u,const MarvelOriginalPreloadRole*rows,size_t n){
 MarvelProductNativePreloadBindings*p=u;
 if(!live(p)||!rows||n!=4||p->inventory_visits||SDL_ThreadID()!=p->process->thread||
    !marvel_product_global_services_step_current(p->process->globals,MARVEL_GLOBAL_PRELOAD_START)||
    p->assembly.workers->source.started||p->assembly.workers->source.starting)return false;
 for(size_t i=0;i<n;i++)if(rows[i]!=inventory_rows[i].role||!inventory_rows[i].type||!inventory_rows[i].impl||!inventory_rows[i].preload)return false;
 ++p->inventory_visits;return true;
}
static bool cpu(void*u,unsigned*out){
 MarvelProductNativePreloadBindings*p=u;if(!live(p)||!out)return false;
 int count=SDL_GetCPUCount();if(count<1)return false;*out=(unsigned)count;return true;
}
static bool suspend(void*u,uint64_t id,bool value){
 MarvelProductNativePreloadBindings*p=u;MarvelStage01NativeBootRuntime*b=p?p->process->boot:NULL;MarvelProductContextSnapshot s={0};
 return live(p)&&b&&id==p->process->source_context_state.manager&&
    marvel_product_context_state_read(&p->process->source_context_state,&s)&&s.worker_alive&&s.worker&&
    marvel_stage01_native_boot_load_on_worker(&b->worker,s.worker,&b->worker.request)&&
    !!SDL_AtomicGet(&p->assembly.workers->source.suspended)!=value;
}
static bool reflection(void*u,MarvelCookedBytes v,uint64_t gen){
 MarvelProductNativePreloadBindings*p=u;uint8_t digest[32];
 if(!live(p)||gen!=p->generation||!span(v,p->reflection_manifest)||v.size!=7002)return false;
 marvel_source_sha256(v.data,v.size,digest);return !memcmp(digest,reflection_sha,32);
}
static bool spawn(void*u,bool*out){
 MarvelProductNativePreloadBindings*p=u;return live(p)&&p->provider->source_bound&&
  marvel_product_global_provider_read_singleton(p->provider,MARVEL_PRELOAD_SPAWN_SEQUENCE_LIST,out);
}
bool marvel_product_native_preload_owns_global_write(void*u,bool value){
 MarvelProductNativePreloadBindings*p=u;return live(p)&&marvel_product_preload_assembly_owns_global_write(&p->assembly,value);
}
bool marvel_product_native_preload_owns_global_load(void*u,uint64_t gen,MarvelCookedBytes k){
 MarvelProductNativePreloadBindings*p=u;return live(p)&&marvel_product_preload_assembly_owns_reached_asset(&p->assembly,gen,k);
}
bool marvel_product_native_preload_owns_worker(void*u,uint64_t gen){
 MarvelProductNativePreloadBindings*p=u;return live(p)&&marvel_product_preload_assembly_current_worker(&p->assembly,gen);
}
bool marvel_product_native_preload_read_route(void*u,const MarvelProductContentContext*c,MarvelCookedBytes k,MarvelProductFrontendLoadRoute*out){
 MarvelProductNativePreloadBindings*p=u;MarvelProductContextSnapshot s={0};
 if(!live(p)||!c||!out||!marvel_product_native_preload_owns_worker(p,p->generation)||
    !marvel_product_preload_assembly_owns_reached_asset(&p->assembly,p->generation,k)||
    !marvel_product_context_state_read(&p->process->source_context_state,&s)||s.handed_off)return false;
 if(c->global){if(s.context||c->context||c->manager!=p->disc->global_manager)return false;}
 else if(!s.context||c->context!=s.context||!c->manager)return false;
 MarvelProductSourceSingletons*ss=p->provider->singletons;uint64_t names=0;
 if(!ss||!ss->preloaded_names_initialized||ss->preloaded_names_count||!marvel_product_source_preloaded_names_owns(ss,&names)||!names)return false;
 /* Original actual source default LoadContent overload reads the live
  * shared flag. Names dictionary actually constructed and empty.
  * Exact original release field ContextManager._globalLoadingThread
  * (FieldDef 0x2af9) has CLR-null constructor state and its only actual
  * IL store is ldnull/stfld at LoadGlobalContent #20054 0175-0177.
  * No worker is that nonexistent source thread reference. Never infer
  * this flag merely from current native standard global worker role. */
 *out=(MarvelProductFrontendLoadRoute){.force_global=s.use_global_content,.use_global=s.use_global_content,.uses_default_overload=true,
   .preloaded_names_present=true,.is_actual_global_loading_thread=false};
 return true;
}
static bool own_anim_source(MarvelProductNativePreloadBindings*p,const MarvelProductAnimatorSource*s){
 return live(p)&&s&&s->source_generation==p->generation&&s->owner.global&&!s->owner.context&&s->owner.manager==p->disc->global_manager&&
    marvel_stage01_product_global_content_owns(p->process->content,s->key,s->decoded,s->source_generation)&&
    marvel_product_preload_assembly_owns_reached_asset(&p->assembly,p->generation,s->key);
}
bool marvel_product_native_preload_owns_native_load(void*u,const MarvelProductAnimatorSource*s,bool paged){
 MarvelProductNativePreloadBindings*p=u;return own_anim_source(p,s)&&
    marvel_product_preload_assembly_owns_native_asset_visit(&p->assembly,p->generation,s->key,paged);
}
bool marvel_product_native_preload_owns_existing(void*u,const MarvelProductAnimatorSource*s,const MarvelRetainedAnimAsset*a){
 MarvelProductNativePreloadBindings*p=u;
 if(!own_anim_source(p,s)||!a||!a->live||a->source_generation!=s->source_generation||!span(a->source_data,s->decoded)||!equiv(key(a->source_key),s->key))return false;
 for(size_t i=0;i<p->disc->master.count;i++)if(a==p->disc->master.assets+i)return true;
 return false;
}
bool marvel_product_native_preload_resolve_template(void*u,uint64_t character,MarvelCookedBytes k,bool beyond,uint64_t*out){
 MarvelProductNativePreloadBindings*p=u;MarvelProductHeroPreloadSession*s=p?&p->assembly.characters.session:NULL;
 if(!live(p)||beyond||!out||!character||!role(p,MARVEL_PRELOAD_CHARACTER_MANAGER)||!s||!s->prepared||!s->content_scope||
    s->setup.pools>=15||!marvel_product_collision_flags_owns_pool_scope(&p->assembly.collision))return false;
 size_t i=s->setup.pools;const MarvelStage01CharacterInfo*c=s->data->catalog.rows[i];const MarvelNativeHeroTemplateRecord*t=s->templates+i;
 if(!c||c!=s->setup.rows[i].character||c->character_info!=character||!equiv(k,c->actor_template)||t->ready||!t->source_path[0]||!t->raw.data||
    !marvel_stage01_product_global_content_owns(s->data->content,key(t->source_path),t->raw,p->generation))return false;
 if(!marvel_product_global_services_identity_begin(s->data->content==p->process->content?p->process->globals:NULL))return false;
 bool ok=!p->template_ids[i]&&*p->process->serial<UINT64_MAX;
 if(ok)*out=p->template_ids[i]=++*p->process->serial;
 return marvel_product_global_services_identity_end(p->process->globals)&&ok;
}
/* Direct source subject recognition for the actual two ParticleFX pool
 * families. No whole pool-class proof reentry while its member is still
 * in the original ctor/virtual Init window. */
enum {PARTICLE_HIT,PARTICLE_ROCKET};
static bool particle_subject(MarvelProductNativePreloadBindings*p,const MarvelLooseParticlePoolOwner*o,
    const MarvelParticleFXNative*b,size_t member,unsigned*kind,size_t*pool)
{
 MarvelProductPreloadAssembly*a=p?&p->assembly:NULL;MarvelProductContextSnapshot c={0};bool disabled=false;
 if(!live(p)||!o||!b||!kind||!pool||!o->prepared||o->registered||!o->pool||member>=o->configured_count||
    b!=o->pool+member||b->source!=&o->actor||!b->shell_prepared||!b->native.obj.pooled||
    b->native.obj.kind!=OBJ_PARTICLEFX||!marvel_product_collision_flags_owns_pool_scope(&a->collision)||
    !marvel_product_collision_flags_read(&a->collision,&disabled)||!disabled||
    !marvel_product_context_state_read(a->context,&c)||!c.use_global_content||c.handed_off)return false;
 if(role(p,MARVEL_PRELOAD_GAME_INFO)&&a->scope&&a->game_visit&&a->hits.prepared&&a->hits.identity_ops==&p->particle_identity&&
    a->hits.global==&a->global&&equiv(key(o->actor_key),a->game_visit->key)){
    for(size_t i=0;i<4;i++)if(o==a->hits.pool+i&&member<MARVEL_GLOBAL_HIT_PARTICLE_POOL_SIZE){
       *kind=PARTICLE_HIT;*pool=i;return true;
    }
 }
 MarvelProductHeroPreloadSession*s=&a->characters.session;
 if(role(p,MARVEL_PRELOAD_CHARACTER_MANAGER)&&a->characters.rocket_bound&&s->rocket.prepared&&
    s->rocket.identity_ops==&p->particle_identity&&s->rocket.global==&a->global&&s->common->pre_context){
    for(size_t i=0;i<2;i++)if(o==s->rocket.pool+i&&member<MARVEL_ROCKET_PARTICLE_POOL_SIZE){
       /* Original Rocket.Init exact in-flight source AddPool(8,true), not
        * resource owner membership alone. Current original source class
        * and native body lease are independently authenticated. */
       size_t found=0;for(size_t j=0;j<s->runtime.capacity;j++){
          const MarvelSourceHeroRuntimeEntry*e=s->runtime.entries+j;
          if(!e->allocated||!e->body||!e->subclass.rocket_add_active||!e->body->plan||!e->body->plan->lease)continue;
          if(marvel_native_hero_rocket_bridge_reached(&s->rocket_bridge,e->body->plan->lease->input,key(o->actor_key)))++found;
       }
       if(found==1){*kind=PARTICLE_ROCKET;*pool=i;return true;}return false;
    }
 }
 return false;
}
static bool particle_scope(void*u,const MarvelLooseParticlePoolOwner*o,const MarvelParticleFXNative*b,size_t j,bool disposed)
{
 MarvelProductNativePreloadBindings*p=u;unsigned kind=0;size_t i=0;
 if(!particle_subject(p,o,b,j,&kind,&i)||b->native.obj.link)return false;
 if(disposed){
    if(!b->initialized||!b->native.obj.initialized||!b->native.obj.disposed||b->native.obj.index!=-1)return false;
 }else if(b->initialized||b->native.obj.initialized||b->native.obj.disposed||b->native.systemCount)return false;
 if(kind==PARTICLE_HIT){const MarvelGameInfoHitMember*m=&p->assembly.hits.member[i][j];return disposed?
    m->prepared&&!m->constructing&&m->particle==b&&m->allocation&&m->ctor_time_recorded&&m->ctor_disposed_recorded&&!m->disposed_recorded:
    !m->prepared&&!m->constructing&&!m->allocation;}
 const MarvelRocketParticleMember*m=&p->assembly.characters.session.rocket.member[i][j];return disposed?
    m->prepared&&!m->constructing&&m->particle==b&&m->allocation&&m->ctor_time_recorded&&m->ctor_disposed_recorded&&!m->disposed_recorded:
    !m->prepared&&!m->constructing&&!m->allocation;
}
enum {SUBJECT_FALLEN,SUBJECT_HERO,SUBJECT_FX,SUBJECT_PARTICLE};
typedef struct UnlinkSubject {
 MarvelProductNativePreloadBindings*p;
 unsigned kind;bool ctor;
 const SceneObject *object;uint64_t allocation;
 const MarvelStage01DetachedBody *hero;
 const MarvelAttackFXRuntime *fx;const MarvelStage01AttackFXPoolResource *resource;
 const MarvelLooseParticlePoolOwner *particle_pool;const MarvelParticleFXNative *particle;size_t particle_ordinal;
} UnlinkSubject;
static bool owns_unlink_subject(void*u,const void*object,uint64_t id){
 UnlinkSubject*q=u;MarvelProductNativePreloadBindings*p=q?q->p:NULL;
 if(!live(p)||!q||object!=q->object||!id||id!=q->allocation||!marvel_product_collision_flags_owns_pool_scope(&p->assembly.collision))return false;
 if(q->kind==SUBJECT_FALLEN){
    MarvelFallenHeroPoolOwner*f=&p->assembly.fallen;
    if(!role(p,MARVEL_PRELOAD_GAME_INFO)||!f->scope_active||!q->object->disposed||q->object->index!=-1||q->object->kind!=OBJ_MARVEL_FALLEN_HERO)return false;
    for(size_t i=0;i<MARVEL_FALLEN_HERO_POOL_SIZE;i++){MarvelFallenHeroBody*x=f->bodies+i;
      if(q->object==&x->obj)return x->owner==f&&x->allocated&&x->allocation==id&&x->unlink_visits<2;
    }
 }else if(q->kind==SUBJECT_HERO){
    MarvelSourceHeroRuntime*r=&p->assembly.characters.session.runtime;
    if(!role(p,MARVEL_PRELOAD_CHARACTER_MANAGER)||!q->hero||q->object!=&q->hero->player.c.obj||q->hero->allocation_generation!=id||
       !q->object->disposed||!r->product->pre_context)return false;
    MarvelSourceHeroRuntimeEntry*x=marvel_source_hero_runtime_entry(r,(MarvelStage01DetachedBody*)q->hero);
    return x&&x->allocation==id&&x->allocated&&x->ctor_done&&x->global_unlink_visits==(q->ctor?0u:1u)&&
       (q->ctor||q->object->initialized);
 }else if(q->kind==SUBJECT_PARTICLE){
    const MarvelParticleFXNative*b=q->particle;size_t i=0,j=q->particle_ordinal;unsigned kind=0;
    if(!b||q->object!=&b->native.obj||!b->native.obj.disposed||b->native.obj.index!=-1||b->native.obj.link||
       !particle_subject(p,q->particle_pool,b,j,&kind,&i))return false;
    if(q->ctor&&(b->initialized||b->native.obj.initialized||b->native.systemCount))return false;
    if(!q->ctor&&(!b->initialized||!b->native.obj.initialized))return false;
    const MarvelCookedGuid zero={0};
    if(kind==PARTICLE_HIT){
       const MarvelGameInfoHitMember*m=&p->assembly.hits.member[i][j];
       return m->particle==b&&m->allocation==id&&m->ctor_time_recorded&&memcmp(m->constructor_guid.identity,zero.identity,16)&&
          (q->ctor?(m->constructing&&!m->prepared&&!m->ctor_disposed_recorded&&!memcmp(m->authored_guid.identity,zero.identity,16)):
           (!m->constructing&&m->prepared&&m->ctor_disposed_recorded&&!m->disposed_recorded&&
            !memcmp(m->authored_guid.identity,q->particle_pool->actor.prefix.id.identity,16)));
    }
    const MarvelRocketParticleMember*m=&p->assembly.characters.session.rocket.member[i][j];
    return m->particle==b&&m->allocation==id&&m->ctor_time_recorded&&memcmp(m->constructor_guid.identity,zero.identity,16)&&
        (q->ctor?(m->constructing&&!m->prepared&&!m->ctor_disposed_recorded&&!memcmp(m->authored_guid.identity,zero.identity,16)):
         (!m->constructing&&m->prepared&&m->ctor_disposed_recorded&&!m->disposed_recorded&&
          !memcmp(m->authored_guid.identity,q->particle_pool->actor.prefix.id.identity,16)));
 }else if(q->kind==SUBJECT_FX){
    const MarvelAttackFXRuntime*r=q->fx;
    if(!r||r!=&p->assembly.ordinary||r->pools.count>=MARVEL_ATTACK_FX_ASSET_COUNT)return false;
    const MarvelStage01AttackFXPool*f=r->pools.pools+r->pools.count;
    if(q->resource!=&f->resource||!f->bodies||f->allocated_count<1||f->allocated_count>16)return false;
    for(int i=0;i<f->allocated_count;i++)if(q->object==&f->bodies[i].obj){
       const MarvelAttackFXRuntimeBody*x=&r->body[r->pools.count][i];
       if(x->source_allocation!=id||!x->ctor_time_recorded)return false;
       return q->ctor?(!x->source_bound&&!x->ctor_disposed_recorded&&!q->object->initialized):
         (x->source_bound&&x->source_identity_ready&&x->ctor_disposed_recorded&&!x->disposed_time_recorded&&q->object->initialized&&q->object->disposed);
    }
 }
 return false;
}
static bool unlink_fallen(void*u,SceneObject*o,uint64_t id){
 MarvelProductNativePreloadBindings*p=u;UnlinkSubject q={.p=p,.kind=SUBJECT_FALLEN,.object=o,.allocation=id};
 if(!live(p)||!marvel_original_product_messages_unlink_all(p->messages,o,id,true,&q,owns_unlink_subject))return false;
 ++p->fallen_unlinks;return true;
}
static bool unlink_hero(void*u,MarvelStage01DetachedBody*b,bool ctor){
 MarvelProductNativePreloadBindings*p=u;
 if(!live(p)||!b)return false;
 if(!p->assembly.characters.common.pre_context)return p->future&&p->future->unlink_hero&&p->future->unlink_hero(p->future->ctx,b,ctor);
 SceneObject*o=&b->player.c.obj;uint64_t id=b->allocation_generation;
 UnlinkSubject q={.p=p,.kind=SUBJECT_HERO,.ctor=ctor,.object=o,.allocation=id,.hero=b};
 if(!marvel_original_product_messages_unlink_all(p->messages,o,id,true,&q,owns_unlink_subject))return false;
 ++p->hero_unlinks;return true;
}
static bool unlink_fx(void*u,const MarvelAttackFXRuntime*r,const MarvelStage01AttackFXPoolResource*res,FX*x,uint64_t id,bool ctor){
 MarvelProductNativePreloadBindings*p=u;SceneObject*o=x?&x->obj:NULL;
 UnlinkSubject q={.p=p,.kind=SUBJECT_FX,.ctor=ctor,.object=o,.allocation=id,.fx=r,.resource=res};
 if(!live(p)||!marvel_original_product_messages_unlink_all(p->messages,o,id,true,&q,owns_unlink_subject))return false;
 ++p->fx_unlinks;return true;
}
static bool unlink_particle(void*u,const MarvelLooseParticlePoolOwner*o,MarvelParticleFXNative*b,uint64_t id,bool ctor)
{
 MarvelProductNativePreloadBindings*p=u;size_t i=0,j=0;unsigned kind=0;bool found=false;
 if(!o||!b||!o->pool)return false;
 for(size_t k=0;k<o->configured_count;k++)if(b==o->pool+k){j=k;found=true;break;}
 if(!found||!particle_subject(p,o,b,j,&kind,&i))return false;
 UnlinkSubject q={.p=p,.kind=SUBJECT_PARTICLE,.ctor=ctor,.object=&b->native.obj,.allocation=id,.particle_pool=o,.particle=b,.particle_ordinal=j};
 if(!marvel_original_product_messages_unlink_all(p->messages,q.object,id,true,&q,owns_unlink_subject))return false;
 if(kind==PARTICLE_HIT)++p->hit_unlinks;else ++p->rocket_unlinks;return true;
}
static const MarvelProductCommonHooks*future(MarvelProductNativePreloadBindings*p){return live(p)&&p->future?p->future->common:NULL;}
#define COMMON(name,sig,args) static bool name sig {MarvelProductNativePreloadBindings*p=u;const MarvelProductCommonHooks*h=future(p);return h&&h->name&&h->name args;}
COMMON(read_engine_flags,(void*u,MarvelProductEngineFlags*x),(h->ctx,x))
COMMON(animation_can,(void*u,const MarvelStage01CommonRuntimeActor*a,const Animator*n,const AnimSet*s,uint32_t k,int32_t t,const char*d),(h->ctx,a,n,s,k,t,d))
COMMON(animation_deliver,(void*u,MarvelStage01CommonRuntimeActor*a,const Animator*n,const AnimSet*s,uint32_t k,int32_t t,const char*d),(h->ctx,a,n,s,k,t,d))
COMMON(animation_sound_qualify,(void*u,const MarvelStage01CommonRuntimeActor*a,const Animator*n,const AnimSet*s,const char*d),(h->ctx,a,n,s,d))
COMMON(clear_source_parent_child,(void*u,MarvelStage01CommonRuntimeActor*a,SceneObject*b),(h->ctx,a,b))
COMMON(sender_scene,(void*u,const SceneObject*b,const Scene**s),(h->ctx,b,s))
COMMON(class_message,(void*u,MarvelStage01CommonRuntimeActor*a,SceneObject*b,int32_t i,const void*v),(h->ctx,a,b,i,v))
COMMON(owns_complete_common_channel,(void*u,int32_t i),(h->ctx,i))
COMMON(message_context,(void*u,SceneObject*b,int32_t i,const void*v),(h->ctx,b,i,v))
COMMON(message_game_info,(void*u,SceneObject*b,int32_t i,const void*v),(h->ctx,b,i,v))
COMMON(message_achievement,(void*u,SceneObject*b,int32_t i,const void*v),(h->ctx,b,i,v))
#undef COMMON
static bool fx_can(void*u,const FX*x,const AnimSet*s,uint32_t k,int32_t t,const char*d){
 MarvelProductNativePreloadBindings*p=u;const MarvelAttackFXRuntimeMessageSystem*f=live(p)&&p->future?p->future->fx:NULL;
 return f&&f->can_deliver&&f->can_deliver(f->ctx,x,s,k,t,d);
}
static bool fx_deliver(void*u,FX*x,const AnimSet*s,uint32_t k,int32_t t,const char*d){
 MarvelProductNativePreloadBindings*p=u;const MarvelAttackFXRuntimeMessageSystem*f=live(p)&&p->future?p->future->fx:NULL;
 return f&&f->deliver&&f->deliver(f->ctx,x,s,k,t,d);
}
#define FUTURE(name,field,sig,args) static bool name sig {MarvelProductNativePreloadBindings*p=u;return live(p)&&p->future&&p->future->field&&p->future->field args;}
FUTURE(other,owns_other_pool,(void*u,const ScenePool*s,uint64_t id),(p->future->ctx,s,id))
FUTURE(guid_other,guid_other_pool,(void*u,const ScenePool*s,uint64_t id,MarvelCookedGuid g,bool*out),(p->future->ctx,s,id,g,out))
FUTURE(guid_scene,guid_scene,(void*u,const Scene*s,MarvelCookedGuid g,bool*out),(p->future->ctx,s,g,out))
FUTURE(draw,owns_draw,(void*u,const MarvelStage01BodyInput*b,const AnimSet*s,unsigned v,unsigned i),(p->future->ctx,b,s,v,i))
FUTURE(hit,owns_admitted_hit,(void*u,const MarvelLooseParticlePoolOwner*o,const MarvelParticleFXNative*b,const Scene*s),(p->future->ctx,o,b,s))
FUTURE(rocket,owns_admitted_rocket,(void*u,const MarvelLooseParticlePoolOwner*o,const MarvelParticleFXNative*b,const Scene*s),(p->future->ctx,o,b,s))
FUTURE(initial_player,owns_initial_unselected_player,(void*u,const MarvelSourcePlayerManager*m,const MarvelSourcePlayer*x),(p->future->ctx,m,x))
#undef FUTURE
bool marvel_product_native_preload_bindings_prepare(MarvelProductNativePreloadBindings*p,const MarvelProductNativePreloadFutureOps*f,
 MarvelProductProcessCtor*c,MarvelProductFrontendDiscProvider*d,MarvelProductGlobalProvider*g,MarvelOriginalProductMessageSystem*m,
 MarvelProductBootWorkerOwner*w,MarvelProductPreloadLeaves*l,MarvelProductLocalNetwork*n,MarvelOriginalProductAudioApp*audio){
 if(!p||p->prepared||!c||!d||!g||!m||!w||!l||!n||!audio||!c->globals||!c->globals->constructed||
    g->source_bound||!g->render||!g->attack||!g->spawn||!d->global_active||!m->constructed||m->globals!=c->globals)return false;
 p->future=f;p->process=c;p->disc=d;p->provider=g;p->messages=m;p->generation=c->generation;p->prepared=true;
 atomic_store(&p->first_fault,NULL);SDL_AtomicSet(&p->first_fault_claimed,0);SDL_AtomicSet(&p->failed,0);
 if(!live(p)||!read_native("manifest/CommonFX.mfxb",1227,fx_sha,&p->fx_manifest)||
   !read_native("manifest/OriginalSourceReflection.mprf",7002,reflection_sha,&p->reflection_manifest)){fault(p,"actual native preload conversion receipts");return false;}
 p->worker_ops=(MarvelProductBootWorkerOwnerOps){p,context,inventory,cpu,suspend};
 p->common_ops=(MarvelProductCommonHooks){.ctx=p,.read_engine_flags=read_engine_flags,.animation_can=animation_can,.animation_deliver=animation_deliver,
   .animation_sound_qualify=animation_sound_qualify,.clear_source_parent_child=clear_source_parent_child,.sender_scene=sender_scene,.class_message=class_message,
   .owns_complete_common_channel=owns_complete_common_channel,.message_context=message_context,.message_game_info=message_game_info,.message_achievement=message_achievement,.fault=body_fault};
 p->character_ops=(MarvelProductCharacterWorkerExternal){.lifecycle=&p->common_ops,.ctx=p,.guid_other_pool=guid_other,.guid_current_scene=guid_scene,
   .owns_reached_draw=draw,.owns_admitted_rocket=rocket,.unlink_global_original_messages=unlink_hero,.fault=fault,.owns_initial_unselected_player=initial_player,.rocket_identity=&p->particle_identity};
 p->fx_ops=(MarvelAttackFXRuntimeMessageSystem){p,fx_can,fx_deliver};
 p->fallen_ops=(MarvelFallenHeroPoolSourceOps){.ctx=p,.unlink_original=unlink_fallen,.fault=fault};
 p->particle_identity=(MarvelLooseParticleIdentityOps){p,particle_scope,unlink_particle};
 p->assembly_ops=(MarvelProductPreloadAssemblyOps){.ctx=p,.workers=&p->worker_ops,.characters=&p->character_ops,.fx_messages=&p->fx_ops,
   .fallen_source=&p->fallen_ops,.hit_identity=&p->particle_identity,.unlink_fx_global_messages=unlink_fx,.owns_admitted_hit=hit,.read_spawn_published=spawn,.owns_reflection_manifest=reflection,.owns_other_pool=other};
 if(!marvel_product_preload_assembly_prepare(&p->assembly,&p->assembly_ops,c->globals,w,l,&c->source_context_state,
    c->boot,&g->render->renderer,n,g->attack,g->spawn,audio,p->fx_manifest,p->reflection_manifest,reflection_sha)){
   fault(p,"actual normal source preloader reservation");return false;
 }
 return true;
}

bool marvel_product_native_preload_attach_players(void*u,const MarvelProductGlobalServices*g)
{
 MarvelProductNativePreloadBindings*p=u;unsigned bits=0;
 if(!live(p)||g!=p->process->globals||SDL_ThreadID()!=p->process->thread||!p->provider->source_bound||
    !p->process->boot->global.initialized||!p->process->boot->global.receipts[MARVEL_GLOBAL_LOAD_ALL_SAVES]||
    !p->assembly.characters.runtime.completed||!p->assembly.characters.session.finished||
    p->assembly.characters.session.player_manager_attached||!g->data->players_ready||
    !marvel_source_preload_read(&p->assembly.workers->source,&bits)||bits!=63)return false;
 return marvel_product_character_worker_service_attach_players(&p->assembly.characters);
}

bool marvel_product_native_preload_read_initial_receipt(MarvelProductNativePreloadBindings*p,MarvelProductNativePreloadReceipt*out)
{
 if(!live(p)||!out||SDL_ThreadID()!=p->process->thread||!p->process->boot->global.initialized||
    !p->assembly.characters.session.player_manager_attached||p->assembly.characters.common.active)return false;
 const MarvelSourcePlayerManager*m=&p->process->globals->data->players;
 if(m->count||m->last_join){
    if(!marvel_source_players_owns_unselected(m,m->id))return false;
    size_t found=0;for(size_t i=0;i<MARVEL_SOURCE_MAX_PLAYERS;i++)if(m->rows[i].live){
       if(!initial_player(p,m,m->rows+i))return false;++found;
    }
    if(found!=m->count)return false;
 }else if(!marvel_source_players_owns_constructor(m,m->id,true))return false;
 MarvelProductPreloadAssembly*a=&p->assembly;unsigned bits=0;MarvelProductHeroPreloadReceipt h;
 if(!marvel_source_preload_read(&a->workers->source,&bits)||bits!=63||
    !marvel_product_hero_preload_still_live(&a->characters.session,&h)||!h.completed||
    !marvel_native_attack_owner_setup_live(&a->ordinary.attack,a->setup_receipt)||
    !marvel_attack_fx_runtime_still_live(&a->ordinary)||!marvel_original_global_pool_runtime_begin(&a->global))return false;
 MarvelProductNativePreloadReceipt r={.preload_bits=bits,.source_pools=(uint32_t)a->global.dictionary.count,
    .hero_bodies=(uint32_t)h.body_count,.hero_classes=(uint32_t)h.template_count,.hero_states=(uint32_t)h.physical_states,
    .rocket_bodies=(uint32_t)h.actual_rocket_bodies,.attack_init_pool_visits=(uint32_t)a->ordinary.attack.load_init_pool_visits,
    .attack_setup_rows=(uint32_t)a->setup_receipt->row_visits,.attack_setup_steps=(uint32_t)a->setup_receipt->step_visits,
    .attack_setup_pool_visits=(uint32_t)a->setup_receipt->pool_visits,.hero_unlinks=(uint32_t)p->hero_unlinks,
    .fx_unlinks=(uint32_t)p->fx_unlinks,.fallen_unlinks=(uint32_t)p->fallen_unlinks,
    .hit_unlinks=(uint32_t)p->hit_unlinks,.rocket_unlinks=(uint32_t)p->rocket_unlinks,.initial_participants=(uint32_t)m->count,.actual_player_manager_bound=true};
 bool ok=a->global.source_ctor_published&&a->global.source_singleton_identity&&a->global.source_preload_snapshot&&
    a->ordinary.source_singleton_id==a->attack->singleton&&a->ordinary.registered_count==4&&a->fallen.registered;
 for(size_t i=0;ok&&i<a->ordinary.registered_count;i++){
    const MarvelStage01AttackFXPool*b=a->ordinary.registered[i];
    if(!b||!b->pool_generation||!marvel_original_global_pool_runtime_owns(&a->global,&b->native_pool,b->pool_generation))ok=false;
    else{++r.ordinary_pools;r.ordinary_bodies+=(uint32_t)b->allocated_count;}
 }
 for(size_t i=0;ok&&i<4;i++){
    const MarvelLooseParticlePoolOwner*b=a->hits.pool+i;
    if(!b->registered||!marvel_gameinfo_hit_owner_class(&a->hits,&b->native_pool,b->pool_generation)||
       !marvel_original_global_pool_runtime_owns(&a->global,&b->native_pool,b->pool_generation))ok=false;
    else{++r.hit_pools;r.hit_bodies+=(uint32_t)b->native_pool.count;}
 }
 if(ok)ok=marvel_fallen_hero_pool_owns_class(&a->fallen,&a->fallen.pool,a->fallen.pool_generation)&&
    marvel_original_global_pool_runtime_owns(&a->global,&a->fallen.pool,a->fallen.pool_generation);
 if(ok)r.fallen_bodies=(uint32_t)a->fallen.count;
 if(!marvel_original_global_pool_runtime_end(&a->global))ok=false;
 if(!ok||r.source_pools!=26||r.ordinary_pools!=4||r.ordinary_bodies!=53||r.hit_pools!=4||r.hit_bodies!=80||r.fallen_bodies!=4||
    r.hero_bodies!=60||r.hero_classes!=15||r.hero_states!=2560||r.rocket_bodies!=16||r.attack_init_pool_visits!=43||
    r.attack_setup_rows!=576||r.attack_setup_steps!=156||r.attack_setup_pool_visits!=21||r.hero_unlinks!=120||h.global_unlinks!=120||
    r.fx_unlinks!=106||r.fallen_unlinks!=8||r.hit_unlinks!=160||r.rocket_unlinks!=32)return false;
 r.complete=true;*out=r;return true;
}
