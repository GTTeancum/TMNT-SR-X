#include "marvel_product_boot_render_registration.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "marvel_boot_global_texture2d.h"
#endif
#include "marvel_product_boot_overlays.h"
#include "marvel_source_sha256.h"
#include "render.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>
static const char *const derived[]={"Shaders\\TintedFlashEffect","Shaders\\IndexedTintedFlashEffect","Shaders\\OutlineEffect","Shaders\\CRTFilterEffect"};
static MarvelCookedBytes key(const char*k){return (MarvelCookedBytes){(const uint8_t*)k,strlen(k)};}
static bool fail(MarvelProductBootRenderRegistration*r){if(r)r->failed=true;return false;}
static bool live(MarvelProductBootRenderRegistration*r){
 return r&&r->prepared&&!r->failed&&r->ops&&r->globals&&r->globals->prepared&&!r->globals->failed&&r->globals->constructed&&r->globals->content&&r->globals->ops->owns_epoch(r->globals->ops->ctx,r->globals->generation);
}
static bool global(void*u,uint64_t gen,const char*k){
 MarvelProductBootRenderRegistration*r=u;return live(r)&&gen==r->globals->generation&&k&&*k&&r->globals->content->generation==gen&&r->globals->content->prepared&&!r->globals->content->failed;
}
static bool raw_global(void*u,const char*k,uint64_t gen){
 return global(u,gen,k)&&(!strcmp(k,"Global\\pixel")||!strcmp(k,"Global\\Circle")||!strcmp(k,"Global\\transparentpixel"));
}
static bool shader(void*u,const MarvelProductBootRenderer*b,const char*k,uint64_t id,const MarvelSourceShaderInvocation*x,bool p){
 MarvelProductBootRenderRegistration*r=u;return live(r)&&b==&r->renderer&&r->ops->owns_actual_source_effect_invocation(r->ops->ctx,b,k,id,x,p);
}
static bool epoch(void*u,uint64_t g,MarvelCookedBytes e){
 MarvelProductBootRenderRegistration*r=u;
 return live(r)&&g==r->globals->generation&&e.data==r->globals->engine.data&&e.size==r->globals->engine.size&&
  marvel_stage01_product_global_content_owns(r->globals->content,key("Global/EngineSettings"),e,g);
}
static bool renderer_visit(void*u,const MarvelProductGlobalServices*s){
 MarvelProductBootRenderRegistration*r=u;return live(r)&&s==r->globals&&marvel_product_global_services_step_current(s,MARVEL_GLOBAL_RENDERER_INIT);
}
static bool context_visit(void*u,const MarvelProductGlobalServices*s){
 MarvelProductBootRenderRegistration*r=u;return live(r)&&s==r->globals&&marvel_product_global_services_step_current(s,MARVEL_GLOBAL_CONTEXT_MANAGER_INIT);
}
static bool priorities(void*u,MarvelCookedBytes*out){
 MarvelProductBootRenderRegistration*r=u;return out&&renderer_visit(r,r->globals)&&
  marvel_stage01_product_global_content_read(r->globals->content,key("Global/RenderPriorities"),262144,&r->priorities)&&(*out=r->priorities).data;
}
static bool owns_priorities(void*u,MarvelCookedBytes b,uint64_t g){
 MarvelProductBootRenderRegistration*r=u;return global(r,g,"Global/RenderPriorities")&&b.data==r->priorities.data&&b.size==r->priorities.size&&
  marvel_stage01_product_global_content_owns(r->globals->content,key("Global/RenderPriorities"),b,g);
}
static bool display_mode(void*u,int*m){
 MarvelProductBootRenderRegistration*r=u;return m&&renderer_visit(r,r->globals)&&r->globals->data&&r->globals->data->settings_ready&&
  r->globals->data->settings_identity&&r->ops->read_actual_settings_display(r->ops->ctx,r->globals->data->settings_identity,m)&&(*m==1||*m==2);
}
static bool backbuffer(void*u,bool fullscreen,unsigned w,unsigned h){
 MarvelProductBootRenderRegistration*r=u;unsigned dw,dh,vw,vh;
 /* Native Xbox is physically fullscreen. Source mode0 is not silently
  * translated into source mode1; a real unsupported windowed mode fails. */
 return renderer_visit(r,r->globals)&&fullscreen&&r->renderer.display_mode!=0&&
  tmnxOriginalScanoutGeometry(480,270,&dw,&dh,&vw,&vh)&&w==dw&&h==dh&&vw&&vh&&
  r->ops->owns_actual_native_fullscreen(r->ops->ctx,r->renderer.display_mode,dw,dh);
}
static bool effect(void*u,const char*k,uint64_t*out){return marvel_product_effect_disc_install(&((MarvelProductBootRenderRegistration*)u)->effects,k,out);}
static bool effect_owns(void*u,const char*k,uint64_t id){return marvel_product_effect_disc_owns(&((MarvelProductBootRenderRegistration*)u)->effects,k,id);}
static bool sampler(void*u,uint64_t*out){return marvel_product_effect_disc_sampler(&((MarvelProductBootRenderRegistration*)u)->effects,out);}
static bool sampler_owns(void*u,uint64_t id){return marvel_product_effect_disc_owns_sampler(&((MarvelProductBootRenderRegistration*)u)->effects,id);}
static bool outer(void*u,uint64_t v,float dt){MarvelProductBootRenderRegistration*r=u;return live(r)&&r->ops->owns_actual_outer_visit(r->ops->ctx,v,dt);}
static bool plan(void*u,uint64_t*c,bool*p,bool*d,bool*v,bool*x){return marvel_original_boot_read_render_plan(&((MarvelProductBootRenderRegistration*)u)->composition,c,p,d,v,x);}
static bool post(void*u,C3D_RenderTarget*a,C3D_RenderTarget*b,uint64_t c){return marvel_original_boot_compose_post_shader(&((MarvelProductBootRenderRegistration*)u)->composition,a,b,c);}
static bool identity(void*u,uint64_t c){return marvel_original_boot_owns_identity_copy(&((MarvelProductBootRenderRegistration*)u)->composition,c);}
static bool compose(void*u,C3D_RenderTarget*a,uint64_t c,bool b){return marvel_original_boot_finish_composition(&((MarvelProductBootRenderRegistration*)u)->composition,a,c,b);}
static bool debug(void*u,C3D_RenderTarget*a,uint64_t c,bool b){return marvel_original_boot_finish_display_debug(&((MarvelProductBootRenderRegistration*)u)->composition,a,c,b);}
bool marvel_product_boot_render_registration_prepare(MarvelProductBootRenderRegistration*r,const MarvelProductBootRenderRegistrationOps*o,
 MarvelProductGlobalServices*g,MarvelStage01NativeBootRuntime*b,MarvelProductMultiDashOwner*d,const uint8_t sha[32],const char*msfx){
 if(!r||r->prepared||!o||!g||!b||!d||!sha||!msfx||!o->read_actual_settings_display||!o->owns_actual_native_fullscreen||!o->owns_actual_outer_visit||
    !o->owns_actual_source_effect_invocation||!o->init_actual_multidash||!o->owns_actual_menu_context_ctor)return false;
 *r=(MarvelProductBootRenderRegistration){.ops=o,.globals=g,.boot=b,.dash=d,.prepared=true};
 if(!live(r)||!g->engine.data||g->step_live)return fail(r);
 size_t n=0;void*m=dataReadFile("manifest/OriginalBootTextures.mbtx",&n);
 r->texture_manifest=(MarvelCookedBytes){m,n};
 if(!m||!marvel_native_boot_texture_prepare(&r->textures,r->texture_manifest,sha)||
   !marvel_boot_raw_texture_prepare(&r->raw,&r->textures,"D:/Marvel",g->generation,(1u<<MARVEL_BOOT_PIXEL)|(1u<<MARVEL_BOOT_CIRCLE)|(1u<<MARVEL_BOOT_TRANSPARENT_PIXEL),r,raw_global))return fail(r);
 r->effect_ops=(MarvelProductEffectDiscOps){r,global,shader};
 if(!marvel_product_effect_disc_prepare(&r->effects,&r->effect_ops,g,&r->renderer,g->generation,g->serial,msfx))return fail(r);
 r->renderer_ops=(MarvelProductBootRendererOps){r,epoch,renderer_visit,context_visit,priorities,owns_priorities,display_mode,backbuffer,effect,effect_owns,sampler,sampler_owns,outer,plan,post,identity,compose,debug};
 return (marvel_product_boot_renderer_prepare(&r->renderer,&r->renderer_ops,b,g,&r->textures,&r->raw.content,g->engine,g->generation,g->serial)&&
  marvel_original_boot_composition_prepare(&r->composition,b,&r->renderer,&r->effects.effect,o->composition))||fail(r);
}
bool marvel_product_boot_render_registration_prefix(void*u,uint64_t*out){MarvelProductBootRenderRegistration*r=u;return live(r)&&marvel_product_boot_renderer_prefix(&r->renderer,out);}
bool marvel_product_boot_render_registration_tail(void*u,uint64_t*out){MarvelProductBootRenderRegistration*r=u;return live(r)&&marvel_product_boot_renderer_tail(&r->renderer,out);}
bool marvel_product_boot_render_registration_owns_init(void*u,uint64_t p,uint64_t t,uint64_t b){MarvelProductBootRenderRegistration*r=u;return live(r)&&marvel_product_boot_renderer_owns_init(&r->renderer,p,t,b);}
bool marvel_product_boot_render_registration_targets(void*u,uint64_t*out){
 MarvelProductBootRenderRegistration*r=u;if(!live(r)||!out||*out||r->targets||!context_visit(r,r->globals)||!r->globals->context_audio_class||
   !marvel_product_boot_renderer_context_targets(&r->renderer)||*r->globals->serial==UINT64_MAX)return fail(r);
 *out=r->targets=++*r->globals->serial;return true;
}
bool marvel_product_boot_render_registration_owns_targets(void*u,uint64_t id){
 MarvelProductBootRenderRegistration*r=u;MarvelProductBootRenderer*b=&r->renderer;
 return live(r)&&id&&id==r->targets&&b->original_context_targets&&b->post&&b->display&&b->post!=b->display&&
 b->post->frameBuf.colorBuf&&b->display->frameBuf.colorBuf&&b->post->depth&&b->display->depth;
}
static bool crt_owns(MarvelProductBootRenderRegistration*r){
 return live(r)&&r->crt.created&&r->crt.identity&&r->crt.generation==r->globals->generation&&r->crt.effect==r->derived_effect[3]&&
 effect_owns(r,derived[3],r->crt.effect);
}
const MarvelProductCRTShaderData *marvel_product_boot_render_registration_crt(const MarvelProductBootRenderRegistration*r){
 return r&&crt_owns((MarvelProductBootRenderRegistration*)r)?&r->crt:NULL;
}
static bool crt_create(MarvelProductBootRenderRegistration*r){
 if(!live(r)||r->crt.created||!r->derived_effect[3]||!effect_owns(r,derived[3],r->derived_effect[3])||*r->globals->serial==UINT64_MAX)return false;
 r->crt=(MarvelProductCRTShaderData){.identity=++*r->globals->serial,.effect=r->derived_effect[3],.generation=r->globals->generation,
  .game_scale=1,.world_view_projection={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1},.diffuse={1,1,1,1},.created=true};
 return crt_owns(r);
}
bool marvel_product_boot_render_registration_derived(void*u,uint64_t*out){
 MarvelProductBootRenderRegistration*r=u;
 if(!live(r)||!out||*out||r->derived||!context_visit(r,r->globals)||!marvel_product_boot_render_registration_owns_targets(r,r->globals->context_targets)||
    !r->globals->overlays||!r->globals->overlays->context_initialized||!r->globals->context_audio_class)return fail(r);
 for(size_t i=0;i<4;i++)if(!effect(r,derived[i],&r->derived_effect[i])||!r->derived_effect[i]||!effect_owns(r,derived[i],r->derived_effect[i]))return fail(r);
 if(!crt_create(r)||
    !r->ops->init_actual_multidash(r->ops->ctx,r->dash)||!marvel_product_multidash_owns(r->dash)||*r->globals->serial==UINT64_MAX)return fail(r);
 *out=r->derived=++*r->globals->serial;return true;
}
bool marvel_product_boot_render_registration_owns_derived(void*u,uint64_t a,uint64_t d){
 MarvelProductBootRenderRegistration*r=u;if(!live(r)||!a||a!=r->globals->context_audio_class||!d||d!=r->derived||
    !marvel_product_boot_render_registration_owns_targets(r,r->globals->context_targets)||!r->globals->overlays||!r->globals->overlays->context_initialized||
    !crt_owns(r)||!marvel_product_multidash_owns(r->dash))return false;
 for(size_t i=0;i<4;i++)if(!effect_owns(r,derived[i],r->derived_effect[i]))return false;
 return true;
}

