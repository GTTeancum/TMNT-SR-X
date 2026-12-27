from pathlib import Path
import sys
p=Path(sys.argv[1])
def edit(f,fn):
 x=p/f;s=x.read_text();t=fn(s);assert t!=s,f;x.write_text(t)
def rep(s,a,b):
 assert s.count(a)==1,(a,s.count(a));return s.replace(a,b)
def ph(s):
 s=rep(s,'struct MarvelNativeBootTexture;','''struct MarvelNativeBootTexture;
struct MarvelProductBootRendererPriority;
typedef struct MarvelProductPriorityListObject {
 uint64_t identity,items_identity,row_identity[26];
 const struct MarvelProductBootRendererPriority*rows[26];
 const struct MarvelOriginalBinaryReader*list_reader,*row_reader[26];
 size_t count;
} MarvelProductPriorityListObject;''')
 s=rep(s,' bool (*owns_actual_renderer_pixel_visit)', ''' bool (*owns_actual_priority_list_visit)(void*,const MarvelProductProcessCtor*,const struct MarvelProductBootRenderer*,bool);
 bool (*owns_actual_renderer_pixel_visit)''')
 s=rep(s,' struct MarvelProductButtonTextureSource*source_button_owner;',''' struct MarvelProductButtonTextureSource*source_button_owner;
 MarvelSourceObjectCacheItem *priority_cache_item;
 MarvelProductPriorityListObject priority_list;
 MarvelCookedBytes priority_source;
 uint64_t priority_cache_identity;
 bool priority_input,priority_manifest,priority_binary,priority_complete;''')
 s=rep(s,'bool marvel_product_process_button_manifest_probe(','''bool marvel_product_process_priority_begin(MarvelProductProcessCtor*,struct MarvelProductBootRenderer*);
bool marvel_product_process_priority_raw(const MarvelProductProcessCtor*);
bool marvel_product_process_priority_binary(MarvelProductProcessCtor*,MarvelCookedBytes);
bool marvel_product_process_priority_list_ctor(MarvelProductProcessCtor*,MarvelCookedBytes);
bool marvel_product_process_priority_row_ctor(MarvelProductProcessCtor*,const struct MarvelProductBootRendererPriority*,size_t,MarvelCookedBytes);
bool marvel_product_process_priority_row_add(MarvelProductProcessCtor*,size_t);
bool marvel_product_process_priority_end(MarvelProductProcessCtor*,struct MarvelProductBootRenderer*,bool);
bool marvel_product_process_priority_owns(const MarvelProductProcessCtor*,const struct MarvelProductBootRenderer*);
bool marvel_product_process_button_manifest_probe(''')
 return s
