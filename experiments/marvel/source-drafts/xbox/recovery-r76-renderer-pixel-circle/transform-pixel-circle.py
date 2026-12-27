from pathlib import Path
import sys
p=Path(sys.argv[1])
def edit(f,fn):
 x=p/f;s=x.read_text();t=fn(s);assert t!=s,f;x.write_text(t)
def rep(s,a,b):
 assert s.count(a)==1,(a,s.count(a));return s.replace(a,b)
def ph(s):
 s=rep(s,'typedef struct MarvelSourceEarlyDictionary', '''struct MarvelProductBootRenderer;
struct MarvelNativeBootTexture;
typedef struct MarvelProductRendererTexture {
 MarvelProductContentContext manager;
 const struct MarvelNativeBootTexture*physical;
 MarvelCookedBytes original;
 uint64_t identity,generation,resource,lease;
 unsigned width,height;
} MarvelProductRendererTexture;
typedef struct MarvelSourceEarlyDictionary''')
 s=rep(s,' bool (*read_actual_menu_object)', ''' bool (*owns_actual_renderer_pixel_visit)(void*,const MarvelProductProcessCtor*,const struct MarvelProductBootRenderer*,unsigned,bool);
 bool (*read_actual_menu_object)''')
 s=rep(s,' unsigned action_scope,action_completed,action_manifest_bits;', ''' unsigned action_scope,action_completed,action_manifest_bits;
 const struct MarvelProductBootRenderer*source_pixel_renderer;
 MarvelSourceObjectCacheItem *renderer_pixel_item[2];
 MarvelProductRendererTexture renderer_pixel[2];
 const MarvelProductRendererTexture *renderer_pixel_field[2];
 unsigned renderer_pixel_count,renderer_pixel_scope,renderer_pixel_manifest_bits[2];''')
 s=rep(s,'bool marvel_product_process_action_load(', '''bool marvel_product_process_renderer_pixel_load(MarvelProductProcessCtor*,struct MarvelProductBootRenderer*,unsigned);
bool marvel_product_process_renderer_pixels_own(const MarvelProductProcessCtor*,const struct MarvelProductBootRenderer*);
bool marvel_product_process_action_load(''')
 return s
edit('marvel_product_process_ctor.h',ph)
def pc(s):
 s=rep(s,'#include "marvel_product_preload_assembly.h"','#include "marvel_product_preload_assembly.h"\n#include "marvel_stage01_product_boot_renderer.h"\n#include "marvel_renderer_pixel_circle_source.h"')
 s=rep(s,'!p->source->read_actual_menu_object||','!p->source->owns_actual_renderer_pixel_visit||!p->source->read_actual_menu_object||')
 s=rep(s,'static int manifest_bg_row(', '''static bool renderer_pixel_source(const MarvelProductProcessCtor*p,const MarvelProductBootRenderer*r){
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
static int manifest_bg_row(''')
 s=rep(s,' unsigned phase=p->manifest_texture_phase;', ''' if(manifest_renderer_pixel_scope(p)){
  unsigned i=p->renderer_pixel_scope-1,bits=p->renderer_pixel_manifest_bits[i];const MarvelRendererPixelSource*x=marvel_renderer_pixel_source(i);
  return manager==p->typed_global.manager&&m->initialized&&x&&
   ((!bits&&!strcmp(path,x->binary_path))||(bits==1&&!strcmp(path,x->json_path)));
 }
 unsigned phase=p->manifest_texture_phase;''')
 s=rep(s,'bool marvel_product_process_bind_global_json_cache(','''static bool renderer_pixel_cached(const MarvelProductProcessCtor*p,const MarvelProductBootRenderer*r,unsigned i){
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
bool marvel_product_process_bind_global_json_cache(''')
 return s
edit('marvel_product_process_ctor.c',pc)
edit('marvel_stage01_product_boot_renderer.c',lambda s:rep(rep(rep(rep(s,'#include <string.h>','#include <string.h>\n#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT\n#include "marvel_product_process_ctor.h"\n#endif'), 'bool marvel_product_boot_renderer_prefix(','''static bool source_pixel_load(MarvelProductBootRenderer*r,MarvelBootTextureId i){
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 if(r->services->binary_process)return marvel_product_process_renderer_pixel_load(r->services->binary_process,r,i);
#endif
 return marvel_native_boot_texture_load(r->textures,i,r->texture_content,r->serial);
}
bool marvel_product_boot_renderer_prefix('''),'!marvel_native_boot_texture_load(r->textures,MARVEL_BOOT_PIXEL,r->texture_content,r->serial)','!source_pixel_load(r,MARVEL_BOOT_PIXEL)'), '!marvel_native_boot_texture_load(r->textures,MARVEL_BOOT_CIRCLE,r->texture_content,r->serial)','!source_pixel_load(r,MARVEL_BOOT_CIRCLE)'))
# independently reproof actual root source before terminal renderer init (not merely matching physical texture)
edit('marvel_stage01_product_boot_renderer.c',lambda s:rep(s,'    for(size_t i=0;i<sizeof effects/sizeof *effects;++i)\n      if(!r->ops->owns_actual_effect', '''#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    if(r->services->binary_process&&!marvel_product_process_renderer_pixels_own(r->services->binary_process,r))return false;
#endif
    for(size_t i=0;i<sizeof effects/sizeof *effects;++i)
      if(!r->ops->owns_actual_effect'''))
def rt(s):
 s=rep(s,'static bool complete_engine_create_or_load(','''static bool renderer_pixel_visit(void*u,const MarvelProductProcessCtor*p,const MarvelProductBootRenderer*r,unsigned i,bool log_phase){
 NativeApp*a=u;bool editor=true,enabled=true,assets=true;
 if(!root(a)||p!=&a->process||r!=&a->render.renderer||i>1||p->renderer_pixel_count!=i||
    r->textures!=&a->render.textures||r->texture_content!=&a->render.raw.content||
    !a->app.constructor_complete||!a->globals.constructed||!a->render.prepared||
    !marvel_product_global_services_step_current(&a->globals,MARVEL_GLOBAL_RENDERER_INIT)||
    a->globals.renderer_prefix||a->globals.buttons||a->render.raw.retained[i].data||a->render.textures.entries[i].live)return false;
 if(log_phase)return a->globals.ctor[MARVEL_CTOR_DEBUG_SETTINGS]==a->debug_epic.debug&&
  marvel_product_debug_epic_asset_log_read(&a->debug_epic,&enabled,&assets)&&!enabled&&!assets;
 return a->debug_epic.ops->read_actual_editor_mode(a->debug_epic.ops->ctx,&editor)&&!editor&&
   !a->local.asset_packs_created&&!a->globals.receipt[MARVEL_GLOBAL_ASSET_PACKS_CREATE];
}
static bool complete_engine_create_or_load(''')
 s=rep(s,' a->process_ops.read_actual_menu_object=actual_menu_object;',' a->process_ops.owns_actual_renderer_pixel_visit=renderer_pixel_visit;\n a->process_ops.read_actual_menu_object=actual_menu_object;')
 return s
edit('marvel_product_native_context_main.c',rt)
