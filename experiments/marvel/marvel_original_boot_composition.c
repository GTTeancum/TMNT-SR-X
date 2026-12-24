#include "marvel_original_boot_composition.h"
#include "render.h"
#include "scene.h"
#include <math.h>
static bool fail(MarvelOriginalBootComposition*o){if(o)o->failed=true;return false;}
static bool live(MarvelOriginalBootComposition*o)
{return o&&o->prepared&&!o->failed&&o->boot&&o->renderer&&o->renderer->boot==o->boot&&
    o->effects&&o->ops.owns_actual_manager(o->ops.ctx,o->boot,o->renderer);}
bool marvel_original_boot_composition_prepare(MarvelOriginalBootComposition*o,MarvelStage01NativeBootRuntime*b,MarvelProductBootRenderer*r,
    MarvelOriginalEffectOwner*effects,MarvelOriginalBootCompositionOps ops)
{
    if(!o||o->prepared||!b||!r||!effects||!ops.owns_actual_manager||!ops.owns_actual_display_toggle||!ops.owns_actual_filter_apply||
       !ops.owns_actual_outer_render||!ops.read_actual_noneditor_no_custom_render||!ops.restore_actual_renderer_offset||
       !ops.draw_original_continue||!ops.draw_original_multidash||!ops.draw_original_ui||!ops.draw_original_debug_tail)return false;
    *o=(MarvelOriginalBootComposition){.boot=b,.renderer=r,.effects=effects,.ops=ops,.prepared=true};
    /* Original ContextManager constructor DisplayShaderEnabled=true,
     * CLR null PostShader/DisplayShader/Data independent of mode setting. */
    SDL_AtomicSet(&o->display_enabled,1);return live(o)||fail(o);
}
bool marvel_original_boot_display_toggle(void*u,uint64_t id,bool enabled)
{
    MarvelOriginalBootComposition*o=u;
    if(!live(o)||!id||!o->ops.owns_actual_display_toggle(o->ops.ctx,id,enabled))return false;
    /* Actual original LogoScreen/VideoContext Init(false), Uninit(true).
     * Source owner callback must prove that exact current lifecycle. */
    SDL_AtomicSet(&o->display_enabled,enabled);return true;
}
bool marvel_original_boot_display_filter(MarvelOriginalBootComposition*o,unsigned mode)
{
    if(!live(o)||!o->ops.owns_actual_filter_apply(o->ops.ctx,mode))return false;
    if(mode==1||mode==2){
        const MarvelOriginalEffectEntry*x=o->effects->entries+8;
        if(!marvel_original_effect_owns(o->effects,"Shaders\\CRTFilterEffect",x->identity))return false;
        o->crt=x->identity; /* mode1 Warp false, mode2 Warp true */
    }else{o->crt=0;}
    o->display_filter=mode;o->filter_applied=true;return true;
}
bool marvel_original_boot_read_render_plan(void*u,uint64_t*id,bool*current,bool*post,bool*display)
{
    MarvelOriginalBootComposition*o=u;bool noneditor=false,custom=true;
    if(!id||!current||!post||!display||!live(o)||o->planned||!o->renderer->outer_live||
       !o->ops.owns_actual_outer_render(o->ops.ctx,o->renderer,o->renderer->outer_visit)||
       !o->ops.read_actual_noneditor_no_custom_render(o->ops.ctx,o->boot,&noneditor,&custom)||!noneditor||custom)return fail(o);
    MarvelStage01NativeBootFadeSnapshot f;
    if(!marvel_stage01_native_boot_runtime_read_fade(o->boot,&f)||f.state>FADER_FADING_IN)return fail(o);
    const MarvelStage01NativeBootContextInfo*c=o->boot->registry.current;
    *id=c?c->id:0;
    /* Original Render has no PostShader setter callers in Game.exe or
     * ParisEngine.dll; ordinary initial source branch CLR null. Current
     * context render iff no source loading thread, current != null and
     * source FadeState != FadedOut. Native fade enum maps explicitly. */
    *post=false;*display=o->crt&&SDL_AtomicGet(&o->display_enabled);
    *current=!o->boot->manager.worker&&c&&f.state!=FADER_FADED_OUT;
    if(*current&&(!c->loaded||c->retired||!c->registered||c->id!=o->boot->manager.current||
       !marvel_stage01_native_boot_registry_owns_loaded(&o->boot->registry,c->kind,c->id,c->ticket)))return fail(o);
    o->context=*id;o->current=*current;o->outer=o->renderer->outer_visit;o->planned=true;o->composed=false;o->plans++;return true;
}
bool marvel_original_boot_compose_post_shader(void*u,C3D_RenderTarget*post,C3D_RenderTarget*display,uint64_t id)
{(void)u;(void)post;(void)display;(void)id;return false; /* ordinary exact source null PostShader */}
static bool frame(MarvelOriginalBootComposition*o,C3D_RenderTarget*t,uint64_t id,bool open)
{
    bool a;const C3D_RenderTarget*current,*completed;
    return live(o)&&o->planned&&o->context==id&&o->renderer->outer_live&&o->renderer->outer_visit==o->outer&&
       t==o->renderer->display&&t&&t->logicalW==480&&t->logicalH==270&&
       tmnxRenderOriginalFrameState(&a,&current,&completed)&&a==open&&(open?current==t:completed==t)&&
       o->ops.owns_actual_outer_render(o->ops.ctx,o->renderer,o->outer);
}
bool marvel_original_boot_owns_identity_copy(void*u,uint64_t id)
{
    MarvelOriginalBootComposition*o=u;
    return o&&o->composed&&frame(o,o->renderer->display,id,false)&&(!o->crt||!SDL_AtomicGet(&o->display_enabled));
}
bool marvel_original_boot_finish_composition(void*u,C3D_RenderTarget*t,uint64_t id,bool post)
{
    MarvelOriginalBootComposition*o=u;
    if(!frame(o,t,id,true)||post||o->composed||!o->ops.restore_actual_renderer_offset(o->ops.ctx,o->boot))return fail(o);
    /* RenderOverDrapes original Context inherited literal ret for all
     * actual Logo/Video/Main native contexts. Source Continue branch
     * only loadingState2, before RenderBehindFade/ColorFadeFX/UI. */
    if(o->boot->manager.loading_state==2&&!o->ops.draw_original_continue(o->ops.ctx,id))return fail(o);
    if(!o->ops.draw_original_multidash(o->ops.ctx,id))return fail(o);
    MarvelStage01NativeBootFadeSnapshot f;
    if(!marvel_stage01_native_boot_runtime_read_fade(o->boot,&f)||f.state>FADER_FADING_IN||!isfinite(f.intensity)||f.intensity<0||f.intensity>1)return fail(o);
    if(f.state!=FADER_FADED_IN&&f.rgba[3]){
        unsigned a=(unsigned)(f.intensity*((float)f.rgba[3]/255.f)*255.f);
        uint32_t color=C2D_Color32((uint8_t)(f.rgba[0]*a/255),(uint8_t)(f.rgba[1]*a/255),(uint8_t)(f.rgba[2]*a/255),(uint8_t)a);
        C2D_Prepare();C3D_DepthTest(false,GPU_ALWAYS,GPU_WRITE_ALL);
        C3D_AlphaBlend(GPU_BLEND_ADD,GPU_BLEND_ADD,GPU_ONE,GPU_ONE_MINUS_SRC_ALPHA,GPU_ONE,GPU_ONE_MINUS_SRC_ALPHA);
        if(!C2D_DrawRectSolid(0,0,1,480,270,color))return fail(o);
    }
    o->fade_passes++;
    if(!o->ops.draw_original_ui(o->ops.ctx,id))return fail(o);
    o->ui_passes++;o->composed=true;return true;
}
bool marvel_original_boot_finish_display_debug(void*u,C3D_RenderTarget*t,uint64_t id,bool display)
{
    MarvelOriginalBootComposition*o=u;
    if(!frame(o,t,id,false)||!o->composed||display!=(o->crt&&SDL_AtomicGet(&o->display_enabled)))return fail(o);
    /* Original display shader drawn to actual physical source viewport,
     * not a 480x270 approximation. Until native physical CRT compositor
     * is wired, preserve selected mode and fail rather than identity copy. */
    if(display)return fail(o);
    if(!o->ops.draw_original_debug_tail(o->ops.ctx,t,id,false))return fail(o);
    o->debug_passes++;o->planned=false;return true;
}
