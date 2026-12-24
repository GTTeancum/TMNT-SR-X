#include "marvel_stage01_product_camera_targets.h"
#include <math.h>
#include <string.h>
static bool fail(MarvelStage01ProductCameraTargets*t){if(t)t->failed=true;return false;}
static bool finite3(Vec3 v){return isfinite(v.x)&&isfinite(v.y)&&isfinite(v.z);}
static bool current(const MarvelStage01ProductCameraTargets*t,MarvelClassCameraState*out)
{
    const MarvelStage01RoomOwner*r=t?t->room:NULL;
    SceneObject*camera=NULL;const MarvelStage01SourceRegistryRow*row=NULL;MarvelCommonContext c;
    if(!t||!t->prepared||t->failed||!r||r->failed||!r->selection_observed||!r->selection.original_story_handoff||
       !r->scene_id||r->phase<MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||r->phase>MARVEL_STAGE01_ROOM_PUBLISHED||
       !r->scene||!r->scene->camera||!t->registry||t->registry->class_proof||t->registry->room!=r||
       !t->common||t->common->class_only||t->common->room!=r||
       !marvel_stage01_product_common_read_context(t->common,&c)||c.active_scene!=r->scene||c.room_generation!=r->room_generation||
       !marvel_stage01_source_registry_active_scene(t->registry,r->scene)||t->room_generation!=r->room_generation||
       !t->players||t->players->class_empty_only||t->players->failed||!t->players->count||!t->source||!t->source->owns_players||
       !t->source->owns_players(t->source->ctx,r,t->players)||!t->source->read_camera||
       r->camera!=t->camera||r->camera_id!=t->camera_id||!t->camera||!t->camera_id||
       !marvel_scene_identity_resolve(&r->identities,t->camera_id,&camera)||camera!=&t->camera->obj||
       !marvel_stage01_source_registry_find_body(t->registry,camera,&row)||!row||row->member_id!=t->camera_id||
       row->external||row->pooled||row->pending||!row->source||row->source->type!=MARVEL_COOKED_STAGE_BEATEMUP_CAMERA||
       !cameraObjectProductResetReady(t->camera,r->scene)||!camera->initialized||camera->disposed||
       !finite3(camera->pos)||camera->pos.x!=r->scene->camera->x||camera->pos.y!=r->scene->camera->y||
       !out||!t->source->read_camera(t->source->ctx,r,t->camera,out)||!out->actual_reset_generation||
       out->actual_reset_generation!=t->reset_generation||!finite3(out->forced_spawn_position)||
       !isfinite(out->width)||!isfinite(out->height)||!isfinite(out->zoom)||out->width<=0||out->height<=0||out->zoom<=0||
       out->movement_taken_over!=r->scene->camera->takenOver)return false;
    return true;
}
static bool target(const MarvelStage01ProductCameraTargets*t,const MarvelClassCameraTarget*v)
{
    const MarvelStage01SourceRegistryRow*row=NULL;
    MarvelStage01DetachedBody*b=v?v->body:NULL,*actual=NULL;SceneObject*object=NULL;uint64_t life=0;
    return b&&v->allocation==b->allocation_generation&&marvel_stage01_native_materialized_body(b->owner,&b->player,&actual)&&actual==b&&
       b->player.c.scene==t->room->scene&&!b->player.c.obj.disposed&&
       marvel_scene_identity_resolve(&t->room->identities,v->member,&object)&&object==&b->player.c.obj&&
       sceneNativeMembershipRead(t->room->scene->nativeMembership,t->room->scene,object,&life)&&life==v->incarnation&&
       marvel_stage01_source_registry_find_body(t->registry,object,&row)&&row&&row->external&&!row->pending&&row->member_id==v->member;
}
bool marvel_stage01_product_camera_target_initial_state(void*u,const MarvelStage01RoomOwner*r,const CameraObject*c,MarvelClassCameraState*out)
{
    MarvelStage01ClassCameraState state;
    if(!out||!marvel_stage01_product_camera_read_initial(u,r,c,&state))return false;
    *out=(MarvelClassCameraState){.forced_spawn_position=state.forced_spawn_position,.width=state.width,.height=state.height,.zoom=state.zoom,
       .disable_auto_force_reset=state.disable_auto_force_reset,.movement_taken_over=state.movement_taken_over,.actual_reset_generation=state.reset_generation};
    return true;
}
bool marvel_stage01_product_camera_targets_prepare(MarvelStage01ProductCameraTargets*t,MarvelStage01RoomOwner*r,
    MarvelStage01SourceRegistry*registry,MarvelStage01ProductCommonOwner*c,MarvelSourcePlayerManager*p,
    const MarvelStage01ProductCameraTargetSource*source,MarvelClassCameraTarget*rows,size_t cap)
{
    MarvelClassCameraState state;
    if(!t||t->prepared||!r||!registry||!c||!p||!source||!source->ctx||!source->read_camera||!rows||!cap||
       cap>SIZE_MAX/sizeof *rows||!r->camera||!r->camera_id||!source->read_camera(source->ctx,r,r->camera,&state)||
       !state.actual_reset_generation)return false;
    for(size_t i=0;i<cap;i++)if(rows[i].body||rows[i].member||rows[i].allocation||rows[i].incarnation)return false;
    *t=(MarvelStage01ProductCameraTargets){.room=r,.registry=registry,.common=c,.players=p,.source=source,.camera=r->camera,
       .camera_id=r->camera_id,.room_generation=r->room_generation,.reset_generation=state.actual_reset_generation,.rows=rows,.capacity=cap,.prepared=true};
    return current(t,&state)||fail(t);
}
bool marvel_stage01_product_camera_targets_clear_for_reset(MarvelStage01ProductCameraTargets*t,const MarvelStage01RoomOwner*r,CameraObject*a,uint64_t prior)
{
 MarvelCommonContext context;const MarvelStage01SourceRegistryRow*row=NULL;SceneObject*camera=NULL;
 if(!t||!t->prepared||t->failed||!r||r!=t->room||r->failed||a!=t->camera||r->camera!=a||
    r->camera_id!=t->camera_id||r->room_generation!=t->room_generation||!prior||prior!=t->reset_generation||
    t->cleared_for_generation||t->reset_clear_visits==UINT64_MAX||!a->productResetRunning||
    !marvel_stage01_product_common_read_context(t->common,&context)||context.active_scene!=r->scene||
    context.room_generation!=r->room_generation||!marvel_scene_identity_resolve(&r->identities,t->camera_id,&camera)||camera!=&a->obj||
    !marvel_stage01_source_registry_find_body(t->registry,camera,&row)||!row||row->member_id!=t->camera_id||
    !t->source->owns_players(t->source->ctx,r,t->players)||t->count>t->capacity)return fail(t);
 for(size_t i=0;i<t->count;i++){
    const MarvelClassCameraTarget*v=t->rows+i;MarvelStage01DetachedBody*b=v->body,*actual=NULL;
    if(!b||!v->member||!v->incarnation||v->allocation!=b->allocation_generation||
       !marvel_stage01_native_materialized_body(b->owner,&b->player,&actual)||actual!=b||
       b->phase!=MARVEL_NATIVE_BODY_READY)return fail(t);
    uint64_t life=0;SceneObject*member=NULL;
    bool present=sceneNativeMembershipRead(r->scene->nativeMembership,r->scene,&b->player.c.obj,&life);
    if(present){
        if(!target(t,v))return fail(t); /* genuine still-source-member */
    }else{
        /* Original GameObjectLayer.Reset can unspawn non-saveable pooled
         * Player before Camera.Reset. List still retains real object ref,
         * not old native incarnation authority. Verify true disposed
         * persistent physical allocation and retired old lifetime. */
        if(r->scene->nativeMembership->fault||b->player.c.scene||!b->player.c.obj.pooled||!b->player.c.obj.disposed||
           b->player.c.obj.active||b->player.c.obj.index!=-1||
           marvel_scene_identity_resolve(&r->identities,v->member,&member))return fail(t);
    }
 }
 t->last_cleared_targets=t->count;memset(t->rows,0,t->count*sizeof*t->rows);t->count=0;
 t->cleared_for_generation=prior;++t->reset_clear_visits;return true;
}
bool marvel_stage01_product_camera_targets_rebind_after_reset(MarvelStage01ProductCameraTargets*t,const MarvelStage01RoomOwner*r,CameraObject*a,uint64_t prior)
{
 MarvelClassCameraState state;
 if(!t||!t->prepared||t->failed||r!=t->room||a!=t->camera||!prior||t->cleared_for_generation!=prior||
    t->reset_generation!=prior||t->count||!cameraObjectProductResetReady(a,r->scene)||
    !t->source->read_camera(t->source->ctx,r,a,&state)||state.actual_reset_generation<=prior)return fail(t);
 for(size_t i=0;i<t->capacity;i++)if(t->rows[i].body||t->rows[i].member||t->rows[i].allocation||t->rows[i].incarnation)return fail(t);
 t->reset_generation=state.actual_reset_generation;t->cleared_for_generation=0;
 return current(t,&state)||fail(t);
}
static bool force_update(MarvelStage01ProductCameraTargets*t,MarvelClassCameraState*state)
{
    if(t->force_update_visits==SIZE_MAX)return false;
    StageCamera*c=t->room->scene->camera;c->forceReset=true;++t->force_update_visits;
    /* Exact reached original BeatEmUpCamera.UpdatePosition(0) taken-over
     * branch clears ForceReset; otherwise real source implementation required. */
    if(state->movement_taken_over)c->forceReset=false;
    else if(!t->source->update_original_position||!t->source->update_original_position(t->source->ctx,t->room,t->camera,0.f))return false;
    return current(t,state);
}
bool marvel_stage01_product_camera_add_target(void*u,MarvelStage01DetachedBody*b)
{
    MarvelStage01ProductCameraTargets*t=u;MarvelClassCameraState state;
    if(!current(t,&state))return false;
    if(!b)return true;
    if(t->add_visits==SIZE_MAX)return fail(t);++t->add_visits;
    for(size_t i=0;i<t->count;i++){if(!target(t,t->rows+i))return fail(t);if(t->rows[i].body==b)return true;}
    const MarvelStage01SourceRegistryRow*row=NULL;uint64_t life;
    if(t->count>=t->capacity||!marvel_stage01_source_registry_find_body(t->registry,&b->player.c.obj,&row)||!row||!row->member_id||
       !sceneNativeMembershipRead(t->room->scene->nativeMembership,t->room->scene,&b->player.c.obj,&life))return fail(t);
    MarvelClassCameraTarget a={b,row->member_id,b->allocation_generation,life};
    if(!target(t,&a))return fail(t);t->rows[t->count++]=a;
    if(t->count==1&&(state.forced_spawn_position.x||state.forced_spawn_position.y||state.forced_spawn_position.z)&&!force_update(t,&state))return fail(t);
    if(t->count==1){
        float w=t->common->common.settings.engine_typed.logical_resolution[0],h=t->common->common.settings.engine_typed.logical_resolution[1];
        Vec3 p=b->player.c.obj.pos,c=t->camera->obj.pos;
        if(!finite3(p)||!finite3(c)||!isfinite(w)||!isfinite(h)||w<=0||h<=0)return fail(t);
        if((fabsf(p.x-c.x)>w||fabsf(p.y-c.y)>h)&&!state.disable_auto_force_reset&&!force_update(t,&state))return fail(t);
    }
    return true;
}
bool marvel_stage01_product_camera_remove_target(MarvelStage01ProductCameraTargets*t,MarvelStage01DetachedBody*b)
{
    MarvelClassCameraState state;
    if(!current(t,&state))return false;
    if(!b)return true;
    for(size_t i=0;i<t->count;i++){if(!target(t,t->rows+i))return fail(t);
      if(t->rows[i].body==b){memmove(t->rows+i,t->rows+i+1,(t->count-i-1)*sizeof *t->rows);--t->count;t->rows[t->count]=(MarvelClassCameraTarget){0};return true;}}
    return true;
}
static bool eligible(MarvelStage01ProductCameraTargets*t,MarvelStage01DetachedBody*b,bool*out)
{
    *out=false;
    /* Original Player.IsActiveHero: Active, state != WaitPlayerInfo(0),
     * actual playerInfo and same current source HeroIndex. ShouldCameraTarget
     * ultimately requires IsActivePlayerObject (=same plus HP>0). The
     * earlier IsDead/Knockdown clause cannot make HP<=0 eligible:
     * original DamageTaker.IsDead is HP<=0, exact final predicate. */
    if(!b->player.c.obj.active||b->player.c.state==MARVEL_NATIVE_SOURCE_WAIT_PLAYER_INFO||!b->player_info)return true;
    MarvelSourcePlayer*p=marvel_source_player(t->players,b->player_info);
    unsigned i=b->player.marvelPlayerIndex;
    if(!p||!p->live||!p->started||!p->hero_limit||i>=p->hero_limit||i>=MARVEL_SOURCE_HERO_LIMIT||
       !p->heroes[i].id||p->heroes[i].id!=b->fixed_hero)return false;
    if(p->current_hero!=i)return true;
    if(!b->fixed_health.installed||b->fixed_health.participant!=p->id||b->fixed_health.hero_info!=b->fixed_hero||b->fixed_health.fixed_index!=i)return false;
    int32_t hp,recover,max;
    if(!marvel_source_hero_health(t->players,p->id,b->fixed_hero,&hp,&recover,&max))return false;
    *out=hp>0;return true;
}
bool marvel_stage01_product_camera_average_targets(MarvelStage01ProductCameraTargets*t,float*x,float*y,size_t*n)
{
    MarvelClassCameraState state;MarvelCommonContext context;
    if(!x||!y||!n||!current(t,&state)||!marvel_stage01_product_common_read_context(t->common,&context))return false;
    float minx=t->camera->obj.pos.x+state.width/state.zoom*.5f,maxx=minx;
    float miny=t->camera->obj.pos.y+state.height/state.zoom*.5f,maxy=miny;
    size_t count=0;
    for(size_t i=0;i<t->count;i++){
        MarvelClassCameraTarget*v=t->rows+i;
        if(!target(t,v))return fail(t);
        MarvelStage01DetachedBody*b=v->body;bool use;
        if(!eligible(t,b,&use))return fail(t);if(!use)continue;
        MarvelStage01NativeCommonActor*a=&b->common;
        if(!marvel_stage01_common_actor_is_live(a))return fail(t);
        /* Source GameObject2d.CameraFollowPosition actual nullable
         * backing field, else owner.Position. Original body rectangle
         * center is signed integral point, then source 3D floor correction. */
        Vec3 p=a->camera_follow_position_present?a->camera_follow_position:b->player.c.obj.pos;
        if(a->body_present){
            BodyBox box=b->player.c.box;
            p.x+=(float)((int64_t)box.x+box.w/2);p.y+=(float)((int64_t)box.y+box.h/2);
            if(context.scene_is3d)p.y-=a->floor_height_ignoring_pits;
        }
        if(!finite3(p))return fail(t);
        if(!count)minx=maxx=p.x,miny=maxy=p.y;
        else{if(p.x<minx)minx=p.x;if(p.x>maxx)maxx=p.x;if(p.y<miny)miny=p.y;if(p.y>maxy)maxy=p.y;}
        ++count;
    }
    *x=(minx+maxx)*.5f;*y=(miny+maxy)*.5f;*n=count;return isfinite(*x)&&isfinite(*y);
}
static bool size_zoom(void*u,const CameraObject*camera,float*w,float*h,float*z)
{
    MarvelStage01ProductCameraTargets*t=u;MarvelClassCameraState state;
    if(!current(t,&state)||camera!=t->camera)return false;*w=state.width;*h=state.height;*z=state.zoom;return true;
}
bool marvel_stage01_product_camera_visible_rect(void*u,const Scene*s,Rect rect,bool*out)
{
    MarvelStage01ProductCameraTargets*t=u;MarvelClassCameraState state;
    if(!current(t,&state)||s!=t->room->scene||!out)return false;
    MarvelStage01CameraBoundsOwner bounds={t->registry,t,size_zoom};
    return marvel_stage01_camera_source_visible_rect(&bounds,s,rect,out);
}
bool marvel_stage01_product_camera_collision_bounds(void*u,const Scene*s,Rect*screen,Rect*collide,bool*permit,bool*force)
{
    MarvelStage01ProductCameraTargets*t=u;MarvelClassCameraState state;
    if(!current(t,&state)||s!=t->room->scene)return false;
    MarvelStage01CameraBoundsOwner bounds={t->registry,t,size_zoom};
    return marvel_stage01_camera_source_bounds(&bounds,s,screen,collide,permit,force);
}
