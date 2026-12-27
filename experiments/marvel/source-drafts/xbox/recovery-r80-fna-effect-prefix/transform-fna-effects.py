from pathlib import Path
import sys
p=Path(sys.argv[1])
def edit(f,fn):
 x=p/f;s=x.read_text();t=fn(s);assert t!=s,f;x.write_text(t)
def rep(s,a,b):
 assert s.count(a)==1,(a,s.count(a));return s.replace(a,b)
def ph(s):
 s=rep(s,'#include "marvel_source_object_cache.h"','#include "marvel_source_object_cache.h"\n#include "marvel_source_fna_cache.h"')
 s=rep(s,'struct MarvelNativeBootTexture;','''struct MarvelNativeBootTexture;
typedef struct MarvelSourceRendererEffect {
 const char*name;
 const void*physical;
 MarvelCookedBytes original;
 uint64_t identity,native_effect,generation;
} MarvelSourceRendererEffect;
typedef struct MarvelSourceRendererShader {
 const char*type,*path;
 const MarvelSourceRendererEffect*effect;
 uint64_t identity;
 bool loaded;
} MarvelSourceRendererShader;''')
 s=rep(s,' bool (*owns_actual_priority_list_visit)', ''' bool (*owns_actual_renderer_shader_route)(void*,const MarvelProductProcessCtor*,const struct MarvelProductBootRenderer*,unsigned,bool);
 /* Original FNA object-level ParameterCollection, not a union of CTAB
    executable parameters. Source unavailable remains strict. */
 bool (*complete_actual_shader_parameter_tail)(void*,const MarvelProductProcessCtor*,const MarvelSourceRendererShader*,unsigned);
 bool (*owns_actual_priority_list_visit)''')
 s=rep(s,' MarvelSourceObjectCacheItem *priority_cache_item;', ''' MarvelSourceFnaCache fna_global;
 MarvelSourceObjectCacheItem *shader_item[5];
 MarvelSourceRendererEffect source_effect[5];
 MarvelSourceRendererShader source_shader[5];
 unsigned shader_constructed,shader_count,shader_scope,shader_manifest_bits[5];
 bool shader_global_write,shader_global_value;
 MarvelSourceObjectCacheItem *priority_cache_item;''')
 s=rep(s,'bool marvel_product_process_priority_begin(','''bool marvel_product_process_renderer_shaders(MarvelProductProcessCtor*,struct MarvelProductBootRenderer*);
bool marvel_product_process_shader_owns_global_write(const MarvelProductProcessCtor*,bool);
bool marvel_product_process_shader_owns_effect_read(const MarvelProductProcessCtor*,const struct MarvelProductBootRenderer*,const char*);
bool marvel_product_process_priority_begin(''')
 return s
