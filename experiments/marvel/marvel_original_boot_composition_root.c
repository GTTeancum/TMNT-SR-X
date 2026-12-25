#include "marvel_original_boot_composition_root.h"
#include "marvel_product_boot_overlays.h"
#include "marvel_product_source_singletons.h"
#include "marvel_product_debug_owner.h"
#include "render.h"
#include <math.h>
#include <string.h>
static bool fail(MarvelOriginalBootCompositionRoot*r){if(r)r->failed=true;return false;}
static bool root(const MarvelOriginalBootCompositionRoot*r){
    uint64_t manager=0;bool load=false,save=false;
    return r&&r->prepared&&!r->failed&&r->app&&r->app->prepared&&r->app->constructor_complete&&!r->app->failed&&
        r->app->source&&r->app->globals&&r->app->globals->constructed&&!r->app->globals->failed&&
        r->app->source->actual_global_provider==r->provider&&r->provider&&r->provider->render==r->render&&
        r->provider->globals==r->app->globals&&r->generation==r->app->generation&&r->process&&
        r->process->globals==r->app->globals&&r->process->boot==r->app->boot&&
        marvel_product_process_context_read(r->process,&manager,&load,&save)&&manager==r->manager&&load&&save&&
        r->app->source->owns_actual_application(r->app->source->ctx,r->generation);
}
static bool manager(void*u,const MarvelStage01NativeBootRuntime*b,const MarvelProductBootRenderer*renderer){
    MarvelOriginalBootCompositionRoot*r=u;
    return root(r)&&r->render->prepared&&!r->render->failed&&r->render->globals==r->app->globals&&
        r->render->boot==b&&b==r->app->boot&&renderer==&r->render->renderer&&
        renderer->boot==b&&renderer->services==r->app->globals&&renderer->generation==r->generation;
}
static bool ready(MarvelOriginalBootCompositionRoot*r){
    return root(r)&&r->app->boot&&r->app->boot->prepared&&manager(r,r->app->boot,&r->render->renderer)&&r->filter_bound&&r->source_filter_visits==1;
}
static bool current_row(const MarvelOriginalBootCompositionRoot*r,uint64_t id,const MarvelStage01NativeBootContextInfo**out){
    const MarvelStage01NativeBootRuntime*b=r->app->boot;
    const MarvelStage01NativeBootContextInfo*c=b->registry.current;
    if(!id||!c||c->id!=id||!c->registered||c->retired||c->kind==MARVEL_BOOT_MAIN)return false;
    if(!marvel_stage01_native_boot_registry_owns_context((void*)&b->registry,c->kind,id))return false;
    if(c->kind==MARVEL_BOOT_LOGO){
       if(c->actual_source_object!=&b->session.logo||!b->session.logo.live||b->session.logo.context!=id)return false;
    }else if(c->kind==MARVEL_BOOT_VIDEO){
       if(c->actual_source_object!=&b->session.opening||!b->session.opening.live||b->session.opening.context!=id)return false;
    }else return false;
    *out=c;return true;
}
static bool toggle(void*u,uint64_t id,bool enabled){
    MarvelOriginalBootCompositionRoot*r=u;const MarvelStage01NativeBootContextInfo*c=NULL;
    if(!ready(r)||!r->outer->worker_render||!r->render->renderer.worker_live||
       r->render->renderer.worker_thread!=SDL_ThreadID()||!current_row(r,id,&c))return false;
    /* Original Logo/Video source .Init performs display false AFTER base
     * Init; original Uninit calls base then true. Actual source registry
     * row is the still-retained source subtype, not a different context. */
    return enabled?c->loaded&&c->base_uninit==1:
        !c->loaded&&c->base_init==1&&!c->base_uninit;
}
static bool source_filter(void*u,unsigned mode){
    MarvelOriginalBootCompositionRoot*r=u;int filter=-1;
    /* Actual initial original Settings.ApplyFilter was already reached by
     * this process before StartInit. Supported fresh source filter0 only;
     * do not set an unimplemented CRT physical renderer to identity. */
    if(!root(r)||!r->process->initial_filter_applied||r->process->early_filter!=mode||
       !marvel_product_process_initial_filter_owns(r->process)||!r->provider->platform||
       !marvel_product_settings_display_filter(&r->provider->platform->settings,&filter)||mode!=0||filter!=0)return false;
    if(r->filter_adopting)return !r->early_filter_adopted&&!r->source_filter_visits&&
       !r->app->globals->step_live; /* adopt existing constructor state */
    if(r->source_filter_visits||!marvel_product_global_services_step_current(r->app->globals,MARVEL_GLOBAL_APPLY_DISPLAY_FILTER))return false;
    ++r->source_filter_visits;r->filter_bound=true;return true;

}
static bool outer(void*u,const MarvelProductBootRenderer*renderer,uint64_t visit){
    MarvelOriginalBootCompositionRoot*r=u;
    return ready(r)&&renderer==&r->render->renderer&&r->outer&&r->outer->prepared&&r->outer->app==r->app&&
        r->outer->render==r->render&&r->outer->outer_live&&r->outer->outer==visit&&
        renderer->outer_live&&renderer->outer_lock&&renderer->outer_visit==visit&&
        marvel_product_native_outer_owns_frame(r->outer,visit,r->outer->elapsed);
}
static bool ordinary(void*u,const MarvelStage01NativeBootRuntime*b,bool*noneditor,bool*custom){
    MarvelOriginalBootCompositionRoot*r=u;bool editor=true;
    if(!ready(r)||!noneditor||!custom||b!=r->app->boot||!r->provider->singletons||
       !r->provider->singletons->prepared||r->provider->singletons->failed||
       !r->provider->singletons->ops->read_actual_editor_mode(r->provider->singletons->ops->ctx,&editor)||editor||
       r->process->post_shader||r->process->post_data||r->process->display_shader||r->process->display_data||
       (!r->app->stage||r->app->stage->mounted))return false;
    /* Source ordinary ContextManager.HasCustomRenderPass false; original
     * Logo/Video/Main route uses normal logical source display target. */
    if(r->app->handed_off&&(!r->app->contexts||r->app->contexts->current.kind!=MARVEL_NY_NATIVE_MAIN_MENU))return false;
    *noneditor=true;*custom=false;return true;
}
static bool offset(void*u,const MarvelStage01NativeBootRuntime*b){
    MarvelOriginalBootCompositionRoot*r=u;if(!r||!r->render)return false;const MarvelProductBootRenderer*renderer=&r->render->renderer;
    if(!ready(r)||b!=r->app->boot||(!r->app->stage||r->app->stage->mounted)||!outer(r,renderer,renderer->outer_visit)||
       r->offset_visit>=renderer->outer_visit)return false;
    /* Original no Active Scene/current camera during these boot contexts;
     * Renderer.Offset = Vector2.Zero is still a reached source write.
     * Native absolute-coordinate overlay draw consumes this same neutral
     * source transform, which is stored and checked by subsequent leaves. */
    /* Original ContextManager ctor explicitly initializes
     * _delayHideSplash=10. Render decrements only after real current
     * Context.Render, before Renderer.Offset=Zero. Actual HidePlatformSplash
     * #20097 (0x4e81) is literal ret, no Game.exe override. */
    if(r->render->composition.current&&r->process->delay_hide_splash){
        if(renderer->cleared_context!=r->render->composition.context)return false;
        --r->process->delay_hide_splash;++r->splash_counter_visits;
        if(!r->process->delay_hide_splash)++r->splash_hide_visits;
    }
    r->source_renderer_offset[0]=r->source_renderer_offset[1]=0;
    r->offset_visit=renderer->outer_visit;return true;
}
static bool logical(MarvelOriginalBootCompositionRoot*r,uint64_t id){
    if(!ready(r)||(!r->app->stage||r->app->stage->mounted))return false;
    const MarvelProductBootRenderer*b=&r->render->renderer;
    bool open=false;const C3D_RenderTarget*target=NULL,*completed=NULL;
    return outer(r,b,b->outer_visit)&&r->render->composition.planned&&r->render->composition.context==id&&
       r->offset_visit==b->outer_visit&&r->source_renderer_offset[0]==0&&r->source_renderer_offset[1]==0&&
       tmnxRenderOriginalFrameState(&open,&target,&completed)&&open&&target==b->display;
}
static bool cont(void*u,uint64_t id){
    MarvelOriginalBootCompositionRoot*r=u;
    return logical(r,id)&&r->app->boot->manager.loading_state==2&&
        r->source->draw_actual_continue(r->source->ctx,r->app->boot,r->offset_visit);
}
static bool dash(void*u,uint64_t id){
    MarvelOriginalBootCompositionRoot*r=u;
    return logical(r,id)&&r->render->dash==r->provider->render->dash&&
        marvel_product_multidash_render_closed(r->render->dash);
}
bool marvel_original_boot_composition_root_owns_ui_render(void*u,uint64_t id){
    MarvelOriginalBootCompositionRoot*r=u;
    return logical(r,id)&&r->ui_visit!=r->offset_visit;
}
static bool ui(void*u,uint64_t id){
    MarvelOriginalBootCompositionRoot*r=u;
    if(!marvel_original_boot_composition_root_owns_ui_render(r,id)||!r->overlays||!r->overlays->prepared||r->overlays->failed||
       r->overlays->manager!=&r->app->boot->manager||r->overlays->globals!=r->provider||
       r->overlays->overlays!=r->provider->overlays)return false;
    /* Direct actual Max source RenderUI owner: Popup virtual, Cursor,
     * actual shouldRenderLoading branch, actual SaveHUD timer/presenter,
     * actual disconnected network SlowPingCount setter. No duplicate
     * simulated overlay state. */
    if(!marvel_product_boot_overlay_render_ui(r->overlays,id))return false;
    r->ui_visit=r->offset_visit;return true;
}
static bool debug(void*u,C3D_RenderTarget*t,uint64_t id,bool display){
    MarvelOriginalBootCompositionRoot*r=u;if(!r||!r->render)return false;const MarvelProductBootRenderer*b=&r->render->renderer;
    bool open=true;const C3D_RenderTarget*target=NULL,*completed=NULL;
    if(!ready(r)||display||t!=b->display||!outer(r,b,b->outer_visit)||
       r->render->composition.context!=id||r->ui_visit!=b->outer_visit||r->debug_visit==b->outer_visit||
       !tmnxRenderOriginalFrameState(&open,&target,&completed)||open||completed!=t||
       !r->provider->debug||!r->provider->overlays)return false;
    /* Actual source noneditor post-display order: debug level, save,
     * network, DLC, cheat. Native ordinary hidden branches only, no
     * fabricated draw into the logical target after source present. */
    for(unsigned i=0;i<3;i++)if(!marvel_product_debug_closed(r->provider->debug,i))return false;
    if(!r->overlays||r->overlays->overlays!=r->provider->overlays||!marvel_product_boot_overlay_render_dlc(r->overlays)||
       !marvel_product_debug_closed(r->provider->debug,3))return false;
    r->debug_visit=b->outer_visit;return true;
}
bool marvel_original_boot_composition_root_prepare(MarvelOriginalBootCompositionRoot*r,MarvelStage01ProductApplicationOwner*a,
    MarvelProductBootRenderRegistration*render,MarvelProductNativeOuterFrame*outer_frame,MarvelProductProcessCtor*process,
    MarvelProductBootOverlayRuntime*overlays,const MarvelOriginalBootCompositionRootSourceOps*source){
    uint64_t id=0;bool load=false,save=false;
    if(!r||r->prepared||!a||!a->constructor_complete||a->boot_prepared||!a->source||
       !a->source->actual_global_provider||!render||render->prepared||!outer_frame||!process||
       !marvel_product_process_context_read(process,&id,&load,&save)||!id||!load||!save||
       !overlays||!source||!source->draw_actual_continue)return false;
    *r=(MarvelOriginalBootCompositionRoot){.app=a,.render=render,.outer=outer_frame,.process=process,
       .provider=a->source->actual_global_provider,.overlays=overlays,.source=source,.generation=a->generation,.manager=id,.prepared=true};
    r->ops=(MarvelOriginalBootCompositionOps){.ctx=r,.owns_actual_manager=manager,.owns_actual_display_toggle=toggle,
       .owns_actual_filter_apply=source_filter,.owns_actual_outer_render=outer,.read_actual_noneditor_no_custom_render=ordinary,
       .restore_actual_renderer_offset=offset,.draw_original_continue=cont,.draw_original_multidash=dash,.draw_original_ui=ui,
       .draw_original_debug_tail=debug};
    return root(r)||fail(r);
}
bool marvel_original_boot_composition_root_adopt_initial_filter(MarvelOriginalBootCompositionRoot*r){
    if(!root(r)||r->filter_bound||r->filter_adopting||r->early_filter_adopted||!r->render->prepared||
       r->render->composition.ops.ctx!=r||r->app->globals->step_live)return false;
    r->filter_adopting=true;
    bool ok=marvel_original_boot_display_filter(&r->render->composition,r->process->early_filter);
    r->filter_adopting=false;r->early_filter_adopted=ok;
    return ok;

}
bool marvel_original_boot_composition_root_display_shader(void*u,uint64_t id,bool enable){
    MarvelOriginalBootCompositionRoot*r=u;return ready(r)&&marvel_original_boot_display_toggle(&r->render->composition,id,enable);
}
static bool effect_frame(MarvelOriginalBootCompositionRoot*r,const MarvelProductBootRenderer*b){
    bool open=false;const C3D_RenderTarget*t=NULL,*done=NULL;
    return ready(r)&&outer(r,b,b->outer_visit)&&b->in_frame&&
        tmnxRenderOriginalFrameState(&open,&t,&done)&&open&&(t==b->display||t==b->post);
}
bool marvel_original_boot_composition_root_owns_shader(void*u,const MarvelProductBootRenderer*b,const char*k,uint64_t id,
    const MarvelSourceShaderInvocation*inv,bool pixel){
    MarvelOriginalBootCompositionRoot*r=u;
    return effect_frame(r,b)&&r->effect_invocation==inv&&r->effect_key&&k&&!strcmp(r->effect_key,k)&&
       r->effect_identity==id&&r->effect_pixel==pixel&&r->effect_outer==b->outer_visit&&r->effect_operands&&
       r->effect_operand_ops&&r->effect_operand_ops->owns_apply(r->effect_operand_ops->ctx,&r->render->effects.effect,k,id,r->effect_operands,pixel);
}
bool marvel_original_boot_composition_root_effect(MarvelOriginalBootCompositionRoot*r,const char*k,uint64_t id,bool pixel,
    const MarvelOriginalEffectSourceOperands*data,const MarvelOriginalEffectSourceOperandOps*source,
    MarvelSourceShaderInvocation*inv,MarvelSourceShaderResult*out){
    if(!r||!effect_frame(r,&r->render->renderer)||r->effect_invocation||!k||!id||!data||!source||!inv||!out||
       !marvel_original_effect_bind_source_operands(&r->render->effects.effect,k,id,data,source,pixel,inv))return false;
    r->effect_invocation=inv;r->effect_operands=data;r->effect_operand_ops=source;r->effect_key=k;
    r->effect_identity=id;r->effect_outer=r->render->renderer.outer_visit;r->effect_pixel=pixel;
    bool ok=marvel_original_effect_run(&r->render->effects.effect,k,id,pixel,inv,out);
    r->effect_invocation=NULL;r->effect_operands=NULL;r->effect_operand_ops=NULL;r->effect_key=NULL;r->effect_identity=r->effect_outer=0;
    if(ok)++r->effect_visits;
    return ok||fail(r);
}
