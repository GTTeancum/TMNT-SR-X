#include "marvel_product_engine_initialize.h"
static bool fail(MarvelProductEngineInitialize*r){if(r)r->failed=true;return false;}
static bool live(const MarvelProductEngineInitialize*r){
 return r&&r->prepared&&!r->failed&&r->globals&&r->globals->constructed&&!r->globals->failed&&r->platform&&r->platform->globals==r->globals&&r->renderer==r->globals->ctor[MARVEL_CTOR_RENDERER_CREATE]&&
 marvel_product_native_platform_ctor_owns(r->platform,MARVEL_CTOR_RENDERER_CREATE,r->renderer)&&
 marvel_product_native_platform_ctor_owns(r->platform,MARVEL_CTOR_RENDERER_FLAGS,r->globals->ctor[MARVEL_CTOR_RENDERER_FLAGS]);
}
bool marvel_product_engine_initialize_prepare(MarvelProductEngineInitialize*r,MarvelProductGlobalServices*g,MarvelProductNativePlatformCtor*p){
 if(!r||r->prepared||!g||!g->constructed||g->step_live||!p||p->globals!=g||!p->renderer)return false;
 *r=(MarvelProductEngineInitialize){.globals=g,.platform=p,.renderer=p->renderer,.prepared=true};return live(r)||fail(r);
}
bool marvel_product_engine_initialize_visit(MarvelProductEngineInitialize*r,uint64_t*out){
 if(!live(r)||r->initialized||!out||*out||!marvel_product_global_services_step_current(r->globals,MARVEL_GLOBAL_ENGINE_INITIALIZE))return fail(r);
 /* FNA Game.Initialize enumerates Game.Components. Original Paris/Game and
  * ParisEngine assemblies have no Game.get_Components reference, and FNA
  * GraphicsDeviceManager ctor registers as a service, not component.
  * Source original Game virtual LoadContent inherits literal ret. */
 if(!marvel_product_global_services_identity_begin(r->globals))return fail(r);
 bool ok=*r->globals->serial<=UINT64_MAX-2;
 if(ok){
  /* Native source Renderer.Create already owns its real graphics device.
   * Preserve that same source service, not a new device. */
  r->graphics_service=r->renderer;
  r->device_disposing=++*r->globals->serial;
  r->device_disposing_registered=true;r->load_content_reached=true;
  /* Steamworks.NET GamepadTextInputDismissed_t.k_iCallback = 714.
   * Callback.Create registers actual callback in managed dictionary/list,
   * false server flag; no native Steam API call or OS keyboard action. */
  r->callback_lock=SDL_CreateMutex();ok=r->callback_lock!=NULL;
  if(ok&&SDL_LockMutex(r->callback_lock)==0){
   r->keyboard_callback=++*r->globals->serial;
   r->callback_type=714;r->callback_count=1;r->keyboard_registered=true;
   if(SDL_UnlockMutex(r->callback_lock))ok=false;
  }else ok=false;
 }
 if(!marvel_product_global_services_identity_end(r->globals)||!ok)return fail(r);
 r->initialized=true;*out=r->keyboard_callback;return marvel_product_engine_initialize_owns(r,*out)||fail(r);
}
bool marvel_product_engine_initialize_owns(const MarvelProductEngineInitialize*r,uint64_t id){
 if(!live(r)||!r->initialized||!id||id!=r->keyboard_callback||r->graphics_service!=r->renderer||!r->device_disposing||!r->device_disposing_registered||!r->load_content_reached||r->component_visits||!r->callback_lock||SDL_LockMutex(r->callback_lock))return false;
 bool ok=r->keyboard_registered&&!r->game_server&&r->callback_type==714&&r->callback_count==1;
 return !SDL_UnlockMutex(r->callback_lock)&&ok;
}