edit('marvel_product_process_ctor.h',ph)
def pc(s):
 s=rep(s,'#include <SDL_timer.h>','#include <SDL_timer.h>\n#include <windows.h>')
 s=rep(s,'if(!marvel_source_object_cache_construct(&p->typed_global,d->global_manager,p->generation))return false;',
 '''if(!marvel_source_object_cache_construct(&p->typed_global,d->global_manager,p->generation)||
    !marvel_source_fna_construct(&p->fna_global,d->global_manager,p->generation,p->serial))return false;''')
 s=rep(s,'static int manifest_bg_row(','''static const char*shader_key(unsigned i){static const char*k[]={"shaders/indexedeffect","shaders/simpleshadereffect","shaders/gradientfonteffect","shaders/inneroutlinefonteffect","shaders/innerglowfonteffect"};return i<5?k[i]:NULL;}
static const char*shader_name(unsigned i){static const char*k[]={"IndexedEffect","SimpleShaderEffect","GradientFontEffect","InnerOutlineFontEffect","InnerGlowFontEffect"};return i<5?k[i]:NULL;}
static const char*shader_path(unsigned i){static const char*k[]={"Shaders\\\\IndexedEffect","Shaders\\\\SimpleShaderEffect","Shaders\\\\GradientFontEffect","Shaders\\\\InnerOutlineFontEffect","Shaders\\\\InnerGlowFontEffect"};return i<5?k[i]:NULL;}
static const char*shader_type(unsigned i){static const char*k[]={"IndexedShader","SimpleShader","GradientFontShader","InnerOutlineFontShader","InnerGlowFontShader"};return i<5?k[i]:NULL;}
static bool shader_scope_live(const MarvelProductProcessCtor*p){
 MarvelProductContextSnapshot s={0};
 return same_thread(p)&&p->shader_scope>=1&&p->shader_scope<=5&&p->shader_scope==p->shader_count+1&&p->priority_complete&&
  p->source_pixel_renderer&&p->source_pixel_renderer->prefix_ready&&!p->source_pixel_renderer->tail_ready&&
  p->paris_object_scope==3&&p->typed_global.loaded.count==269+p->shader_count&&
  p->typed_global.stack.count==270+p->shader_count&&p->shader_item[p->shader_count]&&
  !p->shader_item[p->shader_count]->object&&marvel_source_object_cache_owns_item(&p->typed_global,p->shader_item[p->shader_count])&&
  marvel_product_global_services_step_current(p->globals,MARVEL_GLOBAL_RENDERER_INIT)&&
  marvel_product_context_state_read(&p->source_context_state,&s)&&!s.context&&!s.worker&&!s.worker_alive&&!s.handed_off&&!s.serializing&&!s.editor&&s.use_global_content;
}
static int manifest_bg_row(''')
 s=rep(s,' unsigned phase=p->manifest_texture_phase;', ''' if(shader_scope_live(p)){
  unsigned i=p->shader_count,bits=p->shader_manifest_bits[i];char k[128];
  int n=snprintf(k,sizeof k,"D:/Content/Shaders/%s.%s",shader_name(i),bits==0?"zpbn":bits==1?"zjson":"fxb");
  return m->initialized&&manager==p->typed_global.manager&&bits<3&&n>0&&(size_t)n<sizeof k&&!strcmp(path,k);
 }
 unsigned phase=p->manifest_texture_phase;''')
 # FNA base Texture2D lookup before physical read, publication before Paris item.
 s=rep(s,' const char*k=marvel_native_boot_texture_source_key((MarvelBootTextureId)i);',''' const char*k=marvel_native_boot_texture_source_key((MarvelBootTextureId)i);
 const MarvelFnaObjectEntry*fna=NULL;
 if(!k||p->fna_global.loaded_count!=i||!marvel_source_fna_lookup(&p->fna_global,k,&fna)||fna)goto done;''')
 s=rep(s,' if(!marvel_source_object_cache_publish(&p->typed_global,p->renderer_pixel_item[i],v,v->identity,',' if(!marvel_source_fna_publish(&p->fna_global,k,v,v->identity,MFNA_TEXTURE2D)||\n   !marvel_source_object_cache_publish(&p->typed_global,p->renderer_pixel_item[i],v,v->identity,')
 s=rep(s,'  item->parent==(i?p->renderer_pixel_item[i-1]:p->action_cache_item[2])','  marvel_source_fna_owns(&p->fna_global,marvel_native_boot_texture_source_key((MarvelBootTextureId)i),v,v->identity,MFNA_TEXTURE2D)&&\n  item->parent==(i?p->renderer_pixel_item[i-1]:p->action_cache_item[2])')
 # actual source renderer effect wrappers, source cache publication before Shader parameter tail.
 s=rep(s,'bool marvel_product_process_bind_global_json_cache(','''bool marvel_product_process_shader_owns_global_write(const MarvelProductProcessCtor*p,bool value){
 MarvelProductContextSnapshot s={0};
 return same_thread(p)&&p->shader_global_write&&p->shader_global_value==value&&!p->shader_scope&&p->priority_complete&&
  marvel_product_global_services_step_current(p->globals,MARVEL_GLOBAL_RENDERER_INIT)&&
  (value?((p->shader_count==0&&p->shader_constructed==1)||(p->shader_count==1&&p->shader_constructed==5)):
          ((p->shader_count==1&&p->source_shader[0].loaded)||(p->shader_count==5&&p->source_shader[4].loaded)))&&
  marvel_product_context_state_read(&p->source_context_state,&s)&&!s.context&&!s.worker&&!s.worker_alive&&!s.serializing&&!s.handed_off&&s.use_global_content!=value;
}
static bool shader_global_set(MarvelProductProcessCtor*p,bool value){
 if(!p||p->shader_global_write)return false;p->shader_global_write=true;p->shader_global_value=value;
 bool ok=marvel_product_context_state_use_global(&p->source_context_state,value);p->shader_global_write=false;return ok;
}
static bool shader_construct(MarvelProductProcessCtor*p,unsigned i){
 if(i>=5||p->shader_constructed!=i||p->source_shader[i].identity||*p->serial==UINT64_MAX)return false;
 p->source_shader[i]=(MarvelSourceRendererShader){.type=shader_type(i),.path=shader_path(i),.identity=++*p->serial};p->shader_constructed++;return true;
}
bool marvel_product_process_shader_owns_effect_read(const MarvelProductProcessCtor*p,const MarvelProductBootRenderer*r,const char*k){
 return shader_scope_live(p)&&p->source_pixel_renderer==r&&k&&!strcmp(k,shader_path(p->shader_count))&&p->shader_manifest_bits[p->shader_count]==3;
}
static bool shader_physical_absent(unsigned i,const char*ext){
 char path[128];int n=snprintf(path,sizeof path,"D:\\\\Marvel\\\\Shaders\\\\%s%s",shader_name(i),ext);
 if(n<=0||(size_t)n>=sizeof path)return false;SetLastError(ERROR_SUCCESS);
 return GetFileAttributesA(path)==INVALID_FILE_ATTRIBUTES&&GetLastError()==ERROR_FILE_NOT_FOUND;
}
static bool shader_transaction(MarvelProductProcessCtor*p,MarvelProductBootRenderer*r,unsigned i){
 SDL_mutex*m=NULL;MarvelProductContextSnapshot s={0};MarvelProductContentContext current={0};const MarvelSourceObjectCacheItem*prior=NULL;const MarvelFnaObjectEntry*fna=NULL;
 if(!same_thread(p)||p->source_pixel_renderer!=r||p->shader_count!=i||i>=p->shader_constructed||p->shader_scope||p->shader_item[i]||
  !marvel_product_context_state_read(&p->source_context_state,&s)||!s.use_global_content||s.context||s.worker||s.serializing||
  !p->source_initial_preloaded_names||p->source_initial_preloaded_names->count||!marvel_product_frontend_disc_read_context(p->typed_disc,&current)||
  !current.global||current.context||current.manager!=p->typed_global.manager||!marvel_product_process_content_monitor_read(p,&m)||
  !marvel_source_object_cache_lookup(&p->typed_global,shader_key(i),&prior)||prior||SDL_TryLockMutex(m))return false;
 bool ok=false;MarvelSourceObjectCacheItem*parent=i?p->shader_item[i-1]:p->priority_cache_item;
 if(!parent||p->typed_global.loaded.count!=269+i||p->typed_global.stack.count!=269+i||p->typed_global.stack.rows[268+i]!=parent||
  p->fna_global.loaded_count!=262+i||p->fna_global.disposable_count!=262+i||!marvel_source_object_cache_lookup(&p->typed_global,shader_key(i),&prior)||prior||
  !p->source->owns_actual_renderer_shader_route(p->source->ctx,p,r,i,false))goto done;
 uint32_t started=SDL_GetTicks();
 if(!p->source->owns_actual_renderer_shader_route(p->source->ctx,p,r,i,true)||!source_asset_notice(p,"Effect",shader_name(i),false)||
  !marvel_source_object_cache_begin(&p->typed_global,shader_key(i),shader_name(i),started,&p->shader_item[i])||
  p->shader_item[i]->parent!=parent||!p->source_static_dlc||p->source_static_dlc->count)goto done;
 p->shader_scope=i+1;bool exists=true;char path[128];
 int n=snprintf(path,sizeof path,"D:/Content/Shaders/%s.zpbn",shader_name(i));
 if(n<=0||(size_t)n>=sizeof path||!marvel_original_manifest_file_exists(&p->source_manifest,&p->manifest_ops,p->paris,current.manager,p->generation,p->source_working_directory,path,&exists)||exists)goto done;
 p->shader_manifest_bits[i]=1;
 if(p->source_json_assembly||p->source_global_compressed_json_cache||p->source_global_compressed_json_identity)goto done;
 n=snprintf(path,sizeof path,"D:/Content/Shaders/%s.zjson",shader_name(i));exists=true;
 if(n<=0||(size_t)n>=sizeof path||!marvel_original_manifest_file_exists(&p->source_manifest,&p->manifest_ops,p->paris,current.manager,p->generation,p->source_working_directory,path,&exists)||exists)goto done;
 p->shader_manifest_bits[i]=2;
 /* Real #9780 compiled stream lookup fails on exact missing physical
    .zxnb/.zpbn/.zjson; FNA Effect.Normalize checks extensionless
    then .fxb. Same actual original static manifest proves .fxb. */
 n=snprintf(path,sizeof path,"D:/Content/Shaders/%s.fxb",shader_name(i));exists=false;
 if(n<=0||(size_t)n>=sizeof path||!marvel_original_manifest_file_exists(&p->source_manifest,&p->manifest_ops,p->paris,current.manager,p->generation,p->source_working_directory,path,&exists)||!exists||
  !shader_physical_absent(i,".zxnb")||!shader_physical_absent(i,".zpbn")||!shader_physical_absent(i,".zjson")||!shader_physical_absent(i,"")||
  !marvel_source_fna_lookup(&p->fna_global,shader_path(i),&fna)||fna)goto done;
 p->shader_manifest_bits[i]=3;
 /* Actual native physical Effect owner returns source raw and program
    receipt. No source shader parameter tail inferred from CTAB. */
 if(!r->ops->install_actual_effect(r->ops->ctx,shader_path(i),&r->effect[i])||!r->effect[i]||
   !r->ops->owns_actual_effect(r->ops->ctx,shader_path(i),r->effect[i])||
   !p->source_effect[i].physical||p->source_effect[i].native_effect!=r->effect[i]||p->source_effect[i].generation!=p->generation||
   !p->source_effect[i].original.data||*p->serial==UINT64_MAX)goto done;
 MarvelSourceRendererEffect*v=&p->source_effect[i];v->identity=++*p->serial;v->name=shader_path(i);
 if(!marvel_source_fna_publish(&p->fna_global,shader_path(i),v,v->identity,MFNA_EFFECT)||
   !marvel_source_object_cache_publish(&p->typed_global,p->shader_item[i],v,v->identity,started+(uint32_t)(SDL_GetTicks()-started))||
   !source_asset_notice(p,"Effect",shader_name(i),true))goto done;
 ok=true;
done:p->shader_scope=0;if(SDL_UnlockMutex(m))ok=false;if(!ok)return fail(p);
 /* Actual Shader.Load _effect field store after ContentManager.Load
    returns. Exact FNA ParameterCollection tail remains mandatory. */
 p->source_shader[i].effect=&p->source_effect[i];
 if(!p->source->complete_actual_shader_parameter_tail||
   !p->source->complete_actual_shader_parameter_tail(p->source->ctx,p,&p->source_shader[i],i))return fail(p);
 p->source_shader[i].loaded=true;p->shader_count++;return true;
}
bool marvel_product_process_renderer_shaders(MarvelProductProcessCtor*p,MarvelProductBootRenderer*r){
 if(!same_thread(p)||!r||p->source_pixel_renderer!=r||!p->priority_complete||!p->source->owns_actual_renderer_shader_route||
  p->shader_count||p->shader_constructed||p->shader_scope||!marvel_product_process_priority_owns(p,r))return false;
 if(!shader_construct(p,0)||!shader_global_set(p,true)||!shader_transaction(p,r,0)||!shader_global_set(p,false))return fail(p);
 /* Native noneditor original #15537 constructs all four wrappers before
    second actual UseGlobal store and ordered Load calls. */
 for(unsigned i=1;i<5;i++)if(!shader_construct(p,i))return fail(p);
 if(!shader_global_set(p,true))return fail(p);
 for(unsigned i=1;i<5;i++)if(!shader_transaction(p,r,i))return fail(p);
 return shader_global_set(p,false)||fail(p);
}
bool marvel_product_process_bind_global_json_cache(''')
 return s
