#include "marvel_stage01_all_hero_worker_preflight.h"
#include "marvel_source_sha256.h"
#include "data.h"
#include <SDL.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

struct MarvelAllHeroWorkerPreflight {
 const MarvelAllHeroWorkerNativeOps *native;
 volatile uint32_t *progress; uint64_t serial,generation,manager,content_manager,character_manager,player_manager;
 SDL_threadID game_thread; SDL_mutex *pool_lock;
 bool prepared,worker_started,worker_entered,character_constructing,global_flag,failed;
 /* Source GameInfoBase..ctor(_difficulty=1), GameInfo..ctor MainMenuSaveState255,
  * ArcadeContinuesLeft1, actual empty randomized FX sequence list. No Init/Reset. */
 int32_t difficulty,arcade_continues; uint8_t main_menu_save_state;
 MarvelStage01ProductGlobalContent content;MarvelStage01ProductGlobalContentOps content_ops;
 MarvelStage01ProductGlobalData data;MarvelStage01ProductGlobalDataOps data_ops;
 MarvelProductFrontendContentOwner frontend;MarvelProductFrontendContentOps frontend_ops;
 MarvelRetainedAnimOwner master;
 MarvelOriginalGlobalPoolRuntime global;
 MarvelAttackFXRuntime ordinary;MarvelAttackFXRuntimeGlobalPools ordinary_pool_ops;MarvelAttackFXImmutableSourceOps immutable;
 MarvelParticleRuntimeOwner particle;MarvelParticleRuntimeGlobalPools particle_pool_ops;
 MarvelStage01ProductCommonOwner common;MarvelProductCommonHooks hooks;
 MarvelStage01CommonRuntimeActor *common_rows; MarvelProductCommonLink *links;
 MarvelSourcePreloadOwner workers;MarvelSourcePreloadOps worker_ops;
 MarvelProductHeroPreloadSession hero;MarvelProductHeroPreloadOps hero_ops;
 MarvelRocketParticleOwner *rocket;
 struct {uint64_t character,template_id;MarvelCookedBytes key;} templates[15];
 size_t template_count;
 MarvelCookedBytes engine,game,attack,bundle,particle_bundle,controller_manifest;
 uint64_t completion;MarvelProductHeroPreloadReceipt receipt;
};
static MarvelCookedBytes key(const char*s){return(MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&a.data==b.data&&a.size&&a.size==b.size;}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){
 if(!a.data||!b.data||a.size!=b.size)return false;
 for(size_t i=0;i<a.size;i++){uint8_t x=a.data[i],y=b.data[i];if(x=='\\')x='/';if(y=='\\')y='/';if(x!=y)return false;}return true;}
static void stage(MarvelAllHeroWorkerPreflight*s,uint32_t n){if(s&&s->progress)s->progress[0]=n;}
static bool fail(MarvelAllHeroWorkerPreflight*s,const char*m){if(s&&!s->failed){s->failed=true;if(s->native&&s->native->fault)s->native->fault(s->native->ctx,m);}return false;}
static bool live(const MarvelAllHeroWorkerPreflight*s){return s&&s->prepared&&!s->failed&&s->native&&s->generation&&s->serial&&s->game_thread;}
static bool worker_current(const MarvelAllHeroWorkerPreflight*s,const MarvelSourcePreloadWorker*w){
 return live(s)&&s->worker_started&&s->worker_entered&&w==s->workers.workers+MARVEL_PRELOAD_CHARACTER_MANAGER&&
   w->owner==&s->workers&&w->role==MARVEL_PRELOAD_CHARACTER_MANAGER&&w->id&&w->native_thread==SDL_ThreadID()&&
   SDL_AtomicGet((SDL_atomic_t*)&w->started)&&!SDL_AtomicGet((SDL_atomic_t*)&w->finished)&&!SDL_AtomicGet((SDL_atomic_t*)&w->failed);
}
static bool thread_read(void*u,uint64_t*out){
 MarvelAllHeroWorkerPreflight*s=u;SDL_threadID id=SDL_ThreadID();
 if(!live(s)||!out||(!id)||(id!=s->game_thread&&!worker_current(s,s->workers.workers+MARVEL_PRELOAD_CHARACTER_MANAGER)))return false;
 *out=(uint64_t)id;return true;}
