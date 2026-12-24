#include "marvel_stage01_product_camera_base.h"
#include <math.h>
#include <string.h>
static bool fail(MarvelStage01ProductCameraBase*b){if(b)b->failed=true;return false;}
static bool scope(const MarvelStage01ProductCameraBase*b,const CameraObject*a,const Scene*s)
{
    MarvelCommonContext cx;const MarvelStage01ProductCameraOwner*o=b?b->owner:NULL;
    const MarvelStage01RoomOwner*r=o?o->room:NULL;const MarvelStage01SourceRegistryRow*v=NULL;
    if(!b||!b->prepared||b->failed||!o||!o->prepared||o->failed||!o->initialized||!o->member||!o->source||
       !r||r->failed||!r->selection_observed||!r->selection.original_story_handoff||!r->scene_id||
       r->phase<MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||r->phase>MARVEL_STAGE01_ROOM_PUBLISHED||
       a!=o->camera||a!=r->camera||r->camera_id!=o->member||r->scene!=s||!s||!s->camera||!o->registry||
       o->registry->class_proof||o->registry->room!=r||!marvel_stage01_source_registry_active_scene(o->registry,s)||
       !marvel_stage01_source_registry_find_body(o->registry,&a->obj,&v)||!v||v->member_id!=o->member||v->source!=o->source||
       !b->common||b->common->class_only||b->common->room!=r||b->common->source_generation!=b->source_generation||
       !marvel_stage01_product_common_read_context(b->common,&cx)||cx.editor||cx.network_connected||cx.active_scene!=s||
       cx.room_generation!=r->room_generation||!b->source||!b->source->read_renderer||!b->source->read_forced_spawn_position)return false;
    return true;
}
bool marvel_stage01_product_camera_base_prepare(MarvelStage01ProductCameraBase*b,MarvelStage01ProductCameraOwner*o,
    MarvelStage01ProductCommonOwner*c,const MarvelStage01ProductCameraBaseSource*src,uint64_t*serial)
{
    MarvelProductEngineFlags flags;
    if(!b||b->prepared||!o||!o->prepared||o->failed||o->initialized||!o->room||!o->room->selection_observed||
       !o->room->selection.original_story_handoff||!c||!c->prepared||c->class_only||c->failed||c->room!=o->room||
       !c->hooks||!c->hooks->read_engine_flags||!c->hooks->read_engine_flags(c->hooks->ctx,&flags)||
       !flags.context||flags.editor||flags.network_connected||!src||!src->ctx||!src->read_renderer||!src->read_forced_spawn_position||!serial)return false;
    /* Actual original fresh source noneditor GameCamera2d ctor. */
    *b=(MarvelStage01ProductCameraBase){.owner=o,.common=c,.source=src,.serial=serial,.source_generation=c->source_generation,
       .start_faded_out=true,.prepared=true};
    return true;
}
static bool non_visibility_member(const MarvelStage01ProductCameraOwner*o)
{
    const MarvelStage01TypedCatalog*t=o->room->plan->catalog;
    for(size_t i=0;i<t->group_count;++i){
        const MarvelStage01TypedGroup*g=t->groups+i;if(g->type!=3)continue;
        if(g->first_member>t->member_count||g->member_count>t->member_count-g->first_member)return false;
        for(size_t j=0;j<g->member_count;++j)if(!memcmp(t->members[g->first_member+j].identity,o->source->common.id.identity,16))return false;
    }
    return true;
}
static bool renderer(const MarvelStage01ProductCameraBase*b,const Scene*s,float*w,float*h)
{
    const MarvelCookedBootEngineSettings*e=&b->common->common.settings.engine_typed;
    return b->source->read_renderer(b->source->ctx,s,e,w,h)&&isfinite(*w)&&isfinite(*h)&&*w>0&&*h>0&&
       *w==e->logical_resolution[0]&&*h==e->logical_resolution[1];
}
bool marvel_stage01_product_camera_base_reset(void*u,CameraObject*a,Scene*s,MarvelStage01ClassCameraState*out)
{
    MarvelStage01ProductCameraBase*b=u;MarvelStage01ProductCameraOwner*o=b?b->owner:NULL;float w,h;
    if(!scope(b,a,s)||!out||!b->serial||*b->serial==UINT64_MAX||!o->reset_entered||
       !a->productResetRunning||!o->waypoints||!non_visibility_member(o)||a->obj.link||a->cutscene||a->active||
       s->currentCameraBlock||s->cameraInCutscene||s->camera->takenOver||
       b->reset_visits!=a->productResetCount||b->reset_visits==UINT64_MAX||
       b->reset_done!=(b->reset_visits>0)||b->start_faded_out!=(b->reset_visits==0)||
       b->follow_pause||b->disable_auto_force_reset||
       a->obj.pos.x!=a->obj.initialPos.x||a->obj.pos.y!=a->obj.initialPos.y||a->obj.pos.z!=a->obj.initialPos.z||
       a->obj.pos.x!=s->camera->x||a->obj.pos.y!=s->camera->y||
       (!b->reset_visits&&(a->obj.initialPos.x||a->obj.initialPos.y||a->obj.initialPos.z))||
       !renderer(b,s,&w,&h)||!b->source->read_forced_spawn_position(b->source->ctx,o->room,&b->forced_spawn_position)||
       b->forced_spawn_position.x||b->forced_spawn_position.y||b->forced_spawn_position.z||
       s->camera->waypointCount!=2||!marvel_stage01_plain_role_base_reset(&a->obj,&o->base,s))return fail(b);
    /* Actual original List.Clear at reached Reset. Before first Reset the
     * true camera ctor list has zero members. Subsequent same source
     * Target list must be cleared through its actual owner. */
    if(b->source->clear_original_targets){
        if(!b->source->clear_original_targets(b->source->ctx,o->room,a,b->reset_generation))return fail(b);
    }else if(b->reset_visits||b->targets)return fail(b);
    StageCamera*k=s->camera;b->targets=0;
    s->shakeX=s->shakeY=s->shakeTimer=s->shakePerTickX=s->shakePerTickY=0;s->shakeOffsetX=s->shakeOffsetY=0;
    b->locked_zone=(Rect){0};b->previous_position=b->dest_position=b->speed=(Vec3){0};
    k->destX=k->destY=k->speedX=k->speedY=0;
    b->dest_follow_x=b->dest_follow_y=b->current_follow_x=b->current_follow_y=b->follow_speed_x=b->follow_speed_y=0;
    b->follow_adjust_timer=0;b->group_positions=b->group_far=b->group_near=0;b->group_direction=b->horizontal_direction=0;
    b->group_x=b->group_y=0;k->targetX=k->targetY=0;
    /* Exact original RestoreMovementSettings/RestoreFollowSettings. */
    b->min_speed=100;b->max_speed=280;b->accel=400;b->follow_max=60;b->follow_accel=400;b->follow_adjust_delay=0;b->custom_deadzone=false;
    k->forceReset=true;b->use_last_vertical_delta=false;
    /* Source CheatManager.GetValue(7) literal 0; original cleared
     * Targets and actual nonempty Waypoints give !DoFollow. Exact original
     * virtual BeatEmUpCamera.UpdatePosition(0) clears ForceReset, no movement. */
    k->forceReset=false;
    static const uint8_t black[4]={0,0,0,255};
    if(b->start_faded_out){
        sceneFaderStart(s,0.f,black);b->source_fade_state_changed=true;
    }else{
        /* Original FadeFX.Reset after StartFadedOut constructor flag
         * was already false: same state0 / Black / zero timer and
         * nullable force intensity cleared, no second StartFade. */
        s->faderState=FADER_FADED_IN;s->faderDuration=s->faderTimer=0.f;
        memcpy(s->faderColor,black,sizeof black);b->source_fade_state_changed=false;
    }
    b->source_fade_intensity_override_present=false;
    b->start_faded_out=false;b->reset_generation=++*b->serial;b->reset_done=true;++b->reset_visits;
    *out=(MarvelStage01ClassCameraState){.width=w,.height=h,.zoom=1,.forced_spawn_position=b->forced_spawn_position,
        .disable_auto_force_reset=false,.movement_taken_over=false,.reset_generation=b->reset_generation};
    return marvel_stage01_product_camera_base_owns(b,a,s,out)||fail(b);
}
bool marvel_stage01_product_camera_base_owns(void*u,const CameraObject*a,const Scene*s,const MarvelStage01ClassCameraState*out)
{
    const MarvelStage01ProductCameraBase*b=u;float w,h;
    return scope(b,a,s)&&out&&b->reset_done&&!b->start_faded_out&&b->reset_generation==out->reset_generation&&
       out->zoom==1.f&&!out->forced_spawn_position.x&&!out->forced_spawn_position.y&&!out->forced_spawn_position.z&&
       !out->disable_auto_force_reset&&!out->movement_taken_over&&s->camera&&b->reset_visits&&s->faderState==(b->reset_visits==1?FADER_FADED_OUT:FADER_FADED_IN)&&
       b->source_fade_state_changed==(b->reset_visits==1)&&
       !memcmp(s->faderColor,(const uint8_t[]){0,0,0,255},4)&&renderer(b,s,&w,&h)&&out->width==w&&out->height==h;
}
bool marvel_stage01_product_camera_base_fader(const MarvelStage01ProductCameraBase*b,const Scene*s,MarvelStage01ClassCameraFaderReceipt*out)
{
    const MarvelStage01ProductCameraOwner*o=b?b->owner:NULL;
    if(!o||!out||!marvel_stage01_product_camera_base_owns((void*)b,o->camera,s,&o->state)||
       b->source_fade_intensity_override_present||sceneFaderIntensity(s)!=(b->reset_visits==1?1.f:0.f)||s->faderDuration!=0.f||s->faderTimer!=0.f)return false;
    *out=(MarvelStage01ClassCameraFaderReceipt){.state=s->faderState,.intensity=sceneFaderIntensity(s),.duration=s->faderDuration,.timer=s->faderTimer,
       .source_state_changed=b->source_fade_state_changed,.force_intensity_present=false};memcpy(out->color,s->faderColor,4);return true;
}