edit('marvel_product_process_ctor.c',pc)
# FNA source publication for true earlier ButtonRender texture misses, same actual Obj.
edit('marvel_product_button_texture_source.c',lambda s:rep(rep(rep(s,'  v->width==t->width&&v->height==t->height&&o->frontend','  v->width==t->width&&v->height==t->height&&marvel_source_fna_owns(&o->process->fna_global,t->source_key,v,v->identity,MFNA_TEXTURE2D)&&o->frontend'), '  !marvel_button_texture_source_verify(*out,t->width,t->height))goto done;', '  !marvel_button_texture_source_verify(*out,t->width,t->height))goto done;\n const MarvelFnaObjectEntry*fna=NULL;if(p->fna_global.loaded_count!=2+o->misses||!marvel_source_fna_lookup(&p->fna_global,k,&fna)||fna)goto done;'), '   ok=marvel_source_object_cache_publish(&p->typed_global,o->pending_item,v,v->identity,','   ok=marvel_source_fna_publish(&p->fna_global,t->source_key,v,v->identity,MFNA_TEXTURE2D)&&\n    marvel_source_object_cache_publish(&p->typed_global,o->pending_item,v,v->identity,'))
edit('marvel_stage01_product_boot_renderer.c',lambda s:rep(s,'    for(size_t i=0;i<sizeof effects/sizeof *effects;++i)\n      if(!r->ops->install_actual_effect', '''#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    if(r->services->binary_process){
        if(!marvel_product_process_renderer_shaders(r->services->binary_process,r))return fail(r);
    }else
#endif
    for(size_t i=0;i<sizeof effects/sizeof *effects;++i)
      if(!r->ops->install_actual_effect'''))
