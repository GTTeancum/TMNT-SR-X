#include "marvel_product_process_ctor.h"
#include <locale.h>
#include <stdlib.h>
#include <string.h>
#include <nxdk/mount.h>
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "marvel_product_frontend_disc_provider.h"
#include <SDL_timer.h>
#include "marvel_source_sha256.h"
#include "marvel_prologue_texture_cache.h"
#include "marvel_product_preload_assembly.h"
#include "marvel_stage01_product_boot_renderer.h"
#include "marvel_renderer_pixel_circle_source.h"
#include "marvel_product_button_texture_source.h"
#endif
static MarvelProductProcessCtor *exit_owner;
static bool fail(MarvelProductProcessCtor*p){if(p)p->failed=true;return false;}
static bool live(const MarvelProductProcessCtor*p){return p&&p->prepared&&!p->failed&&p->source&&p->globals&&p->boot&&p->content&&p->serial&&p->generation&&
 p->source->owns_application(p->source->ctx,p->generation,p->boot);}
static bool same_thread(const MarvelProductProcessCtor*p){return live(p)&&p->thread&&p->thread==SDL_ThreadID();}
static bool epoch(void*u,uint64_t g){MarvelProductProcessCtor*p=u;return live(p)&&g==p->generation;}
static bool source_load(void*u,uint64_t g,MarvelCookedBytes k){MarvelProductProcessCtor*p=u;return epoch(p,g)&&p->context&&p->content_root&&
 !strcmp(p->content_root,"Content")&&p->source->owns_actual_global_load(p->source->ctx,g,k);}
bool marvel_product_process_ctor_prepare(MarvelProductProcessCtor*p,const MarvelProductProcessCtorOps*o,MarvelProductGlobalServices*g,MarvelStage01NativeBootRuntime*b,MarvelStage01ProductGlobalContent*c,uint64_t gen,uint64_t*serial){
 if(!p||p->prepared||!o||!g||g->prepared||!b||b->prepared||b->manager.prepared||!c||c->prepared||!gen||!serial||
 !o->owns_application||!o->owns_actual_global_load||!o->owns_actual_initial_filter||!o->actual_exit||!o->owns_actual_use_global_write||!o->owns_application(o->ctx,gen,b))return false;
 *p=(MarvelProductProcessCtor){.source=o,.globals=g,.boot=b,.content=c,.generation=gen,.serial=serial,.prepared=true};
 p->content_ops=(MarvelStage01ProductGlobalContentOps){p,epoch,source_load};
 /* Mutex/cache storage reservation only, no source activation or load. */
 return marvel_stage01_product_global_content_prepare(c,&p->content_ops,gen)||fail(p);
}
bool marvel_product_process_exit(MarvelProductProcessCtor*p){
 if(!p||p!=exit_owner||!p->exit_registered||p->exit_called||!p->project||!p->source||!p->source->actual_exit)return false;
 p->exit_called=true;p->source->actual_exit(p->source->ctx,p->generation);return true;
}
static void source_exit_handler(void){if(exit_owner&&!exit_owner->exit_called)(void)marvel_product_process_exit(exit_owner);}
static bool context_idle(const MarvelProductProcessCtor*p){const MarvelBootContextManager*m=&p->boot->manager;MarvelProductContextSnapshot source={0};
 /* Original constructor initially stores5; original ContextManager.Init
  * later writes0 even with no ContextInfo or worker/request yet. Keep
  * actual shared source state and native manager equal across that edge. */
 return !p->boot->prepared&&!m->prepared&&!m->current&&!m->request_pending&&!m->worker&&
  marvel_product_context_state_read(&p->source_context_state,&source)&&!source.context&&!source.worker&&!source.handed_off&&
  source.loading_state==m->loading_state&&source.loading_state==(p->source_context_state.context_initialized?0u:5u);
}
bool marvel_product_process_ctor_visit(void*u,MarvelProductCtorStep s,MarvelCookedBytes b,uint64_t*out){
 MarvelProductProcessCtor*p=u;
 if(!live(p)||!p->globals->prepared||p->globals->generation!=p->generation||p->globals->serial!=p->serial||p->globals->content!=p->content||
 !out||*out||b.data||b.size||*p->serial==UINT64_MAX||!marvel_product_global_services_ctor_current(p->globals,s))return false;
 if(s==MARVEL_CTOR_PARIS_ENGINE){
  if(p->paris||p->boot->prepared||!nxIsDriveMounted('D')||!tmnxOriginalPreRendererInputStart())return fail(p);
  p->thread=SDL_ThreadID();if(!same_thread(p))return fail(p);*out=p->paris=++*p->serial;return true;
 }
 if(!same_thread(p)||!p->paris||!tmnxOriginalPreRendererInputReady())return fail(p);
 if(s==MARVEL_CTOR_PROJECT_CULTURE_EXIT){
  if(p->project||exit_owner||p->context||!setlocale(LC_ALL,"C")||strcmp(setlocale(LC_ALL,NULL),"C")||
     strcmp(localeconv()->decimal_point,".")||atexit(source_exit_handler))return fail(p);
  /* Original en-US managed source culture; native C locale projection for
   * invariant numeric/typed parsing, not an assertion of OS en-US locale. */
  p->project_name="Game";p->culture="en-US";p->exit_registered=true;exit_owner=p;*out=p->project=++*p->serial;return true;
 }
 if(s==MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT){
  if(!p->project||p->context||p->boot->prepared||p->boot->manager.prepared||p->boot->manager.current||
     p->content->count||p->content->source_bytes||p->message_lock||p->asset_registry_lock)return fail(p);
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
  /* Game.exe Paris .ctor #36 new ParisContentManager at 0x59 precedes
     native ContextManager ctor at 0x65. The original static Monitor
     initializer #9797 therefore precedes both ContextManager locks.
     Allocate exactly once at this real process source occurrence. */
  if(p->paris_content_cctor||p->paris_content_monitor)return fail(p);
  p->paris_content_monitor=SDL_CreateMutex();
  if(!p->paris_content_monitor)return fail(p);
  /* #9797 actual static _dlc dictionary allocation before first
     manager source calls; no original DLC entries before DLC Load. */
  p->source_static_dlc=calloc(1,sizeof*p->source_static_dlc);
  if(!p->source_static_dlc)return fail(p);
  p->paris_content_cctor=true;
  /* Source logical current project directory projection at actual D:
     mounted process startup. Logical Content paths map to the actual
     port's physical D:/Marvel owner, not an original desktop cwd. */
  p->source_working_directory="D:/";
#endif
  p->message_lock=SDL_CreateMutex();p->asset_registry_lock=SDL_CreateMutex();
  if(!p->message_lock||!p->asset_registry_lock||p->message_lock==p->asset_registry_lock)return fail(p);
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
  if(p->paris_content_monitor==p->message_lock||p->paris_content_monitor==p->asset_registry_lock||
     p->paris_content_monitor==p->content->lock)return fail(p);
  /* #19988 real _messages List after its locks, then constructor's
     actual empty PreloadedGlobalAssetsNames dictionary. Independent
     later source names publication remains separate. */
  p->source_display_messages=calloc(1,sizeof*p->source_display_messages);
  p->source_initial_preloaded_names=calloc(1,sizeof*p->source_initial_preloaded_names);
  if(!p->source_display_messages||!p->source_initial_preloaded_names)return fail(p);
#endif
  p->content_root="Content";p->boot->manager.loading_state=5;p->loading_text=-1;p->delay_hide_splash=10;
  p->threaded_load=p->threaded_save=p->display_enabled=true;
  /* Original constructor owns an empty loading Animator; no ANM data or
   * clip is bound before actual later ContextManager.Init. */
  p->loading_animation=(Animator){.visible=true,.playSpeed=1,.marvelLoopingSound=-1};
  /* Original FadeFX constructor sets Black, remaining CLR default. */
  gContextFade=(ContextFade){.color={0,0,0,255}};
  *out=p->context=++*p->serial;
  if(!marvel_product_context_state_prepare(&p->source_context_state,p->boot,p->globals,p->context,p->generation,p->source->ctx,p->source->owns_actual_use_global_write))return fail(p);
  p->boot->source_context_state=&p->source_context_state;return context_idle(p);
 }
 return false;
}
bool marvel_product_process_ctor_owns(void*u,MarvelProductCtorStep s,uint64_t id){
 MarvelProductProcessCtor*p=u;if(!live(p)||!id||p->globals->generation!=p->generation||p->globals->serial!=p->serial)return false;
 if(s==MARVEL_CTOR_PARIS_ENGINE)return id==p->paris&&p->thread&&nxIsDriveMounted('D')&&tmnxOriginalPreRendererInputReady();
 if(s==MARVEL_CTOR_PROJECT_CULTURE_EXIT)return id==p->project&&exit_owner==p&&p->exit_registered&&p->project_name&&p->culture&&!strcmp(p->project_name,"Game")&&!strcmp(p->culture,"en-US");
 if(s==MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT)return id==p->context&&p->message_lock&&p->asset_registry_lock&&p->message_lock!=p->asset_registry_lock&&
  p->content->prepared&&p->content->ops==&p->content_ops&&p->globals->content==p->content&&p->threaded_load&&p->threaded_save&&
  p->boot->source_context_state==&p->source_context_state&&marvel_product_context_state_owns_boot(&p->source_context_state,p->boot,p->globals)&&p->content_root&&!strcmp(p->content_root,"Content")&&(p->boot->prepared||context_idle(p));
 return false;
}
bool marvel_product_process_ctor_bind_leaves(MarvelProductProcessCtor*p,MarvelProductGlobalProviderOps*o){
 if(!live(p)||!o||p->globals->prepared)return false;
 for(unsigned i=MARVEL_CTOR_PARIS_ENGINE;i<=MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT;i++){
   if(o->ctor[i].visit||o->ctor[i].owns||o->ctor[i].ctx)return false;
 }
 for(unsigned i=MARVEL_CTOR_PARIS_ENGINE;i<=MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT;i++)o->ctor[i]=(MarvelProductCtorLeaf){p,marvel_product_process_ctor_visit,marvel_product_process_ctor_owns};return true;
}
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
bool marvel_product_process_content_monitor_read(const MarvelProductProcessCtor*p,SDL_mutex**out){
 if(!p||!out||!p->paris_content_cctor||!p->paris_content_monitor||
    p->paris_content_monitor==p->message_lock||p->paris_content_monitor==p->asset_registry_lock||
    !p->content||p->paris_content_monitor==p->content->lock||
    !marvel_product_process_ctor_owns((void*)p,MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT,p->context))return false;
 *out=p->paris_content_monitor;return true;
}
/* Actual global manager activation supplies the authentic #9766 owner.
    No late initialization or claim of a complete later typed dictionary. */