edit('marvel_product_process_ctor.h',ph)
def pc(s):
 s=rep(s,'#include "marvel_product_button_texture_source.h"','#include "marvel_product_button_texture_source.h"\n#ifdef TMNX_MARVEL_BINARY_READER_SOURCE\n#include "marvel_original_binary_readers.h"\n#endif')
 s=rep(s,'!p->source->owns_actual_renderer_pixel_visit||!p->source->read_actual_menu_object||','!p->source->owns_actual_priority_list_visit||!p->source->owns_actual_renderer_pixel_visit||!p->source->read_actual_menu_object||')
 s=rep(s,'static int manifest_bg_row(','''static bool priority_manifest_scope(const MarvelProductProcessCtor*p){
 return same_thread(p)&&p->priority_input&&!p->priority_binary&&!p->priority_complete&&p->paris_object_scope==3&&
  p->priority_cache_item&&p->priority_cache_identity&&marvel_source_object_cache_owns_item(&p->typed_global,p->priority_cache_item)&&
  !p->priority_cache_item->object&&!p->priority_cache_item->object_identity&&p->typed_global.stack.count==269&&
  p->typed_global.stack.rows[268]==p->priority_cache_item&&p->typed_global.loaded.count==268&&
  p->source_button_owner&&marvel_product_button_texture_owns_complete(p->source_button_owner)&&
  renderer_pixel_source(p,p->source_pixel_renderer)&&marvel_product_global_services_step_current(p->globals,MARVEL_GLOBAL_RENDERER_INIT);
}
static int manifest_bg_row(''')
 s=rep(s,' unsigned phase=p->manifest_texture_phase;', ''' if(priority_manifest_scope(p))return manager==p->typed_global.manager&&m->initialized&&!p->priority_manifest&&!strcmp(path,"D:/Content/Global/RenderPriorities.zpbn");
 unsigned phase=p->manifest_texture_phase;''')
 s=rep(s,'bool marvel_product_process_bind_global_json_cache(','''bool marvel_product_process_priority_raw(const MarvelProductProcessCtor*p){
 return priority_manifest_scope(p)&&p->priority_manifest&&!p->priority_source.data;
}
bool marvel_product_process_priority_begin(MarvelProductProcessCtor*p,MarvelProductBootRenderer*r){
 SDL_mutex*m=NULL;MarvelProductContentContext current={0};const MarvelSourceObjectCacheItem*prior=NULL;
 if(!renderer_pixel_source(p,r)||p->source_pixel_renderer!=r||!r->prefix_ready||r->tail_ready||p->priority_input||p->priority_complete||
  p->priority_cache_item||p->priority_cache_identity||p->priority_list.identity||p->priority_source.data||!p->source->owns_actual_priority_list_visit||
  !p->source_button_owner||!marvel_product_button_texture_reprove(p->source_button_owner)||
  !p->globals->buttons||!marvel_product_global_services_step_current(p->globals,MARVEL_GLOBAL_RENDERER_INIT)||
  !p->source_initial_preloaded_names||p->source_initial_preloaded_names->count||!marvel_product_process_content_monitor_read(p,&m)||
  !marvel_product_frontend_disc_read_context(p->typed_disc,&current)||!current.global||current.context||current.manager!=p->typed_global.manager||
  !marvel_source_object_cache_lookup(&p->typed_global,"global/renderpriorities",&prior)||prior||SDL_TryLockMutex(m))return false;
 /* Actual #18628 explicit true,false and current ContextInfo absent;
    same #9777 cache/Monitor and genuine last ButtonRender source item. */
 MarvelSourceObjectCacheItem*parent=p->source_button_owner->objects[259].item;
 if(p->typed_global.loaded.count!=268||p->typed_global.stack.count!=268||p->content->count!=6||!parent||
  p->typed_global.stack.rows[267]!=parent||!marvel_source_object_cache_lookup(&p->typed_global,"global/renderpriorities",&prior)||prior||
  !p->source->owns_actual_priority_list_visit(p->source->ctx,p,r,false))goto bad;
 uint32_t started=SDL_GetTicks();
 if(!p->source->owns_actual_priority_list_visit(p->source->ctx,p,r,true)||!source_asset_notice(p,"RenderPriorityList","RenderPriorities",false)||
  !marvel_source_object_cache_begin(&p->typed_global,"global/renderpriorities","RenderPriorities",started,&p->priority_cache_item)||
  p->priority_cache_item->parent!=parent||*p->serial==UINT64_MAX||!p->source_static_dlc||p->source_static_dlc->count)goto bad;
 p->priority_cache_identity=++*p->serial;p->priority_input=true;bool exists=false;
 if(!marvel_original_manifest_file_exists(&p->source_manifest,&p->manifest_ops,p->paris,current.manager,p->generation,p->source_working_directory,
  "D:/Content/Global/RenderPriorities.zpbn",&exists)||!exists)goto bad;
 p->priority_manifest=true;return true;
bad:p->priority_input=false;(void)SDL_UnlockMutex(m);return fail(p);
}
bool marvel_product_process_priority_binary(MarvelProductProcessCtor*p,MarvelCookedBytes b){
 static const char*k="Global/RenderPriorities";
 if(!marvel_product_process_priority_raw(p)||!marvel_stage01_product_global_content_owns(p->content,(MarvelCookedBytes){(const uint8_t*)k,strlen(k)},b,p->generation))return false;
 static const uint8_t expected[32]={0xd1,0x50,0x1f,0xf7,0x94,0x6c,0xee,0xf9,0x51,0xdf,0x80,0xdc,0x47,0x1a,0xab,0x27,0x65,0xca,0x86,0x96,0x97,0xd8,0x29,0xa2,0x1b,0xca,0xe9,0x45,0x24,0x8c,0x77,0x41};
 uint8_t digest[32];if(!b.data||b.size!=2886)return false;marvel_source_sha256(b.data,b.size,digest);if(memcmp(digest,expected,32))return false;
 p->priority_source=b;p->paris_object_scope=2;p->priority_binary=true;return true;
}
static bool priority_read_scope(const MarvelProductProcessCtor*p){return same_thread(p)&&p->priority_input&&p->priority_binary&&!p->priority_complete&&p->paris_object_scope==2&&
 p->priority_source.data&&p->priority_cache_item&&p->priority_cache_identity&&!p->priority_cache_item->object&&
 marvel_product_global_services_step_current(p->globals,MARVEL_GLOBAL_RENDERER_INIT);}
bool marvel_product_process_priority_list_ctor(MarvelProductProcessCtor*p,MarvelCookedBytes tag){
 if(!priority_read_scope(p)||p->priority_list.identity||p->priority_list.items_identity||*p->serial>UINT64_MAX-2)return false;
#ifdef TMNX_MARVEL_BINARY_READER_SOURCE
 if(!p->globals->binary_readers||!marvel_original_binary_readers_priority_lookup(p->globals->binary_readers,tag,false,&p->priority_list.list_reader))return false;
#else
 return false;
#endif
 p->priority_list.identity=++*p->serial;p->priority_list.items_identity=++*p->serial;return true;
}
bool marvel_product_process_priority_row_ctor(MarvelProductProcessCtor*p,const MarvelProductBootRendererPriority*r,size_t i,MarvelCookedBytes tag){
 if(!priority_read_scope(p)||!p->priority_list.identity||i>=26||i!=p->priority_list.count||p->priority_list.rows[i]||
  r!=p->source_pixel_renderer->priorities+i||*p->serial==UINT64_MAX)return false;
#ifdef TMNX_MARVEL_BINARY_READER_SOURCE
 if(!p->globals->binary_readers||!marvel_original_binary_readers_priority_lookup(p->globals->binary_readers,tag,true,&p->priority_list.row_reader[i]))return false;
#else
 return false;
#endif
 p->priority_list.rows[i]=r;p->priority_list.row_identity[i]=++*p->serial;return true;
}
bool marvel_product_process_priority_row_add(MarvelProductProcessCtor*p,size_t i){
 if(!priority_read_scope(p)||i>=26||i!=p->priority_list.count||!p->priority_list.rows[i]||!p->priority_list.rows[i]->name.size||!p->priority_list.row_identity[i])return false;
 p->priority_list.count++;return true;
}
bool marvel_product_process_priority_end(MarvelProductProcessCtor*p,MarvelProductBootRenderer*r,bool read){
 if(!p||!p->priority_input||!p->paris_content_monitor||p->thread!=SDL_ThreadID())return false;
 bool ok=read&&priority_read_scope(p)&&r==p->source_pixel_renderer&&p->priority_list.count==26&&r->priority_count==26&&
  r->priorities_source.data==p->priority_source.data&&r->priorities_source.size==p->priority_source.size;
 if(ok){
  p->paris_object_scope=3;uint64_t start=p->priority_cache_item->started_ms;const MarvelSourceObjectCacheItem*i=NULL;
  ok=marvel_source_object_cache_publish(&p->typed_global,p->priority_cache_item,&p->priority_list,p->priority_list.identity,start+(uint32_t)(SDL_GetTicks()-(uint32_t)start))&&
   marvel_source_object_cache_lookup(&p->typed_global,"global/renderpriorities",&i)&&i==p->priority_cache_item&&source_asset_notice(p,"RenderPriorityList","RenderPriorities",true);
  if(ok)p->priority_complete=true;
 }
 p->priority_input=false;p->priority_binary=false;if(SDL_UnlockMutex(p->paris_content_monitor))ok=false;return ok||fail(p);
}
bool marvel_product_process_priority_owns(const MarvelProductProcessCtor*p,const MarvelProductBootRenderer*r){
 SDL_mutex*m=NULL;if(!p||!r||p->source_pixel_renderer!=r||!p->priority_complete||p->priority_input||p->priority_binary||
  !p->source_button_owner||!p->priority_cache_identity||!p->priority_list.identity||!p->priority_list.items_identity||p->priority_list.count!=26||r->priority_count!=26||
  !marvel_product_process_content_monitor_read(p,&m)||SDL_LockMutex(m))return false;
 const MarvelSourceObjectCacheItem*i=NULL;bool ok=marvel_source_object_cache_lookup(&p->typed_global,"global/renderpriorities",&i)&&i&&i==p->priority_cache_item&&
  i->object==&p->priority_list&&i->object_identity==p->priority_list.identity&&i->parent==p->source_button_owner->objects[259].item&&
  p->typed_global.stack.count>=269&&p->typed_global.stack.rows[268]==i&&p->priority_cache_identity!=p->priority_list.identity&&p->priority_list.identity!=p->priority_list.items_identity&&
  r->priorities_source.data==p->priority_source.data&&r->priorities_source.size==p->priority_source.size;
#ifdef TMNX_MARVEL_BINARY_READER_SOURCE
 ok=ok&&p->globals->binary_readers&&marvel_original_binary_readers_priority_owns(p->globals->binary_readers,p->priority_list.list_reader,false);
 for(size_t n=0;n<26&&ok;n++)ok=p->priority_list.rows[n]==r->priorities+n&&p->priority_list.row_identity[n]&&
   marvel_original_binary_readers_priority_owns(p->globals->binary_readers,p->priority_list.row_reader[n],true);
#else
 ok=false;
#endif
 return !SDL_UnlockMutex(m)&&ok;
}
bool marvel_product_process_bind_global_json_cache(''')
 return s
