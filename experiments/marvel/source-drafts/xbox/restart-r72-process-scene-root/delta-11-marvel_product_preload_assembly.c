#include "marvel_product_preload_assembly.h"
#include "marvel_product_source_singletons.h"
#include "marvel_stage01_native_boot_runtime.h"
#include <string.h>
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "marvel_product_process_ctor.h"
#endif
static MarvelCookedBytes k(const char*s){return(MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
typedef struct MarvelPreloadAssetVisit {MarvelCookedBytes key;bool native,paged;} MarvelPreloadAssetVisit;
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){
 if(!a.data||!b.data||!a.size||a.size!=b.size)return false;
 for(size_t i=0;i<a.size;i++)if((a.data[i]=='\\'?'/':a.data[i])!=(b.data[i]=='\\'?'/':b.data[i]))return false;
 return true;
}
static bool live(MarvelProductPreloadAssembly*p){return p&&p->prepared&&!p->failed&&p->source&&p->globals&&p->globals->constructed&&!p->globals->failed&&p->context&&p->context->generation==p->globals->generation;}
static bool role(MarvelProductPreloadAssembly*p,MarvelOriginalPreloadRole r){return live(p)&&marvel_product_boot_worker_owner_current_role(p->workers,r);}
static bool next(MarvelProductPreloadAssembly*p,uint64_t*out){
 if(!live(p)||!out||!marvel_product_global_services_identity_begin(p->globals))return false;
 bool ok=*p->globals->serial!=UINT64_MAX;if(ok)*out=++*p->globals->serial;
 return marvel_product_global_services_identity_end(p->globals)&&ok;
}
/* worker_load_inner opens the genuine global boot-source ownership
 * proof before retiring or registering any context. AttackList's
 * published source owner validates the exact real global dictionary
 * under its own recursive mutex. Admit only this actual loader
 * occurrence, not general AddPool mutation or an invented worker role.
 * The original pool constructors, source writes, and AddPool visits
 * retain all their independently authenticated occurrence checks. */
static bool loader_thread(const MarvelProductPreloadAssembly*p,bool unwind)
{
    const MarvelProductContextState*c=p?p->context:NULL;
    const MarvelStage01NativeBootRuntime*b=c?c->boot:NULL;
    if(!p||!p->prepared||!p->workers||!p->globals||!c||!b||
       c->globals!=p->globals||p->globals->preload!=&p->workers->source||
       c->manager!=p->workers->source.manager||c->generation!=b->generation||
       c->generation!=p->globals->generation||
       SDL_AtomicGet((SDL_atomic_t*)&b->source_loader_progress)!=10||
       !b->worker.worker_tls||SDL_TLSGet(b->worker.worker_tls)!=&b->worker||
       !marvel_stage01_native_boot_load_on_worker((void*)&b->worker,b->worker.worker,&b->worker.request))return false;
    if(unwind)return true; /* only caller's existing physical scope can exit */
    return SDL_AtomicGet((SDL_atomic_t*)&p->workers->source.suspended)==1&&
       marvel_product_context_state_owns_loader_wait(c,b,b->worker.worker,b->worker.request.ticket,
           b->worker.request.source_context,b->worker.request.target);
}
static bool retire_thread(const MarvelProductPreloadAssembly*p,uint64_t current)
{
 /* A root/worker source fault must not strand the actual native pool
  * mutex. This callback is entered with that real mutex held; a failed
  * assembly may prove only the thread already owning a nonempty source
  * dictionary scope, never a fresh source operation. Worker ownership
  * comes from the original stable native worker registry, not a guessed
  * thread or a positive result from the now-failed normal live gate. */
 if(!p||!p->prepared||!current||!p->global.dictionary.scope_depth||
    p->global.dictionary.scope_thread!=current)return false;
 if(current==p->game_thread||loader_thread(p,true))return true;
 MarvelProductBootWorkerOwner*w=p->workers;
 if(!w||!w->prepared||w->globals!=p->globals||!w->registry||
    w->source.generation!=p->globals->generation||SDL_LockMutex(w->registry))return false;
 bool found=false;
 for(unsigned i=0;i<MARVEL_PRELOAD_ROLE_COUNT;i++){
    const MarvelProductBootWorkerRow*r=w->row+i;const MarvelSourcePreloadWorker*q=w->source.workers+i;
    if(r->registered&&r->worker==q&&r->id&&r->id==q->id&&q->owner==&w->source&&q->role==i&&
       r->thread==current&&q->native_thread==current&&SDL_AtomicGet((SDL_atomic_t*)&q->started)&&
       !SDL_AtomicGet((SDL_atomic_t*)&q->finished)){found=true;break;}
 }
 return SDL_UnlockMutex(w->registry)==0&&found;
}
static bool current_thread(void*u,uint64_t*out){
 MarvelProductPreloadAssembly*p=u;if(!p||!out)return false;uint64_t current=SDL_ThreadID();if(!current)return false;
 bool ok=false;
 if(live(p)){
    ok=current==p->game_thread||loader_thread(p,false);
    for(unsigned i=0;!ok&&i<MARVEL_PRELOAD_ROLE_COUNT;i++)ok=role(p,(MarvelOriginalPreloadRole)i);
 }
 if(!ok)ok=retire_thread(p,current);
 if(ok)*out=current;return ok;
}
static bool owns_other(void*u,const ScenePool*b,uint64_t id){
 MarvelProductPreloadAssembly*p=u;return live(p)&&
 (marvel_gameinfo_hit_owner_class(&p->hits,b,id)||marvel_fallen_hero_pool_owns_class(&p->fallen,b,id)||
 (p->source->owns_other_pool&&p->source->owns_other_pool(p->source->ctx,b,id)));
}
static bool pool_ctor(void*u,MarvelOriginalPoolGetterVisit v,uint64_t*out){
 MarvelProductPreloadAssembly*p=u;
 bool ok=v==MARVEL_POOL_GETTER_PRELOAD_ITERATOR?role(p,MARVEL_PRELOAD_POOL):
 v==MARVEL_POOL_GETTER_HERO_ADD?role(p,MARVEL_PRELOAD_CHARACTER_MANAGER):
 (marvel_product_global_services_step_current(p->globals,MARVEL_GLOBAL_ATTACK_LIST)&&SDL_ThreadID()==p->game_thread)||
 role(p,MARVEL_PRELOAD_ATTACK_LIST)||role(p,MARVEL_PRELOAD_CHARACTER_MANAGER)||role(p,MARVEL_PRELOAD_GAME_INFO);
 return ok&&next(p,out);
}
static bool ensure_fx(void*u){return marvel_original_global_pool_runtime_ensure_source_singleton(u,MARVEL_POOL_GETTER_ATTACK_ADD);}
static bool owns_asset(void*u,MarvelCookedBytes key,MarvelCookedBytes v,uint64_t gen){
 MarvelProductPreloadAssembly*p=u;
 if(!live(p)||!key.data||!key.size)return false;
 if(key.size>=3&&key.data[0]=='F'&&key.data[1]=='X'&&(key.data[2]=='/'||key.data[2]=='\\')){
    char path[192]="Actor2d/";if(key.size>=sizeof path-8)return false;
    memcpy(path+8,key.data,key.size);path[8+key.size]=0;
    return marvel_stage01_product_global_content_owns(p->globals->content,k(path),v,gen);
 }
 return marvel_stage01_product_global_content_owns(p->globals->content,key,v,gen);
}
static bool immutable(void*u,const char*key,MarvelCookedBytes v,uint64_t gen){return key&&owns_asset(u,k(key),v,gen);}
static bool pool_scope(MarvelProductPreloadAssembly*p){return live(p)&&marvel_product_collision_flags_owns_pool_scope(&p->collision);}
static bool reached_attack_alloc(void*u,const MarvelAttackFXRuntime*r,MarvelCookedBytes key,int32_t n,bool persist){
 MarvelProductPreloadAssembly*p=u;return pool_scope(p)&&r==&p->ordinary&&persist&&
 ((n==5&&eq(key,k("FX\\HealthRegen"))&&role(p,MARVEL_PRELOAD_CHARACTER_MANAGER))||
  (n==16&&(eq(key,k("FX\\SlowFX"))||eq(key,k("FX\\Webbed"))||eq(key,k("FX\\CosmicHold")))&&
   ((SDL_ThreadID()==p->game_thread&&marvel_product_global_services_step_current(p->globals,MARVEL_GLOBAL_ATTACK_LIST))||
     role(p,MARVEL_PRELOAD_ATTACK_LIST)||role(p,MARVEL_PRELOAD_CHARACTER_MANAGER)||role(p,MARVEL_PRELOAD_GAME_INFO))));
}
static bool owns_fx_identity(void*u,const MarvelAttackFXRuntime*r,const MarvelStage01AttackFXPoolResource*res,const FX*x,bool disposed)
{
 MarvelProductPreloadAssembly*p=u;MarvelProductContextSnapshot s={0};bool disabled=false;
 if(!pool_scope(p)||!r||r!=&p->ordinary||!res||!res->input||!x||
    r->pools.count>=MARVEL_ATTACK_FX_ASSET_COUNT||!marvel_product_context_state_read(p->context,&s)||!s.use_global_content||
    !marvel_product_collision_flags_read(&p->collision,&disabled)||!disabled)return false;
 const MarvelStage01AttackFXPool*b=r->pools.pools+r->pools.count;
 bool member=false;if(!b->bodies||b->allocated_count<1||b->allocated_count>16||res!=&b->resource||!b->persistent)return false;
 for(int i=0;i<b->allocated_count;i++)if(x==b->bodies+i)member=true;
 if(!member||!eq(k(b->key),res->input->actor_key)||
    !reached_attack_alloc(p,r,res->input->actor_key,b->allocated_count,b->persistent)||
    !marvel_attack_fx_assets_owns_resource(&p->ordinary.assets,res))return false;
 return disposed?(x->obj.initialized&&x->obj.disposed&&x->obj.pooled):!x->obj.initialized;
}
static bool unlink_fx_global(void*u,const MarvelAttackFXRuntime*r,const MarvelStage01AttackFXPoolResource*res,FX*x,uint64_t id,bool ctor){
 MarvelProductPreloadAssembly*p=u;
 return owns_fx_identity(p,r,res,x,!ctor)&&id&&p->source->unlink_fx_global_messages&&
    p->source->unlink_fx_global_messages(p->source->ctx,r,res,x,id,ctor);
}
bool marvel_product_preload_assembly_owns_global_write(MarvelProductPreloadAssembly*p,bool value){
 (void)value;
 return live(p)&&(role(p,MARVEL_PRELOAD_CHARACTER_MANAGER)||pool_scope(p));
}
bool marvel_product_preload_assembly_owns_reached_asset(MarvelProductPreloadAssembly*p,uint64_t gen,MarvelCookedBytes key){
 if(!live(p)||gen!=p->globals->generation||!key.data||!key.size)return false;
 const MarvelPreloadAssetVisit *current=SDL_TLSGet(p->asset_tls);
 if(current&&eq(key,current->key))return true;
 if(role(p,MARVEL_PRELOAD_AUDIO))return p->audio&&p->audio->audio&&
    marvel_original_product_audio_owns_sound_settings_read(p->audio->audio,gen,key);
 return role(p,MARVEL_PRELOAD_CHARACTER_MANAGER)&&marvel_product_hero_preload_owns_reached_asset(&p->characters.session,key);
}
bool marvel_product_preload_assembly_owns_native_asset_visit(MarvelProductPreloadAssembly*p,uint64_t gen,MarvelCookedBytes key,bool paged){
 if(!live(p)||gen!=p->globals->generation)return false;
 const MarvelPreloadAssetVisit*v=SDL_TLSGet(p->asset_tls);
 if(v&&eq(key,v->key))return v->native&&v->paged==paged;
 return role(p,MARVEL_PRELOAD_CHARACTER_MANAGER)&&marvel_product_hero_preload_owns_native_asset_visit(&p->characters.session,key,paged);
}
bool marvel_product_preload_assembly_current_worker(MarvelProductPreloadAssembly*p,uint64_t gen){
 if(!live(p)||gen!=p->globals->generation)return false;
 for(unsigned i=0;i<MARVEL_PRELOAD_ROLE_COUNT;i++)if(role(p,(MarvelOriginalPreloadRole)i))return true;
 return false;
}
static bool read_fx(void*u,MarvelCookedBytes template_key,MarvelCookedBytes key,uint64_t gen,MarvelCookedBytes*out){
 MarvelProductPreloadAssembly*p=u;MarvelProductContextSnapshot s={0};bool disable=false;
 if(!live(p)||!pool_scope(p)||!template_key.data||!template_key.size||!out||gen!=p->globals->generation||
    SDL_TLSGet(p->asset_tls)||!marvel_product_context_state_read(p->context,&s)||!s.use_global_content||
    !marvel_product_collision_flags_read(&p->collision,&disable)||!disable)return false;
 MarvelPreloadAssetVisit visit={.key=key};if(SDL_TLSSet(p->asset_tls,&visit,NULL))return false;
 bool ok=marvel_stage01_product_global_content_read(p->globals->content,key,65536,out)&&owns_asset(p,key,*out,gen);
 return SDL_TLSSet(p->asset_tls,NULL,NULL)==0&&ok;
}
static bool attack_read(void*u,const char*key,MarvelCookedBytes*out,uint64_t*id){
 MarvelProductPreloadAssembly*p=u;
 if(!live(p)||SDL_ThreadID()!=p->game_thread||!eq(k(key),k("Attacks/Attacks"))||SDL_TLSGet(p->asset_tls)||
    !marvel_product_global_services_step_current(p->globals,MARVEL_GLOBAL_ATTACK_LIST))return false;
 MarvelPreloadAssetVisit actual={.key=k(key)};if(SDL_TLSSet(p->asset_tls,&actual,NULL))return false;
 bool ok=marvel_stage01_product_global_content_read(p->globals->content,k(key),2u*1024u*1024u,out)&&
    owns_asset(p,k(key),*out,p->globals->generation)&&next(p,id);
 return SDL_TLSSet(p->asset_tls,NULL,NULL)==0&&ok;
}
static bool attack_owns(void*u,const char*key,MarvelCookedBytes raw,uint64_t id){
 MarvelProductPreloadAssembly*p=u;return id&&id==p->attack->content&&eq(k(key),k("Attacks/Attacks"))&&owns_asset(p,k(key),raw,p->globals->generation);
}
static bool attack_prepare(void*u,MarvelAttackFXRuntime*r){
 MarvelProductPreloadAssembly*p=u;return live(p)&&r==&p->ordinary&&r->reached_loader==&p->fx_loader&&r->immutable_source==&p->immutable&&r->attack_catalog_attached;
}
static bool attack_bind(void*u,MarvelAttackFXRuntime*r){MarvelProductPreloadAssembly*p=u;return attack_prepare(p,r)&&marvel_attack_fx_runtime_bind_immutable_source(r,&p->immutable)&&marvel_attack_fx_runtime_publish_attack_source(r);}
static bool attack_singleton(void*u,const MarvelNativeAttackOwner*r,uint64_t id);
static bool attack_publish(void*u,const MarvelNativeAttackOwner*r,uint64_t*out){
 MarvelProductPreloadAssembly*p=u;
 if(!live(p)||r!=&p->ordinary.attack||p->attack_id||!marvel_native_attack_owner_published_live(r)||!next(p,&p->attack_id))return false;
 *out=p->attack_id;return marvel_attack_fx_runtime_mark_singleton_published(&p->ordinary,p->attack_id,p,attack_singleton);
}
static bool attack_singleton(void*u,const MarvelNativeAttackOwner*r,uint64_t id){
 MarvelProductPreloadAssembly*p=u;return live(p)&&id&&id==p->attack_id&&r==&p->ordinary.attack&&marvel_native_attack_owner_published_live(r);
}
static bool attack_allocation(void*u,const MarvelAttackFXRuntime*r){
 MarvelProductPreloadAssembly*p=u;return live(p)&&r==&p->ordinary&&r->allocation_ops==&p->attack_flags.runtime_ops&&r->global_pools==&p->fx_pools;
}
static bool noneditor(void*u,bool*out){MarvelProductPreloadAssembly*p=u;MarvelProductContextSnapshot s={0};return live(p)&&out&&marvel_product_context_state_read(p->context,&s)&&(*out=!s.editor,true);}
static bool owns_setup_visit(void*u,const MarvelNativeAttackOwner*r,bool force){
 MarvelProductPreloadAssembly*p=u;bool published=false;
 return !force&&role(p,MARVEL_PRELOAD_ATTACK_LIST)&&r==&p->ordinary.attack&&
    marvel_product_attack_load_read_published(p->attack,&published)&&published;
}
static bool setup_run(void*u,uint64_t*out){
 MarvelProductPreloadAssembly*p=u;if(!out||p->setup_id||!owns_setup_visit(p,&p->ordinary.attack,false)||
    !marvel_native_attack_owner_setup(&p->ordinary.attack,&p->setup_ops,false,&p->setup_receipt)||!next(p,&p->setup_id))return false;
 *out=p->setup_id;return true;
}
static bool setup_owns(void*u,uint64_t id){MarvelProductPreloadAssembly*p=u;return live(p)&&id&&id==p->setup_id&&marvel_native_attack_owner_setup_live(&p->ordinary.attack,p->setup_receipt);}
static bool worker(void*u,const MarvelSourcePreloadWorker*w){MarvelProductPreloadAssembly*p=u;return live(p)&&marvel_product_boot_worker_owner_current(p->workers,w);}
static bool globals(void*u,MarvelCookedBytes e,MarvelCookedBytes g,uint64_t gen){
 MarvelProductPreloadAssembly*p=u;return owns_asset(p,k("Global/EngineSettings"),e,gen)&&owns_asset(p,k("Global/GameSettings"),g,gen);
}
static bool json_bind(void*u,const void*d,uint64_t*out){
 MarvelProductPreloadAssembly*p=u;if(!role(p,MARVEL_PRELOAD_JSON)||p->json_dictionary||d!=&p->leaves->json_dictionary||!next(p,&p->json_id))return false;
 p->json_dictionary=d;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 if(p->globals->binary_process&&!marvel_product_process_bind_global_json_cache(p->globals->binary_process,p,d,p->json_id))return false;
#endif
 *out=p->json_id;return true;
}
static bool json_owns(void*u,const void*d,uint64_t id){MarvelProductPreloadAssembly*p=u;return live(p)&&d==p->json_dictionary&&d==&p->leaves->json_dictionary&&id&&id==p->json_id&&!p->leaves->json_dictionary.count;}
static bool names(void*u,uint64_t*out){MarvelProductPreloadAssembly*p=u;return live(p)&&marvel_product_source_preloaded_names_owns(p->globals->source_singletons,out);}
static bool dlc(void*u,uint64_t*out){MarvelProductPreloadAssembly*p=u;return role(p,MARVEL_PRELOAD_GLOBAL_CONTENT)&&marvel_product_boot_overlays_dlc_load(p->globals->overlays,out);}
static bool dlc_owns(void*u,uint64_t id){MarvelProductPreloadAssembly*p=u;return live(p)&&marvel_product_boot_overlays_dlc_load_owns(p->globals->overlays,id);}
static bool audio(void*u,uint64_t*out){MarvelProductPreloadAssembly*p=u;return role(p,MARVEL_PRELOAD_AUDIO)&&marvel_original_product_audio_app_worker_init(p->audio,out);}
static bool audio_owns(void*u,uint64_t id){MarvelProductPreloadAssembly*p=u;return live(p)&&marvel_original_product_audio_app_worker_owns(p->audio,id);}
static bool singleton(void*u,MarvelOriginalPreloadRole r,bool*out){
 MarvelProductPreloadAssembly*p=u;if(!role(p,r)||!out)return false;
 return r==MARVEL_PRELOAD_ATTACK_LIST?marvel_product_attack_load_read_published(p->attack,out):
    r==MARVEL_PRELOAD_SPAWN_SEQUENCE_LIST&&p->source->read_spawn_published(p->source->ctx,out);
}
static bool char_setup(void*u,MarvelProductCharacterSetup*s){MarvelProductPreloadAssembly*p=u;return live(p)&&marvel_product_character_worker_service_setup(&p->characters,s);}
static bool char_complete(void*u,MarvelProductCharacterSetup*s,uint64_t*out){MarvelProductPreloadAssembly*p=u;return live(p)&&marvel_product_character_worker_service_complete(&p->characters,s,out);}
static bool char_owns(void*u,const MarvelProductCharacterSetup*s,uint64_t id){MarvelProductPreloadAssembly*p=u;return live(p)&&marvel_product_character_worker_service_owns_complete(&p->characters,s,id);}
static bool owns_manifest(void*u,MarvelCookedBytes b,uint64_t gen){MarvelProductPreloadAssembly*p=u;return live(p)&&gen==p->globals->generation&&p->source->owns_reflection_manifest(p->source->ctx,b,gen);}
static bool game_visit(MarvelProductPreloadAssembly*p,const MarvelGameInfoPreloadVisit*v){
 return role(p,MARVEL_PRELOAD_GAME_INFO)&&pool_scope(p)&&v&&p->leaves->gameinfo_worker&&
 p->leaves->gameinfo.visits<p->leaves->plan.count&&v==p->leaves->plan.visits+p->leaves->gameinfo.visits;
}
static bool ordinary_visit(const MarvelGameInfoPreloadVisit*v){return v&&(v->kind==MARVEL_PRELOAD_SLOWED||v->kind==MARVEL_PRELOAD_COSMIC_HOLD);}
static bool begin_game(MarvelProductPreloadAssembly*p,const MarvelGameInfoPreloadVisit*v){
 if(!game_visit(p,v)||p->game_visit)return false;p->game_visit=v;
 if(ordinary_visit(v))return true; /* actual CommonFX AddPool owns flags itself */
 MarvelProductContextSnapshot s={0};
 if(!marvel_original_global_pool_runtime_begin(&p->global))return false;
 bool read=marvel_product_collision_flags_read(&p->collision,&p->old_invalid);
 bool set=read&&marvel_product_collision_flags_set(&p->collision,true);
 bool snapshot=set&&marvel_product_context_state_read(p->context,&s);
 bool ok=false;
 if(snapshot){p->old_global=s.use_global_content;ok=marvel_product_context_state_use_global(p->context,true);}
 if(!ok){
    if(snapshot)(void)marvel_product_context_state_use_global(p->context,p->old_global);
    if(set)(void)marvel_product_collision_flags_set(&p->collision,p->old_invalid);
    p->game_visit=NULL;
 }
 if(!marvel_original_global_pool_runtime_end(&p->global))ok=false;
 p->scope=ok;p->global_restored=false;return ok;
}
static bool before_max(void*u,const ScenePool*b,uint64_t id){
 MarvelProductPreloadAssembly*p=u;
 MarvelNativeHeroRocketBridge*rocket=&p->characters.session.rocket_bridge;
 if(rocket->active_source_scope)return role(p,MARVEL_PRELOAD_CHARACTER_MANAGER)&&pool_scope(p)&&
    marvel_native_hero_rocket_bridge_restore_before_max(rocket,b,id);
 if(!p->scope)return true;
 if(!pool_scope(p)||!p->game_visit||!b||!id||!eq(k(b->key),p->game_visit->key)||p->global_restored)return false;
 if(!marvel_original_global_pool_runtime_begin(&p->global))return false;
 bool ok=marvel_product_context_state_use_global(p->context,p->old_global);
 if(!marvel_original_global_pool_runtime_end(&p->global))ok=false;
 p->global_restored=ok;return ok;
}
static bool end_game(MarvelProductPreloadAssembly*p,const MarvelGameInfoPreloadVisit*v){
 if(!game_visit(p,v)||v!=p->game_visit)return false;bool ok=true;
 if(p->scope){
   if(!marvel_original_global_pool_runtime_begin(&p->global))return false;
   if(!p->global_restored)ok=marvel_product_context_state_use_global(p->context,p->old_global);
   if(!marvel_product_collision_flags_set(&p->collision,p->old_invalid))ok=false;
   if(!marvel_original_global_pool_runtime_end(&p->global))ok=false;
 }
 p->scope=false;p->global_restored=false;p->game_visit=NULL;return ok;
}
bool marvel_product_preload_assembly_read_game_asset(MarvelProductPreloadAssembly*p,MarvelCookedBytes key,size_t cap,MarvelCookedBytes*out){
 if(!p||!p->scope||!game_visit(p,p->game_visit)||SDL_TLSGet(p->asset_tls))return false;
 MarvelPreloadAssetVisit visit={.key=key};if(SDL_TLSSet(p->asset_tls,&visit,NULL))return false;bool ok=marvel_stage01_product_global_content_read(p->globals->content,key,cap,out)&&owns_asset(p,key,*out,p->globals->generation);
 return SDL_TLSSet(p->asset_tls,NULL,NULL)==0&&ok;
}
const MarvelRetainedAnimAsset*marvel_product_preload_assembly_load_game_anim(MarvelProductPreloadAssembly*p,MarvelCookedBytes key){
 if(!p||!p->scope||!game_visit(p,p->game_visit)||SDL_TLSGet(p->asset_tls))return NULL;
 MarvelPreloadAssetVisit visit={.key=key,.native=true,.paged=false};if(SDL_TLSSet(p->asset_tls,&visit,NULL))return NULL;const MarvelRetainedAnimAsset*a=marvel_product_frontend_anim_require_strict(p->globals->frontend,key,0);
 return SDL_TLSSet(p->asset_tls,NULL,NULL)==0?a:NULL;
}
static bool game_actor(MarvelProductPreloadAssembly*p,const MarvelGameInfoPreloadVisit*v,MarvelCookedBytes*out){
 char path[192]="Actor2d/";if(!v||!v->key.data||v->key.size>=sizeof path-8)return false;
 memcpy(path+8,v->key.data,v->key.size);path[8+v->key.size]=0;
 return marvel_product_preload_assembly_read_game_asset(p,k(path),65536,out);
}
static bool prepare_fallen_direct(MarvelProductPreloadAssembly*p,const MarvelGameInfoPreloadVisit*v,MarvelCookedBytes*out){
 MarvelFallenHeroInput typed={0};
 return game_actor(p,v,out)&&marvel_fallen_hero_input_read(*out,&typed)&&
    marvel_product_preload_assembly_load_game_anim(p,typed.animator_key)!=NULL;
}
static bool prepare_hit_direct(MarvelProductPreloadAssembly*p,const MarvelGameInfoPreloadVisit*v,MarvelGameInfoHitInput*out){
 MarvelParticleFXSource typed={0};MarvelParticleNativeProject project={0};
 if(!out||!game_actor(p,v,&out->actor)||!marvel_particle_fx_loose_read(out->actor,p->globals->generation,p->globals->storage,&typed)||
    typed.count!=1||typed.defs[0].delay!=0.f||typed.defs[0].time_limit!=0.f||!typed.defs[0].project_key.size)return false;
 out->actor_key=v->key;out->project_key=typed.defs[0].project_key;
 if(!marvel_product_preload_assembly_read_game_asset(p,out->project_key,65536,&out->project)||
    !marvel_particle_native_project_read(out->project,&project))return false;
 bool ok=project.exact_decoded&&project.omitted_behavior_neutral;
 for(int i=0;ok&&i<project.project.particlePatternCount;i++){
    MarvelCookedBytes key=project.pattern_source[i].animation_path;
    if(key.size)ok=marvel_product_preload_assembly_load_game_anim(p,key)!=NULL;
 }
 marvel_particle_native_project_free(&project);return ok;
}
static bool game_prepare(void*u,const MarvelGameInfoPreloadVisit*v){
 MarvelProductPreloadAssembly*p=u;
 if(!begin_game(p,v))return false;bool ok=true;
 if(v->kind==MARVEL_PRELOAD_FALLEN_HERO){
   MarvelCookedBytes raw={0};ok=prepare_fallen_direct(p,v,&raw)&&
    marvel_fallen_hero_pool_prepare(&p->fallen,&p->global,p->globals->frontend->master,raw,p->globals->generation,&p->fallen_ops,p->globals->serial);
 }else if(!ordinary_visit(v)){
   MarvelGameInfoHitInput in={0};ok=prepare_hit_direct(p,v,&in)&&marvel_gameinfo_hit_owner_prepare_one(&p->hits,v,&in);
 }
 if(!ok)(void)end_game(p,v);return ok;
}
static bool game_begin(void*u,const MarvelGameInfoPreloadVisit*v){MarvelProductPreloadAssembly*p=u;return game_visit(p,v)&&p->game_visit==v;}
static bool game_end(void*u,const MarvelGameInfoPreloadVisit*v){return end_game(u,v);}
static bool fallen_asset(void*u,MarvelCookedBytes key,MarvelCookedBytes b,uint64_t gen){return owns_asset(u,key,b,gen);}
static bool fallen_context(void*u,MarvelFallenHeroContext*out){
 MarvelProductPreloadAssembly*p=u;MarvelProductContextSnapshot s={0};bool connected=false,disabled=false;
 if(!live(p)||!out||!role(p,MARVEL_PRELOAD_GAME_INFO)||!marvel_product_context_state_read(p->context,&s)||s.handed_off||
    !marvel_product_local_network_connected(p->characters.precontext.network,&connected)||!marvel_product_collision_flags_read(&p->collision,&disabled))return false;
 *out=(MarvelFallenHeroContext){.active_scene=NULL,.global_generation=s.generation,.editor=s.editor,.network_connected=connected,.use_global_content=s.use_global_content,.disable_invalidate=disabled};
 return true;
}
static bool fallen_begin(void*u,const char*key,bool persistent){MarvelProductPreloadAssembly*p=u;return persistent&&game_begin(p,p->game_visit)&&p->scope&&eq(k(key),p->game_visit->key);}
static bool fallen_end(void*u,const char*key){MarvelProductPreloadAssembly*p=u;return p->game_visit&&eq(k(key),p->game_visit->key)&&game_end(p,p->game_visit);}
static bool fallen_unlink(void*u,SceneObject*b,uint64_t id){MarvelProductPreloadAssembly*p=u;const MarvelFallenHeroPoolSourceOps*s=p->source->fallen_source;return live(p)&&s->unlink_original(s->ctx,b,id);}
static bool new_guid(void*u,MarvelCookedGuid*out){MarvelProductPreloadAssembly*p=u;return pool_scope(p)&&marvel_source_new_guid(&p->hit_guid,out);}
static void fallen_fault(void*u,const char*why){MarvelProductPreloadAssembly*p=u;const MarvelFallenHeroPoolSourceOps*s=p->source->fallen_source;s->fault(s->ctx,why);}
static bool admitted(void*u,const MarvelLooseParticlePoolOwner*o,const MarvelParticleFXNative*b,const Scene*s){
 MarvelProductPreloadAssembly*p=u;return live(p)&&p->source->owns_admitted_hit(p->source->ctx,o,b,s);
}
bool marvel_product_preload_assembly_prepare(MarvelProductPreloadAssembly*p,const MarvelProductPreloadAssemblyOps*o,
 MarvelProductGlobalServices*g,MarvelProductBootWorkerOwner*w,MarvelProductPreloadLeaves*l,MarvelProductContextState*c,
 MarvelStage01NativeBootRuntime*b,MarvelProductBootRenderer*r,MarvelProductLocalNetwork*n,MarvelProductAttackLoadOwner*a,
 MarvelNativeSpawnSequenceOwner*s,MarvelOriginalProductAudioApp*audioapp,MarvelCookedBytes mfxb,MarvelCookedBytes refl,const uint8_t sha[32]){
 if(!p||p->prepared||!o||!o->workers||!o->characters||!o->fx_messages||!o->fallen_source||
    !o->hit_identity||!o->unlink_fx_global_messages||!o->fallen_source->unlink_original||!o->fallen_source->fault||!o->owns_admitted_hit||
    !o->read_spawn_published||!o->owns_reflection_manifest||!g||!g->constructed||!w||!l||!c||!b||!r||!n||!a||!s||!audioapp||
    !g->character_lock||!g->serial||g->preload!=&w->source||w->prepared||l->ready||!g->frontend||!g->frontend->master)return false;
 p->prepare_step=1;p->source=o;p->globals=g;p->workers=w;p->leaves=l;p->context=c;p->attack=a;p->spawn=s;p->audio=audioapp;p->game_thread=SDL_ThreadID();p->asset_tls=SDL_TLSCreate();if(!p->asset_tls)return false;p->prepared=true;
 uint64_t reflection_id=0;
 bool ok=true;
#define PREPARE_STEP(n,visit) do {if(ok){p->prepare_step=(n);ok=(visit);}}while(0)
 PREPARE_STEP(2,marvel_product_pool_lock_prepare_shared(&p->lock,g->character_lock));
 PREPARE_STEP(3,marvel_original_global_pool_runtime_reserve_source(&p->global,g->generation,p,current_thread,owns_other,&p->lock,marvel_product_pool_lock_begin,marvel_product_pool_lock_end,p,pool_ctor));
 PREPARE_STEP(4,marvel_product_collision_flags_prepare(&p->collision,g,&p->global));
 PREPARE_STEP(5,marvel_attack_fx_runtime_prepare_pools(&p->ordinary,g->game,mfxb,g->generation,o->fx_messages));
 /* Native reserved owner binding is not an original singleton getter.
  * The dictionary attach API nevertheless requires current native lock
  * ownership. No actual source _poolMaxes/identity is constructed here. */
 if(ok){
    p->prepare_step=6;
    bool entered=marvel_original_global_pool_runtime_begin(&p->global);
    bool attached=entered&&marvel_original_global_pool_runtime_attach_source_ordinary(&p->global,&p->ordinary);
    bool ended=entered&&marvel_original_global_pool_runtime_end(&p->global);
    ok=attached&&ended&&!p->global.source_ctor_published&&!p->global.source_singleton_identity;
 }
 p->fx_pools=(MarvelAttackFXRuntimeGlobalPools){&p->global,marvel_original_global_pool_runtime_begin,marvel_original_global_pool_runtime_end,marvel_original_global_pool_runtime_register,marvel_original_global_pool_runtime_owns};
 p->immutable=(MarvelAttackFXImmutableSourceOps){p,immutable};p->fx_loader=(MarvelAttackFXReachedSourceLoader){p,read_fx};
 p->attack_flags_ops=(MarvelProductAttackAllocationOps){p,reached_attack_alloc};
 p->attack_ops=(MarvelProductAttackLoadOps){p,attack_read,attack_owns,attack_prepare,attack_bind,attack_publish,attack_singleton,attack_allocation,noneditor};
 p->setup_ops=(MarvelOriginalAttackSetupOps){p,owns_setup_visit};
 p->fallen_ops=(MarvelFallenHeroPoolSourceOps){p,fallen_asset,fallen_context,fallen_begin,fallen_end,fallen_unlink,new_guid,fallen_fault};
 PREPARE_STEP(7,marvel_attack_fx_runtime_bind_global_pools(&p->ordinary,&p->fx_pools));
 PREPARE_STEP(8,marvel_attack_fx_runtime_bind_singleton_ensure(&p->ordinary,ensure_fx));
 PREPARE_STEP(9,marvel_attack_fx_runtime_bind_immutable_pool_source(&p->ordinary,&p->immutable));
 PREPARE_STEP(10,marvel_attack_fx_runtime_bind_reached_source_loader(&p->ordinary,&p->fx_loader));
 PREPARE_STEP(11,marvel_product_attack_allocation_flags_prepare(&p->attack_flags,&p->attack_flags_ops,&p->global,&p->ordinary,&p->collision,c));
 PREPARE_STEP(12,marvel_product_attack_load_prepare(a,&p->attack_ops,g,&p->ordinary));
 PREPARE_STEP(13,marvel_original_global_pool_runtime_bind_before_source_max(&p->global,p,before_max));
 PREPARE_STEP(14,marvel_product_character_worker_service_prepare(&p->characters,o->characters,g,w,b,c,&p->collision,n,r,l,&p->global,&p->hits,&p->fallen));
 PREPARE_STEP(15,next(p,&reflection_id));
 PREPARE_STEP(16,marvel_product_source_reflection_prepare(&p->reflection,refl,sha,g->generation,reflection_id,p,owns_manifest));
 p->leaves_ops=(MarvelProductPreloadLeavesOps){.ctx=p,.owns_worker=worker,.owns_globals=globals,.bind_json_cache=json_bind,.owns_json_cache=json_owns,
    .owns_empty_global_names=names,.visit_dlc_load=dlc,.owns_dlc_load=dlc_owns,.audio_init=audio,.owns_audio_init=audio_owns,
    .ensure_gameinfo_dependencies=game_prepare,.begin_add_scope=game_begin,.end_add_scope=game_end,.read_singleton=singleton,
    .attack_setup=setup_run,.owns_attack_setup=setup_owns,.prepare_character_setup=char_setup,.complete_character_setup=char_complete,.owns_character_setup_completion=char_owns};
 PREPARE_STEP(17,marvel_product_preload_leaves_prepare(l,&p->leaves_ops,&w->source,&p->global,&p->ordinary,&p->hits,&p->fallen,&p->characters.session.setup,s,&p->reflection,g->engine,g->game,g->generation));
 p->hit_guid=(MarvelSourceNewGuidOwner){.source_session=g->generation,.durable_serial=g->serial,.ctx=&p->characters,.guid_exists=marvel_product_character_worker_service_guid_peer};
 p->fx_identity=(MarvelAttackFXRuntimeIdentityOps){p,&p->hit_guid,owns_fx_identity,unlink_fx_global};
 PREPARE_STEP(18,marvel_attack_fx_runtime_bind_source_identity(&p->ordinary,&p->fx_identity));
 PREPARE_STEP(19,marvel_gameinfo_hit_owner_reserve(&p->hits,&l->plan,&p->global,&p->hit_guid,g->serial,g->frontend->master,p,owns_asset,admitted));
 PREPARE_STEP(21,marvel_gameinfo_hit_owner_bind_identity(&p->hits,o->hit_identity));
 PREPARE_STEP(22,marvel_product_boot_worker_owner_prepare(w,o->workers,g,l,c->manager,g->generation,g->serial));
#undef PREPARE_STEP
 if(!ok)p->failed=true;else p->prepare_step=100;return ok;
}
