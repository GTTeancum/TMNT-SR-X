#include "marvel_level01_actual_camera_frame.h"
#include "marvel_stage01_class_camera.h"
#include <citro2d.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#if defined(TMNX_XBOX) && defined(TMNX_MARVEL_SOURCE_VIEWPORT)
#include "render.h"
#endif
#if defined(TMNX_XBOX) && defined(TMNX_MARVEL_SOURCE_VIEWPORT) && defined(TMNX_MARVEL_COMPLETED_SOURCE_TARGET)
static bool pixels(C3D_RenderTarget*t,uint32_t reference,uint32_t*sum,uint32_t*changed)
{
    const uint32_t*p=NULL;unsigned w=0,h=0;
    if(!tmnxRenderCompletedOriginalTargetPixels(t,&p,&w,&h)||w!=480||h!=270)return false;
    uint32_t x=2166136261u,n=0;
    for(size_t i=0;i<(size_t)w*h;i++){uint32_t color=p[i];n+=color!=reference;
      for(unsigned k=0;k<4;k++){x^=(color>>(8*k))&255u;x*=16777619u;}}
    *sum=x;*changed=n;return true;
}
static bool world(Stage*view,C3D_RenderTarget*t,float x,float y,const StageActor*rows,size_t n,uint32_t*sum,uint32_t*changed)
{
    if(n>INT32_MAX||!C3D_FrameBegin(C3D_FRAME_SYNCDRAW))return false;
    gfxSet3D(false);stageSetStereo(0);
    const uint8_t*b=view->hdr->bgColor;uint32_t bg=C2D_Color32(b[0],b[1],b[2],b[3]);
    C2D_TargetClear(t,bg);C2D_SceneBegin(t);
    bool ok=stageDrawOriginalViewport(view,x,y,480,270,rows,(int)n);C3D_FrameEnd(0);
    return ok&&pixels(t,bg,sum,changed);
}
#endif
bool marvel_level01_actual_camera_frame(MarvelLevel01ActualCameraFrame*r,Stage*view,const MarvelLevel01ClassRendererLease*l,
    const Scene*scene,const StageActor*rows,size_t n,const SceneObject*hero,bool present_raw)
{
#if defined(TMNX_XBOX) && defined(TMNX_MARVEL_SOURCE_VIEWPORT) && defined(TMNX_MARVEL_COMPLETED_SOURCE_TARGET)
    const MarvelStage01ClassLocalScope*s=l?l->scope:NULL;MarvelStage01ClassCameraState state={0};
    if(!r||r->source_camera||!view||!view->hdr||!l||!s||!s->proof||!scene||!scene->camera||!s->proof->room.camera||
       !s->camera_runtime||!s->owns_camera_runtime||!s->owns_camera_runtime(s->camera_runtime,s)||
       s->proof->room.scene!=scene||s->camera!=scene->camera||s->proof->plan.camera_source!=15||
       !marvel_level01_class_renderer_owns((void*)l,scene,l->engine)||
       !marvel_stage01_class_camera_read(s->camera_runtime,s->proof->room.camera,&state)||
       state.width!=480.f||state.height!=270.f||state.zoom!=1.f||state.movement_taken_over||
       (n&&!rows)||scene->started||scene->cameraInCutscene||scene->faderState!=FADER_FADED_OUT||sceneFaderIntensity(scene)!=1.f||
       memcmp(scene->faderColor,(uint8_t[]){0,0,0,255},4))return false;
    const StageCamera*c=scene->camera;const SceneObject*camera=&s->proof->room.camera->obj;
    if(!isfinite(c->x)||!isfinite(c->y)||camera->pos.x!=c->x||camera->pos.y!=c->y)return false;
    r->source_camera=true;r->x=c->x;r->y=c->y;r->width=state.width;r->height=state.height;r->zoom=state.zoom;
    uint32_t unused=0;
    if(!world(view,l->target,r->x,r->y,NULL,0,&r->static_checksum,&unused))return false;
    if(hero){
        StageActor*filtered=malloc(n*sizeof *filtered);if(!filtered&&n)return false;size_t count=0;
        for(size_t i=0;i<n;i++)if(rows[i].marvelActualObject!=hero)filtered[count++]=rows[i];
        bool ok=world(view,l->target,r->x,r->y,filtered,count,&r->without_hero_checksum,&unused);free(filtered);
        if(!ok)return false;r->hero_compared=true;
    }
    if(!world(view,l->target,r->x,r->y,rows,n,&r->raw_checksum,&r->raw_nonbackground)||!r->raw_nonbackground)return false;
    r->raw_changed=r->raw_checksum!=r->static_checksum;r->hero_pixels_changed=r->hero_compared&&r->raw_checksum!=r->without_hero_checksum;
    if(present_raw){if(!tmnxRenderPresentCompletedOriginalTarget(l->target))return false;r->raw_presented=true;}
    /* Original GameCamera2d.RenderHUD finishes with actual ColorFadeFX
     * filling the logical viewport. Current source actual FADER_FADED_OUT
     * is black; submit genuine native rectangle after raw world. This is
     * scoped Fader proof, not a claim of omitted HUD content. */
    if(!C3D_FrameBegin(C3D_FRAME_SYNCDRAW))return false;
    C2D_SceneBegin(l->target);C2D_Prepare();C3D_DepthTest(false,GPU_ALWAYS,GPU_WRITE_ALL);
    const uint8_t*f=scene->faderColor;
    int alpha=(int)(sceneFaderIntensity(scene)*(f[3]/255.f)*255.f);
    bool painted=C2D_DrawRectSolid(0,0,1,480,270,C2D_Color32(f[0],f[1],f[2],(uint8_t)alpha));
    C3D_FrameEnd(0);
    if(!painted||!pixels(l->target,C2D_Color32(0,0,0,255),&r->final_checksum,&r->final_nonblack)||
       r->final_nonblack||scene->faderState!=FADER_FADED_OUT||sceneFaderIntensity(scene)!=1.f||
       c->x!=r->x||c->y!=r->y)return false;
    r->black_fader_composited=true;return true;
#else
    (void)r;(void)view;(void)l;(void)scene;(void)rows;(void)n;(void)hero;(void)present_raw;
    return false; /* native opt-in renderer/viewport patches required */
#endif
}
