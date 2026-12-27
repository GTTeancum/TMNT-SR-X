#include "marvel_product_native_platform_ctor.h"
#include "3ds.h"
#include "render.h"
#include <hal/xbox.h>
#include <xboxkrnl/xboxkrnl.h>
#include <string.h>
#include <SDL.h>
#include "tmnx-original-pad.h"
static bool fail(MarvelProductNativePlatformCtor*p){if(p)p->failed=true;return false;}
static bool live(const MarvelProductNativePlatformCtor*p){
 return p&&p->prepared&&!p->failed&&p->globals&&p->globals->prepared&&!p->globals->failed&&p->generation==p->globals->generation&&
 p->serial==p->globals->serial&&p->globals->ops->owns_epoch(p->globals->ops->ctx,p->generation);
}
static bool params(void*u,bool*force,int*mode,float*scale){
 MarvelProductNativePlatformCtor*p=u;if(!live(p)||!force||!mode||!scale||!p->no_startup_args)return false;
 *force=false;*mode=0;*scale=0;return true;
}
static bool owns_params(void*u,bool force,int mode,float scale){
 MarvelProductNativePlatformCtor*p=u;return live(p)&&p->no_startup_args&&!force&&mode==0&&scale==0;
}
bool marvel_product_native_platform_ctor_prepare(MarvelProductNativePlatformCtor*p,MarvelProductGlobalServices*g){
 if(!p||p->prepared||!g||!g->prepared||!g->generation||!g->serial||g->constructor_live||g->constructed)return false;
 unsigned long type=0;const unsigned char *bytes=NULL;
 /* Explicitly supported original no-argument dashboard source path only.
  * Reject payloads rather than guessing startup overrides. */
 if(XGetLaunchInfo(&type,&bytes)||type!=LDT_FROM_DASHBOARD||!bytes||!LaunchDataPage||bytes!=LaunchDataPage->LaunchData)return false;
 for(size_t i=0;i<sizeof LaunchDataPage->LaunchData;i++)if(bytes[i])return false;
 *p=(MarvelProductNativePlatformCtor){.globals=g,.generation=g->generation,.serial=g->serial,.launch_type=type,.no_startup_args=true,.prepared=true};
 p->params=(MarvelProductSettingsDisplayOps){p,params,owns_params};return live(p);
}
bool marvel_product_native_platform_ctor_supports(MarvelProductCtorStep s){return s==MARVEL_CTOR_RENDERER_CREATE||s==MARVEL_CTOR_RENDERER_FLAGS;}
static bool geometry(MarvelProductNativePlatformCtor*p){
 unsigned w,h,vw,vh;return live(p)&&tmnxOriginalScanoutGeometry(480,270,&w,&h,&vw,&vh)&&w==p->device_width&&h==p->device_height&&vw&&vh;
}
bool marvel_product_native_platform_ctor_visit(void*u,MarvelProductCtorStep s,MarvelCookedBytes bytes,uint64_t*out){
 MarvelProductNativePlatformCtor*p=u;
 if(!live(p)||!out||*out||bytes.data||bytes.size||!marvel_product_native_platform_ctor_supports(s)||
   !marvel_product_global_services_ctor_current(p->globals,s)||*p->serial==UINT64_MAX)return false;
 if(s==MARVEL_CTOR_RENDERER_CREATE){
  if(p->renderer||!p->globals->data||!marvel_product_settings_display_prepare(&p->settings,p->globals->data,&p->params)||p->settings.mode==0)return fail(p);
#ifdef TMNX_MARVEL_PROLOGUE_PRIORITY_SOURCE
  if(!marvel_product_priority_source_ctor(&p->priority_source,p))return fail(p);
#endif
  /* Native physical scanout; actual SpriteBatch/effects/targets later. */
  gfxInitDefault();unsigned vw,vh;
  if(!tmnxOriginalScanoutGeometry(480,270,&p->device_width,&p->device_height,&vw,&vh)||!vw||!vh)return fail(p);
  *out=p->renderer=++*p->serial;return true;
 }
 if(!p->renderer||p->flags||!geometry(p)||!marvel_product_settings_display_owns(&p->settings))return fail(p);
 /* Exact ordered original StaticVSync/MenuAllowMouse setter writes, then
  * original final HasNoMouse=false. No native input or consent generated. */
 bool a=p->globals->data->engine.menu_allow_mouse;
 p->vsync=p->settings.vsync;p->disable_mouse_hiding=a;p->has_no_mouse=a;p->is_mouse_visible=a;p->has_no_mouse=false;
 *out=p->flags=++*p->serial;return true;
}
bool marvel_product_native_platform_ctor_owns(void*u,MarvelProductCtorStep s,uint64_t id){
 MarvelProductNativePlatformCtor*p=u;if(!id||!geometry(p)||!marvel_product_settings_display_owns(&p->settings))return false;
 if(s==MARVEL_CTOR_RENDERER_CREATE)return id==p->renderer
#ifdef TMNX_MARVEL_PROLOGUE_PRIORITY_SOURCE
 &&marvel_product_priority_source_owns_ctor(&p->priority_source,p)
#endif
 ;
 if(s==MARVEL_CTOR_RENDERER_FLAGS)return id==p->flags&&p->vsync==p->settings.vsync&&!p->has_no_mouse&&
   p->disable_mouse_hiding==p->globals->data->engine.menu_allow_mouse&&p->is_mouse_visible==p->globals->data->engine.menu_allow_mouse;
 return false;
}
bool marvel_product_native_platform_read_display(void*u,uint64_t id,int*mode){
 MarvelProductNativePlatformCtor*p=u;return live(p)&&p->renderer&&p->flags&&id==p->settings.settings&&marvel_product_settings_display_mode(&p->settings,mode);
}
bool marvel_product_native_platform_owns_fullscreen(void*u,int mode,unsigned w,unsigned h){
 MarvelProductNativePlatformCtor*p=u;int current;return geometry(p)&&p->renderer&&p->flags&&marvel_product_settings_display_mode(&p->settings,&current)&&mode==current&&mode!=0&&w==p->device_width&&h==p->device_height;
}

