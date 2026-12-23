#include "marvel_stage01_native_camera_effects.h"
#include <math.h>
#include <limits.h>
#include <string.h>

static bool fail(MarvelStage01NativeCameraEffects *e)
{if(e)e->failed=true;return false;}
static bool member(const MarvelStage01NativeCameraEffects *e)
{
    SceneObject *o=NULL;
    return e&&!e->failed&&e->scene&&e->camera&&e->scene_id&&e->camera_id&&e->scene->camera&&
        e->ids&&e->ids->scene==e->scene&&marvel_scene_identity_resolve(e->ids,e->camera_id,&o)&&
        o==&e->camera->obj&&o->kind==OBJ_CAMERA;
}
static bool selected(MarvelStage01NativeCameraEffects *e,bool *scene,bool *camera)
{
    MarvelStage01Id s=0,c=0;
    if(!member(e)||!e->bound||!e->reset||!e->active_scene_camera(e->ctx,&s,&c)||
        (c&&(!s||s!=e->scene_id||c!=e->camera_id))||(s&&s!=e->scene_id))return fail(e);
    *scene=s!=0;*camera=c!=0;return true;
}
static void clear_shake(Scene *s)
{s->shakeTimer=0.f;s->shakeOffsetX=s->shakeOffsetY=0.f;}
static bool post_tick(void *ctx,CameraObject *cam,Scene *s,float dt)
{
    MarvelStage01NativeCameraEffects *e=ctx;
    bool active,selected_camera,disabled;
    float ratio;
    if(!selected(e,&active,&selected_camera)||!active||!selected_camera||
        e->camera!=cam||e->scene!=s||!isfinite(dt)||dt<0.f||
        !e->read_speed_ratio(e->ctx,e->scene_id,&ratio)||!isfinite(ratio)||ratio<=0.f)
        return fail(e);
    /* Original GameCamera2d.PostTick #12941 unscales by Scene.SpeedRatio,
     * visits base GameObject2d.Tick, shake, HUD, and actual camera Fader. */
    dt/=ratio;
    if(!isfinite(dt)||!e->visit_base_tick(e->ctx,e->camera_id,dt)||
        !e->read_disable_shake(e->ctx,e->camera_id,&disabled))return fail(e);
    s->disableCameraShake=disabled;
    if(s->shakeTimer<=0.f||disabled)clear_shake(s);
    else {
        s->shakeTimer-=dt;
        if(s->shakeTimer>0.f) {
            s->shakeX-=s->shakePerTickX*dt;s->shakeY-=s->shakePerTickY*dt;
            const float x=s->shakeX,y=s->shakeY;
            if(!isfinite(x)||!isfinite(y)||fabsf(x)>=(float)(INT_MAX/4)||fabsf(y)>=(float)(INT_MAX/4))return fail(e);
            /* Source #12951 Rectangle ctor truncates each field separately;
             * ParisMath.GetRandom(Rectangle) #12424 visits X then Y, inclusive. */
            const int32_t rx=(int32_t)-x,ry=(int32_t)-y,rw=(int32_t)(2.f*x),rh=(int32_t)(2.f*y);
            int32_t px,py;
            if(!e->random_inclusive(e->ctx,rx,rx+rw,&px)||!e->random_inclusive(e->ctx,ry,ry+rh,&py))return fail(e);
            s->shakeOffsetX=(float)px;s->shakeOffsetY=(float)py;
        } else clear_shake(s); /* source clears now, not following frame */
    }
    if(!e->visit_camera_hud_tick(e->ctx,e->camera_id,dt))return fail(e);
    sceneFaderTick(s,dt);
    return true;
}
bool marvel_stage01_native_camera_effects_arm(MarvelStage01NativeCameraEffects *e)
{
    if(!member(e)||e->bound||e->reset||!e->active_scene_camera||!e->read_speed_ratio||
        !e->read_disable_shake||!e->read_start_faded_out||!e->clear_start_faded_out||
        !e->visit_base_tick||!e->visit_camera_hud_tick||!e->random_inclusive||
        e->camera->productEffectsTick||e->camera->productEffectsFailed)return false;
    e->camera->productEffectsTick=post_tick;e->camera->productEffectsContext=e;
    e->bound=true;return true;
}
bool marvel_stage01_native_camera_effects_reset(MarvelStage01NativeCameraEffects *e)
{
    bool faded;
    if(!member(e)||!e->bound||!e->read_start_faded_out(e->ctx,e->camera_id,&faded))return fail(e);
    Scene *s=e->scene;
    s->shakeX=s->shakeY=s->shakePerTickX=s->shakePerTickY=0.f;clear_shake(s);
    const uint8_t black[4]={0,0,0,255};
    if(faded)sceneFaderStart(s,0.f,black);
    else {
        s->faderState=FADER_FADED_IN;s->faderDuration=s->faderTimer=0.f;
        memcpy(s->faderColor,black,4);
    }
    if(!e->clear_start_faded_out(e->ctx,e->camera_id))return fail(e);
    e->reset=true;return true;
}
bool marvel_stage01_native_camera_effects_ready(const MarvelStage01NativeCameraEffects *e)
{return member(e)&&e->bound&&e->reset&&e->camera->productEffectsTick==post_tick&&
    e->camera->productEffectsContext==e&&!e->camera->productEffectsFailed;}
bool marvel_stage01_native_camera_effects_view(MarvelStage01NativeCameraEffects *e,bool *scene,bool *camera,bool *shaking,bool *fading)
{
    if(!scene||!camera||!shaking||!fading||!selected(e,scene,camera))return fail(e);
    *shaking=*camera&&e->scene->shakeTimer>0.f;
    *fading=*camera&&(e->scene->faderState==FADER_FADING_OUT||e->scene->faderState==FADER_FADING_IN);
    return true;
}
bool marvel_stage01_native_camera_effects_shake(MarvelStage01NativeCameraEffects *e,const float v[2],float seconds)
{
    bool scene,camera,disabled;
    if(!v||!isfinite(v[0])||!isfinite(v[1])||!isfinite(seconds)||
        !selected(e,&scene,&camera)||!scene||!camera||
        !e->read_disable_shake(e->ctx,e->camera_id,&disabled))return fail(e);
    e->scene->disableCameraShake=disabled;
    sceneCameraShake(e->scene,v[0],v[1],seconds); /* original #12950 fields */
    return true;
}
bool marvel_stage01_native_camera_effects_fade(MarvelStage01NativeCameraEffects *e,bool start,float seconds,const uint8_t rgba[4])
{
    bool scene,camera;
    if(!rgba||!isfinite(seconds)||!selected(e,&scene,&camera)||!scene||!camera)return fail(e);
    if(start)sceneFaderStart(e->scene,seconds,rgba);else sceneFaderStop(e->scene,seconds,rgba);
    return true;
}