static bool entered_thread(MarvelAllHeroWorkerPreflight*s){uint64_t id;return thread_read(s,&id);}
static bool epoch(void*u,uint64_t g){MarvelAllHeroWorkerPreflight*s=u;return live(s)&&g==s->generation;}
static bool owns_load(void*u,uint64_t g,MarvelCookedBytes k){
 MarvelAllHeroWorkerPreflight*s=u;return epoch(s,g)&&entered_thread(s)&&k.data&&k.size&&!s->common.active&&!s->common.room;}
static bool load(MarvelAllHeroWorkerPreflight*s,MarvelCookedBytes k,size_t cap,MarvelCookedBytes*out)
{return marvel_stage01_product_global_content_read(&s->content,k,cap,out)&&marvel_stage01_product_global_content_owns(&s->content,k,*out,s->generation);}
static bool owns_file(void*u,const char*k,MarvelCookedBytes b,uint64_t g){MarvelAllHeroWorkerPreflight*s=u;return epoch(s,g)&&marvel_stage01_product_global_content_owns(&s->content,key(k),b,g);}
static bool read_file(void*u,const char*k,MarvelCookedBytes*b,uint64_t*g){MarvelAllHeroWorkerPreflight*s=u;if(!g||!load(s,key(k),4u*1024u*1024u,b))return false;*g=s->generation;return true;}
static bool storage(void*u,uint64_t st,uint64_t g){MarvelAllHeroWorkerPreflight*s=u;return epoch(s,g)&&st==s->native->storage&&s->native->owns_native_storage(s->native->ctx,st);}
static bool constructing(void*u,uint64_t id){MarvelAllHeroWorkerPreflight*s=u;return live(s)&&s->character_constructing&&id==s->character_manager&&worker_current(s,s->workers.workers+MARVEL_PRELOAD_CHARACTER_MANAGER);}
static bool template_id(void*u,uint64_t character,MarvelCookedBytes k,bool beyond,uint64_t*out){
 MarvelAllHeroWorkerPreflight*s=u;
 if(!live(s)||!out||beyond||!worker_current(s,s->workers.workers+MARVEL_PRELOAD_CHARACTER_MANAGER)||!s->data.characters_loaded)return false;
 const MarvelStage01CharacterInfo*c=NULL;
 for(size_t i=0;i<s->data.catalog.count;i++)if(s->data.catalog.rows[i]->character_info==character){if(c)return false;c=s->data.catalog.rows[i];}
 if(!c||!eq(c->actor_template,k))return false;
 for(size_t i=0;i<s->template_count;i++)if(s->templates[i].character==character){if(!eq(s->templates[i].key,k))return false;*out=s->templates[i].template_id;return true;}
 if(s->template_count>=15||s->serial==UINT64_MAX)return false;
 size_t i=s->template_count++;s->templates[i].character=character;s->templates[i].key=c->actor_template;s->templates[i].template_id=++s->serial;
 *out=s->templates[i].template_id;return true;
}
/* Unreached original source services fail, not no-op success. */
static bool reject_step(void*u,MarvelSourceGlobalBootStep x){(void)u;(void)x;return false;}
static bool reject_ids2(void*u,uint64_t a,uint64_t b){(void)u;(void)a;(void)b;return false;}
static bool reject_ids3(void*u,uint64_t a,uint64_t b,uint64_t c){(void)u;(void)a;(void)b;(void)c;return false;}
static bool reject_save_req(void*u,unsigned a,unsigned b){(void)u;(void)a;(void)b;return false;}
static bool reject_save(void*u,const MarvelSourceSaveGame*p){(void)u;(void)p;return false;}
static bool reject_join(void*u,uint64_t v,unsigned p,uint64_t c,uint64_t s){(void)u;(void)v;(void)p;(void)c;(void)s;return false;}
static bool reject_player(void*u,const MarvelSourcePlayer*p){(void)u;(void)p;return false;}
static bool reject_mode(void*u,unsigned*out){(void)u;(void)out;return false;}
static bool reject_earlier(void*u,uint64_t s,uint64_t p,MarvelStage01EarlierSpawnView*v){(void)u;(void)s;(void)p;(void)v;return false;}
static bool reject_dlc(void*u,MarvelCookedBytes k,bool*v){(void)u;(void)k;(void)v;return false;}
static bool reject_stage(void*u,const MarvelStageDataObject*d){(void)u;(void)d;return false;}
static bool reject_resource_step(void*u,MarvelProductResourceStep p){(void)u;(void)p;return false;}
static bool reject_locale(void*u,MarvelCookedBytes*b){(void)u;(void)b;return false;}
static bool reject_language(void*u,int p){(void)u;(void)p;return false;}
static bool reject_bool(void*u,bool b){(void)u;(void)b;return false;}
static bool reject0(void*u){(void)u;return false;}
static bool reject_frame(void*u,uint64_t f){(void)u;(void)f;return false;}
static bool reject_context_view(void*u,const MarvelProductContentContext*c,const MarvelFrontendAnimLease*v){(void)u;(void)c;(void)v;return false;}
static bool reject_context_retired(void*u,const MarvelProductContentContext*c,const MarvelRetainedAnimAsset*a){(void)u;(void)c;(void)a;return false;}
static bool reject_promotion(void*u,const MarvelProductAnimatorSource*x,const MarvelRetainedAnimAsset*a){(void)u;(void)x;(void)a;return false;}
static bool master(void*u,const MarvelRetainedAnimOwner*m,uint64_t g){MarvelAllHeroWorkerPreflight*s=u;return epoch(s,g)&&m==&s->master&&m->accepted_manifest;}
static bool context_read(void*u,MarvelProductContentContext*out){MarvelAllHeroWorkerPreflight*s=u;if(!live(s)||!out||!s->content_manager)return false;
 *out=(MarvelProductContentContext){.manager=s->content_manager,.global=true};return true; }
