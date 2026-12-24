#include "marvel_stage01_class_camera_targets.h"
#include <math.h>
#include <limits.h>
#include <string.h>
static bool finite3(Vec3 p){return isfinite(p.x)&&isfinite(p.y)&&isfinite(p.z);}
static bool scope(const MarvelStage01ClassCameraTargets*t,MarvelClassCameraState*out)
{
    const MarvelStage01ClassLocalScope*q=t?t->scope:NULL;
    const MarvelStage01RoomOwner*r=q&&q->proof?&q->proof->room:NULL;
    SceneObject*camera=NULL;const MarvelStage01SourceRegistryRow*row=NULL;
    if(!q||!r||!t->prepared||t->failed||!t->source||!t->source->read_actual_camera||
       !q->init_active||!q->reset_active||!marvel_stage01_product_common_class_scene_live(q->common)||
       !marvel_stage01_source_registry_active_scene(&q->registry,r->scene)||
       r->room_generation!=t->room_generation||r->camera!=t->camera||r->camera_id!=t->camera_id||
       !marvel_scene_identity_resolve(&r->identities,t->camera_id,&camera)||camera!=&t->camera->obj||
       !marvel_stage01_source_registry_find_body(&q->registry,camera,&row)||!row||row->member_id!=t->camera_id||
       !row->source||row->source->type!=MARVEL_COOKED_STAGE_BEATEMUP_CAMERA||
       !cameraObjectProductResetReady(t->camera,r->scene)||!camera->initialized||camera->disposed||
       !r->scene->camera||!finite3(camera->pos)||
       camera->pos.x!=r->scene->camera->x||camera->pos.y!=r->scene->camera->y||
       !t->source->read_actual_camera(t->source->ctx,q,t->camera,out)||
       !out->actual_reset_generation||out->actual_reset_generation!=t->reset_generation||
       !finite3(out->forced_spawn_position)||!isfinite(out->width)||!isfinite(out->height)||
       !isfinite(out->zoom)||out->width<=0||out->height<=0||out->zoom<=0||
       out->movement_taken_over!=r->scene->camera->takenOver)return false;
    return true;
}
static bool target(const MarvelStage01ClassCameraTargets*t,const MarvelClassCameraTarget*target)
{
    const MarvelStage01RoomOwner*r=&t->scope->proof->room;
    MarvelStage01DetachedBody*b=target->body,*actual=NULL;SceneObject*o=NULL;uint64_t life;
    const MarvelStage01SourceRegistryRow*row=NULL;
    return b&&target->allocation==b->allocation_generation&&
        marvel_stage01_native_materialized_body(b->owner,&b->player,&actual)&&actual==b&&
        b->player.c.scene==r->scene&&!b->player.c.obj.disposed&&
        marvel_scene_identity_resolve(&r->identities,target->member,&o)&&o==&b->player.c.obj&&
        sceneNativeMembershipRead(r->scene->nativeMembership,r->scene,o,&life)&&life==target->incarnation&&
        marvel_stage01_source_registry_find_body(&t->scope->registry,o,&row)&&row&&row->external&&row->member_id==target->member;
}
static bool fail(MarvelStage01ClassCameraTargets*t){if(t)t->failed=true;return false;}
bool marvel_class_camera_target_state_read(void*u,const MarvelStage01ClassLocalScope*q,
    const CameraObject*a,MarvelClassCameraState*out)
{
    MarvelStage01ClassCamera*c=u;MarvelStage01ClassCameraState state;
    if(!c||q!=c->scope||!out||!marvel_stage01_class_camera_read(c,a,&state))return false;
    *out=(MarvelClassCameraState){.forced_spawn_position=state.forced_spawn_position,
      .width=state.width,.height=state.height,.zoom=state.zoom,
      .disable_auto_force_reset=state.disable_auto_force_reset,.movement_taken_over=state.movement_taken_over,
      .actual_reset_generation=state.reset_generation};
    return true;
}
bool marvel_class_camera_targets_prepare(MarvelStage01ClassCameraTargets*t,MarvelStage01ClassLocalScope*q,
    const MarvelClassCameraTargetOps*ops,MarvelClassCameraTarget*rows,size_t cap)
{
    if(!t||t->prepared||!q||!q->proof||!q->common||!ops||!ops->read_actual_camera||!rows||!cap||
       !q->proof->room.camera||!q->proof->room.camera_id)return false;
    MarvelStage01RoomOwner*r=&q->proof->room;MarvelClassCameraState state;
    if(!cameraObjectProductResetReady(r->camera,r->scene)||
       !ops->read_actual_camera(ops->ctx,q,r->camera,&state)||!state.actual_reset_generation)return false;
    *t=(MarvelStage01ClassCameraTargets){.scope=q,.source=ops,.camera=r->camera,.camera_id=r->camera_id,
        .reset_generation=state.actual_reset_generation,.room_generation=r->room_generation,.targets=rows,
        .capacity=cap,.prepared=true};
    t->hero=(MarvelClassHeroActualCameraOps){t,marvel_class_camera_add_target,marvel_class_camera_visible_rect};
    return scope(t,&state)||fail(t);
}
static bool force_update(MarvelStage01ClassCameraTargets*t,MarvelClassCameraState*state)
{
    StageCamera*c=t->scope->proof->room.scene->camera;
    c->forceReset=true;++t->force_update_visits;
    /* Original BeatEmUpCamera.UpdatePosition: actual movement taken over
     * branch only sets ForceReset false, no path or camera change. */
    if(state->movement_taken_over)c->forceReset=false;
    else if(!t->source->update_original_position||
      !t->source->update_original_position(t->source->ctx,t->scope,t->camera,0.f))return false;
    return scope(t,state);
}
bool marvel_class_camera_add_target(void*u,const MarvelStage01ClassLocalScope*q,MarvelStage01DetachedBody*b)
{
    MarvelStage01ClassCameraTargets*t=u;MarvelClassCameraState state;
    if(!t||q!=t->scope||!scope(t,&state))return false;
    if(!b)return true; /* actual null no-op */
    ++t->add_visits;
    for(size_t i=0;i<t->count;++i){
        if(!target(t,t->targets+i))return fail(t);
        if(t->targets[i].body==b)return true; /* original List.Contains */
    }
    const MarvelStage01SourceRegistryRow*row=NULL;uint64_t inc;
    if(t->count>=t->capacity||!marvel_stage01_source_registry_find_body(&q->registry,&b->player.c.obj,&row)||
       !row||!row->member_id||!sceneNativeMembershipRead(q->proof->room.scene->nativeMembership,
          q->proof->room.scene,&b->player.c.obj,&inc))return fail(t);
    MarvelClassCameraTarget add={b,row->member_id,b->allocation_generation,inc};
    if(!target(t,&add))return fail(t);
    t->targets[t->count++]=add;
    /* Actual base GameCamera2d.ForceResetOnSingleTarget returns true,
     * BeatEmUpCamera does not override. Scene2d.ForcedSpawnPos from
     * original current scope, never inferred from the Player0Spawn marker. */
    if(t->count==1&&(state.forced_spawn_position.x||state.forced_spawn_position.y||state.forced_spawn_position.z)&&
       !force_update(t,&state))return fail(t);
    if(t->count==1){
        const float w=q->common->common.settings.engine_typed.logical_resolution[0],h=q->common->common.settings.engine_typed.logical_resolution[1];
        Vec3 p=b->player.c.obj.pos,c=t->camera->obj.pos;
        if(!finite3(p)||!finite3(c)||!isfinite(w)||!isfinite(h)||w<=0||h<=0)return fail(t);
        if((fabsf(p.x-c.x)>w||fabsf(p.y-c.y)>h)&&!state.disable_auto_force_reset&&!force_update(t,&state))return fail(t);
    }
    return true;
}
bool marvel_class_camera_remove_target(MarvelStage01ClassCameraTargets*t,MarvelStage01DetachedBody*b)
{
    MarvelClassCameraState state;
    if(!scope(t,&state))return false;
    if(!b)return true;
    /* Original List.Remove, no effect if absent. Real target body
     * is still retained at this original RemoveTarget visit. */
    for(size_t i=0;i<t->count;++i){
        if(!target(t,t->targets+i))return fail(t);
        if(t->targets[i].body==b){
            memmove(t->targets+i,t->targets+i+1,(t->count-i-1)*sizeof *t->targets);
            --t->count;t->targets[t->count]=(MarvelClassCameraTarget){0};return true;
        }
    }
    return true;
}
static bool size_zoom(void*u,const CameraObject*camera,float*w,float*h,float*z)
{
    MarvelStage01ClassCameraTargets*t=u;MarvelClassCameraState state;
    if(!scope(t,&state)||camera!=t->camera)return false;
    *w=state.width;*h=state.height;*z=state.zoom;return true;
}
bool marvel_class_camera_visible_rect(void*u,const Scene*s,Rect r,bool*out)
{
    MarvelStage01ClassCameraTargets*t=u;MarvelClassCameraState state;
    if(!scope(t,&state)||!out||s!=t->scope->proof->room.scene)return false;
    MarvelStage01CameraBoundsOwner bounds={.registry=&t->scope->registry,.ctx=t,.read_current_size_zoom=size_zoom};
    return marvel_stage01_camera_source_visible_rect(&bounds,s,r,out);
}
bool marvel_class_camera_average_targets(MarvelStage01ClassCameraTargets*t,float*x,float*y,size_t*n)
{
    MarvelClassCameraState state;
    if(!scope(t,&state)||!x||!y||!n)return false;
    /* Actual Player.ShouldCameraTarget delegates IsActivePlayerObject,
     * then IsActiveHero which requires nonnull PlayerInfo; class-local
     * diagnostics intentionally have no participants. Thus the complete
     * actual registered target list has no eligible follow target. */
    for(size_t i=0;i<t->count;++i)if(!target(t,t->targets+i)||t->targets[i].body->player_info)return false;
    *x=t->camera->obj.pos.x+state.width/state.zoom*.5f;
    *y=t->camera->obj.pos.y+state.height/state.zoom*.5f;
    *n=0;return isfinite(*x)&&isfinite(*y);
}