edit('marvel_product_process_ctor.c',pc)
def rr(s):
 a=s.index('static bool priority_read(');b=s.index('bool marvel_product_boot_renderer_prepare(',a)
 old=s[a:b]
 assert 'marvel_product_priority_source_load_current' in old and 'marvel_product_priority_source_init' in old
 new='''static bool priority_decode(MarvelProductBootRenderer*r,MarvelCookedBytes raw){
    MarvelCookedBytes tag;int32_t count;MarvelCookedReader p={.bytes=raw};
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    MarvelProductProcessCtor*source=r->services->binary_process;
#endif
    if(!marvel_cooked_string(&p,&tag)||!marvel_cooked_string_equals(tag,"ParisSerializer.RenderPriorityListReadWriter"))return false;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    if(source&&!marvel_product_process_priority_list_ctor(source,tag))return false;
#endif
    if(!marvel_cooked_i32(&p,&count)||count<=0||count>256)return false;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    if(source&&count!=26)return false;
#endif
    for(int i=0;i<count;++i){
        MarvelProductBootRendererPriority*q=&r->priorities[i];
        if(!marvel_cooked_string(&p,&tag)||!marvel_cooked_string_equals(tag,"ParisSerializer.RenderPriorityInfoReadWriter"))return false;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
        if(source&&!marvel_product_process_priority_row_ctor(source,q,(size_t)i,tag))return false;
#endif
        if(!marvel_cooked_string(&p,&q->description)||!marvel_cooked_flag(&p,&q->background)||!marvel_cooked_string(&p,&q->name)||!q->name.size)return false;
        for(int j=0;j<i;++j)if(same(q->name,r->priorities[j].name))return false;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
        if(source&&!marvel_product_process_priority_row_add(source,(size_t)i))return false;
#endif
    }
    if(p.at!=raw.size)return false;
    r->priority_count=(size_t)count;r->priorities_source=raw;return true;
}
static bool priority_read(MarvelProductBootRenderer*r){
#ifdef TMNX_MARVEL_PROLOGUE_PRIORITY_SOURCE
    if(!r->priority_source||!marvel_product_priority_source_load_current(r->priority_source))return false;
#endif
    MarvelCookedBytes raw={0};bool ok;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    MarvelProductProcessCtor*source=r->services->binary_process;
    if(source){
        if(!marvel_product_process_priority_begin(source,r))return false;
        ok=r->ops->read_actual_priorities(r->ops->ctx,&raw)&&r->ops->owns_actual_priorities(r->ops->ctx,raw,r->generation)&&
          marvel_product_process_priority_binary(source,raw)&&priority_decode(r,raw);
        if(!marvel_product_process_priority_end(source,r,ok))return false;
    }else
#endif
    if(!r->ops->read_actual_priorities(r->ops->ctx,&raw)||!r->ops->owns_actual_priorities(r->ops->ctx,raw,r->generation)||!priority_decode(r,raw))return false;
#ifdef TMNX_MARVEL_PROLOGUE_PRIORITY_SOURCE
    /* #18628 actual typed Load returned, source Monitor released, now
       manager List/Dictionary Add and derived priority values. */
    if(!r->priority_source||!marvel_product_priority_source_init(r->priority_source,raw))return false;
#endif
    return true;
}
'''
 return s[:a]+new+s[b:]