static bool owns_context(void*u,const MarvelProductContentContext*c){MarvelProductContentContext a;return c&&context_read(u,&a)&&c->manager==a.manager&&c->context==0&&c->global;}
static bool resolve_anim(void*u,const MarvelProductContentContext*c,MarvelCookedBytes k,MarvelProductAnimatorSource*out){
 MarvelAllHeroWorkerPreflight*s=u;MarvelCookedBytes b={0};
 if(!out||!owns_context(u,c)||!load(s,k,4u*1024u*1024u,&b))return false;
 *out=(MarvelProductAnimatorSource){k,b,*c,s->generation};return true;}
static bool owns_anim(void*u,const MarvelProductAnimatorSource*a){MarvelAllHeroWorkerPreflight*s=u;return a&&owns_context(u,&a->owner)&&a->source_generation==s->generation&&marvel_stage01_product_global_content_owns(&s->content,a->key,a->decoded,a->source_generation);}
static bool adopted(void*u,const MarvelProductAnimatorSource*x,const MarvelRetainedAnimAsset*a){MarvelAllHeroWorkerPreflight*s=u;return a&&owns_anim(u,x)&&same(a->source_data,x->decoded)&&a->source_generation==s->generation&&
 (a->paged?marvel_retained_anim_owns_paged(&s->master,a):marvel_retained_anim_owns(&s->master,a));}
static bool native_boundary(void*u,const MarvelProductAnimatorSource*x,bool paged){MarvelAllHeroWorkerPreflight*s=u;return owns_anim(u,x)&&entered_thread(s)&&s->native->owns_native_load(s->native->ctx,paged);}
static bool global_flags(void*u,MarvelProductEngineFlags*out){MarvelAllHeroWorkerPreflight*s=u;if(!live(s)||!out||s->common.active||s->common.room)return false;
 *out=(MarvelProductEngineFlags){.use_global_content=s->global_flag,.loading=gContextLoading};return true;}
