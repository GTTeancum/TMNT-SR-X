#include "marvel_product_boot_render_root.h"
static bool fail(MarvelProductBootRenderRoot*r){if(r)r->failed=true;return false;}
static bool root(const MarvelProductBootRenderRoot*r){
 return r&&r->prepared&&!r->failed&&r->app&&r->app->prepared&&r->app->constructor_complete&&!r->app->failed&&
    r->app->source&&r->provider&&r->provider==r->app->source->actual_global_provider&&
    r->provider->prepared&&!r->provider->failed&&r->provider->globals==r->app->globals&&
    r->provider->render==r->render&&r->app->globals->constructed&&!r->app->globals->failed&&
    r->app->generation==r->generation&&r->composition&&r->composition->prepared&&
    r->composition->app==r->app&&r->composition->render==r->render&&r->composition->outer==r->outer&&
    r->app->source->owns_actual_application(r->app->source->ctx,r->generation);
}
static bool settings(void*u,uint64_t id,int*m){
 MarvelProductBootRenderRoot*r=u;return root(r)&&marvel_product_native_platform_read_display(r->provider->platform,id,m);
}
static bool fullscreen(void*u,int m,unsigned w,unsigned h){
 MarvelProductBootRenderRoot*r=u;return root(r)&&marvel_product_native_platform_owns_fullscreen(r->provider->platform,m,w,h);
}
static bool outer(void*u,uint64_t v,float dt){
 MarvelProductBootRenderRoot*r=u;return root(r)&&marvel_product_native_outer_owns_frame(r->outer,v,dt);
}
static bool effect(void*u,const MarvelProductBootRenderer*b,const char*k,uint64_t id,const MarvelSourceShaderInvocation*x,bool pixel){
 MarvelProductBootRenderRoot*r=u;return root(r)&&marvel_original_boot_composition_root_owns_shader(r->composition,b,k,id,x,pixel);
}
static bool menu_ctor(void*u,uint64_t id){
 MarvelProductBootRenderRoot*r=u;const MarvelProductMenuContext*m=NULL;
 if(!root(r)||!id||!r->render->prepared||!r->render->renderer.original_context_targets)return false;
 for(unsigned i=0;i<4;i++)if(r->menus[i]&&r->menus[i]->context==id){
    if(m||r->menus[i]->kind!=(MarvelProductMenuContextKind)i)return false;m=r->menus[i];
 }
 if(!m||!m->prepared||m->failed||!m->constructor_live||m->globals!=r->app->globals||
    !m->ops||!m->ops->owns_actual_constructor(m->ops->ctx,m))return false;
 const MarvelProductGlobalServices*g=r->app->globals;
 switch(m->kind){
 case MARVEL_PRODUCT_MENU_POPUP:case MARVEL_PRODUCT_MENU_MULTIDASH:
    return marvel_product_global_services_step_current(g,MARVEL_GLOBAL_CONTEXT_MANAGER_INIT)&&
       marvel_product_native_overlay_boot_owns_menu_ctor(r->overlays,id);
 case MARVEL_PRODUCT_MENU_DLC:
    return marvel_product_global_services_step_current(g,MARVEL_GLOBAL_DLC_INIT)&&
       marvel_product_native_overlay_boot_owns_menu_ctor(r->overlays,id);
 case MARVEL_PRODUCT_MENU_MAIN:{
    MarvelStage01NativeBootRuntime*b=r->app->boot;
    return b&&b->prepared&&r->render->renderer.worker_live&&r->render->renderer.worker_thread==SDL_ThreadID()&&
      b->registry.current&&b->registry.current->kind==MARVEL_BOOT_MAIN&&b->registry.current->id==id&&
      marvel_stage01_native_boot_registry_owns_context(&b->registry,MARVEL_BOOT_MAIN,id);
 }
 default:return false;
 }
}
static bool multidash(void*u,MarvelProductMultiDashOwner*d){
 MarvelProductBootRenderRoot*r=u;MarvelProductMenuContext*m=r?r->menus[MARVEL_PRODUCT_MENU_MULTIDASH]:NULL;
 if(!root(r)||!m||m->prepared||!d||d!=r->render->dash||d->prepared||r->derived_visits||
    !marvel_product_global_services_step_current(r->app->globals,MARVEL_GLOBAL_CONTEXT_MANAGER_INIT)||
    !marvel_product_boot_render_registration_owns_targets(r->render,r->app->globals->context_targets)||
    !r->provider->overlays||!r->provider->overlays->context_initialized||!r->app->globals->context_audio_class||
    !r->overlays||!r->overlays->prepared||r->overlays->failed||r->overlays->globals!=r->app->globals||
    r->overlays->render!=r->render||r->overlays->dash!=d||m!=&r->overlays->row[3].menu||
    !marvel_product_native_overlay_boot_multidash(r->overlays,d))return false;
 if(!marvel_product_multidash_owns(d)||!marvel_product_menu_context_owns(m,true)||
    m->kind!=MARVEL_PRODUCT_MENU_MULTIDASH||m->globals!=r->app->globals||d->context!=m->context||d->tree!=m->tree||
    !marvel_product_boot_render_registration_owns_menu_shared(r->render,m->shared_receipt))return fail(r);
 ++r->derived_visits;return true;
}
bool marvel_product_boot_render_root_prepare(MarvelProductBootRenderRoot*r,MarvelStage01ProductApplicationOwner*a,
 MarvelProductBootRenderRegistration*render,MarvelProductNativeOuterFrame*outer_frame,MarvelOriginalBootCompositionRoot*composition,
 MarvelProductNativeOverlayBoot*overlays,MarvelProductMenuContext*main){
 MarvelProductMenuContext*popup=overlays?&overlays->row[MARVEL_BOOT_OVERLAY_POPUP].menu:NULL;
 MarvelProductMenuContext*dlc=overlays?&overlays->row[MARVEL_BOOT_OVERLAY_DLC].menu:NULL;
 MarvelProductMenuContext*dash=overlays?&overlays->row[3].menu:NULL;
 if(!r||r->prepared||!a||!a->constructor_complete||!a->source||!a->source->actual_global_provider||
    !render||render->prepared||!outer_frame||!composition||!popup||!dlc||!dash||!main||
    popup==dlc||popup==dash||popup==main||dlc==dash||dlc==main||dash==main||
    popup->prepared||dlc->prepared||dash->prepared||main->prepared||!overlays)return false;
 *r=(MarvelProductBootRenderRoot){.app=a,.provider=a->source->actual_global_provider,.render=render,.outer=outer_frame,
    .composition=composition,.menus={popup,dlc,dash,main},.overlays=overlays,.generation=a->generation,.prepared=true};
 r->ops=(MarvelProductBootRenderRegistrationOps){.ctx=r,.read_actual_settings_display=settings,.owns_actual_native_fullscreen=fullscreen,
    .owns_actual_outer_visit=outer,.owns_actual_source_effect_invocation=effect,.init_actual_multidash=multidash,
    .owns_actual_menu_context_ctor=menu_ctor,.composition=composition->ops};
 return root(r)||fail(r);
}
bool marvel_product_boot_render_root_menu_shared(void*u,uint64_t id,uint64_t*out){
 MarvelProductBootRenderRoot*r=u;
 if(!root(r)||!menu_ctor(r,id)||!marvel_product_boot_render_registration_menu_shared(r->render,id,out))return false;
 ++r->menu_ctor_visits;return true;
}
bool marvel_product_boot_render_root_owns_menu_shared(void*u,uint64_t id){
 MarvelProductBootRenderRoot*r=u;return root(r)&&marvel_product_boot_render_registration_owns_menu_shared(r->render,id);
}