# Physical existing Effect disc actual raw/program owner qualifies source receipt only at real reached pending source transaction.
edit('marvel_product_effect_disc_owner.c',lambda s:rep(rep(s,'#include "marvel_product_effect_disc_owner.h"','#include "marvel_product_effect_disc_owner.h"\n#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT\n#include "marvel_product_process_ctor.h"\n#endif'), '    MarvelProductEffectDiscOwner*o=u;return live(o)&&marvel_original_effect_install(&o->effect,k,out);','''    MarvelProductEffectDiscOwner*o=u;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    if(live(o)&&o->globals->binary_process&&o->effect.installed<5){
        MarvelProductProcessCtor*p=o->globals->binary_process;unsigned i=(unsigned)o->effect.installed;
        if(!marvel_product_process_shader_owns_effect_read(p,o->renderer,k)||p->source_effect[i].physical||
           !marvel_original_effect_install(&o->effect,k,out))return false;
        p->source_effect[i].physical=&o->effect.entries[i];p->source_effect[i].native_effect=*out;
        p->source_effect[i].original=o->raw[i];p->source_effect[i].generation=o->generation;return true;
    }
#endif
    return live(o)&&marvel_original_effect_install(&o->effect,k,out);'''))
def rt(s):
 s=rep(s,'marvel_product_process_menu_owns_global_write(&a->process,v)||','marvel_product_process_menu_owns_global_write(&a->process,v)||marvel_product_process_shader_owns_global_write(&a->process,v)||')
 s=rep(s,'static bool priority_list_visit(','''static bool renderer_shader_route(void*u,const MarvelProductProcessCtor*p,const MarvelProductBootRenderer*r,unsigned i,bool log_phase){
 NativeApp*a=u;bool editor=true,enabled=true,assets=true;
 if(!root(a)||p!=&a->process||r!=&a->render.renderer||i>=5||a->render.effects.effect.installed!=i||
    !r->prefix_ready||r->tail_ready||!a->globals.buttons||!a->process.priority_complete||
    !marvel_product_global_services_step_current(&a->globals,MARVEL_GLOBAL_RENDERER_INIT)||a->render.effects.raw[i].data)return false;
 if(log_phase)return a->globals.ctor[MARVEL_CTOR_DEBUG_SETTINGS]==a->debug_epic.debug&&marvel_product_debug_epic_asset_log_read(&a->debug_epic,&enabled,&assets)&&!enabled&&!assets;
 return a->debug_epic.ops->read_actual_editor_mode(a->debug_epic.ops->ctx,&editor)&&!editor&&!a->local.asset_packs_created&&!a->globals.receipt[MARVEL_GLOBAL_ASSET_PACKS_CREATE];
}
static bool priority_list_visit(''')
 s=rep(s,' a->process_ops.owns_actual_priority_list_visit=priority_list_visit;',' a->process_ops.owns_actual_renderer_shader_route=renderer_shader_route;\n /* Actual FNA EffectParameterCollection source owner is not yet restored;\n    do not infer it from CTAB executable parameters or report Shader.Load. */\n a->process_ops.complete_actual_shader_parameter_tail=NULL;\n a->process_ops.owns_actual_priority_list_visit=priority_list_visit;')
 return s