static bool set_global(void*u,bool b){MarvelAllHeroWorkerPreflight*s=u;if(!live(s)||!entered_thread(s))return false;s->global_flag=b;return true;}
static bool own_globals(void*u,MarvelCookedBytes e,MarvelCookedBytes g,uint64_t gen){
 MarvelAllHeroWorkerPreflight*s=u;return epoch(s,gen)&&same(e,s->engine)&&same(g,s->game)&&owns_file(u,"Global/EngineSettings",e,gen)&&owns_file(u,"Global/GameSettings",g,gen);}
static bool own_worker_flags(void*u){MarvelAllHeroWorkerPreflight*s=u;return worker_current(s,s->workers.workers+MARVEL_PRELOAD_CHARACTER_MANAGER);}
static bool source_worker(void*u,const MarvelSourcePreloadWorker*w,const MarvelStage01ProductGlobalData*d){MarvelAllHeroWorkerPreflight*s=u;return d==&s->data&&worker_current(s,w);}
static bool game_thread(void*u){MarvelAllHeroWorkerPreflight*s=u;return live(s)&&SDL_ThreadID()==s->game_thread;}
static bool difficulty(void*u,int32_t*out){MarvelAllHeroWorkerPreflight*s=u;if(!own_worker_flags(u)||!out||s->main_menu_save_state!=255||s->arcade_continues!=1)return false;*out=s->difficulty;return true;}
static bool renderer(void*u,float*w,float*h){MarvelAllHeroWorkerPreflight*s=u;return own_worker_flags(u)&&s->native->read_original_renderer_size(s->native->ctx,w,h);}
static bool no_scene_source(const void*u,const MarvelParticleFXSource*p){(void)u;(void)p;return false;}
static bool lock_begin(void*u){return SDL_LockMutex((SDL_mutex*)u)==0;}
static bool lock_end(void*u){return SDL_UnlockMutex((SDL_mutex*)u)==0;}
static bool other_pool(void*u,const ScenePool*p,uint64_t gen){MarvelAllHeroWorkerPreflight*s=u;return live(s)&&s->rocket&&marvel_rocket_particle_owner_class(s->rocket,p,gen);}
static bool attach_rocket(void*u,MarvelOriginalGlobalPoolRuntime*g,MarvelRocketParticleOwner*r){
 MarvelAllHeroWorkerPreflight*s=u;if(!own_worker_flags(u)||g!=&s->global||!r||!r->prepared||s->rocket)return false;s->rocket=r;return true;}
static bool guid_eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool guid_peer(void*u,MarvelCookedGuid id,bool*out){
 MarvelAllHeroWorkerPreflight*s=u;if(!live(s)||!out||!marvel_original_global_pool_runtime_begin(&s->global))return false;
 bool found=false,ok=true;
 /* Original source global peers all actual registered FX/Particle bodies.
  * Hero/Rocket per-instance domain checked separately by source session. */
 for(size_t k=0;k<s->ordinary.registered_count&&ok;k++){
  const MarvelStage01AttackFXPool*p=s->ordinary.registered[k];
  if(!p||!marvel_stage01_attack_fx_pool_owns(&s->ordinary.pools,key(p->key),p->allocated_count,true)) {ok=false;break;}
  for(int i=0;i<p->allocated_count;i++){const MarvelAttackFXRuntimeBody*b=&s->ordinary.body[k][i];
   if(b->fx!=p->bodies+i||!b->source_bound){ok=false;break;}found|=guid_eq(b->input.prefix.id,id);}
 }
 if(ok&&s->particle.pool_generation){
  if(!marvel_particle_runtime_owns_spawnbin(&s->particle,key("FX\\SpawnBin"),5,true))ok=false;
  else found|=guid_eq(s->particle.spawn_bin.prefix.id,id);
 }
 bool end=marvel_original_global_pool_runtime_end(&s->global);*out=found;return ok&&end;
}
static void fault(void*u,const char*m){fail(u,m);}
static void common_fault(void*u,const SceneObject*o,const char*m){(void)o;fail(u,m);}
static bool digest(const char*s,uint8_t out[32]){
 if(strlen(s)!=64)return false;for(unsigned i=0;i<32;i++){unsigned v=0;for(unsigned j=0;j<2;j++){unsigned char c=s[2*i+j];if(c>='0'&&c<='9')v=v*16+c-'0';else if(c>='a'&&c<='f')v=v*16+c-'a'+10;else return false;}out[i]=(uint8_t)v;}return true;}