edit('marvel_stage01_product_boot_renderer.c',rr)
def rt(s):
 s=rep(s,' if(marvel_product_global_services_step_current(&a->globals,MARVEL_GLOBAL_RENDERER_INIT))return key(k,"Global/RenderPriorities");',''' if(marvel_product_global_services_step_current(&a->globals,MARVEL_GLOBAL_RENDERER_INIT)){
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
  if(a->globals.binary_process&&!marvel_product_process_priority_raw(&a->process))return false;
#endif
  return key(k,"Global/RenderPriorities");
 }''')
 s=rep(s,'static bool renderer_pixel_visit(','''static bool priority_list_visit(void*u,const MarvelProductProcessCtor*p,const MarvelProductBootRenderer*r,bool log_phase){
 NativeApp*a=u;bool editor=true,enabled=true,assets=true;
 if(!root(a)||p!=&a->process||r!=&a->render.renderer||!r->prefix_ready||r->tail_ready||!a->globals.buttons||
  !marvel_product_frontend_buttons_owns(&a->frontend,a->globals.buttons)||
  !marvel_product_global_services_step_current(&a->globals,MARVEL_GLOBAL_RENDERER_INIT)||a->render.priorities.data)return false;
 if(log_phase)return a->globals.ctor[MARVEL_CTOR_DEBUG_SETTINGS]==a->debug_epic.debug&&marvel_product_debug_epic_asset_log_read(&a->debug_epic,&enabled,&assets)&&!enabled&&!assets;
 return a->debug_epic.ops->read_actual_editor_mode(a->debug_epic.ops->ctx,&editor)&&!editor&&!a->local.asset_packs_created&&!a->globals.receipt[MARVEL_GLOBAL_ASSET_PACKS_CREATE];
}
static bool renderer_pixel_visit(''')
 s=rep(s,' a->process_ops.owns_actual_renderer_pixel_visit=renderer_pixel_visit;',' a->process_ops.owns_actual_priority_list_visit=priority_list_visit;\n a->process_ops.owns_actual_renderer_pixel_visit=renderer_pixel_visit;')
 s=rep(s,' MarvelProductNativePlatformCtor platform;',' MarvelProductNativePlatformCtor platform;\n#ifdef TMNX_MARVEL_PROLOGUE_PRIORITY_SOURCE\n MarvelProductPrioritySourceOps priority_source_ops;\n#endif')
 s=rep(s,'static bool prepare_renderer(NativeApp*a){','''#ifdef TMNX_MARVEL_PROLOGUE_PRIORITY_SOURCE
static bool priority_source_current(void*u,const MarvelProductPrioritySource*m){
 NativeApp*a=u;
 return root(a)&&m==&a->platform.priority_source&&m->renderer==&a->render.renderer&&a->globals.binary_process==&a->process&&
  a->globals.buttons&&marvel_product_global_services_step_current(&a->globals,MARVEL_GLOBAL_RENDERER_INIT)&&
  a->process.source_button_owner==&a->button_texture&&marvel_product_button_texture_reprove(&a->button_texture)&&!a->process.priority_input&&!a->process.priority_complete;
}
static bool priority_source_read(void*u,const MarvelProductPrioritySource*m,MarvelCookedBytes raw,const void**out,uint64_t*item){
 NativeApp*a=u;const MarvelProductProcessCtor*p=&a->process;
 if(!root(a)||m!=&a->platform.priority_source||m->renderer!=&a->render.renderer||!out||*out||!item||*item||
  raw.data!=p->priority_source.data||raw.size!=p->priority_source.size||!marvel_product_process_priority_owns(p,m->renderer))return false;
 *out=&p->priority_list;*item=p->priority_cache_identity;return true;
}
static bool priority_source_owns(void*u,const MarvelProductPrioritySource*m,const void*list,uint64_t item,MarvelCookedBytes raw,const MarvelProductBootRendererPriority*rows,size_t count){
 NativeApp*a=u;const MarvelProductProcessCtor*p=&a->process;
 return root(a)&&m==&a->platform.priority_source&&m->renderer==&a->render.renderer&&list==&p->priority_list&&item&&item==p->priority_cache_identity&&
  raw.data==p->priority_source.data&&raw.size==p->priority_source.size&&rows==a->render.renderer.priorities&&count==26&&marvel_product_process_priority_owns(p,m->renderer);
}
#endif
static bool prepare_renderer(NativeApp*a){''')
 s=rep(s,'  if(!marvel_product_button_texture_prepare(&a->button_texture,&a->button_texture_ops,&a->process,&a->frontend,&a->render.renderer))return false;','  if(!marvel_product_button_texture_prepare(&a->button_texture,&a->button_texture_ops,&a->process,&a->frontend,&a->render.renderer))return false;\n#ifdef TMNX_MARVEL_PROLOGUE_PRIORITY_SOURCE\n  a->priority_source_ops=(MarvelProductPrioritySourceOps){a,priority_source_current,priority_source_read,priority_source_owns};\n  if(!marvel_product_priority_source_bind(&a->platform.priority_source,&a->render.renderer,&a->priority_source_ops))return false;\n#endif')
 return s
