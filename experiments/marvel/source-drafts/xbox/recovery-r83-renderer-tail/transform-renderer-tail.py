from pathlib import Path
import sys
q=Path(sys.argv[1]);s=q/'egr-stage/experiments/marvel';x=q/'xbox'
def edit(p,pairs):
 v=p.read_text()
 for a,b in pairs:
  assert v.count(a)==1,(str(p),a[:100],v.count(a));v=v.replace(a,b)
 p.write_text(v)
edit(x/'render/render.h',[
 ('bool tmnxOriginalScanoutGeometry(unsigned,unsigned,unsigned*,unsigned*,unsigned*,unsigned*);','''bool tmnxOriginalScanoutGeometry(unsigned,unsigned,unsigned*,unsigned*,unsigned*,unsigned*);
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
bool tmnxOriginalDeviceViewportBind(uint64_t,unsigned,unsigned);
bool tmnxOriginalDeviceViewportSet(uint64_t,unsigned,unsigned,int,int,int,int);
bool tmnxOriginalDeviceViewportRead(uint64_t,int*,int*,int*,int*);
#endif'''),
])
edit(x/'src/runtime.c',[
 ('static TmnxScanout scanout;','''static TmnxScanout scanout;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
/* Actual native source device viewport backing; canonical logical source
   pass must match actual presenter fit when submitted. No change to legacy. */
static struct {uint64_t owner;unsigned source_w,source_h;int x,y,w,h;bool centered;} originalDeviceViewport;
#endif'''),
 (''' if(!copied){
     trace("presentation error","invalid direct scanout input");alive=false;return;
 }
 XVideoFlushFB();''',''' if(!copied){
     trace("presentation error","invalid direct scanout input");alive=false;return;
 }
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 if(originalDeviceViewport.centered&&w==originalDeviceViewport.source_w&&h==originalDeviceViewport.source_h&&
    (scanout.x!=(unsigned)originalDeviceViewport.x||scanout.y!=(unsigned)originalDeviceViewport.y||
     scanout.w!=(unsigned)originalDeviceViewport.w||scanout.h!=(unsigned)originalDeviceViewport.h)){
    trace("presentation error","original source device viewport mismatch");alive=false;return;
 }
#endif
 XVideoFlushFB();'''),
 ('''#if defined(TMNX_MARVEL_PRODUCT_BOOT_INPUT_CTOR) && defined(TMNX_XBOX) && defined(TMNX_LOCAL_COOP) && TMNX_CRTC_SCANOUT
static bool originalEarlyInput;''','''#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
bool tmnxOriginalDeviceViewportBind(uint64_t id,unsigned w,unsigned h){
#if defined(TMNX_XBOX) && TMNX_CRTC_SCANOUT
 if(!id||originalDeviceViewport.owner||!init||!alive||!scanoutFB||w!=TMNX_OUT_W||h!=TMNX_OUT_H)return false;
 const VIDEO_MODE mode=XVideoGetMode();if(mode.width!=w||mode.height!=h||mode.bpp!=32)return false;
 originalDeviceViewport.owner=id;originalDeviceViewport.w=(int)w;originalDeviceViewport.h=(int)h;return true;
#else
 (void)id;(void)w;(void)h;return false;
#endif
}
bool tmnxOriginalDeviceViewportSet(uint64_t id,unsigned sw,unsigned sh,int x,int y,int w,int h){
#if defined(TMNX_XBOX) && TMNX_CRTC_SCANOUT
 TmnxScanout fit={0};if(!id||id!=originalDeviceViewport.owner||originalDeviceViewport.centered||
  !init||!alive||!scanoutFB||x<0||y<0||w<=0||h<=0||!tmnxScanoutFit(&fit,sw,sh)||
  fit.x!=(unsigned)x||fit.y!=(unsigned)y||fit.w!=(unsigned)w||fit.h!=(unsigned)h)return false;
 const VIDEO_MODE mode=XVideoGetMode();if(mode.width!=TMNX_OUT_W||mode.height!=TMNX_OUT_H||mode.bpp!=32)return false;
 originalDeviceViewport.source_w=sw;originalDeviceViewport.source_h=sh;originalDeviceViewport.x=x;originalDeviceViewport.y=y;
 originalDeviceViewport.w=w;originalDeviceViewport.h=h;originalDeviceViewport.centered=true;return true;
#else
 (void)id;(void)sw;(void)sh;(void)x;(void)y;(void)w;(void)h;return false;
#endif
}
bool tmnxOriginalDeviceViewportRead(uint64_t id,int*x,int*y,int*w,int*h){
#if defined(TMNX_XBOX) && TMNX_CRTC_SCANOUT
 if(!id||id!=originalDeviceViewport.owner||!x||!y||!w||!h||!init||!alive||!scanoutFB)return false;
 const VIDEO_MODE mode=XVideoGetMode();if(mode.width!=TMNX_OUT_W||mode.height!=TMNX_OUT_H||mode.bpp!=32)return false;
 *x=originalDeviceViewport.x;*y=originalDeviceViewport.y;*w=originalDeviceViewport.w;*h=originalDeviceViewport.h;return true;
#else
 (void)id;(void)x;(void)y;(void)w;(void)h;return false;
#endif
}
#endif
#if defined(TMNX_MARVEL_PRODUCT_BOOT_INPUT_CTOR) && defined(TMNX_XBOX) && defined(TMNX_LOCAL_COOP) && TMNX_CRTC_SCANOUT
static bool originalEarlyInput;''')
])
edit(s/'marvel_product_native_platform_ctor.h',[
 ('#include "marvel_product_platform_controllers.h"','#include "marvel_product_platform_controllers.h"\n#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT\n#include "marvel_source_renderer_init_tail.h"\n#include "marvel_source_graphics_resources.h"\n#endif'),
 (' MarvelProductSettingsDisplay settings;',' MarvelProductSettingsDisplay settings;\n#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT\n MarvelSourceRendererInitTail source_init;\n MarvelSourceGraphicsResources source_resources;\n#endif'),
])
edit(s/'marvel_product_native_platform_ctor.c',[
 ('''  /* Native physical scanout; actual SpriteBatch/effects/targets later. */
  gfxInitDefault();unsigned vw,vh;''','''#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
  if(p->globals->binary_process&&(!marvel_source_renderer_init_ctor(&p->source_init,p,p->generation,p->serial)||
    !marvel_source_renderer_device_begin(&p->source_init)||
    !marvel_source_graphics_resources_ctor(&p->source_resources,&p->source_init,p->source_init.device_identity,p->generation,p->serial)))return fail(p);
#endif
  /* Native physical scanout; actual SpriteBatch/effects/targets later. */
  gfxInitDefault();unsigned vw,vh;'''),
 ('''  *out=p->renderer=++*p->serial;return true;''','''#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
  if(p->globals->binary_process&&(!marvel_source_renderer_device_ctor(&p->source_init,p->device_width,p->device_height)||
    !tmnxOriginalDeviceViewportBind(p->source_init.device_identity,p->device_width,p->device_height)))return fail(p);
#endif
  *out=p->renderer=++*p->serial;return true;'''),
])
edit(s/'marvel_stage01_product_boot_renderer.h',[
 ('#include <SDL_thread.h>','#include <SDL_thread.h>\n#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT\n#include "marvel_source_renderer_init_tail.h"\n#include "marvel_source_graphics_resources.h"\n#endif'),
 ('    MarvelProductBootRendererPriority priorities[256];','''#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    MarvelSourceRendererInitTail *source_init;
    MarvelSourceGraphicsResources *source_resources;
    /* True full original FNA #3608 SpriteBatch source ctor required.
       Current physical C2D_Prepare alone is not this source owner. */
    bool (*construct_source_sprite_batch)(struct MarvelProductBootRenderer*);
    bool (*owns_source_sprite_batch)(const struct MarvelProductBootRenderer*);
    const void*source_alpha_field;
    bool (*construct_source_alpha_test)(struct MarvelProductBootRenderer*,uint64_t*);
    bool (*owns_source_alpha_test)(const struct MarvelProductBootRenderer*,uint64_t);
#endif
    MarvelProductBootRendererPriority priorities[256];'''),
])
edit(s/'marvel_product_native_context_main.c',[
 ('#include "data.h"','#include "data.h"\n#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT\n#include "marvel_source_sha256.h"\n#include "marvel_original_alpha_test_effect.h"\n#endif'),
 (' MarvelProductBootRenderRegistration render;',''' MarvelProductBootRenderRegistration render;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 MarvelOriginalAlphaTestEffect alpha_effect;
 MarvelOriginalAlphaOps alpha_ops;
 MarvelSourceGraphicsResourceLink alpha_link;
 MarvelCookedBytes alpha_resource;
 MarvelAlphaAllocation alpha_allocations[MARVEL_ALPHA_ALLOCS];
 size_t alpha_allocation_count;
 uint64_t alpha_identity,alpha_resource_id,alpha_set_visit;
 bool alpha_constructing,alpha_native_gate_reached;
#endif'''),
 ('static bool prepare_renderer(NativeApp*a){','#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT\n'+(Path(__file__).parent/'alpha-root-source.c.inc').read_text()+'\n#endif\nstatic bool prepare_renderer(NativeApp*a){'),
 (''' if(a->globals.binary_process){
  a->button_texture_ops=''', ''' if(a->globals.binary_process){
  if(!marvel_source_renderer_init_bind(&a->platform.source_init,&a->render.renderer,a->platform.renderer)||
     a->platform.source_resources.actual_device!=&a->platform.source_init||
     a->platform.source_resources.device_identity!=a->platform.source_init.device_identity)return false;
  a->render.renderer.source_init=&a->platform.source_init;
  a->render.renderer.source_resources=&a->platform.source_resources;
  /* Full original SpriteBatch resource owner not yet restored. */
  a->render.renderer.construct_source_sprite_batch=NULL;a->render.renderer.owns_source_sprite_batch=NULL;
  a->render.renderer.construct_source_alpha_test=source_alpha_test_construct;
  a->render.renderer.owns_source_alpha_test=source_alpha_test_owns;
  a->button_texture_ops='''),
])
edit(s/'marvel_stage01_product_boot_renderer.c',[
 ('''    /* Source SpriteBatch constructor owns a real native batch state. */
    C2D_Prepare();''','''    /* Physical batch state alone cannot stand in for source FNA #3608
       GraphicsResource, buffers, embedded Effect and exact source fields. */
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    if(r->services->binary_process){
      size_t resources=0;
      if(!r->source_init||!r->source_resources||
         !marvel_source_graphics_resources_count(r->source_resources,&resources)||resources!=262||
         !r->construct_source_sprite_batch||!r->owns_source_sprite_batch||
         !r->construct_source_sprite_batch(r)||!r->owns_source_sprite_batch(r))return fail(r);
    }else
#endif
    C2D_Prepare();'''),
 ('''      !r->ops->set_actual_backbuffer(r->ops->ctx,r->display_mode!=0,r->device_width,r->device_height))return fail(r);
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT''','''      !r->ops->set_actual_backbuffer(r->ops->ctx,r->display_mode!=0,r->device_width,r->device_height))return fail(r);
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    if(r->services->binary_process){
      if(!marvel_source_renderer_init_backbuffer(r->source_init,r->device_width,r->device_height,
        r->settings.logical_resolution[0],r->settings.logical_resolution[1],r->display_mode!=0))return fail(r);
      r->game_scale=r->source_init->game_scale;
    }
#endif
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT'''),
 ('''    if(!tmnxOriginalScanoutGeometry(480,270,&r->device_width,&r->device_height,&r->viewport_width,&r->viewport_height)||
       !r->viewport_width||!r->viewport_height)return fail(r);
    r->game_scale=(float)r->viewport_width/480.f;
    if(r->game_scale<=0||(unsigned)(270.f*r->game_scale)!=r->viewport_height||
       !r->ops->install_actual_sampler_and_alpha_test(r->ops->ctx,&r->sampler_alpha)||!r->sampler_alpha||
       !r->ops->owns_sampler_and_alpha_test(r->ops->ctx,r->sampler_alpha))return fail(r);''','''    if(!tmnxOriginalScanoutGeometry(480,270,&r->device_width,&r->device_height,&r->viewport_width,&r->viewport_height)||
       !r->viewport_width||!r->viewport_height)return fail(r);
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    if(r->services->binary_process){
      /* Exact source #15602 then #3606 PointClamp reference/modified
         flag (not native Apply), actual FNA AlphaTestEffect ctor/fields. */
      if(!marvel_source_renderer_init_viewport(r->source_init,r->settings.logical_resolution[0],r->settings.logical_resolution[1],
        tmnxOriginalDeviceViewportSet,tmnxOriginalDeviceViewportRead)||
        r->source_init->default_viewport.width!=(int)r->viewport_width||r->source_init->default_viewport.height!=(int)r->viewport_height||
        !marvel_source_renderer_init_sampler1(r->source_init)||!r->construct_source_alpha_test||!r->owns_source_alpha_test||
        !r->construct_source_alpha_test(r,&r->sampler_alpha)||!r->sampler_alpha||!r->owns_source_alpha_test(r,r->sampler_alpha)||
        !marvel_source_renderer_init_finalize(r->source_init,tmnxOriginalDeviceViewportRead))return fail(r);
    }else
#endif
    {
      r->game_scale=(float)r->viewport_width/480.f;
      if(r->game_scale<=0||(unsigned)(270.f*r->game_scale)!=r->viewport_height||
         !r->ops->install_actual_sampler_and_alpha_test(r->ops->ctx,&r->sampler_alpha)||!r->sampler_alpha||
         !r->ops->owns_sampler_and_alpha_test(r->ops->ctx,r->sampler_alpha))return fail(r);
    }'''),
 ('''       r->render_target_usage!=1||!r->ops->owns_sampler_and_alpha_test(r->ops->ctx,r->sampler_alpha))return false;''','''       r->render_target_usage!=1)return false;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    if(r->services->binary_process){
      if(!r->source_init||!r->source_init->final_projection||!r->owns_source_alpha_test||!r->owns_source_alpha_test(r,r->sampler_alpha))return false;
    }else
#endif
    if(!r->ops->owns_sampler_and_alpha_test(r->ops->ctx,r->sampler_alpha))return false;'''),
])
# Exact native texture source ctor registration prior to actual physical import.
edit(s/'marvel_product_process_ctor.h',[
 ('#include "marvel_original_effect_parameters.h"','#include "marvel_original_effect_parameters.h"\n#include "marvel_source_graphics_resources.h"'),
 (' const struct MarvelProductBootRenderer*device; /* actual native GraphicsDevice owner */',' const struct MarvelProductBootRenderer*device; /* actual native GraphicsDevice owner */\n MarvelSourceGraphicsResourceLink graphics_resource;'),
 (' const struct MarvelNativeBootTexture*physical;\n MarvelCookedBytes original;',' const struct MarvelNativeBootTexture*physical;\n MarvelSourceGraphicsResourceLink graphics_resource;\n MarvelCookedBytes original;'),
])
edit(s/'marvel_product_process_ctor.c',[
 ('''  v->physical==t&&v->original.data==t->original.data''','''  r->source_resources&&marvel_source_graphics_resources_owns(r->source_resources,v,v->identity,&v->graphics_resource)&&
  v->physical==t&&v->original.data==t->original.data'''),
 (''' if(!manifest_renderer_pixel_scope(p)||!k||!r->texture_content->read(r->texture_content->ctx,k,&raw,&gen)||gen!=p->generation||
   !r->texture_content->owns(r->texture_content->ctx,k,raw,gen)||!marvel_renderer_pixel_source_verify(i,raw)||
   !marvel_native_boot_texture_load(r->textures,(MarvelBootTextureId)i,r->texture_content,p->serial))goto done;
 const MarvelNativeBootTexture*t=r->textures->entries+i;
 if(t->original.data!=raw.data||t->original.size!=raw.size||*p->serial==UINT64_MAX)goto done;
 MarvelProductRendererTexture*v=&p->renderer_pixel[i];
 *v=(MarvelProductRendererTexture){.manager=current,.physical=t,.original=raw,.identity=++*p->serial,.generation=gen,.resource=t->resource,.lease=t->lease,.width=x->width,.height=x->height};''',''' if(!manifest_renderer_pixel_scope(p)||!k||!r->texture_content->read(r->texture_content->ctx,k,&raw,&gen)||gen!=p->generation||
   !r->texture_content->owns(r->texture_content->ctx,k,raw,gen)||!marvel_renderer_pixel_source_verify(i,raw)||*p->serial==UINT64_MAX)goto done;
 /* FNA #4397 new Texture2D -> #3393 before native physical texture
    create. Same actual source object later FNA/Paris typed publication. */
 MarvelProductRendererTexture*v=&p->renderer_pixel[i];size_t resources=0;
 if(!r->source_resources||!marvel_source_graphics_resources_count(r->source_resources,&resources)||resources!=i||v->identity)goto done;
 *v=(MarvelProductRendererTexture){.manager=current,.original=raw,.identity=++*p->serial,.generation=gen,.width=x->width,.height=x->height};
 if(!marvel_source_graphics_resources_add(r->source_resources,v,v->identity,&v->graphics_resource)||
   !marvel_native_boot_texture_load(r->textures,(MarvelBootTextureId)i,r->texture_content,p->serial))goto done;
 const MarvelNativeBootTexture*t=r->textures->entries+i;
 if(t->original.data!=raw.data||t->original.size!=raw.size)goto done;
 v->physical=t;v->resource=t->resource;v->lease=t->lease;'''),
 (''' v->generation=p->generation;v->physical_owner=o;v->original=raw;return true;''',''' v->generation=p->generation;v->physical_owner=o;v->original=raw;
 /* Actual source FNA GraphicsResource device/self weak reference before
    physical CreateEffect. Prior full SpriteBatch source is mandatory. */
 size_t resources=0;
 return r->source_resources&&r->owns_source_sprite_batch&&r->owns_source_sprite_batch(r)&&
  marvel_source_graphics_resources_count(r->source_resources,&resources)&&resources==267+i&&
  marvel_source_graphics_resources_add(r->source_resources,v,v->identity,&v->graphics_resource);'''),
 ('''  v->device==p->source_pixel_renderer&&v->generation==p->generation&&v->identity&&v->sampler_map_identity&&''','''  v->device==p->source_pixel_renderer&&v->device->source_resources&&
  marvel_source_graphics_resources_owns(v->device->source_resources,v,v->identity,&v->graphics_resource)&&
  v->generation==p->generation&&v->identity&&v->sampler_map_identity&&'''),
])
edit(s/'marvel_product_button_texture_source.h',[
 (' MarvelCookedBytes raw;\n uint64_t identity,generation,resource,lease;',' MarvelCookedBytes raw;\n MarvelSourceGraphicsResourceLink graphics_resource;\n uint64_t identity,generation,resource,lease;'),
])
edit(s/'marvel_product_button_texture_source.c',[
 ('''  v->width==t->width&&v->height==t->height&&marvel_source_fna_owns''','''  v->width==t->width&&v->height==t->height&&o->renderer->source_resources&&
  marvel_source_graphics_resources_owns(o->renderer->source_resources,v,v->identity,&v->graphics_resource)&&marvel_source_fna_owns'''),
 ('''  !marvel_button_texture_source_verify(*out,t->width,t->height))goto done;
 *hit=false;return true;''','''  !marvel_button_texture_source_verify(*out,t->width,t->height))goto done;
 /* Actual FNA Texture2D constructor, GraphicsResource source registration
    before native physical button texture import; repeated hits skip it. */
 size_t resources=0;MarvelProductButtonTexture*v=o->objects+o->misses;
 if(!o->renderer->source_resources||!marvel_source_graphics_resources_count(o->renderer->source_resources,&resources)||
    resources!=2+o->misses||v->identity||*p->serial==UINT64_MAX)goto done;
 *v=(MarvelProductButtonTexture){.item=o->pending_item,.raw=*out,.identity=++*p->serial,.generation=*gen,.width=t->width,.height=t->height};
 if(!marvel_source_graphics_resources_add(o->renderer->source_resources,v,v->identity,&v->graphics_resource))goto done;
 o->pending_object=v;*hit=false;return true;'''),
 ('''   MarvelProductButtonTexture*v=&o->objects[o->misses];*v=(MarvelProductButtonTexture){.physical=t,.item=o->pending_item,.raw=t->source_raw,
     .identity=++*p->serial,.generation=t->source_generation,.resource=t->resource,.lease=t->lease,.width=t->width,.height=t->height};
   o->pending_object=v;o->phase=MBT_DONE;''','''   MarvelProductButtonTexture*v=&o->objects[o->misses];
   if(o->pending_object!=v||!v->identity||v->item!=o->pending_item||v->raw.data!=t->source_raw.data||v->raw.size!=t->source_raw.size||
      v->generation!=t->source_generation||v->width!=t->width||v->height!=t->height||!o->renderer->source_resources||
      !marvel_source_graphics_resources_owns(o->renderer->source_resources,v,v->identity,&v->graphics_resource))ok=false;
   if(ok){v->physical=t;v->resource=t->resource;v->lease=t->lease;}
   o->phase=MBT_DONE;'''),
 ('''   ok=marvel_source_fna_publish(&p->fna_global,t->source_key,v,v->identity,MFNA_TEXTURE2D)&&''','''   ok=ok&&marvel_source_fna_publish(&p->fna_global,t->source_key,v,v->identity,MFNA_TEXTURE2D)&&'''),
])