bool marvel_product_process_bind_global_typed_cache(MarvelProductProcessCtor*p,MarvelProductFrontendDiscProvider*d){
 if(!same_thread(p)||!d||p->typed_disc||p->typed_global.initialized||!d->prepared||!d->global_active||
    d->process!=p||d->boot!=p->boot||d->globals!=p->globals||d->generation!=p->generation||!d->global_manager||
    d->contexts_used||!p->source->read_actual_engine_object||!p->source->complete_actual_engine_create_or_load||!p->source->owns_actual_early_asset_route||
    !p->source->read_actual_game_object||!p->source->complete_actual_game_create_or_load||
    !p->source->owns_actual_renderer_pixel_visit||!p->source->read_actual_menu_object||!p->source->complete_actual_menu_create_or_load||
    !marvel_product_global_services_ctor_current(p->globals,MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT))return false;
 if(!marvel_source_object_cache_construct(&p->typed_global,d->global_manager,p->generation))return false;
 p->typed_disc=d;return true;
}
/* Source #18384 CreateOrLoad uses actual ContextManager property
    true before original default LoadContent, false after return.
    Only this real reached constructor/main-thread source scope. */
bool marvel_product_process_engine_owns_global_write(const MarvelProductProcessCtor*p,bool value){
 MarvelProductContextSnapshot s={0};
 return same_thread(p)&&p->engine_global_write&&p->engine_global_value==value&&
  marvel_product_global_services_ctor_current(p->globals,MARVEL_CTOR_ENGINE_SETTINGS)&&
  !p->engine_binary_input&&!p->engine_create_or_load_complete&&
  (value?!p->engine_binary_complete:p->engine_binary_complete)&&
  marvel_product_context_state_read((MarvelProductContextState*)&p->source_context_state,&s)&&
  s.generation==p->generation&&!s.context&&!s.worker&&!s.worker_alive&&s.loading_state==5&&
  s.use_global_content!=value&&!s.serializing&&!s.handed_off;
}
static bool engine_global_set(MarvelProductProcessCtor*p,bool value){
 if(!p||p->engine_global_write)return false;
 p->engine_global_write=true;p->engine_global_value=value;
 bool ok=marvel_product_context_state_use_global(&p->source_context_state,value);
 p->engine_global_write=false;return ok;
}
static bool manifest_engine_scope(const MarvelProductProcessCtor*p){
 MarvelProductContextSnapshot s={0};
 return same_thread(p)&&p->engine_binary_input&&!p->engine_binary_read&&!p->engine_binary_complete&&
  p->typed_disc&&p->typed_disc->process==p&&p->typed_disc->global_manager==p->typed_global.manager&&
  p->engine_cache_item&&marvel_source_object_cache_owns_item(&p->typed_global,p->engine_cache_item)&&
  !p->engine_cache_item->object&&!p->engine_cache_item->object_identity&&
  marvel_product_global_services_ctor_current(p->globals,MARVEL_CTOR_ENGINE_SETTINGS)&&
  marvel_product_context_state_read((MarvelProductContextState*)&p->source_context_state,&s)&&
  s.generation==p->generation&&!s.context&&!s.worker&&s.use_global_content&&!s.serializing&&!s.handed_off;
}
static bool manifest_game_scope(const MarvelProductProcessCtor*p){
 MarvelProductContextSnapshot s={0};
 return same_thread(p)&&p->engine_create_or_load_complete&&p->game_binary_input&&!p->game_binary_read&&!p->game_binary_complete&&
  p->typed_disc&&p->typed_disc->process==p&&p->typed_disc->global_manager==p->typed_global.manager&&
  p->game_cache_item&&marvel_source_object_cache_owns_item(&p->typed_global,p->game_cache_item)&&
  !p->game_cache_item->object&&!p->game_cache_item->object_identity&&
  marvel_product_global_services_ctor_current(p->globals,MARVEL_CTOR_GAME_SETTINGS)&&
  marvel_product_context_state_read(&p->source_context_state,&s)&&s.generation==p->generation&&!s.context&&!s.worker&&
  s.use_global_content&&!s.serializing&&!s.handed_off;
}
static bool manifest_menu_scope(const MarvelProductProcessCtor*p){
 MarvelProductContextSnapshot s={0};
 return same_thread(p)&&p->game_create_or_load_complete&&p->menu_binary_input&&!p->menu_binary_read&&!p->menu_binary_complete&&
  p->typed_disc&&p->typed_disc->process==p&&p->typed_disc->global_manager==p->typed_global.manager&&
  p->menu_cache_item&&marvel_source_object_cache_owns_item(&p->typed_global,p->menu_cache_item)&&
  !p->menu_cache_item->object&&!p->menu_cache_item->object_identity&&
  marvel_product_global_services_ctor_current(p->globals,MARVEL_CTOR_MENU_SETTINGS)&&
  marvel_product_context_state_read(&p->source_context_state,&s)&&s.generation==p->generation&&!s.context&&!s.worker&&
  s.use_global_content&&!s.serializing&&!s.handed_off;
}
static const char*action_manifest_path(unsigned i){
 static const char*paths[]={"D:/Content/Global/InputActionSets.zpbn","D:/Content/InputActions/Menu.zpbn","D:/Content/InputActions/Player.zpbn"};
 return i<3?paths[i]:NULL;
}
static bool manifest_action_scope(const MarvelProductProcessCtor*p){
 MarvelProductContextSnapshot s={0};
 if(!same_thread(p)||!p->menu_create_or_load_complete||p->action_scope<1||p->action_scope>3||
   p->action_completed!=p->action_scope-1||!p->typed_disc||p->typed_disc->process!=p||
   p->typed_disc->global_manager!=p->typed_global.manager||p->paris_object_scope!=3||
   !marvel_product_global_services_ctor_current(p->globals,MARVEL_CTOR_ACTION_LOAD)||
   !marvel_product_context_state_read(&p->source_context_state,&s)||s.generation!=p->generation||s.context||s.worker||
   s.use_global_content||s.serializing||s.handed_off)return false;
 const MarvelSourceObjectCacheItem*x=p->action_cache_item[p->action_scope-1];
 return x&&marvel_source_object_cache_owns_item(&p->typed_global,x)&&!x->object&&!x->object_identity;
}
static bool renderer_pixel_source(const MarvelProductProcessCtor*p,const MarvelProductBootRenderer*r){
 MarvelProductContextSnapshot st={0};
 return same_thread(p)&&r&&r->prepared&&!r->failed&&r->services==p->globals&&r->boot==p->boot&&r->serial==p->serial&&
  r->generation==p->generation&&p->globals->binary_process==p&&p->typed_disc&&p->typed_disc->process==p&&p->source_manifest.initialized&&
  p->typed_global.initialized&&p->typed_global.manager==p->typed_disc->global_manager&&p->paris_object_scope==3&&
  p->menu_create_or_load_complete&&p->action_completed==3&&p->action_manifest_bits==7&&
  marvel_product_context_state_read(&p->source_context_state,&st)&&st.generation==p->generation&&!st.context&&!st.worker&&!st.worker_alive&&
  !st.use_global_content&&!st.serializing&&!st.editor&&!st.handed_off;
}
static bool manifest_renderer_pixel_scope(const MarvelProductProcessCtor*p){
 if(!p||p->renderer_pixel_scope<1||p->renderer_pixel_scope>2||p->renderer_pixel_count!=p->renderer_pixel_scope-1||
  !renderer_pixel_source(p,p->source_pixel_renderer)||!marvel_product_global_services_step_current(p->globals,MARVEL_GLOBAL_RENDERER_INIT))return false;
 unsigned i=p->renderer_pixel_scope-1;const MarvelSourceObjectCacheItem*x=p->renderer_pixel_item[i];
 return x&&marvel_source_object_cache_owns_item(&p->typed_global,x)&&!x->object&&!x->object_identity&&
  p->typed_global.stack.count==7+i&&p->typed_global.stack.rows[6+i]==x&&p->typed_global.loaded.count==6+i;
}
static int manifest_bg_row(MarvelCookedBytes key){
 static const char*p[2]={"BG\\Prologue\\Main01","BG\\Prologue\\Main00"};
 for(unsigned i=0;i<2;i++)if(key.data&&key.size==strlen(p[i])&&!memcmp(key.data,p[i],key.size))return (int)i;
 return -1;
}
static const char* manifest_bg_path(unsigned row,bool json){
 static const char*p[2][2]={{"D:/Content/BG/Prologue/Main01.zpbn","D:/Content/BG/Prologue/Main01.zjson"},
                           {"D:/Content/BG/Prologue/Main00.zpbn","D:/Content/BG/Prologue/Main00.zjson"}};
 return row<2?p[row][json?1:0]:NULL;
}
static bool manifest_context_same(MarvelProductContentContext a,MarvelProductContentContext b){return a.manager==b.manager&&a.context==b.context&&a.global==b.global;}
static bool manifest_texture_source(const MarvelProductProcessCtor*p,const MarvelPrologueTextureCache*c,const MarvelProloguePhysicalTexture*a,MarvelProductContentContext manager,MarvelCookedBytes key,MarvelPrologueTextureCacheVisit phase){
 return same_thread(p)&&c&&c->content&&c->content->process==p&&c->content->disc==p->typed_disc&&
   p->engine_manifest_reached&&p->source_manifest.initialized&&!p->source_manifest.failed&&
   p->source_manifest.identity==p->manifest_static_identity&&p->source_manifest.ops==&p->manifest_ops&&
   p->source_manifest.process==p->paris&&p->source_manifest.generation==p->generation&&
   !p->manifest_stream&&!p->manifest_raw.data&&manifest_bg_row(key)>=0&&
   marvel_prologue_texture_cache_owns_fallback(c,a,manager,key,phase);
}
static bool manifest_visit(void*u,const MarvelOriginalManifestFiles*m,uint64_t process,uint64_t manager,uint64_t gen,const char*cwd,const char*path,bool first){
 MarvelProductProcessCtor*p=u;
 if(!p||m!=&p->source_manifest||process!=p->paris||gen!=p->generation||!cwd||!p->source_working_directory||strcmp(cwd,p->source_working_directory)||!path)return false;
 if(first)return manifest_engine_scope(p)&&manager==p->typed_global.manager&&!strcmp(path,"D:/Content/Global/EngineSettings.zpbn")&&
  !m->initialized&&!p->engine_manifest_reached;
 if(manifest_game_scope(p))return manager==p->typed_global.manager&&!strcmp(path,"D:/Content/Global/GameSettings.zpbn")&&
   m->initialized&&p->engine_manifest_reached&&!p->game_manifest_reached;
 if(manifest_menu_scope(p))return manager==p->typed_global.manager&&!strcmp(path,"D:/Content/Global/MenuSettings.zpbn")&&
   m->initialized&&p->game_manifest_reached&&!p->menu_manifest_reached;
 if(manifest_action_scope(p))return manager==p->typed_global.manager&&m->initialized&&p->menu_manifest_reached&&
   !(p->action_manifest_bits&(1u<<(p->action_scope-1)))&&!strcmp(path,action_manifest_path(p->action_scope-1));
 if(manifest_renderer_pixel_scope(p)){
  unsigned i=p->renderer_pixel_scope-1,bits=p->renderer_pixel_manifest_bits[i];const MarvelRendererPixelSource*x=marvel_renderer_pixel_source(i);
  return manager==p->typed_global.manager&&m->initialized&&x&&
   ((!bits&&!strcmp(path,x->binary_path))||(bits==1&&!strcmp(path,x->json_path)));
 }
 if(p->source_button_owner&&marvel_product_button_texture_owns_manifest(p->source_button_owner,p,manager,path))return m->initialized;
 unsigned phase=p->manifest_texture_phase;int row=manifest_bg_row(p->manifest_texture_path);
 if(row<0||(phase!=MPT_BINARY_LOOKUP&&phase!=MPT_JSON_LOOKUP)||manager!=p->manifest_texture_manager.manager||
   strcmp(path,manifest_bg_path((unsigned)row,phase==MPT_JSON_LOOKUP)))return false;
 return manifest_texture_source(p,p->manifest_texture_cache,p->manifest_texture_actor,p->manifest_texture_manager,p->manifest_texture_path,(MarvelPrologueTextureCacheVisit)phase);
}
static bool manifest_read(void*u,MarvelOriginalManifestFiles*m,uint64_t manager,const char*key,MarvelCookedBytes*out,uint64_t*id){
 MarvelProductProcessCtor*p=u;
 if(!manifest_engine_scope(p)||m!=&p->source_manifest||manager!=p->typed_global.manager||!key||strcmp(key,"manifest.json")||
    !out||out->data||out->size||!id||*id||p->manifest_stream||p->manifest_raw.data||p->manifest_stream_identity)return false;
 extern FILE*tmnx_fopen(const char*,const char*);
 FILE*f=tmnx_fopen("D:/Marvel/manifest.json","rb");if(!f)return false;
 size_t extent=164660;uint8_t*b=malloc(extent);if(!b){(void)fclose(f);return false;}
 bool ok=fread(b,1,extent,f)==extent&&!ferror(f);
 if(ok&&!feof(f))ok=fgetc(f)==EOF&&feof(f)&&!ferror(f);
 if(!ok){free(b);(void)fclose(f);return false;}
 p->manifest_stream=f;p->manifest_raw=(MarvelCookedBytes){b,extent};p->manifest_stream_identity=(uint64_t)(uintptr_t)f;p->manifest_clean_eof=true;
 *out=p->manifest_raw;*id=p->manifest_stream_identity;return *id!=0;
}
static bool manifest_read_owns(void*u,const MarvelOriginalManifestFiles*m,uint64_t manager,const char*key,MarvelCookedBytes raw,uint64_t id){
 MarvelProductProcessCtor*p=u;
 if(!manifest_engine_scope(p)||m!=&p->source_manifest||manager!=p->typed_global.manager||!key||strcmp(key,"manifest.json")||
    !p->manifest_stream||!id||id!=p->manifest_stream_identity||id!=(uint64_t)(uintptr_t)p->manifest_stream||!p->manifest_clean_eof||
    raw.data!=p->manifest_raw.data||raw.size!=p->manifest_raw.size||raw.size!=164660||!feof(p->manifest_stream)||ferror(p->manifest_stream))return false;
 static const char expected[]="9673a7b827a1ea8ef41be62af268ad97c3183e6ee93b684ccc88da4719c31c00",hex[]="0123456789abcdef";
 uint8_t h[32];marvel_source_sha256(raw.data,raw.size,h);
 for(unsigned i=0;i<32;i++)if(expected[2*i]!=hex[h[i]>>4]||expected[2*i+1]!=hex[h[i]&15])return false;
 return true;
}
static bool manifest_close(void*u,MarvelOriginalManifestFiles*m,uint64_t manager,MarvelCookedBytes raw,uint64_t id){
 MarvelProductProcessCtor*p=u;
 /* Real source finally closes even when strict deserialize/authority fails.
    Validate exact opened source identity, not successful parse. */
 if(!p||p->thread!=SDL_ThreadID()||m!=&p->source_manifest||manager!=p->typed_global.manager||
    !p->manifest_stream||id!=p->manifest_stream_identity||raw.data!=p->manifest_raw.data||raw.size!=p->manifest_raw.size)return false;
 bool ok=fclose(p->manifest_stream)==0;free((void*)p->manifest_raw.data);p->manifest_stream=NULL;p->manifest_raw=(MarvelCookedBytes){0};
 p->manifest_stream_identity=0;p->manifest_clean_eof=false;return ok;
}
static bool manifest_register(void*u,MarvelOriginalManifestFiles*m,uint64_t process,uint64_t gen,uint64_t*out){
 MarvelProductProcessCtor*p=u;
 if(!manifest_engine_scope(p)||m!=&p->source_manifest||process!=p->paris||gen!=p->generation||!out||*out||p->manifest_static_identity||
    p->manifest_stream||p->manifest_raw.data||m->identity||m->index.count||!m->index.text||!m->index.offsets||!m->index.slots||
    !marvel_product_global_services_identity_begin(p->globals))return false;
 bool ok=*p->serial<UINT64_MAX;if(ok)*out=p->manifest_static_identity=++*p->serial;
 return marvel_product_global_services_identity_end(p->globals)&&ok;
}
static bool manifest_static_owns(void*u,const MarvelOriginalManifestFiles*m,uint64_t process,uint64_t gen,uint64_t id){
 MarvelProductProcessCtor*p=u;
 return same_thread(p)&&m==&p->source_manifest&&process==p->paris&&gen==p->generation&&
  id&&id==p->manifest_static_identity&&id==m->identity&&!m->failed&&m->index.count==MARVEL_ORIGINAL_MANIFEST_COUNT&&
  m->index.rooted_count==48&&m->index.text&&m->index.offsets&&m->index.slots&&!p->manifest_stream&&!p->manifest_raw.data;
}
static bool engine_manifest(MarvelProductProcessCtor*p){
 if(!manifest_engine_scope(p)||p->engine_manifest_reached||p->source_manifest.initialized)return false;
 p->manifest_ops=(MarvelOriginalManifestFilesOps){p,manifest_visit,manifest_read,manifest_read_owns,manifest_close,manifest_register,manifest_static_owns};
 bool exists=false;
 if(!marvel_original_manifest_file_exists(&p->source_manifest,&p->manifest_ops,p->paris,p->typed_global.manager,p->generation,
      p->source_working_directory,"D:/Content/Global/EngineSettings.zpbn",&exists)||!exists)return false;
 p->engine_manifest_reached=true;return true;
}
/* Original #20055 actual preloaded-name check and plain global
    IsAssetLoaded before acquiring selected ContentManager Monitor.
    Actual original constructor dictionary exists and is empty. */
