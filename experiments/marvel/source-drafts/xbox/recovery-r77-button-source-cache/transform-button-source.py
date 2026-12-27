from pathlib import Path
import sys
p=Path(sys.argv[1])
def edit(f,fn):
 x=p/f;s=x.read_text();t=fn(s);assert t!=s,f;x.write_text(t)
def rep(s,a,b):
 assert s.count(a)==1,(a,s.count(a));return s.replace(a,b)
edit('marvel_native_controller_owner.h',lambda s:rep(s,'bool marvel_native_controller_init(','''#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelNativeControllerSourceLoadOps {
 void*ctx;uint64_t*serial;
 bool(*begin)(void*,MarvelNativeControllerOwner*,MarvelNativeControllerTexture*,const char*,bool,MarvelCookedBytes*,uint64_t*,bool*);
 bool(*end)(void*,MarvelNativeControllerOwner*,MarvelNativeControllerTexture*,bool hit,bool completed);
 bool(*finish)(void*,const MarvelNativeControllerOwner*);
} MarvelNativeControllerSourceLoadOps;
bool marvel_native_controller_init_source(MarvelNativeControllerOwner*,const MarvelControllerOriginalContent*,const MarvelNativeControllerSourceLoadOps*);
#endif
bool marvel_native_controller_init('''))
# preserve existing legacy load_visit unchanged; add source-specific actual original loop sharing native load implementation semantics
edit('marvel_native_controller_owner.c',lambda s:rep(s,'bool marvel_native_controller_init(MarvelNativeControllerOwner*o,','''#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct {MarvelNativeControllerOwner*o;const MarvelControllerOriginalContent*c;const MarvelNativeControllerSourceLoadOps*s;} SourceInit;
static bool source_visit(void*u,const char*k,bool normal){
 SourceInit*i=u;MarvelNativeControllerOwner*o=i->o;MarvelNativeControllerTexture*t=find(o,k);MarvelCookedBytes raw={0};uint64_t gen=0;bool hit=false;
 if(!t||!i->s->begin(i->s->ctx,o,t,k,normal,&raw,&gen,&hit))return false;
 bool ok=gen==o->source_generation&&i->c->owns(i->c->ctx,k,raw,gen);
 if(ok&&hit)ok=t->live&&t->source_raw.data==raw.data&&t->source_raw.size==raw.size&&texture_live(t,i->c);
 else if(ok){
  ok=!t->live&&hash(raw,t->source_sha)&&*i->s->serial<=UINT64_MAX-3;
  if(ok){
   size_t n=0;void*b=dataReadFile(t->native_key,&n);ok=b&&n==t->file_bytes&&hash((MarvelCookedBytes){b,n},t->native_sha);free(b);
   if(ok)ok=dataLoadTexture(t->native_key,&t->texture);
   if(ok){dataDecodeFinish();ok=t->texture.data&&t->texture.width==t->native_width&&t->texture.height==t->native_height&&
     (size_t)t->texture.fmt==t->format&&t->texture.size==t->decoded_bytes;}
   if(ok){t->source_raw=raw;t->source_generation=gen;t->resource=++*i->s->serial;t->lease=++*i->s->serial;t->live=true;o->live_count++;}
   else if(t->texture.data){C3D_TexDelete(&t->texture);memset(&t->texture,0,sizeof t->texture);}
  }
 }
 /* Always complete actual source Monitor finally. Partial typed/native
    ownership stays retained on failure, never fake Unload or restart. */
 if(!i->s->end(i->s->ctx,o,t,hit,ok)||!ok)return false;
 if(normal&&t->width>o->max_button_width)o->max_button_width=t->width;
 o->visit_count++;return true;
}
bool marvel_native_controller_init_source(MarvelNativeControllerOwner*o,const MarvelControllerOriginalContent*c,const MarvelNativeControllerSourceLoadOps*s){
 if(!o||!o->prepared||o->initialized||o->live_count||!c||!c->owns||!s||!s->serial||!s->begin||!s->end||!s->finish)return false;
 size_t visits=0,unique=0;
 if(!marvel_native_controller_manifest_closure(o,&visits,&unique)||visits!=480||unique!=260||o->count!=285)return false;
 SourceInit i={o,c,s};
 if(!marvel_controller_source_init_visit(source_visit,&i)||o->visit_count!=visits||o->live_count!=unique)return false;
 o->initialized=true;return marvel_native_controller_live(o,c)&&s->finish(s->ctx,o);
}
#endif
bool marvel_native_controller_init(MarvelNativeControllerOwner*o,'''))
edit('marvel_product_frontend_content_owner.h',lambda s:rep(s,' MarvelNativeControllerOwner controllers;',''' MarvelNativeControllerOwner controllers;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 const MarvelNativeControllerSourceLoadOps*source_buttons;
 struct MarvelProductButtonTextureSource*button_source_owner;
#endif'''))
edit('marvel_product_frontend_content_owner.c',lambda s:rep(rep(rep(s,'#include "marvel_product_frontend_content_owner.h"','#include "marvel_product_frontend_content_owner.h"\n#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT\n#include "marvel_product_button_texture_source.h"\n#endif'), ' if(!marvel_native_controller_init(&o->controllers,&o->raw_buttons.content)||',''' bool ok;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 if(o->source_buttons)ok=marvel_native_controller_init_source(&o->controllers,&o->raw_buttons.content,o->source_buttons);
 else
#endif
 ok=marvel_native_controller_init(&o->controllers,&o->raw_buttons.content);
 if(!ok||'''), ' return live(o)&&o->buttons_ready&&r&&r==o->button_receipt&&o->raw_buttons.generation==o->generation&&','''#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 if(o&&o->source_buttons&&!marvel_product_button_texture_owns_complete(o->button_source_owner))return false;
#endif
 return live(o)&&o->buttons_ready&&r&&r==o->button_receipt&&o->raw_buttons.generation==o->generation&&'''))