edit('marvel_product_native_context_main.c',rt)

edit('marvel_product_button_texture_source.c',lambda s:rep(rep(s,' const MarvelFnaObjectEntry*fna=NULL;if(p->fna_global.loaded_count!=2+o->misses||!marvel_source_fna_lookup(&p->fna_global,k,&fna)||fna)goto done;\n',''),' if(!o->frontend->raw_buttons.content.read(o->frontend->raw_buttons.content.ctx,k,out,gen)',' const MarvelFnaObjectEntry*fna=NULL;if(p->fna_global.loaded_count!=2+o->misses||!marvel_source_fna_lookup(&p->fna_global,k,&fna)||fna)goto done;\n if(!o->frontend->raw_buttons.content.read(o->frontend->raw_buttons.content.ctx,k,out,gen)'))
edit('marvel_product_process_ctor.c',lambda s:rep(rep(s,'  !shader_physical_absent(i,".zxnb")||','  !marvel_source_fna_lookup(&p->fna_global,shader_path(i),&fna)||fna||\n  !shader_physical_absent(i,".zxnb")||'),'!shader_physical_absent(i,"")||\n  !marvel_source_fna_lookup(&p->fna_global,shader_path(i),&fna)||fna)goto done;', '!shader_physical_absent(i,""))goto done;'))

