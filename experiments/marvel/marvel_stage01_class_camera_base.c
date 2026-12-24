#include "marvel_stage01_class_camera_base.h"
#include <math.h>
#include <string.h>
static bool scope(const MarvelStage01ClassCameraBase*b,const CameraObject*a,const Scene*s)
{
    const MarvelStage01ClassCamera*c=b?b->camera_class:NULL;
    const MarvelStage01ClassLocalScope*q=c?c->scope:NULL;MarvelCommonContext cx;
    if(!b||!b->prepared||b->failed||!c||a!=&c->camera||!q||!q->proof||!q->common||!q->init_active||!q->reset_active||
       !q->proof->prepared||q->proof->failed||q->proof->room.scene!=s||!s||s->started||!s->camera||
       !c->initialized||!c->member||q->proof->room.camera!=a||q->proof->room.camera_id!=c->member||
       !marvel_stage01_product_common_class_scene_live(q->common)||
       !marvel_stage01_product_common_read_context(q->common,&cx)||cx.editor||cx.network_connected||
       cx.active_scene!=s||q->proof->room.scene_id||!b->owns_actual_renderer||
       q->common->source_generation!=b->source_generation||
       !b->owns_actual_renderer(b->renderer_ctx,s,&q->common->common.settings.engine_typed))return false;
    return true;
}
bool marvel_stage01_class_camera_base_prepare(MarvelStage01ClassCameraBase*b,MarvelStage01ClassCamera*c,
    void*renderer,bool(*owns)(void*,const Scene*,const MarvelCookedBootEngineSettings*),uint64_t*serial)
{
    if(!b||b->prepared||!c||!c->scope||!c->scope->common||!owns||!serial)return false;
    /* Actual fresh noneditor GameCamera2d constructor: StartFadedOut =
     * !Editor; Zoom=1; Size=Renderer.ScreenSize, getter is authentic
     * EngineSettings.GameResolution; DisableAutoForceReset and FollowPause
     * CLR false. This diagnostic never calls source ForcedSpawnPos setter
     * so its process static cctor Vector3.Zero is retained. */
    *b=(MarvelStage01ClassCameraBase){.camera_class=c,.renderer_ctx=renderer,.owns_actual_renderer=owns,
      .serial=serial,.source_generation=c->scope->common->source_generation,.start_faded_out=true,.prepared=true};
    return true;
}
static bool fail(MarvelStage01ClassCameraBase*b){if(b)b->failed=true;return false;}
static bool source_non_visibility_member(const MarvelStage01ClassCamera*c)
{
    const MarvelStage01TypedCatalog*t=c->scope->proof->plan.catalog;
    for(size_t i=0;i<t->group_count;++i){
        const MarvelStage01TypedGroup*g=t->groups+i;
        if(g->type!=3)continue;
        if(g->first_member>t->member_count||g->member_count>t->member_count-g->first_member)return false;
        for(size_t j=0;j<g->member_count;++j)if(!memcmp(t->members[g->first_member+j].identity,c->source->common.id.identity,16))return false;
    }
    return true;
}
bool marvel_stage01_class_camera_base_reset(void*u,CameraObject*a,Scene*s,MarvelStage01ClassCameraState*out)
{
    MarvelStage01ClassCameraBase*b=u;MarvelStage01ClassCamera*c=b?b->camera_class:NULL;
    if(!scope(b,a,s)||!out||!b->serial||*b->serial==UINT64_MAX||!c->reset_entered||
       !a->productResetRunning||!c->waypoints||!source_non_visibility_member(c)||a->obj.link||
       a->cutscene||a->active||s->currentCameraBlock||s->cameraInCutscene||s->camera->takenOver||
       b->targets||b->follow_pause||b->disable_auto_force_reset||
       b->reset_visits!=a->productResetCount||b->reset_visits==UINT64_MAX||
       b->reset_done!=(b->reset_visits>0)||b->start_faded_out!=(b->reset_visits==0)||
       a->obj.pos.x!=a->obj.initialPos.x||a->obj.pos.y!=a->obj.initialPos.y||a->obj.pos.z!=a->obj.initialPos.z||
       (!b->reset_visits&&(a->obj.initialPos.x||a->obj.initialPos.y||a->obj.initialPos.z))||
       a->obj.pos.x!=s->camera->x||a->obj.pos.y!=s->camera->y)return fail(b);
    const MarvelCookedBootEngineSettings*engine=&c->scope->common->common.settings.engine_typed;
    const float w=engine->logical_resolution[0],h=engine->logical_resolution[1];
    /* Source native stage representation and verified renderer size. */
    if(!isfinite(w)||!isfinite(h)||w<=0||h<=0||
       s->camera->waypointCount!=2||!marvel_stage01_plain_role_base_reset(&a->obj,&c->base,s))return fail(b);
    StageCamera*k=s->camera;
    b->targets=0; /* genuine initial source List.Clear */
    s->shakeX=s->shakeY=s->shakeTimer=s->shakePerTickX=s->shakePerTickY=0;
    s->shakeOffsetX=s->shakeOffsetY=0;
    b->locked_zone=(Rect){0};b->previous_position=b->dest_position=b->speed=(Vec3){0};
    k->destX=k->destY=k->speedX=k->speedY=0;
    b->dest_follow_x=b->dest_follow_y=b->current_follow_x=b->current_follow_y=b->follow_speed_x=b->follow_speed_y=0;
    b->follow_adjust_timer=0;b->group_positions=b->group_far=b->group_near=0;
    b->group_direction=b->horizontal_direction=0;b->group_x=b->group_y=0;
    k->targetX=k->targetY=0;
    /* RestoreMovementSettings and RestoreFollowSettings actual constants. */
    b->min_speed=100;b->max_speed=280;b->accel=400;b->follow_max=60;b->follow_accel=400;b->follow_adjust_delay=0;
    b->custom_deadzone=false;
    k->forceReset=true;b->use_last_vertical_delta=false;
    /* Original CheatManager.GetValue(7) nonvirtual returns 0; actual
     * GameCamera2d.DoFollow=Targets.Count>0. BeatEmUp override also
     * permits no-waypoints, but actual source WaypointContainer exists.
     * Thus real UpdatePosition(0) takes exact !DoFollow branch,
     * clears ForceReset and returns without projection/movement. */
    k->forceReset=false;
    static const uint8_t black[4]={0,0,0,255};
    if(b->start_faded_out){
        sceneFaderStart(s,0.f,black); /* actual source ColorFadeFX.StartFade(0,Black) */
        b->source_fade_state_changed=true;
    }else{
        /* Exact original FadeFX.Reset: state0 clear, duration/timer0,
         * Color.Black, _fadeStateChanged=false, nullable forced intensity
         * cleared. Do not reapply first constructor-only StartFadedOut. */
        s->faderState=FADER_FADED_IN;s->faderDuration=s->faderTimer=0.f;
        memcpy(s->faderColor,black,sizeof black);
        b->source_fade_state_changed=false;
    }
    b->source_fade_intensity_override_present=false;
    b->start_faded_out=false;b->reset_generation=++*b->serial;b->reset_done=true;++b->reset_visits;
    *out=(MarvelStage01ClassCameraState){.width=w,.height=h,.zoom=1,.forced_spawn_position=b->forced_spawn_position,
       .disable_auto_force_reset=false,.movement_taken_over=false,.reset_generation=b->reset_generation};
    return marvel_stage01_class_camera_base_owns(b,a,s,out)||fail(b);
}
bool marvel_stage01_class_camera_base_owns(void*u,const CameraObject*a,const Scene*s,const MarvelStage01ClassCameraState*out)
{
    const MarvelStage01ClassCameraBase*b=u;
    if(!scope(b,a,s)||!out||!b->reset_done||b->start_faded_out||b->reset_generation!=out->reset_generation||
       out->zoom!=1.f||out->forced_spawn_position.x||out->forced_spawn_position.y||out->forced_spawn_position.z||
       out->disable_auto_force_reset||out->movement_taken_over||!s->camera||
       !b->reset_visits||s->faderState!=(b->reset_visits==1?FADER_FADED_OUT:FADER_FADED_IN)||
       b->source_fade_state_changed!=(b->reset_visits==1)||memcmp(s->faderColor,(const uint8_t[]){0,0,0,255},4))return false;
    const MarvelCookedBootEngineSettings*engine=&b->camera_class->scope->common->common.settings.engine_typed;
    return out->width==engine->logical_resolution[0]&&out->height==engine->logical_resolution[1];
}


bool marvel_stage01_class_camera_base_read_fader(const MarvelStage01ClassCameraBase*b,const Scene*s,MarvelStage01ClassCameraFaderReceipt*out)
{
    const MarvelStage01ClassCamera*c=b?b->camera_class:NULL;
    if(!c||!out||!marvel_stage01_class_camera_base_owns((void*)b,&c->camera,s,&c->state)||
       b->source_fade_intensity_override_present||
       sceneFaderIntensity(s)!=(b->reset_visits==1?1.f:0.f)||s->faderDuration!=0.f||s->faderTimer!=0.f)return false;
    *out=(MarvelStage01ClassCameraFaderReceipt){.state=s->faderState,.intensity=sceneFaderIntensity(s),
       .duration=s->faderDuration,.timer=s->faderTimer,.source_state_changed=b->source_fade_state_changed,.force_intensity_present=false};
    memcpy(out->color,s->faderColor,4);return true;
}
