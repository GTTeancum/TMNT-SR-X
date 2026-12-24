#include "marvel_level01_product_frame_owner.h"
#include <citro2d.h>
#include <math.h>
#include <string.h>
#ifdef TMNX_XBOX
#include "render.h"
#endif
static bool fail(MarvelLevel01ProductFrameOwner*o){if(o)o->failed=true;return false;}
static bool target(const C3D_RenderTarget*t)
{
#ifdef TMNX_XBOX
    return t&&t->frameBuf.colorBuf&&t->depth&&t->frameBuf.width==480&&t->frameBuf.height==270&&t->logicalW==480&&t->logicalH==270;
#else
    (void)t;return false;
#endif
}
static bool live(MarvelLevel01ProductFrameOwner*o)
{
    if(!o||!o->prepared||o->failed||!o->room||o->room->phase!=MARVEL_STAGE01_ROOM_PUBLISHED||o->room->failed||
       !o->room->scene||!o->room->camera||!o->room->scene->camera||!o->room->native_level||
       !o->draw||!o->draw->finished||o->draw->room!=o->room||!o->camera||o->camera->room!=o->room||
       !o->camera->factory_bound||o->camera->failed||!o->camera->camera.reset_complete||
       o->camera->camera.camera!=o->room->camera||o->camera->common!=o->draw->source_common||o->camera->registry!=o->draw->source_registry||
       !target(o->target))return false;
    MarvelCommonContext c;const MarvelStage01SourceRegistryRow*r=NULL;
    const MarvelCookedBootEngineSettings*e=&o->camera->common->common.settings.engine_typed;
    return !o->camera->common->class_only&&!o->camera->registry->class_proof&&
       marvel_stage01_product_common_read_context(o->camera->common,&c)&&c.active_scene==o->room->scene&&
       c.room_generation==o->room->room_generation&&c.scene_is3d&&
       marvel_stage01_source_registry_find_body(o->camera->registry,&o->room->camera->obj,&r)&&r&&
       r->member_id==o->room->camera_id&&r->source==o->room->plan->catalog->objects+o->room->plan->camera_source&&
       e->logical_resolution[0]==480.f&&e->logical_resolution[1]==270.f&&
       o->ops->owns_actual_renderer(o->ops->ctx,o->room,o->target,e);
}
static bool projection(MarvelLevel01ProductFrameOwner*o,MarvelLevel01ProductCameraFrame*out)
{
    if(!out||!live(o)||!o->ops->read_actual_camera_frame(o->ops->ctx,o->camera,o->room,out))return false;
    const Scene*s=o->room->scene;const StageCamera*c=s->camera;const SceneObject*n=&o->room->camera->obj;
    /* Actual source current projection can evolve, but must retain the
     * same real source Camera.Reset identity. First exact unit zoom path;
     * actual non-unit source zoom needs a separate native projection. */
    return out->actual_reset_generation&&out->actual_reset_generation==o->camera->camera.state.reset_generation&&
       out->width==480.f&&out->height==270.f&&out->zoom==1.f&&isfinite(out->x)&&isfinite(out->y)&&
       out->x==c->x&&out->y==c->y&&out->x==n->pos.x&&out->y==n->pos.y&&
       isfinite(out->shake_x)&&isfinite(out->shake_y)&&out->shake_x==s->shakeOffsetX&&out->shake_y==s->shakeOffsetY;
}
static bool same_projection(MarvelLevel01ProductCameraFrame a,MarvelLevel01ProductCameraFrame b)
{return a.x==b.x&&a.y==b.y&&a.width==b.width&&a.height==b.height&&a.zoom==b.zoom&&
    a.shake_x==b.shake_x&&a.shake_y==b.shake_y&&a.actual_reset_generation==b.actual_reset_generation;}
static bool visit(MarvelLevel01ProductFrameOwner*o,const GameRunProductLaunchView*l,const Scene*s)
{return live(o)&&o->drawing&&l&&l==o->launch&&s==o->room->scene&&o->frame&&
    o->ops->owns_actual_render_visit(o->ops->ctx,o->room,l,o->frame);}
