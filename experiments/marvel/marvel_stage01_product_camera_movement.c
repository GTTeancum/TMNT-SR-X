#include "marvel_stage01_product_camera_movement.h"
#include <math.h>
#include <string.h>
static MarvelOriginalCameraVec3 vector(Vec3 a){return(MarvelOriginalCameraVec3){a.x,a.y,a.z};}
static Vec3 native(MarvelOriginalCameraVec3 a){return(Vec3){a.x,a.y,a.z};}
static MarvelOriginalCameraRect rectangle(Rect a){return(MarvelOriginalCameraRect){a.x,a.y,a.w,a.h};}
static bool fail(MarvelStage01ProductCameraBase*b){if(b)b->failed=true;return false;}
bool marvel_stage01_product_camera_apply_movement(MarvelStage01ProductCameraBase*b,const MarvelStage01ProductCameraMotionSource*s,float dt)
{
    MarvelStage01ProductCameraOwner*o=b?b->owner:NULL;MarvelStage01RoomOwner*r=o?o->room:NULL;
    CameraObject*a=o?o->camera:NULL;Scene*sc=r?r->scene:NULL;StageCamera*k=sc?sc->camera:NULL;
    MarvelCommonContext ctx;const MarvelStage01SourceRegistryRow*row=NULL;
    if(!b||!b->prepared||b->failed||!b->reset_done||!b->reset_generation||!b->reset_visits||
       !o||!o->initialized||!o->reset_complete||o->failed||!o->member||!o->source||!a||!a->obj.initialized||a->obj.disposed||
       a->obj.link||a->productResetRunning||a->productResetCount!=b->reset_visits||o->state.reset_generation!=b->reset_generation||
       !r||r->failed||!r->selection_observed||!r->selection.original_story_handoff||r->phase!=MARVEL_STAGE01_ROOM_PUBLISHED||
       !sc||!k||r->camera!=a||r->camera_id!=o->member||!o->registry||o->registry->room!=r||o->registry->class_proof||
       !marvel_stage01_source_registry_active_scene(o->registry,sc)||
       !marvel_stage01_source_registry_find_body(o->registry,&a->obj,&row)||!row||row->member_id!=o->member||row->source!=o->source||
       !b->common||b->common->class_only||b->common->pre_context||b->common->room!=r||
       !marvel_stage01_product_common_read_context(b->common,&ctx)||ctx.active_scene!=sc||ctx.room_generation!=r->room_generation||
       ctx.editor||ctx.network_connected||!s||!s->owns_reached_apply_movement||!s->read_original_camera_geometry||
       !s->read_original_editor_lock||!s->read_original_block_zone||!s->visit_original_position_dirty||
       !s->owns_reached_apply_movement(s->ctx,b,sc,dt)||
       a->obj.pos.x!=k->x||a->obj.pos.y!=k->y||b->dest_position.x!=k->destX||b->dest_position.y!=k->destY||
       b->speed.x!=k->speedX||b->speed.y!=k->speedY||!isfinite(dt)||dt<0.f)return false;
    float w=0,h=0,z=0,rw=0,rh=0;bool editor_lock;
    const MarvelStage01NativeContent*c=r->plan?r->plan->original:NULL;
    if(!c||!c->has_collision||!c->scene_bytes.data||!c->playfield_bytes.data||c->collision.width<=0||c->collision.height<=0||c->collision.tile_scale<=0||
       !s->read_original_camera_geometry(s->ctx,b,sc,&w,&h,&z)||!b->source||!b->source->read_renderer||
       !b->source->read_renderer(b->source->ctx,sc,&b->common->common.settings.engine_typed,&rw,&rh)||
       w!=rw||h!=rh||!isfinite(z)||z!=1.f|| /* source Stage01 current native zoom1 only */
       !s->read_original_editor_lock(s->ctx,r,&editor_lock))return false;
    float fw=(float)c->collision.width*(float)c->collision.tile_scale,fh=(float)c->collision.height*(float)c->collision.tile_scale;
    if(k->mapW!=fw||k->mapH!=fh)return false;
    MarvelOriginalGameCameraMotion m={ .position=vector(a->obj.pos),.destination=vector(b->dest_position),
       .previous=vector(b->previous_position),.speed=vector(b->speed),
       .follow_current={b->current_follow_x,b->current_follow_y},.follow_destination={b->dest_follow_x,b->dest_follow_y},
       .follow_speed={b->follow_speed_x,b->follow_speed_y},.follow_timer=b->follow_adjust_timer,
       .min_speed=b->min_speed,.max_speed=b->max_speed,.accel=b->accel,.follow_max=b->follow_max,
       .follow_accel=b->follow_accel,.follow_delay=b->follow_adjust_delay,.width=w,.height=h,.zoom=z,
       .horizontal_direction=b->horizontal_direction,.locked_zone=rectangle(b->locked_zone),.force_reset=k->forceReset};
    MarvelOriginalGameCameraBoundaries q={.offset_x=c->scene.offset_x,.offset_y=c->scene.offset_y,
      .field_width=fw,.field_height=fh,.camera_block=a->active!=NULL,.movement_taken_over=k->takenOver,
      .has_playfield=true,.editor_lock_camera=editor_lock};
    if(q.camera_block){
        const MarvelStage01SourceRegistryRow*br=NULL;Rect zone={0};
        if(!k->blocked||sc->currentCameraBlock!=&a->active->obj||a->active->obj.kind!=OBJ_CAMBLOCK||
           !a->active->obj.initialized||a->active->obj.disposed||
           !marvel_stage01_source_registry_find_body(o->registry,&a->active->obj,&br)||!br||
           !br->source||br->source->type!=MARVEL_COOKED_STAGE_CAMERA_BLOCK||br->pending||br->external||br->pooled||
           !s->read_original_block_zone(s->ctx,r,a->active,br->member_id,&zone))return false;
        q.block_world_zone=rectangle(zone);
    }else if(sc->currentCameraBlock||k->blocked)return false;
    MarvelOriginalCameraVec3 proposal,result;bool changed;
    if(!marvel_original_gamecamera_apply_movement(&m,dt,&proposal)||
       !marvel_original_gamecamera_position_value(&m,&q,proposal,&result,&changed)||
       !s->owns_reached_apply_movement(s->ctx,b,sc,dt))return false;
    /* Actual source backing mutation follows #12958, then the original
       virtual setter. Do not invoke stock cameraSetPosition (it clamps
       with guessed fixed viewport and omits original source Dirty). */
    const Vec3 old=a->obj.pos,current=native(result);
    b->horizontal_direction=m.horizontal_direction;b->speed=native(m.speed);
    b->follow_adjust_timer=m.follow_timer;b->current_follow_x=m.follow_current[0];b->current_follow_y=m.follow_current[1];
    b->follow_speed_x=m.follow_speed[0];b->follow_speed_y=m.follow_speed[1];
    b->previous_position=native(m.previous);
    a->obj.pos=current;k->x=current.x;k->y=current.y;k->speedX=m.speed.x;k->speedY=m.speed.y;
    /* Source ApplyCameraMovement does NOT clear ForceReset itself. */
    return (s->visit_original_position_dirty(s->ctx,b,a,old,current,changed)&&
        a->obj.pos.x==k->x&&a->obj.pos.y==k->y&&k->forceReset==m.force_reset)||fail(b);
}