bool marvel_product_native_platform_owns_init(const MarvelProductNativePlatformCtor*p,uint64_t id){
 unsigned slots=0;bool xid=false;
 return live(p)&&id&&p->platform_initialized&&id==p->platform_init&&p->controllers&&p->controllers->prepared&&!p->controllers->failed&&
  p->controllers->last_visit>=id&&p->controllers->ops->owns_source_paris(p->controllers->ops->ctx,p->controllers->paris)&&
  (SDL_WasInit(SDL_INIT_GAMECONTROLLER|SDL_INIT_TIMER)&(SDL_INIT_GAMECONTROLLER|SDL_INIT_TIMER))==(SDL_INIT_GAMECONTROLLER|SDL_INIT_TIMER)&&
  tmnxOriginalPadTopology(&slots,&xid)&&slots==4&&xid;
}
bool marvel_product_native_platform_init(MarvelProductNativePlatformCtor*p,MarvelProductPlatformController*c,uint64_t*out){
 unsigned slots=0;bool xid=false;
 if(!live(p)||p->platform_init||!c||!c->prepared||c->failed||!out||*out||!p->renderer||!p->flags||
  !marvel_product_global_services_step_current(p->globals,MARVEL_GLOBAL_PLATFORM_INIT)||
  (SDL_WasInit(SDL_INIT_GAMECONTROLLER|SDL_INIT_TIMER)&(SDL_INIT_GAMECONTROLLER|SDL_INIT_TIMER))!=(SDL_INIT_GAMECONTROLLER|SDL_INIT_TIMER)||
  !tmnxOriginalPadTopology(&slots,&xid)||slots!=4||!xid||*p->serial==UINT64_MAX)return false;
 /* Source native Xbox is not Win32NT desktop; original VC registry check
  * is not reached. Native SDK has no SetThreadExecutionState; original
  * try/catch accepts that unsupported API, not a fake success. */
 p->controllers=c;p->platform_init=++*p->serial;
 if(!marvel_product_platform_controller_visit(c,MARVEL_PLATFORM_INITIALIZE,p->platform_init))return fail(p);
 p->platform_initialized=true;
 if(!marvel_product_native_platform_owns_init(p,p->platform_init))return fail(p);
 *out=p->platform_init;return true;
}