edit('marvel_product_process_ctor.c',lambda s:rep(rep(rep(rep(s,'bits==0?"zpbn":bits==1?"zjson":"fxb"','bits==0?"zpbn":"zjson"'),'manager==p->typed_global.manager&&bits<3&&n>0','manager==p->typed_global.manager&&bits<2&&n>0'),'!marvel_original_manifest_file_exists(&p->source_manifest,&p->manifest_ops,p->paris,current.manager,p->generation,p->source_working_directory,path,&exists)||!exists||','!manifest_static_owns(p,&p->source_manifest,p->paris,p->generation,p->source_manifest.identity)||\n  !marvel_original_manifest_contains(&p->source_manifest.index,path,&exists)||!exists||'),'!shader_physical_absent(i,".zjson")||!shader_physical_absent(i,""))goto done;', '''!shader_physical_absent(i,".zjson")||!shader_physical_absent(i,""))goto done;
 /* Effect.Normalize physical .fxb FileExists; static .fxb membership
    above is independent validation, not another source #9795 visit. */
 char native_path[128];n=snprintf(native_path,sizeof native_path,"D:\\\\Marvel\\\\Shaders\\\\%s.fxb",shader_name(i));
 if(n<=0||(size_t)n>=sizeof native_path)goto done;
 SetLastError(ERROR_SUCCESS);DWORD attrs=GetFileAttributesA(native_path);if(attrs==INVALID_FILE_ATTRIBUTES||(attrs&FILE_ATTRIBUTE_DIRECTORY))goto done;'''))