edit('marvel_product_native_context_main.c',rt)

edit('marvel_original_binary_readers.h',lambda s:rep(s,'bool marvel_original_binary_readers_engine_lookup(','''bool marvel_original_binary_readers_priority_lookup(MarvelOriginalBinaryReaders*,MarvelCookedBytes,bool,const MarvelOriginalBinaryReader**);
bool marvel_original_binary_readers_priority_owns(const MarvelOriginalBinaryReaders*,const MarvelOriginalBinaryReader*,bool);
bool marvel_original_binary_readers_engine_lookup('''))
edit('marvel_original_binary_readers.c',lambda s:rep(s,'bool marvel_original_binary_readers_engine_lookup(','''bool marvel_original_binary_readers_priority_owns(const MarvelOriginalBinaryReaders*r,const MarvelOriginalBinaryReader*x,bool row){
 return marvel_original_binary_readers_owns_engine(r)&&marvel_original_binary_readers_owns_registered(r,x)&&
  x->source->type_def==(row?288:287)&&x->linked_assembly==2&&x->linked_type_def==(row?2954:2953);
}
bool marvel_original_binary_readers_priority_lookup(MarvelOriginalBinaryReaders*r,MarvelCookedBytes tag,bool row,const MarvelOriginalBinaryReader**out){
 if(!marvel_original_binary_readers_owns_engine(r)||!out||*out||!tag.data||!tag.size)return false;
 MarvelProductProcessCtor*p=r->process;SDL_mutex*m=NULL;MarvelCookedBytes b=p->priority_source;
 if(!b.data||!b.size||(uintptr_t)tag.data<(uintptr_t)b.data||(uintptr_t)tag.data-(uintptr_t)b.data>b.size||
  tag.size>b.size-((uintptr_t)tag.data-(uintptr_t)b.data)||!p->priority_input||!p->priority_binary||p->priority_complete||p->paris_object_scope!=2||
  !p->priority_cache_item||p->priority_cache_item->object||p->priority_cache_item->object_identity||
  !marvel_source_object_cache_owns_item(&p->typed_global,p->priority_cache_item)||!marvel_product_process_content_monitor_read(p,&m)||m!=r->monitor||
  !marvel_product_global_services_step_current(p->globals,MARVEL_GLOBAL_RENDERER_INIT)||
  (row?(!p->priority_list.identity||p->priority_list.count>=26):p->priority_list.identity!=0))return false;
 const MarvelOriginalBinaryReader*x=reader(r,tag,row?288:287,row?2954:2953);
 if(!marvel_original_binary_readers_priority_owns(r,x,row))return false;
 *out=x;return true;
}
bool marvel_original_binary_readers_engine_lookup('''))