edit('marvel_product_process_ctor.h',lambda s:rep(rep(s,' const struct MarvelProductBootRenderer*source_pixel_renderer;',' const struct MarvelProductBootRenderer*source_pixel_renderer;\n struct MarvelProductButtonTextureSource*source_button_owner;'),'bool marvel_product_process_renderer_pixel_load(','''bool marvel_product_process_button_manifest_probe(MarvelProductProcessCtor*,const struct MarvelProductButtonTextureSource*,const char*,bool*);
bool marvel_product_process_button_asset_notice(MarvelProductProcessCtor*,const struct MarvelProductButtonTextureSource*,const char*,bool);
bool marvel_product_process_renderer_pixel_load('''))
edit('marvel_product_process_ctor.c',lambda s:rep(rep(rep(s,'#include "marvel_renderer_pixel_circle_source.h"','#include "marvel_renderer_pixel_circle_source.h"\n#include "marvel_product_button_texture_source.h"'), ' unsigned phase=p->manifest_texture_phase;', ''' if(p->source_button_owner&&marvel_product_button_texture_owns_manifest(p->source_button_owner,p,manager,path))return m->initialized;
 unsigned phase=p->manifest_texture_phase;'''), 'static bool early_asset_notice(MarvelProductProcessCtor*p,const char*name,bool complete)', '''bool marvel_product_process_button_manifest_probe(MarvelProductProcessCtor*p,const MarvelProductButtonTextureSource*o,const char*path,bool*out){
 return p&&p->source_button_owner==o&&out&&marvel_product_button_texture_owns_manifest(o,p,p->typed_global.manager,path)&&
  marvel_original_manifest_file_exists(&p->source_manifest,&p->manifest_ops,p->paris,p->typed_global.manager,p->generation,p->source_working_directory,path,out);
}
bool marvel_product_process_button_asset_notice(MarvelProductProcessCtor*p,const MarvelProductButtonTextureSource*o,const char*name,bool done){
 return p&&p->source_button_owner==o&&marvel_product_button_texture_owns_notice(o,p,done,name)&&source_asset_notice(p,"Texture2D",name,done);
}
static bool early_asset_notice(MarvelProductProcessCtor*p,const char*name,bool complete)'''))
def rt(s):
 s=rep(s,'#include "marvel_game_loaded_death_animation.h"','#include "marvel_game_loaded_death_animation.h"\n#include "marvel_product_button_texture_source.h"')
 s=rep(s,' MarvelProductFrontendContentOwner frontend;',' MarvelProductFrontendContentOwner frontend;\n#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT\n MarvelProductButtonTextureSource button_texture;\n MarvelProductButtonTextureSourceOps button_texture_ops;\n#endif')
 s=rep(s,'static bool prepare_renderer(NativeApp*a){','''#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
static bool button_texture_visit(void*u,const MarvelProductButtonTextureSource*o,bool log_phase){
 NativeApp*a=u;bool editor=true,enabled=true,assets=true;
 if(!root(a)||o!=&a->button_texture||o->process!=&a->process||o->frontend!=&a->frontend||o->renderer!=&a->render.renderer||
   !a->app.constructor_complete||!a->render.renderer.prefix_ready||a->render.renderer.tail_ready||
   a->globals.renderer_prefix!=a->render.renderer.prefix||a->globals.buttons||
   !marvel_product_global_services_step_current(&a->globals,MARVEL_GLOBAL_RENDERER_INIT))return false;
 if(log_phase)return a->globals.ctor[MARVEL_CTOR_DEBUG_SETTINGS]==a->debug_epic.debug&&
  marvel_product_debug_epic_asset_log_read(&a->debug_epic,&enabled,&assets)&&!enabled&&!assets;
 return a->debug_epic.ops->read_actual_editor_mode(a->debug_epic.ops->ctx,&editor)&&!editor&&
  !a->local.asset_packs_created&&!a->globals.receipt[MARVEL_GLOBAL_ASSET_PACKS_CREATE];
}
#endif
static bool prepare_renderer(NativeApp*a){''')
 s=rep(s,' return marvel_product_boot_render_registration_prepare(&a->render,&a->render_root.ops,&a->globals,&a->boot,&a->dash,mbtx,"d1d758d2079b81fc29cbf6a47e16ea838d9a661a6f0a3b08603907e7fb304b6e")&&\n  marvel_original_boot_composition_root_adopt_initial_filter(&a->composition_root);',''' if(!marvel_product_boot_render_registration_prepare(&a->render,&a->render_root.ops,&a->globals,&a->boot,&a->dash,mbtx,"d1d758d2079b81fc29cbf6a47e16ea838d9a661a6f0a3b08603907e7fb304b6e")||
  !marvel_original_boot_composition_root_adopt_initial_filter(&a->composition_root))return false;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 if(a->globals.binary_process){
  a->button_texture_ops=(MarvelProductButtonTextureSourceOps){a,button_texture_visit};
  if(!marvel_product_button_texture_prepare(&a->button_texture,&a->button_texture_ops,&a->process,&a->frontend,&a->render.renderer))return false;
 }
#endif
 return true;''')
 return s
edit('marvel_product_native_context_main.c',rt)

edit('marvel_product_process_ctor.c',lambda s:rep(s,'strlen(name)>24','strlen(name)>27'))
edit('marvel_product_frontend_content_owner.c',lambda s:rep(s,'static bool marvel_product_frontend_content_release_locked(MarvelProductFrontendContentOwner*o,uint64_t frame){','''static bool marvel_product_frontend_content_release_locked(MarvelProductFrontendContentOwner*o,uint64_t frame){
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 /* Actual global typed source owner may not be silently retired by the
    earlier physical-only path. Original global Unload still unbound. */
 if(o&&o->source_buttons)return false;
#endif'''))