static bool early_settings_select(MarvelProductProcessCtor*p,const char*key){
 MarvelProductContextSnapshot s={0};const MarvelSourceObjectCacheItem*prior=NULL;
 return same_thread(p)&&p->source_initial_preloaded_names&&!p->source_initial_preloaded_names->count&&
   marvel_product_context_state_read(&p->source_context_state,&s)&&s.use_global_content&&!s.context&&!s.worker&&!s.serializing&&
   marvel_source_object_cache_lookup(&p->typed_global,key,&prior)&&!prior;
}
/* Original #20075 same _messageLock, FindIndex(asset.load), Add or
    update same message object and actual text/timer. All early settings
    share this retained list; no generic message or later Tick owner. */
static bool source_asset_notice(MarvelProductProcessCtor*p,const char*type,const char*name,bool complete){
 if(!p||!p->source_display_messages||!p->message_lock||!type||strlen(type)>24||!name||strlen(name)>27)return false;
 char text[96];int n=snprintf(text,sizeof text,"Loading %s : %s ...%s",type,name,complete?"DONE!":"");
 if(n<=0||(size_t)n>=sizeof text)return false;
 char*b=malloc((size_t)n+1);if(!b)return false;memcpy(b,text,(size_t)n+1);
 if(SDL_LockMutex(p->message_lock)){free(b);return false;}
 MarvelSourceEarlyDisplayMessages*l=p->source_display_messages;bool ok=true;
 if(!l->asset){
  if(l->count||complete)ok=false;
  else {l->asset=calloc(1,sizeof*l->asset);if(l->asset){l->asset->id="asset.load";l->count=1;}else ok=false;}
 }
 if(ok&&(l->count!=1||!l->asset->id||strcmp(l->asset->id,"asset.load")))ok=false;
 if(ok){
  free(l->asset->text);l->asset->text=b;b=NULL;l->asset->timer=complete?2.f:30.f;
 }
 free(b);return !SDL_UnlockMutex(p->message_lock)&&ok;
}
bool marvel_product_process_button_manifest_probe(MarvelProductProcessCtor*p,const MarvelProductButtonTextureSource*o,const char*path,bool*out){
 return p&&p->source_button_owner==o&&out&&marvel_product_button_texture_owns_manifest(o,p,p->typed_global.manager,path)&&
  marvel_original_manifest_file_exists(&p->source_manifest,&p->manifest_ops,p->paris,p->typed_global.manager,p->generation,p->source_working_directory,path,out);
}
bool marvel_product_process_button_asset_notice(MarvelProductProcessCtor*p,const MarvelProductButtonTextureSource*o,const char*name,bool done){
 return p&&p->source_button_owner==o&&marvel_product_button_texture_owns_notice(o,p,done,name)&&source_asset_notice(p,"Texture2D",name,done);
}
static bool early_asset_notice(MarvelProductProcessCtor*p,const char*name,bool complete){return source_asset_notice(p,name,name,complete);}
static bool early_settings_cache_begin(MarvelProductProcessCtor*p,MarvelProductCtorStep step,const char*key,const char*name,MarvelSourceObjectCacheItem**item){
 const MarvelSourceObjectCacheItem*prior=NULL;
 if(!same_thread(p)||!marvel_source_object_cache_lookup(&p->typed_global,key,&prior)||prior||
   !p->source->owns_actual_early_asset_route(p->source->ctx,p,step,false))return false;
 /* Source cache TryGetValue then actual AssetPack replacement decision,
    Stopwatch, platform filename (no PLATFORM component in these exact
    authored keys), actual Debug.LogOutput branch then DisplayMessage,
    genuine cache item and actual initially-empty DLC map lookup. */
 uint32_t started=SDL_GetTicks();
 return p->source->owns_actual_early_asset_route(p->source->ctx,p,step,true)&&early_asset_notice(p,name,false)&&marvel_source_object_cache_begin(&p->typed_global,key,name,started,item)&&
  p->source_static_dlc&&!p->source_static_dlc->count;
}
/* Original #9777 enters the process Monitor before the actual file input.
    This first source constructor is on the original main thread; no worker
    or nested source lock is live. Contended source waits stay unsupported. */