#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
bool marvel_product_boot_render_registration_bind_global_texture(MarvelProductBootRenderRegistration*r,MarvelBootGlobalTexture2DOwner*o){
 if(!live(r)||!o||!o->prepared||o->failed||o->render!=r||o->process->globals!=r->globals||o->generation!=r->globals->generation||
 r->global_transparent_pixel||r->menu_shared||r->menu_secondary||r->textures.entries[MARVEL_BOOT_TRANSPARENT_PIXEL].live||o->menu_loads||o->source_context)return false;
 r->global_transparent_pixel=o;return true;
}
#endif
bool marvel_product_boot_render_registration_owns_menu_shared(const MarvelProductBootRenderRegistration*r,uint64_t id){
 return live((MarvelProductBootRenderRegistration*)r)&&id&&id==r->menu_shared&&r->menu_first_context&&r->menu_secondary&&
  r->menu_secondary!=r->renderer.post&&r->menu_secondary!=r->renderer.display&&r->menu_secondary->depth&&r->menu_secondary->frameBuf.colorBuf&&
  marvel_native_boot_texture_live(&r->textures,MARVEL_BOOT_TRANSPARENT_PIXEL)&&
  r->textures.entries[MARVEL_BOOT_TRANSPARENT_PIXEL].source==&r->raw.content&&
  r->textures.entries[MARVEL_BOOT_TRANSPARENT_PIXEL].generation==r->globals->generation
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
  &&(!r->global_transparent_pixel||marvel_boot_global_texture_owns(r->global_transparent_pixel))
#endif
  ;
}
bool marvel_product_boot_render_registration_menu_shared(MarvelProductBootRenderRegistration*r,uint64_t c,uint64_t*out){
 if(!live(r)||!c||!out||*out||!r->renderer.original_context_targets||!r->ops->owns_actual_menu_context_ctor(r->ops->ctx,c))return fail(r);
 if(r->menu_shared){
  if(!marvel_product_boot_render_registration_owns_menu_shared(r,r->menu_shared))return fail(r);
  *out=r->menu_shared;return true;
 }
 /* Actual first original MenuContext constructor loads global source
  * transparentpixel, then separate static SecondaryTarget; later reuse. */
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 if(r->global_transparent_pixel){
   if(!marvel_boot_global_texture_menu_load(r->global_transparent_pixel,c))return fail(r);
 }else
#endif
 if(!marvel_native_boot_texture_load(&r->textures,MARVEL_BOOT_TRANSPARENT_PIXEL,&r->raw.content,r->globals->serial))return fail(r);
 r->menu_secondary=C3D_RenderTargetCreate(480,270,GPU_RB_RGBA8,0);
 if(!r->menu_secondary||*r->globals->serial==UINT64_MAX)return fail(r);
 r->menu_first_context=c;r->menu_shared=++*r->globals->serial;
 if(!marvel_product_boot_render_registration_owns_menu_shared(r,r->menu_shared))return fail(r);
 *out=r->menu_shared;return true;
}