static bool native_manifest(const char*p,const char*sha,MarvelCookedBytes*out){
 size_t n=0;uint8_t expected[32],actual[32];const void*b=dataReadFile(p,&n);
 if(!b||!n||!digest(sha,expected))return false;marvel_source_sha256(b,n,actual);
 if(memcmp(expected,actual,32))return false;*out=(MarvelCookedBytes){b,n};return true;}
static bool prepare_global(MarvelAllHeroWorkerPreflight*s){
 s->content_ops=(MarvelStage01ProductGlobalContentOps){s,epoch,owns_load};
 if(!marvel_stage01_product_global_content_prepare(&s->content,&s->content_ops,s->generation)||
    !load(s,key("Global/EngineSettings"),262144,&s->engine)||!load(s,key("Global/GameSettings"),524288,&s->game))return false;
 s->data_ops=(MarvelStage01ProductGlobalDataOps){.ctx=s,.owns_source_visit=reject_step,.owns_character_manager_construct=constructing,
   .owns_storage=storage,.owns_fresh_settings=reject_ids2,.owns_controller_visit=reject_ids3,.owns_controller_tick=reject_ids2,
   .owns_initial_player_save_request=reject_save_req,.owns_missing_save_completion=reject_save,.send_save_done_loading9=reject_save,
   .owns_actual_join=reject_join,.send_player_added3=reject_player,.read_actual_game_mode=reject_mode,.energy_bar_filled=reject_player,
   .write_player_packet10=reject_player,.read_earlier_spawn_view=reject_earlier,.resolve_template_identity=template_id,
   .read_source_dlc_unlocked=reject_dlc,.owns_stage_selection=reject_stage};
 if(!marvel_stage01_product_global_data_prepare(&s->data,&s->data_ops,&s->content,s->engine,s->game,s->native->storage,&s->serial))return false;
 stage(s,2);
 MarvelCookedBytes art={0};uint8_t controller_sha[32];
 if(!native_manifest("manifest/ProductAssets.manb","ec76cc7efa2d17898d372e464ba5f9d7b76a366bff155fbcc3b81dea079bcae3",&art)||
    !marvel_retained_anim_manifest_read(&s->master,art)||!native_manifest("manifest/ScopeController.mcbt","98a85173f06e8e6f29d8b2dbf2a5eae2d8a0195338460a455b69de47a0c21873",&s->controller_manifest)||
    !digest("98a85173f06e8e6f29d8b2dbf2a5eae2d8a0195338460a455b69de47a0c21873",controller_sha))return false;
 s->frontend_ops=(MarvelProductFrontendContentOps){.ctx=s,.owns_epoch=epoch,.owns_reached_resource_step=reject_resource_step,
  .read_cooked=read_file,.owns_cooked=owns_file,.read_actual_os_locale=reject_locale,.owns_actual_language_change=reject_language,
  .set_actual_japanese=reject_bool,.send_actual_language_changed=reject0,.owns_native_manifest=master,.read_actual_context=context_read,
  .resolve_animator=resolve_anim,.owns_animator=owns_anim,.owns_adopted_master=adopted,.owns_native_load_boundary=native_boundary,
  .owns_context=owns_context,.owns_view_release=reject_context_view,.owns_context_retired=reject_context_retired,
  .owns_completed_frame=reject_frame,.owns_promotion=reject_promotion,.owns_global_retired=reject_frame};
 if(!marvel_product_frontend_content_prepare(&s->frontend,&s->frontend_ops,s->generation,&s->serial,"D:/Marvel",&s->master,64,s->controller_manifest,controller_sha))return false;
 stage(s,3);
 s->pool_lock=SDL_CreateMutex();
 if(!s->pool_lock||!marvel_original_global_pool_runtime_prepare_source_empty(&s->global,s->generation,s,thread_read,other_pool,s->pool_lock,lock_begin,lock_end))return false;
 if(!native_manifest("manifest/CommonFX.mfxb","8ee724d6da6c6f0528b54ebc83d07773db9c322edd4deeb30537a0e7b59cdc47",&s->bundle)||
    !load(s,key("Attacks/Attacks"),2u*1024u*1024u,&s->attack)||
    !marvel_attack_fx_runtime_prepare_pools(&s->ordinary,s->game,s->bundle,s->generation,NULL))return false;
 s->immutable=(MarvelAttackFXImmutableSourceOps){s,owns_file};
 s->ordinary_pool_ops=(MarvelAttackFXRuntimeGlobalPools){&s->global,marvel_original_global_pool_runtime_begin,marvel_original_global_pool_runtime_end,marvel_original_global_pool_runtime_register,marvel_original_global_pool_runtime_owns};
 if(!marvel_original_global_pool_runtime_begin(&s->global))return false;
 bool ok=marvel_original_global_pool_runtime_attach_source_ordinary(&s->global,&s->ordinary)&&marvel_attack_fx_runtime_bind_global_pools(&s->ordinary,&s->ordinary_pool_ops)&&
    marvel_attack_fx_runtime_attach_attack_catalog(&s->ordinary,s->attack,s->game)&&marvel_attack_fx_runtime_bind_immutable_source(&s->ordinary,&s->immutable);
 if(!marvel_original_global_pool_runtime_end(&s->global)||!ok)return false;
 const char*fx[]={"FX\\SlowFX","FX\\Webbed","FX\\CosmicHold","FX\\HealthRegen"};
 const char*anim[]={"Animations/FX/Status/Slowed/Slowed","Animations/FX/Status/Webbed/Webbed","Animations/FX/Status/Cosmic/Cosmic","Animations/FX/Status/Regen/Regen"};
 for(size_t i=0;i<4;i++){char path[96];MarvelCookedBytes a={0},b={0};snprintf(path,sizeof path,"Actor2d/%s",fx[i]);
  if(!load(s,key(path),8192,&a)||!load(s,key(anim[i]),65536,&b)||!marvel_attack_fx_runtime_load(&s->ordinary,key(fx[i]),a,b))return false;dataDecodeFinish();}
 if(!marvel_attack_fx_runtime_init(&s->ordinary))return false;
 stage(s,4);
 if(!native_manifest("manifest/ParticleAssets.mpab","0573dc23fb202dcf30fa235764e82c69a41fd41dfb58f300306a7b41b2983183",&s->particle_bundle)||
    !marvel_particle_runtime_prepare(&s->particle,s->particle_bundle,s->generation,s,no_scene_source))return false;
 s->particle_pool_ops=(MarvelParticleRuntimeGlobalPools){&s->global,marvel_original_global_pool_runtime_begin,marvel_original_global_pool_runtime_end,marvel_original_global_pool_runtime_register,marvel_original_global_pool_runtime_owns,&s->serial};
 if(!marvel_original_global_pool_runtime_begin(&s->global))return false;
 ok=marvel_original_global_pool_runtime_attach_source_particle(&s->global,&s->particle)&&marvel_particle_runtime_bind_global_pools(&s->particle,&s->particle_pool_ops);
 if(!marvel_original_global_pool_runtime_end(&s->global)||!ok)return false;
 /* Actual SpawnBin-only source project and animator: other native room FX
  * remain unreached in this isolated eager source worker. */
 MarvelCookedBytes a={0},b={0},c={0};
 if(!load(s,key("Animations/Particles/Garbage/Garbage"),65536,&a)||!marvel_particle_runtime_load_animator(&s->particle,key("Animations/Particles/Garbage/Garbage"),a)||
    !load(s,key("Particles/SpawnBin"),32768,&b)||!marvel_particle_runtime_load_project(&s->particle,key("Particles\\SpawnBin"),b)||
    !load(s,key("Actor2d/FX/SpawnBin"),8192,&c)||!marvel_particle_runtime_load_spawnbin(&s->particle,c))return false;
 dataDecodeFinish();
 return !s->particle.pool_generation&&s->ordinary.add_visits==43&&s->ordinary.registered_count==3;
}
static bool owns_manager(void*u,uint64_t m,uint64_t g){MarvelAllHeroWorkerPreflight*s=u;return epoch(s,g)&&m==s->manager;}
static bool reject_source_start(void*u,uint64_t m,uint64_t g){(void)u;(void)m;(void)g;return false;}
static bool reject_inventory(void*u,const MarvelOriginalPreloadRole*r,size_t n){(void)u;(void)r;(void)n;return false;}
static bool enter(void*u,const MarvelSourcePreloadWorker*w,bool type2){
 MarvelAllHeroWorkerPreflight*s=u;if(!live(s)||!s->worker_started||s->worker_entered||type2||w!=s->workers.workers+MARVEL_PRELOAD_CHARACTER_MANAGER||
   w->owner!=&s->workers||w->native_thread!=SDL_ThreadID()||w->role!=MARVEL_PRELOAD_CHARACTER_MANAGER||!w->id||!SDL_AtomicGet((SDL_atomic_t*)&w->started))return false;
 s->worker_entered=true;return true;}