static bool camera_frame(void*u,const GameRunProductLaunchView*l,const Scene*s,const C3D_RenderTarget*t,
    float x,float y,float cx,float cy,unsigned w,unsigned h,float zoom)
{
    MarvelLevel01ProductFrameOwner*o=u;MarvelLevel01ProductCameraFrame p={0};
    return visit(o,l,s)&&t==o->target&&projection(o,&p)&&same_projection(p,o->projection)&&
       w==480&&h==270&&zoom==p.zoom&&x==p.x&&y==p.y&&cx==p.x+240.f&&cy==p.y+135.f;
}
static bool collect(void*u,const GameRunProductLaunchView*l,const Scene*s,const void*actor,void*out,size_t cap,size_t*written)
{
    MarvelLevel01ProductFrameOwner*o=u;
    return visit(o,l,s)&&marvel_level01_collect_live_other_actor(o->draw,l,s,actor,out,cap,written);
}
static bool verify(void*u,const GameRunProductLaunchView*l,const Scene*s,const void*stage,const void*rows,size_t count)
{
    MarvelLevel01ProductFrameOwner*o=u;
    return visit(o,l,s)&&marvel_level01_verify_live_draw_actors(o->draw,l,s,stage,rows,count);
}
static bool fader(MarvelLevel01ProductFrameOwner*o,const Scene*s)
{
    MarvelLevel01ProductFaderFrame f={0};
    if(!o->ops->read_actual_fader(o->ops->ctx,o->camera,o->room,&f)||f.native_state>FADER_FADING_IN||
       f.native_state!=s->faderState||f.duration!=s->faderDuration||f.timer!=s->faderTimer||
       memcmp(f.source_rgba,s->faderColor,4)||!isfinite(f.intensity)||f.intensity<0||f.intensity>1||
       f.force_intensity_present||f.intensity!=sceneFaderIntensity(s))return false;
    if(f.native_state==FADER_FADED_IN||!f.source_rgba[3])return true;
    /* Actual original ColorFadeFX.CurrentColor: source alpha from
     * CurrentFadeIntensity * (A/255f) *255f, truncation, then source
     * Color.FromNonPremultiplied. Original approved source final HUD
     * pass is a full viewport rectangle using premultiplied blend. */
    unsigned a=(unsigned)(f.intensity*((float)f.source_rgba[3]/255.f)*255.f);
    uint8_t rgba[4]={(uint8_t)(f.source_rgba[0]*a/255u),(uint8_t)(f.source_rgba[1]*a/255u),(uint8_t)(f.source_rgba[2]*a/255u),(uint8_t)a};
    C2D_Prepare();C3D_DepthTest(false,GPU_ALWAYS,GPU_WRITE_ALL);
    C3D_AlphaBlend(GPU_BLEND_ADD,GPU_BLEND_ADD,GPU_ONE,GPU_ONE_MINUS_SRC_ALPHA,GPU_ONE,GPU_ONE_MINUS_SRC_ALPHA);
    return C2D_DrawRectSolid(0,0,1,480,270,C2D_Color32(rgba[0],rgba[1],rgba[2],rgba[3]));
}
static bool overlays(void*u,const GameRunProductLaunchView*l,Scene*s,float x,float y)
{
    MarvelLevel01ProductFrameOwner*o=u;
    return visit(o,l,s)&&x==o->projection.x-o->projection.shake_x&&y==o->projection.y-o->projection.shake_y&&
        o->ops->draw_original_hud_and_cinematics(o->ops->ctx,o->room,l,x,y,o->frame)&&fader(o,s);
}
bool marvel_level01_product_frame_prepare(MarvelLevel01ProductFrameOwner*o,MarvelStage01RoomOwner*r,MarvelStage01ProductCameraRuntime*c,
    MarvelLevel01LiveDrawBridge*d,C3D_RenderTarget*t,const MarvelLevel01ProductFrameOps*ops)
{
    if(!o||o->prepared||!r||!c||!d||!t||!ops||!ops->owns_actual_render_visit||!ops->owns_actual_renderer||
       !ops->read_actual_camera_frame||!ops->draw_original_hud_and_cinematics||!ops->read_actual_fader)return false;
    *o=(MarvelLevel01ProductFrameOwner){.room=r,.camera=c,.draw=d,.target=t,.ops=ops,.prepared=true};
    return live(o)||fail(o);
}
bool marvel_level01_product_frame_render(MarvelLevel01ProductFrameOwner*o,const GameRunProductLaunchView*l,uint64_t frame)
{
#if defined(TMNX_XBOX) && defined(TMNX_MARVEL_COMPLETED_SOURCE_TARGET)
    if(!live(o)||o->drawing||!l||!frame||frame<=o->last_completed||
       !o->ops->owns_actual_render_visit(o->ops->ctx,o->room,l,frame)||!projection(o,&o->projection))return fail(o);
    o->drawing=true;o->launch=l;o->frame=frame;
    GameRunProductOriginalDrawFrame f={.ctx=o,.viewX=o->projection.x,.viewY=o->projection.y,
       .centerX=o->projection.x+240.f,.centerY=o->projection.y+135.f,.source_width=480,.source_height=270,.source_zoom=1.f,
       .verify_original_camera_frame=camera_frame,.collect_original_other_actor=collect,.verify_original_draw_actors=verify,.draw_original_overlays=overlays};
    bool ok=gameProductDrawOriginalStageFrame(o->target,l,o->room->native_level,o->room->scene,&f)&&
       visit(o,l,o->room->scene)&&tmnxRenderPresentCompletedOriginalTarget(o->target);
    o->drawing=false;o->launch=NULL;o->frame=0;if(ok)o->last_completed=frame;
    return ok||fail(o);
#else
    (void)o;(void)l;(void)frame;return false;
#endif
}