bool marvel_product_process_engine_input_begin(MarvelProductProcessCtor*p){
 SDL_mutex*m=NULL;
 if(!same_thread(p)||!marvel_product_global_services_ctor_current(p->globals,MARVEL_CTOR_ENGINE_SETTINGS)||
    !marvel_product_process_content_monitor_read(p,&m)||p->engine_binary_input||p->engine_binary_read||
    p->engine_binary_complete||p->globals->engine.data||p->globals->engine.size||
    !p->typed_disc||p->typed_disc->process!=p||p->typed_disc->global_manager!=p->typed_global.manager||
    !p->typed_global.initialized||p->typed_global.generation!=p->generation||p->engine_cache_item||
    p->content->count||p->content->source_bytes||p->paris_object_scope_initialized||p->paris_object_scope||
    !p->source_working_directory||!engine_global_set(p,true)||!early_settings_select(p,"global/enginesettings")||SDL_TryLockMutex(m))return false;
 /* Exact key and actual first retained source manager. Check real typed
    dictionary, then allocate the actual ObjectCacheItem/children/list.
    Source asset debug/display notices still require their own owner. */
 if(!early_settings_cache_begin(p,MARVEL_CTOR_ENGINE_SETTINGS,"global/enginesettings","EngineSettings",&p->engine_cache_item)){
  (void)SDL_UnlockMutex(m);return fail(p);
 }
 p->engine_binary_input=true;
 if(!engine_manifest(p)){
  p->engine_binary_input=false;(void)SDL_UnlockMutex(m);return fail(p);
 }
 return true;
}
bool marvel_product_process_engine_binary_begin(MarvelProductProcessCtor*p,MarvelCookedBytes b){
 static const uint8_t k[]="Global/EngineSettings";
 if(!same_thread(p)||!p->engine_binary_input||p->engine_binary_read||p->engine_binary_complete||
    !marvel_product_global_services_ctor_current(p->globals,MARVEL_CTOR_ENGINE_SETTINGS)||
    !p->engine_manifest_reached||!p->source_manifest.initialized||p->source_manifest.identity!=p->manifest_static_identity||
    p->paris_object_scope_initialized||p->paris_object_scope||!b.data||!b.size||
    b.data!=p->globals->engine.data||b.size!=p->globals->engine.size||
    !marvel_stage01_product_global_content_owns(p->content,(MarvelCookedBytes){k,sizeof k-1},b,p->generation))return false;
 /* #9728 .cctor establishes scope3 before the first reached static
    getter. Reflection-backed generic cache is a separate unsupported owner.
    #10502 saves the previous scope and writes2 before actual typed Read. */
 p->paris_object_scope_initialized=true;p->paris_object_scope=3;
 p->engine_binary_saved_scope=p->paris_object_scope;p->paris_object_scope=2;
 p->engine_binary_read=true;return true;
}
bool marvel_product_process_engine_input_end(MarvelProductProcessCtor*p,bool actual_read_complete){
 if(!p||!p->engine_binary_input||!p->paris_content_monitor||p->thread!=SDL_ThreadID())return false;
 bool ok=same_thread(p)&&marvel_product_global_services_ctor_current(p->globals,MARVEL_CTOR_ENGINE_SETTINGS)&&actual_read_complete&&p->engine_binary_read&&p->paris_object_scope_initialized&&
   p->paris_object_scope==2&&p->engine_binary_saved_scope==3&&p->engine_binary_identity&&!p->globals->ctor[MARVEL_CTOR_ENGINE_SETTINGS];
 if(ok){
   p->paris_object_scope=p->engine_binary_saved_scope;
   const void*object=NULL;uint64_t id=0;const MarvelSourceObjectCacheItem*published=NULL;
   uint64_t started=p->engine_cache_item?p->engine_cache_item->started_ms:0;
   uint64_t finished=started+(uint32_t)(SDL_GetTicks()-(uint32_t)started);
   ok=p->engine_cache_item&&p->source->read_actual_engine_object(p->source->ctx,p,&object,&id)&&
      object&&id==p->engine_binary_identity&&
      marvel_source_object_cache_publish(&p->typed_global,p->engine_cache_item,object,id,finished)&&
      marvel_source_object_cache_lookup(&p->typed_global,"global/enginesettings",&published)&&published==p->engine_cache_item&&
      early_asset_notice(p,"EngineSettings",true);
   if(ok)p->engine_binary_complete=true;
 }
 /* #10502 restores only on successful Read; #9777 finally always exits
    its Monitor. Failed partial scope is retained, not falsely repaired. */
 p->engine_binary_input=false;p->engine_binary_read=false;
 if(SDL_UnlockMutex(p->paris_content_monitor))ok=false;
 return ok||fail(p);
}
bool marvel_product_process_engine_create_or_load_finish(MarvelProductProcessCtor*p){
 if(!same_thread(p)||!p->engine_binary_complete||p->engine_binary_input||p->engine_binary_read||
    p->engine_create_or_load_complete||!p->engine_binary_identity||p->paris_object_scope!=3||p->globals->ctor[MARVEL_CTOR_ENGINE_SETTINGS]||
    !marvel_product_global_services_ctor_current(p->globals,MARVEL_CTOR_ENGINE_SETTINGS)||
    !engine_global_set(p,false)||!p->source->complete_actual_engine_create_or_load(p->source->ctx,p,p->engine_binary_identity))return fail(p);
 p->engine_create_or_load_complete=true;return true;
}
bool marvel_product_process_game_owns_global_write(const MarvelProductProcessCtor*p,bool value){
 MarvelProductContextSnapshot s={0};
 return same_thread(p)&&p->game_global_write&&p->game_global_value==value&&p->engine_create_or_load_complete&&
  marvel_product_global_services_ctor_current(p->globals,MARVEL_CTOR_GAME_SETTINGS)&&!p->game_binary_input&&!p->game_create_or_load_complete&&
  (value?!p->game_binary_complete:p->game_binary_complete)&&marvel_product_context_state_read(&p->source_context_state,&s)&&
  s.generation==p->generation&&!s.context&&!s.worker&&!s.worker_alive&&s.loading_state==5&&s.use_global_content!=value&&!s.serializing&&!s.handed_off;
}
static bool game_global_set(MarvelProductProcessCtor*p,bool value){
 if(!p||p->game_global_write)return false;
 p->game_global_write=true;p->game_global_value=value;
 bool ok=marvel_product_context_state_use_global(&p->source_context_state,value);
 p->game_global_write=false;return ok;
}
bool marvel_product_process_game_input_begin(MarvelProductProcessCtor*p){
 SDL_mutex*m=NULL;const MarvelSourceObjectCacheItem*engine=NULL;
 if(!same_thread(p)||!p->engine_create_or_load_complete||!p->engine_manifest_reached||!p->source_manifest.initialized||
   !marvel_product_global_services_ctor_current(p->globals,MARVEL_CTOR_GAME_SETTINGS)||!marvel_product_process_content_monitor_read(p,&m)||
   p->game_binary_input||p->game_binary_read||p->game_binary_complete||p->game_cache_item||p->globals->game.data||
   p->typed_global.loaded.count!=1||p->typed_global.stack.count!=1||p->content->count!=1||
   !marvel_source_object_cache_lookup(&p->typed_global,"global/enginesettings",&engine)||engine!=p->engine_cache_item||
   !p->paris_object_scope_initialized||p->paris_object_scope!=3||
   !game_global_set(p,true)||!early_settings_select(p,"global/gamesettings")||SDL_TryLockMutex(m))return false;
 if(!early_settings_cache_begin(p,MARVEL_CTOR_GAME_SETTINGS,"global/gamesettings","GameSettings",&p->game_cache_item)){
  (void)SDL_UnlockMutex(m);return fail(p);
 }
 p->game_binary_input=true;bool exists=false;
 if(!marvel_original_manifest_file_exists(&p->source_manifest,&p->manifest_ops,p->paris,p->typed_global.manager,p->generation,
      p->source_working_directory,"D:/Content/Global/GameSettings.zpbn",&exists)||!exists){
  p->game_binary_input=false;(void)SDL_UnlockMutex(m);return fail(p);
 }
 p->game_manifest_reached=true;return true;
}
bool marvel_product_process_game_binary_begin(MarvelProductProcessCtor*p,MarvelCookedBytes b){
 static const uint8_t k[]="Global/GameSettings";
 if(!manifest_game_scope(p)||!p->game_manifest_reached||p->paris_object_scope!=3||!b.data||!b.size||
   b.data!=p->globals->game.data||b.size!=p->globals->game.size||
   !marvel_stage01_product_global_content_owns(p->content,(MarvelCookedBytes){k,sizeof k-1},b,p->generation))return false;
 p->paris_object_scope=2;p->game_binary_read=true;return true;
}
bool marvel_product_process_game_input_end(MarvelProductProcessCtor*p,bool actual_read_complete){
 if(!p||!p->game_binary_input||!p->paris_content_monitor||p->thread!=SDL_ThreadID())return false;
 bool ok=same_thread(p)&&marvel_product_global_services_ctor_current(p->globals,MARVEL_CTOR_GAME_SETTINGS)&&actual_read_complete&&p->game_binary_read&&
   p->paris_object_scope==2&&p->game_binary_identity&&!p->globals->ctor[MARVEL_CTOR_GAME_SETTINGS]&&p->game_cache_item;
 if(ok){
  p->paris_object_scope=3;
  const void*object=NULL;uint64_t id=0;const MarvelSourceObjectCacheItem*published=NULL;
  uint64_t started=p->game_cache_item->started_ms,finished=started+(uint32_t)(SDL_GetTicks()-(uint32_t)started);
  ok=p->source->read_actual_game_object(p->source->ctx,p,&object,&id)&&object&&id==p->game_binary_identity&&
    marvel_source_object_cache_publish(&p->typed_global,p->game_cache_item,object,id,finished)&&
    marvel_source_object_cache_lookup(&p->typed_global,"global/gamesettings",&published)&&published==p->game_cache_item&&
    early_asset_notice(p,"GameSettings",true);
  if(ok)p->game_binary_complete=true;
 }
 p->game_binary_input=false;p->game_binary_read=false;
 if(SDL_UnlockMutex(p->paris_content_monitor))ok=false;return ok||fail(p);
}
bool marvel_product_process_game_create_or_load_finish(MarvelProductProcessCtor*p){
 if(!same_thread(p)||!p->game_binary_complete||p->game_binary_input||p->game_binary_read||p->game_create_or_load_complete||
   !p->game_binary_identity||p->paris_object_scope!=3||p->globals->ctor[MARVEL_CTOR_GAME_SETTINGS]||
   !marvel_product_global_services_ctor_current(p->globals,MARVEL_CTOR_GAME_SETTINGS)||
   !game_global_set(p,false)||!p->source->complete_actual_game_create_or_load(p->source->ctx,p,p->game_binary_identity))return fail(p);
 p->game_create_or_load_complete=true;return true;
}
bool marvel_product_process_menu_owns_global_write(const MarvelProductProcessCtor*p,bool value){
 MarvelProductContextSnapshot s={0};
 return same_thread(p)&&p->menu_global_write&&p->menu_global_value==value&&p->game_create_or_load_complete&&
  marvel_product_global_services_ctor_current(p->globals,MARVEL_CTOR_MENU_SETTINGS)&&!p->menu_binary_input&&!p->menu_create_or_load_complete&&
  (value?!p->menu_binary_complete:p->menu_binary_complete)&&marvel_product_context_state_read(&p->source_context_state,&s)&&
  s.generation==p->generation&&!s.context&&!s.worker&&!s.worker_alive&&s.loading_state==5&&s.use_global_content!=value&&!s.serializing&&!s.handed_off;
}
static bool menu_global_set(MarvelProductProcessCtor*p,bool value){
 if(!p||p->menu_global_write)return false;
 p->menu_global_write=true;p->menu_global_value=value;
 bool ok=marvel_product_context_state_use_global(&p->source_context_state,value);
 p->menu_global_write=false;return ok;
}
bool marvel_product_process_menu_input_begin(MarvelProductProcessCtor*p){
 SDL_mutex*m=NULL;const MarvelSourceObjectCacheItem*engine=NULL,*game=NULL;
 if(!same_thread(p)||!p->game_create_or_load_complete||!p->game_manifest_reached||!p->source_manifest.initialized||
   !marvel_product_global_services_ctor_current(p->globals,MARVEL_CTOR_MENU_SETTINGS)||!marvel_product_process_content_monitor_read(p,&m)||
   p->menu_binary_input||p->menu_binary_read||p->menu_binary_complete||p->menu_cache_item||p->globals->data->menu_source.data||
   p->typed_global.loaded.count!=2||p->typed_global.stack.count!=2||p->content->count!=2||
   !marvel_source_object_cache_lookup(&p->typed_global,"global/enginesettings",&engine)||engine!=p->engine_cache_item||
   !marvel_source_object_cache_lookup(&p->typed_global,"global/gamesettings",&game)||game!=p->game_cache_item||
   p->typed_global.stack.rows[0]!=engine||p->typed_global.stack.rows[1]!=game||game->parent!=engine||
   p->globals->ctor[MARVEL_CTOR_GAME_SETTINGS]!=p->game_binary_identity||
   !p->paris_object_scope_initialized||p->paris_object_scope!=3||
   !menu_global_set(p,true)||!early_settings_select(p,"global/menusettings")||SDL_TryLockMutex(m))return false;
 if(!early_settings_cache_begin(p,MARVEL_CTOR_MENU_SETTINGS,"global/menusettings","MenuSettings",&p->menu_cache_item)){
  (void)SDL_UnlockMutex(m);return fail(p);
 }
 p->menu_binary_input=true;bool exists=false;
 if(!marvel_original_manifest_file_exists(&p->source_manifest,&p->manifest_ops,p->paris,p->typed_global.manager,p->generation,
      p->source_working_directory,"D:/Content/Global/MenuSettings.zpbn",&exists)||!exists){
  p->menu_binary_input=false;(void)SDL_UnlockMutex(m);return fail(p);
 }
 p->menu_manifest_reached=true;return true;
}
bool marvel_product_process_menu_binary_begin(MarvelProductProcessCtor*p,MarvelCookedBytes b){
 static const uint8_t k[]="Global/MenuSettings";
 if(!manifest_menu_scope(p)||!p->menu_manifest_reached||p->paris_object_scope!=3||!b.data||!b.size||
   b.data!=p->globals->data->menu_source.data||b.size!=p->globals->data->menu_source.size||
   !marvel_stage01_product_global_content_owns(p->content,(MarvelCookedBytes){k,sizeof k-1},b,p->generation))return false;
 p->paris_object_scope=2;p->menu_binary_read=true;return true;
}
bool marvel_product_process_menu_input_end(MarvelProductProcessCtor*p,bool actual_read_complete){
 if(!p||!p->menu_binary_input||!p->paris_content_monitor||p->thread!=SDL_ThreadID())return false;
 bool ok=same_thread(p)&&marvel_product_global_services_ctor_current(p->globals,MARVEL_CTOR_MENU_SETTINGS)&&actual_read_complete&&p->menu_binary_read&&
   p->paris_object_scope==2&&p->menu_binary_identity&&!p->globals->ctor[MARVEL_CTOR_MENU_SETTINGS]&&p->menu_cache_item;
 if(ok){
  p->paris_object_scope=3;
  const void*object=NULL;uint64_t id=0;const MarvelSourceObjectCacheItem*published=NULL;
  uint64_t started=p->menu_cache_item->started_ms,finished=started+(uint32_t)(SDL_GetTicks()-(uint32_t)started);
  ok=p->source->read_actual_menu_object(p->source->ctx,p,&object,&id)&&object&&id==p->menu_binary_identity&&
    marvel_source_object_cache_publish(&p->typed_global,p->menu_cache_item,object,id,finished)&&
    marvel_source_object_cache_lookup(&p->typed_global,"global/menusettings",&published)&&published==p->menu_cache_item&&
    early_asset_notice(p,"MenuSettings",true);
  if(ok)p->menu_binary_complete=true;
 }
 p->menu_binary_input=false;p->menu_binary_read=false;
 if(SDL_UnlockMutex(p->paris_content_monitor))ok=false;return ok||fail(p);
}
bool marvel_product_process_menu_create_or_load_finish(MarvelProductProcessCtor*p){
 if(!same_thread(p)||!p->menu_binary_complete||p->menu_binary_input||p->menu_binary_read||p->menu_create_or_load_complete||
   !p->menu_binary_identity||p->paris_object_scope!=3||p->globals->ctor[MARVEL_CTOR_MENU_SETTINGS]||
   !marvel_product_global_services_ctor_current(p->globals,MARVEL_CTOR_MENU_SETTINGS)||
   !menu_global_set(p,false)||!p->source->complete_actual_menu_create_or_load(p->source->ctx,p,p->menu_binary_identity))return fail(p);
 p->menu_create_or_load_complete=true;return true;
}
bool marvel_product_process_action_owns_raw(const MarvelProductProcessCtor*p,MarvelCookedBytes k){
 if(!manifest_action_scope(p))return false;
 static const char*slash[]={"Global/InputActionSets","InputActions/Menu","InputActions/Player"};
 static const char*back[]={"Global\\InputActionSets","InputActions\\Menu","InputActions\\Player"};
 unsigned i=p->action_scope-1;
 return (p->action_manifest_bits&(1u<<i))&&(marvel_cooked_string_equals(k,slash[i])||marvel_cooked_string_equals(k,back[i]));
}
bool marvel_product_process_action_load(MarvelProductProcessCtor*p){
 SDL_mutex*m=NULL;MarvelProductContextSnapshot state={0};
 if(!same_thread(p)||!p->menu_create_or_load_complete||!p->menu_manifest_reached||p->action_scope||p->action_completed||
   !marvel_product_global_services_ctor_current(p->globals,MARVEL_CTOR_ACTION_LOAD)||!marvel_product_process_content_monitor_read(p,&m)||
   !p->source_initial_preloaded_names||p->source_initial_preloaded_names->count||p->paris_object_scope!=3||
   !marvel_product_context_state_read(&p->source_context_state,&state)||state.context||state.worker||state.use_global_content||state.serializing||
   !p->globals->data->input.source_product_ctor||p->globals->data->input.id!=p->globals->ctor[MARVEL_CTOR_ACTION_MANAGER])return false;
 MarvelSourceInputRegistry*r=&p->globals->data->input;
 static const char*keys[]={"global/inputactionsets","inputactions/menu","inputactions/player"};
 static const char*names[]={"InputActionSets","Menu","Player"};
 static const char*types[]={"InputActionSetList","InputActionSet","InputActionSet"};
 for(unsigned i=0;i<3;i++){
  const MarvelSourceObjectCacheItem*prior=NULL;MarvelSourceObjectCacheItem*parent=i?p->action_cache_item[i-1]:p->menu_cache_item;
  /* #11859 explicit true,false; #11860 default overload uses actual
     UseGlobal=false, no current ContextInfo -> same actual global manager.
     Original #20055 still checks actual preloaded names/plain global key. */
  if(p->typed_global.loaded.count!=3+i||p->typed_global.stack.count!=3+i||p->content->count!=3+i||
    !parent||p->typed_global.stack.rows[2+i]!=parent||!parent->object_identity||
    !marvel_source_object_cache_lookup(&p->typed_global,keys[i],&prior)||prior||SDL_TryLockMutex(m))return fail(p);
  bool ok=marvel_source_object_cache_lookup(&p->typed_global,keys[i],&prior)&&!prior&&
    p->source->owns_actual_early_asset_route(p->source->ctx,p,MARVEL_CTOR_ACTION_LOAD,false);
  uint32_t started=SDL_GetTicks();
  ok=ok&&p->source->owns_actual_early_asset_route(p->source->ctx,p,MARVEL_CTOR_ACTION_LOAD,true)&&
    source_asset_notice(p,types[i],names[i],false)&&marvel_source_object_cache_begin(&p->typed_global,keys[i],names[i],started,&p->action_cache_item[i])&&
    p->action_cache_item[i]->parent==parent&&p->source_static_dlc&&!p->source_static_dlc->count;
  if(ok)p->action_scope=i+1;
  bool exists=false;MarvelCookedBytes b={0};
  ok=ok&&marvel_original_manifest_file_exists(&p->source_manifest,&p->manifest_ops,p->paris,p->typed_global.manager,p->generation,
    p->source_working_directory,action_manifest_path(i),&exists)&&exists;
  if(ok)p->action_manifest_bits|=1u<<i;
  ok=ok&&marvel_stage01_product_global_input_source_read(p->globals->data,i,&b);
  if(ok){p->paris_object_scope=2;ok=marvel_stage01_product_global_input_source_decode(p->globals->data,i,b);}
  const void*obj=i==0?(const void*)&r->source_list:i==1?(const void*)&r->menu:(const void*)&r->player;
  uint64_t id=i?r->set_identity[i-1]:r->source_list.identity;
  if(ok){
   p->paris_object_scope=3;uint64_t finished=started+(uint32_t)(SDL_GetTicks()-started);
   ok=id&&marvel_source_object_cache_publish(&p->typed_global,p->action_cache_item[i],obj,id,finished)&&
      marvel_source_object_cache_lookup(&p->typed_global,keys[i],&prior)&&prior==p->action_cache_item[i]&&source_asset_notice(p,types[i],names[i],true);
  }
  p->action_scope=0;
  if(SDL_UnlockMutex(m))ok=false;
  if(!ok)return fail(p);
  p->action_completed++;
  if(!i){if(!marvel_source_input_registry_source_select_paths(r,p->serial))return fail(p);}
  else if(!marvel_source_input_registry_source_add(r,i-1,obj,id))return fail(p);
 }
 return (p->action_completed==3&&p->action_manifest_bits==7&&marvel_stage01_product_global_input_source_finish(p->globals->data))||fail(p);
}
static bool renderer_pixel_cached(const MarvelProductProcessCtor*p,const MarvelProductBootRenderer*r,unsigned i){
 const MarvelRendererPixelSource*x=marvel_renderer_pixel_source(i);const MarvelSourceObjectCacheItem*item=NULL;
 if(!x||!r->textures||!r->texture_content||!marvel_source_object_cache_lookup(&p->typed_global,x->key,&item)||!item||item!=p->renderer_pixel_item[i])return false;
 const MarvelProductRendererTexture*v=&p->renderer_pixel[i];const MarvelNativeBootTexture*t=r->textures->entries+i;
 return item->object==v&&item->object_identity==v->identity&&v->identity&&v->identity!=t->resource&&v->identity!=t->lease&&
  v->physical==t&&v->original.data==t->original.data&&v->original.size==t->original.size&&v->generation==p->generation&&
  t->generation==p->generation&&v->resource==t->resource&&v->lease==t->lease&&t->source==r->texture_content&&
  v->manager.global&&!v->manager.context&&v->manager.manager==p->typed_global.manager&&v->width==x->width&&v->height==x->height&&
  t->width==x->width&&t->height==x->height&&t->native_width==x->native_axis&&t->native_height==x->native_axis&&t->format==GPU_RGBA8&&
  t->decoded_bytes==x->native_axis*x->native_axis*4u&&t->original.size==x->raw_bytes&&marvel_native_boot_texture_live(r->textures,(MarvelBootTextureId)i)&&
  item->parent==(i?p->renderer_pixel_item[i-1]:p->action_cache_item[2])&&p->typed_global.stack.count>6+i&&p->typed_global.stack.rows[6+i]==item;
}
bool marvel_product_process_renderer_pixels_own(const MarvelProductProcessCtor*p,const MarvelProductBootRenderer*r){
 /* Read-only durable source receipt. Later actual source rows may append;
    original renderer objects and typed source leases remain the same. */
 SDL_mutex*m=NULL;
 if(!p||!r||p->source_pixel_renderer!=r||p->renderer_pixel_count!=2||p->renderer_pixel_scope||
   p->renderer_pixel_manifest_bits[0]!=3||p->renderer_pixel_manifest_bits[1]!=3||
   p->renderer_pixel_field[0]!=&p->renderer_pixel[0]||p->renderer_pixel_field[1]!=&p->renderer_pixel[1]||
   !marvel_product_process_content_monitor_read(p,&m)||SDL_LockMutex(m))return false;
 bool ok=renderer_pixel_cached(p,r,0)&&renderer_pixel_cached(p,r,1)&&p->renderer_pixel[0].identity!=p->renderer_pixel[1].identity;
 return !SDL_UnlockMutex(m)&&ok;
}
bool marvel_product_process_renderer_pixel_load(MarvelProductProcessCtor*p,MarvelProductBootRenderer*r,unsigned i){
 const MarvelRendererPixelSource*x=marvel_renderer_pixel_source(i);SDL_mutex*m=NULL;MarvelProductContentContext current={0};
 if(!x||!renderer_pixel_source(p,r)||r->prefix_ready||r->tail_ready||
  !marvel_product_global_services_step_current(p->globals,MARVEL_GLOBAL_RENDERER_INIT)||!p->source->owns_actual_renderer_pixel_visit||
  p->renderer_pixel_count!=i||p->renderer_pixel_scope||p->renderer_pixel_item[i]||p->renderer_pixel_field[i]||p->renderer_pixel_manifest_bits[i]||
  (i?p->source_pixel_renderer!=r:p->source_pixel_renderer!=NULL)||!r->textures||!r->texture_content||r->textures->entries[i].live||
  !marvel_product_process_content_monitor_read(p,&m)||!p->source_initial_preloaded_names||p->source_initial_preloaded_names->count||
  !marvel_product_frontend_disc_read_context(p->typed_disc,&current)||!current.global||current.context||current.manager!=p->typed_global.manager)return fail(p);
 const MarvelSourceObjectCacheItem*prior=NULL;MarvelSourceObjectCacheItem*parent=i?p->renderer_pixel_item[0]:p->action_cache_item[2];
 /* Actual #20055 first checks preloaded names/plain global IsAssetLoaded,
    current ContextInfo absent -> actual same global manager; default
    overload reads UseGlobal=false, forceReload=false. */
 if(!marvel_source_object_cache_lookup(&p->typed_global,x->key,&prior)||prior||SDL_TryLockMutex(m))return fail(p);
 bool ok=false;MarvelCookedBytes raw={0};uint64_t gen=0;
 if(p->typed_global.loaded.count!=6+i||p->typed_global.stack.count!=6+i||p->content->count!=6||
   !parent||!parent->object_identity||p->typed_global.stack.rows[5+i]!=parent||
   !marvel_source_object_cache_lookup(&p->typed_global,x->key,&prior)||prior||
   (i&&!renderer_pixel_cached(p,r,0))||!p->source->owns_actual_renderer_pixel_visit(p->source->ctx,p,r,i,false))goto done;
 /* Actual AssetPack/Debug source route, Stopwatch and #20075 notice
    before source ObjectCacheItem append; process owns same DLC map. */
 uint32_t start=SDL_GetTicks();
 if(!p->source->owns_actual_renderer_pixel_visit(p->source->ctx,p,r,i,true)||
   !source_asset_notice(p,"Texture2D",x->basename,false)||
   !marvel_source_object_cache_begin(&p->typed_global,x->key,x->basename,start,&p->renderer_pixel_item[i])||
   p->renderer_pixel_item[i]->parent!=parent||!p->source_static_dlc||p->source_static_dlc->count)goto done;
 p->source_pixel_renderer=r;p->renderer_pixel_scope=i+1;bool exists=true;
 if(!marvel_original_manifest_file_exists(&p->source_manifest,&p->manifest_ops,p->paris,current.manager,p->generation,p->source_working_directory,x->binary_path,&exists)||exists)goto done;
 p->renderer_pixel_manifest_bits[i]=1;
 /* #9782 raw generic default(T) null; actual #9772 global JSON cache
    has not yet been allocated by later real preload worker. */
 if(p->source_json_assembly||p->source_global_compressed_json_cache||p->source_global_compressed_json_identity)goto done;
 exists=true;
 if(!marvel_original_manifest_file_exists(&p->source_manifest,&p->manifest_ops,p->paris,current.manager,p->generation,p->source_working_directory,x->json_path,&exists)||exists)goto done;
 p->renderer_pixel_manifest_bits[i]=3;
 /* Actual base Texture2D source .zxnb open/strict XNB typed read, then
    independently verified approved native MBTX physical lease. */
 const char*k=marvel_native_boot_texture_source_key((MarvelBootTextureId)i);
 if(!manifest_renderer_pixel_scope(p)||!k||!r->texture_content->read(r->texture_content->ctx,k,&raw,&gen)||gen!=p->generation||
   !r->texture_content->owns(r->texture_content->ctx,k,raw,gen)||!marvel_renderer_pixel_source_verify(i,raw)||
   !marvel_native_boot_texture_load(r->textures,(MarvelBootTextureId)i,r->texture_content,p->serial))goto done;
 const MarvelNativeBootTexture*t=r->textures->entries+i;
 if(t->original.data!=raw.data||t->original.size!=raw.size||*p->serial==UINT64_MAX)goto done;
 MarvelProductRendererTexture*v=&p->renderer_pixel[i];
 *v=(MarvelProductRendererTexture){.manager=current,.physical=t,.original=raw,.identity=++*p->serial,.generation=gen,.resource=t->resource,.lease=t->lease,.width=x->width,.height=x->height};
 if(!marvel_source_object_cache_publish(&p->typed_global,p->renderer_pixel_item[i],v,v->identity,start+(uint32_t)(SDL_GetTicks()-start))||
   !renderer_pixel_cached(p,r,i)||!source_asset_notice(p,"Texture2D",x->basename,true))goto done;
 ok=true;
done:
 p->renderer_pixel_scope=0;
 if(SDL_UnlockMutex(m))ok=false;
 if(!ok)return fail(p);
 /* Actual #15562 stores renderer Pixel then Circle after Load returns. */
 p->renderer_pixel_field[i]=&p->renderer_pixel[i];p->renderer_pixel_count++;
 return true;
}
bool marvel_product_process_bind_global_json_cache(MarvelProductProcessCtor*p,const MarvelProductPreloadAssembly*a,const void*d,uint64_t id){
 if(!live(p)||!a||!a->prepared||a->failed||!a->workers||!a->leaves||!d||!id||p->source_json_assembly||p->source_global_compressed_json_cache||
    p->source_global_compressed_json_identity||!p->typed_disc||!p->typed_global.initialized||
    a->globals!=p->globals||a->context!=&p->source_context_state||p->globals->preload!=&a->workers->source||
    d!=&a->leaves->json_dictionary||a->json_dictionary!=d||a->json_id!=id||a->leaves->json_dictionary.identity||a->leaves->json_dictionary.count||
    !marvel_product_boot_worker_owner_current_role(a->workers,MARVEL_PRELOAD_JSON))return false;
 /* #9772 only actual global manager call in #20049 source worker.
    Existing dictionary is the actual allocated empty object; not a
    second synthetic cache. Worker completion publishes it before read. */
 p->source_json_assembly=a;p->source_global_compressed_json_cache=d;p->source_global_compressed_json_identity=id;
 return true;
}
bool marvel_product_process_global_json_cache_empty(const MarvelProductProcessCtor*p){
 if(!same_thread(p)||!p->globals->preload||!p->typed_disc||!p->typed_global.initialized)return false;
 const MarvelSourcePreloadWorker*w=p->globals->preload->workers+MARVEL_PRELOAD_JSON;
 if(!SDL_AtomicGet((SDL_atomic_t*)&w->finished)||SDL_AtomicGet((SDL_atomic_t*)&w->failed)||!w->completion_receipt)return false;
 const MarvelProductPreloadAssembly*a=p->source_json_assembly;
 const void*d=p->source_global_compressed_json_cache;
 uint64_t id=p->source_global_compressed_json_identity;
 return a&&a->prepared&&!a->failed&&a->globals==p->globals&&a->context==&p->source_context_state&&a->workers&&
   &a->workers->source==p->globals->preload&&a->leaves&&d==&a->leaves->json_dictionary&&d==a->json_dictionary&&id&&
   id==a->json_id&&id==a->leaves->json_dictionary.identity&&id==w->completion_receipt&&
   !a->leaves->json_dictionary.count&&a->leaves->ops->owns_json_cache(a->leaves->ops->ctx,d,id);
}
bool marvel_product_process_texture_manifest_probe(MarvelProductProcessCtor*p,const MarvelPrologueTextureCache*c,const MarvelProloguePhysicalTexture*a,MarvelProductContentContext manager,MarvelCookedBytes key,bool json){
 int row=manifest_bg_row(key);MarvelPrologueTextureCacheVisit phase=json?MPT_JSON_LOOKUP:MPT_BINARY_LOOKUP;
 if(!p||row<0||p->manifest_texture_phase||p->manifest_texture_cache||
    !manifest_texture_source(p,c,a,manager,key,phase))return false;
 unsigned i=(unsigned)row;const MarvelSourceObjectCacheItem*item=c->inflight_item;
 if(json){
  if(p->manifest_bg_bits[i]!=1||p->manifest_bg_item[i]!=item||!manifest_context_same(p->manifest_bg_manager[i],manager)||
     !marvel_product_frontend_disc_json_cache_miss(p->typed_disc,manager,key))return false;
 }else if(p->manifest_bg_bits[i]||p->manifest_bg_item[i]||p->manifest_bg_manager[i].manager)return false;
 p->manifest_texture_cache=c;p->manifest_texture_actor=a;p->manifest_texture_manager=manager;p->manifest_texture_path=key;p->manifest_texture_phase=phase;
 bool exists=true;bool ok=marvel_original_manifest_file_exists(&p->source_manifest,&p->manifest_ops,p->paris,manager.manager,p->generation,
   p->source_working_directory,manifest_bg_path(i,json),&exists)&&!exists;
 p->manifest_texture_phase=0;p->manifest_texture_cache=NULL;p->manifest_texture_actor=NULL;p->manifest_texture_manager=(MarvelProductContentContext){0};p->manifest_texture_path=(MarvelCookedBytes){0};
 if(ok){
  p->manifest_bg_item[i]=item;p->manifest_bg_manager[i]=manager;p->manifest_bg_bits[i]|=json?2u:1u;
 }
 return ok;
}
bool marvel_product_process_texture_manifest_owns_probes(const MarvelProductProcessCtor*p,const MarvelPrologueTextureCache*c,const MarvelProloguePhysicalTexture*a,MarvelProductContentContext manager,MarvelCookedBytes key){
 int row=manifest_bg_row(key);
 return row>=0&&manifest_texture_source(p,c,a,manager,key,MPT_NATIVE_LOAD)&&!p->manifest_texture_phase&&!p->manifest_texture_cache&&
   p->manifest_bg_bits[row]==3&&p->manifest_bg_item[row]==c->inflight_item&&manifest_context_same(p->manifest_bg_manager[row],manager);
}
#endif
bool marvel_product_process_context_read(const MarvelProductProcessCtor*p,uint64_t*out,bool*load,bool*save){
 if(!p||!out||!load||!save||!marvel_product_process_ctor_owns((void*)p,MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT,p->context))return false;
 *out=p->context;*load=p->threaded_load;*save=p->threaded_save;return true;
}
bool marvel_product_process_early_filter(MarvelProductProcessCtor*p,unsigned mode){
 if(!live(p)||!p->context||!context_idle(p)||p->initial_filter_applied||mode!=0||
   !p->source->owns_actual_initial_filter(p->source->ctx,p->context,mode))return fail(p);
 p->display_shader=p->display_data=NULL;p->early_filter=mode;p->initial_filter_applied=true;return true;
}
bool marvel_product_process_initial_filter_owns(const MarvelProductProcessCtor*p){return live(p)&&p->context&&p->initial_filter_applied&&!p->early_filter&&!p->display_shader&&!p->display_data;}