static bool owns_worker(void*u,const MarvelSourcePreloadWorker*w){return worker_current(u,w);}
static bool reject_singleton(void*u,MarvelOriginalPreloadRole r,bool*out){(void)u;(void)r;(void)out;return false;}
static bool visit(void*u,const MarvelSourcePreloadWorker*w,size_t i,MarvelOriginalPreloadResult*result,uint64_t*out){
 MarvelAllHeroWorkerPreflight*s=u;
 if(!worker_current(s,w)||i||!result||!out||s->completion)return false;
 stage(s,6);s->character_constructing=true;s->character_manager=++s->serial;
 bool ok=marvel_stage01_product_global_character_manager(&s->data,s->character_manager);s->character_constructing=false;
 /* Actual empty source native PlayerManager ctor only, needed for stable
  * canonical ownership; zero participants, no AddPlayer or Save/EULA. */
 if(!ok)return fail(s,"actual CharacterManager source inventory");s->player_manager=++s->serial;
 if(!marvel_stage01_product_global_players_prepare(&s->data,s->player_manager))return fail(s,"actual empty PlayerManager source");
 stage(s,7);
 s->common_rows=calloc(60,sizeof*s->common_rows);s->links=calloc(2048,sizeof*s->links);
 if(!s->common_rows||!s->links)return fail(s,"native physical common storage");
 s->hooks=(MarvelProductCommonHooks){.ctx=s,.read_engine_flags=global_flags,.set_use_global_content=set_global,.owns_precontext_globals=own_globals,
    .owns_precontext_worker=own_worker_flags,.fault=common_fault};
 if(!marvel_stage01_product_common_prepare_precontext(&s->common,s->engine,s->game,&s->hooks,&s->ordinary,&s->particle,&s->master,s->common_rows,60,&s->serial,s->links,2048))return fail(s,"actual source precontext common");
 stage(s,8);s->hero_ops=(MarvelProductHeroPreloadOps){.ctx=s,.owns_actual_character_worker=source_worker,.owns_actual_game_thread=game_thread,.read_original_difficulty=difficulty,
   .read_actual_renderer_size=renderer,.guid_exists_other_global=guid_peer,.attach_actual_rocket_owner=attach_rocket,.fault=fault};
 s->hero.progress=s->progress?s->progress+1:NULL;
 if(!marvel_product_hero_preload_prepare(&s->hero,&s->hero_ops,w,&s->data,&s->frontend,&s->common,&s->global,60,&s->serial)||
    !marvel_product_hero_preload_run(&s->hero,&s->receipt))return fail(s,"actual original CharacterManager.Setup worker");
 if(!s->receipt.completed||s->receipt.body_count!=60||!marvel_particle_runtime_owns_global_spawnbin(&s->particle,key("FX\\SpawnBin"),5,true))return fail(s,"actual full Player pool and same global SpawnBin");
 s->completion=++s->serial;*out=s->completion;*result=MARVEL_PRELOAD_FINISHED;stage(s,9);return true;
}
static bool result(void*u,const MarvelSourcePreloadWorker*w,size_t i,MarvelOriginalPreloadResult r,uint64_t id){MarvelAllHeroWorkerPreflight*s=u;return worker_current(s,w)&&!i&&r==MARVEL_PRELOAD_FINISHED&&id&&id==s->completion&&s->receipt.completed;}
static bool complete(void*u,const MarvelSourcePreloadWorker*w,size_t n,uint64_t id){
 MarvelAllHeroWorkerPreflight*s=u;return live(s)&&w==s->workers.workers+MARVEL_PRELOAD_CHARACTER_MANAGER&&w->id==s->receipt.worker_id&&
    !n&&id==s->completion&&id&&s->receipt.completed&&s->receipt.body_count==60&&
    w->owner==&s->workers&&s->hero.finished&&s->hero.receipt.completed&&s->data.players.count==0;
}
static bool reject_suspend(void*u,uint64_t m,bool b){(void)u;(void)m;(void)b;return false;}
static bool owns_scope(void*u,const MarvelSourcePreloadOwner*o){MarvelAllHeroWorkerPreflight*s=u;return live(s)&&game_thread(s)&&o==&s->workers&&s->worker_started&&s->global.prepared&&s->ordinary.attack.init_complete&&!s->particle.pool_generation&&!s->common.prepared;}
MarvelAllHeroWorkerPreflight *marvel_all_hero_worker_create(const MarvelAllHeroWorkerNativeOps*o,volatile uint32_t*progress){
 if(!o||!o->ctx||!o->storage||!o->owns_native_storage||!o->read_original_renderer_size||!o->owns_native_load||!o->fault)return NULL;
 MarvelAllHeroWorkerPreflight*s=calloc(1,sizeof*s);if(!s)return NULL;
 s->native=o;s->progress=progress;s->game_thread=SDL_ThreadID();s->generation=++s->serial;s->manager=++s->serial;s->content_manager=++s->serial;
 s->difficulty=1;s->arcade_continues=1;s->main_menu_save_state=255;s->prepared=true;return s;
}
bool marvel_all_hero_worker_run(MarvelAllHeroWorkerPreflight*s,MarvelProductHeroPreloadReceipt*out){
 if(!live(s)||!out||!game_thread(s)||s->worker_started||gContextLoading)return false;stage(s,1);
 if(!prepare_global(s))return fail(s,"actual retained source global prerequisites");stage(s,5);
 s->worker_ops=(MarvelSourcePreloadOps){s,owns_manager,reject_source_start,reject_inventory,enter,owns_worker,reject_singleton,visit,result,complete,reject_suspend};
 if(!marvel_source_preload_prepare(&s->workers,&s->worker_ops,s->manager,s->generation,&s->serial))return fail(s,"actual source worker owner");
 s->worker_started=true;
 if(!marvel_source_preload_start_character_scope(&s->workers,s,owns_scope)||!marvel_source_preload_join_character_scope(&s->workers))return fail(s,"actual native CharacterManager worker execution");
 /* Actual source worker has finished and native SDL thread joined, no
  * other preload bit. Return its independent in-thread physical receipt. */
 if(SDL_AtomicGet(&s->workers.bits)||!s->receipt.completed||!complete(s,s->workers.workers+MARVEL_PRELOAD_CHARACTER_MANAGER,0,s->completion))return fail(s,"actual source isolated completion");
 *out=s->receipt;stage(s,10);return true;
}
