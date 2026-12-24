#include "marvel_level01_class_renderer_lease.h"
#include <citro2d.h>
static bool target_live(const C3D_RenderTarget*t)
{
#ifdef TMNX_XBOX
    return t&&t->frameBuf.colorBuf&&t->depth&&t->frameBuf.width==480&&t->frameBuf.height==270&&t->logicalW==480&&t->logicalH==270;
#else
    (void)t;return false;
#endif
}
bool marvel_level01_class_renderer_prepare(MarvelLevel01ClassRendererLease*l,const MarvelStage01ClassLocalScope*s)
{
    if(!l||l->initialized||l->target||!s||!s->prepared||!s->common||!s->proof||!s->proof->prepared||
       !s->proof->room.scene||!s->common->source_generation)return false;
    const MarvelCookedBootEngineSettings*e=&s->common->common.settings.engine_typed;
    if(e->logical_resolution[0]!=480.f||e->logical_resolution[1]!=270.f)return false;
    C3D_RenderTarget*t=C3D_RenderTargetCreate(480,270,GPU_RB_RGBA8,0);
    if(!target_live(t)){if(t)C3D_RenderTargetDelete(t);return false;}
    if(!C3D_FrameBegin(C3D_FRAME_SYNCDRAW)){C3D_RenderTargetDelete(t);return false;}
    /* actual native offscreen allocation and draw readiness, never the
     * source Camera Fader/normal composed world or scanout. */
    C2D_TargetClear(t,C2D_Color32(0,0,0,255));C3D_FrameEnd(0);
#ifdef TMNX_XBOX
    const uint32_t*p=t->frameBuf.colorBuf;uint32_t c=C2D_Color32(0,0,0,255);
    if(p[0]!=c||p[480u*270u-1]!=c){C3D_RenderTargetDelete(t);return false;}
#endif
    *l=(MarvelLevel01ClassRendererLease){s,e,t,s->common->source_generation,true};return true;
}
bool marvel_level01_class_renderer_owns(void*u,const Scene*scene,const MarvelCookedBootEngineSettings*e)
{
    const MarvelLevel01ClassRendererLease*l=u;
    return l&&l->initialized&&l->scope&&l->scope->common&&l->scope->proof&&l->scope->proof->room.scene==scene&&
      e&&e==l->engine&&e==&l->scope->common->common.settings.engine_typed&&
      l->source_generation==l->scope->common->source_generation&&e->logical_resolution[0]==480.f&&e->logical_resolution[1]==270.f&&
      marvel_stage01_product_common_class_scene_live(l->scope->common)&&target_live(l->target);
}
