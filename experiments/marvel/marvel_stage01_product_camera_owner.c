#include "marvel_stage01_product_camera_owner.h"
#include <math.h>
#include <string.h>
static bool fail(MarvelStage01ProductCameraOwner*o){if(o)o->failed=true;return false;}
static bool live(const MarvelStage01ProductCameraOwner*o)
{
    return o&&o->prepared&&!o->failed&&o->room&&!o->room->failed&&o->registry&&o->registry->room==o->room&&
       !o->registry->class_proof&&o->room->phase>=MARVEL_STAGE01_ROOM_FACTORY_BOUND&&o->room->phase<=MARVEL_STAGE01_ROOM_PUBLISHED&&
       o->room->scene&&o->room->scene_id&&o->room->selection.original_story_handoff&&o->camera&&o->camera==o->room->camera&&
       o->member&&o->member==o->room->camera_id&&o->emitted<o->room->receipt_count&&
       o->room->plan->joins[o->emitted].source_ordinal==15&&o->source==o->room->plan->catalog->objects+15&&
       o->room->storage.receipts[o->emitted].admitted_row==o->row&&o->room->storage.receipts[o->emitted].actor_id==o->member&&
       marvel_stage01_room_verify_actor_join(o->room,o->room->scene,o->emitted,o->row,&o->camera->obj);
}
bool marvel_stage01_product_camera_qualify_shell(const MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,
    const MarvelStage01TypedActor*a,const SceneObject*b)
{
    if(!r||r->failed||r->phase!=MARVEL_STAGE01_ROOM_STAGED||!r->scene||!r->plan||!r->plan->admission||!j||
       j->source_ordinal!=15||j->emitted_index>=r->plan->join_count||j!=r->plan->joins+j->emitted_index||
       a!=r->plan->catalog->objects+15||a->type!=MARVEL_COOKED_STAGE_BEATEMUP_CAMERA||
       !marvel_cooked_string_equals(a->common.name,"BeatEmUpCamera")||!b||b->initialized||b->kind!=OBJ_CAMERA||
       !b->name||!marvel_cooked_string_equals(a->common.name,b->name)||b->pooled||b->transient||!b->vt||
       b->index<0||b->index>=r->scene->objectCount||r->scene->objects[b->index]!=b)return false;
    const LvlHeader*h=r->plan->admission->admitted;
    if(!h)return false;
    const LvlObject*row=(const LvlObject*)((const uint8_t*)h+h->objectsOffset)+j->emitted_index;
    return row->kind==LVL_OBJ_CAMERA&&b->startActive==a->common.starts_active&&b->initialPos.x==a->common.x&&
      b->initialPos.y==a->common.y&&b->initialPos.z==a->common.z&&b->pos.x==b->initialPos.x&&
      b->pos.y==b->initialPos.y&&b->pos.z==b->initialPos.z&&!((const CameraObject*)b)->productReset;
}
bool marvel_stage01_product_camera_prepare(MarvelStage01ProductCameraOwner*o,MarvelStage01RoomOwner*r,
    MarvelStage01SourceRegistry*reg,MarvelStage01ClassCamBlocks*blocks,const MarvelStage01ClassCameraOps*ops)
{
    if(!o||o->prepared||!r||r->phase!=MARVEL_STAGE01_ROOM_FACTORY_BOUND||r->failed||!r->camera||r->camera->obj.initialized||
       !r->camera_id||!reg||reg->room!=r||reg->class_proof||!blocks||blocks->proof||blocks->room!=r||blocks->count!=16||
       !ops||!ops->link_original_camera||!ops->reset_original_base||!ops->owns_original_base_reset||!ops->allow_start_without_authority)return false;
    size_t i=0;while(i<r->receipt_count&&r->storage.receipts[i].actor_id!=r->camera_id)++i;
    if(i==r->receipt_count||r->plan->joins[i].source_ordinal!=15)return false;
    *o=(MarvelStage01ProductCameraOwner){.room=r,.registry=reg,.blocks=blocks,.ops=ops,.camera=r->camera,
      .source=r->plan->catalog->objects+15,.row=r->storage.receipts[i].admitted_row,.member=r->camera_id,.emitted=i,.prepared=true};
    return live(o)||fail(o);
}
bool marvel_stage01_product_camera_init(MarvelStage01ProductCameraOwner*o,SceneObject*b,MarvelSceneIdentity id)
{
    if(!live(o)||o->room->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||o->initialized||
       id!=o->member||b!=&o->camera->obj||b->initialized||!marvel_stage01_source_registry_active_scene(o->registry,o->room->scene))return fail(o);
    const MarvelStage01TypedActor*w=o->room->plan->catalog->objects+16;SceneObject*body=NULL;
    const MarvelStage01SourceRegistryRow*v=NULL;
    if(w->type!=MARVEL_COOKED_STAGE_WAYPOINTS||!marvel_stage01_source_registry_read(o->registry,w->common.id,&body)||!body||
       body->kind!=OBJ_MARVEL_WAYPOINT_CONTAINER||!marvel_stage01_source_registry_find_body(o->registry,body,&v)||!v||
       v->source!=w||!marvel_stage01_native_scene_role_member((MarvelStage01NativeSceneRole*)body,o->room->scene,&o->room->identities,v->member_id))return fail(o);
    o->waypoints=(const MarvelStage01NativeSceneRole*)body;
    /* Original BeatEmUpCamera.Init resolves Waypoint, then GameCamera2d
       sets Position zero and reaches source GameObject2d.Init. */
    b->pos=(Vec3){0};
    if(!marvel_stage01_plain_role_base_init(b,&o->base))return fail(o);
    const int32_t ids[]={15,16,30,67,68};
    for(size_t i=0;i<5;++i)if(!o->ops->link_original_camera(o->ops->ctx,o->camera,o->member,ids[i]))return fail(o);
    o->initialized=true;return true;
}
static bool authorize_repeat(void*u,const CameraObject*a,const Scene*s,unsigned visit)
{
    MarvelStage01ProductCameraOwner*o=u;
    return live(o)&&a==o->camera&&s==o->room->scene&&visit==2&&o->room->repeated_reset_running&&
       o->owns_repeat&&o->owns_repeat(o->repeat_ctx,o->room,visit);
}
bool marvel_stage01_product_camera_begin_repeat(MarvelStage01ProductCameraOwner*o,void*ctx,bool(*owns)(void*,const MarvelStage01RoomOwner*,unsigned))
{
    if(!live(o)||!o->room->repeated_reset_running||o->room->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||
       !o->reset_complete||!ctx||!owns||o->owns_repeat||o->camera->productResetCount!=1||
       o->reset_registry_generation==o->registry->generation||!owns(ctx,o->room,2))return false;
    o->repeat_ctx=ctx;o->owns_repeat=owns;
    return cameraObjectAllowOriginalRepeatReset(o->camera,o->room->scene,o,authorize_repeat)||fail(o);
}
bool marvel_stage01_product_camera_reset(void*u,MarvelStage01RoomOwner*r,CameraObject*a)
{
    MarvelStage01ProductCameraOwner*o=u;
    if(!live(o)||r!=o->room||r->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||!o->initialized||
       a!=o->camera||!a->productResetRunning||a->cutscene||r->scene->cameraInCutscene||
       !marvel_stage01_source_registry_active_scene(o->registry,r->scene)||!o->waypoints||
       !marvel_stage01_native_waypoint_matches_camera(o->waypoints,r->scene->camera))return fail(o);
    const bool again=o->reset_entered;
    if(again&&(!o->reset_complete||!o->owns_repeat||!r->repeated_reset_running||a->productResetCount!=1||
       o->reset_registry_generation==o->registry->generation||!o->owns_repeat(o->repeat_ctx,r,2)))return fail(o);
    if(!again&&a->productResetCount)return fail(o);
    Scene*s=r->scene;StageCamera*k=s->camera;o->reset_entered=true;o->reset_complete=false;
    if(a->obj.pos.x!=a->obj.initialPos.x||a->obj.pos.y!=a->obj.initialPos.y||a->obj.pos.z!=a->obj.initialPos.z||
       !o->ops->reset_original_base(o->ops->ctx,a,s,&o->state)||!o->ops->owns_original_base_reset(o->ops->ctx,a,s,&o->state)||
       !o->state.reset_generation||o->state.width!=480.f||o->state.height!=270.f||o->state.zoom!=1.f||
       o->state.forced_spawn_position.x||o->state.forced_spawn_position.y||o->state.forced_spawn_position.z||
       o->state.movement_taken_over||k->takenOver)return fail(o);
    cameraSetPosition(k,a->obj.initialPos.x,a->obj.initialPos.y);a->obj.pos=(Vec3){k->x,k->y,0};
    k->pathRatio=0.f;k->dragRatio=-1.f;k->dragSegment=0;
    const MarvelStage01TypedCatalog*cat=r->plan->catalog;
    size_t n=0;
    for(int i=0;i<s->objectCount;++i){
        SceneObject*body=s->objects[i];if(body->kind!=OBJ_CAMBLOCK)continue;
        const MarvelStage01ClassCamBlock*b=NULL;
        for(size_t j=0;j<o->blocks->count;++j)if(body==&o->blocks->blocks[j].body.obj){if(b)return fail(o);b=o->blocks->blocks+j;}
        if(!b||!b->init_done||++n>16)return fail(o);
        if(b->body.data->triggerPoint==2&&b->body.data->waveCount>0&&b->body.waves[0].startActive){
            int group=b->body.waves[0].group;if(group<0||(size_t)group>=cat->group_count)return fail(o);
            const MarvelStage01TypedGroup*g=cat->groups+group;
            for(size_t j=0;j<g->member_count;++j){
                SceneObject*receiver=NULL;const MarvelStage01SourceRegistryRow*v=NULL;
                if(!marvel_stage01_source_registry_read(o->registry,cat->members[g->first_member+j],&receiver)||!receiver)return fail(o);
                if(receiver->kind!=OBJ_CUTSCENE)continue;
                if(!marvel_stage01_source_registry_find_body(o->registry,receiver,&v)||!v||v->source!=cat->objects+74||
                   receiver!=&r->intro->proxy.obj||v->member_id!=r->intro_id||o->starting_permission_visits!=a->productResetCount||
                   !o->ops->allow_start_without_authority(o->ops->ctx,receiver,v->member_id))return fail(o);
                ++o->starting_permission_visits;
            }
        }
    }
    if(n!=16||o->starting_permission_visits!=a->productResetCount+1u||!marvel_stage01_room_reset_camera_queue(r,a))return fail(o);
    float tx=0.f,ty=0.f;size_t count=0;
    for(int i=0;i<s->objectCount;++i){
        SceneObject*body=s->objects[i];if(body->kind!=OBJ_MARVEL_PLAYER_SPAWN_POINT)continue;
        const MarvelStage01SourceRegistryRow*v=NULL;
        if(!marvel_stage01_source_registry_find_body(o->registry,body,&v)||!v||!v->source||
           v->source->type!=MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT||!v->member_id||!body->initialized||
           !marvel_stage01_native_scene_role_member((MarvelStage01NativeSceneRole*)body,s,&r->identities,v->member_id))return fail(o);
        tx+=body->pos.x;ty+=body->pos.y-body->pos.z;++count;
    }
    if(count!=4||k->waypointCount!=2||k->waypoints[0][1]!=k->waypoints[1][1]||!r->plan->original)return fail(o);
    tx/=(float)count;ty/=(float)count;
    const float ratio=cameraFlatRatio(k,tx,ty);if(!isfinite(ratio)||ratio<0.f||ratio>1.f)return fail(o);
    const float wx=k->waypoints[0][0]+ratio*(k->waypoints[1][0]-k->waypoints[0][0]),wy=k->waypoints[0][1];
    const float hx=o->state.width/o->state.zoom*.5f-r->plan->original->scene.offset_x,hy=o->state.height/o->state.zoom*.5f;
    k->forceReset=true;k->targetX=tx;k->targetY=ty;cameraSetPosition(k,wx-hx,wy-hy);
    a->obj.pos=(Vec3){k->x,k->y,0};
    if(!marvel_stage01_source_registry_set_initial_position(o->registry,&a->obj,a->obj.pos))return fail(o);
    k->destX=k->x;k->destY=k->y;o->reset_registry_generation=o->registry->generation;o->reset_complete=true;return true;
}
bool marvel_stage01_product_camera_verify(const MarvelStage01ProductCameraOwner*o,bool reset_ready)
{
    if(!live(o)||!o->initialized||!o->camera->obj.initialized||!o->base.has_focus||!o->waypoints)return false;
    if(!reset_ready)return !o->reset_entered;
    return o->reset_complete&&o->starting_permission_visits==o->camera->productResetCount&&o->camera->productQueueReady&&
        o->room->intro&&o->room->intro->sourceCanStartWithoutAuthority&&cameraObjectProductResetReady(o->camera,o->room->scene)&&
        o->ops->owns_original_base_reset(o->ops->ctx,o->camera,o->room->scene,&o->state);
}

bool marvel_stage01_product_camera_read_initial(void*u,const MarvelStage01RoomOwner*r,const CameraObject*c,MarvelStage01ClassCameraState*out)
{
    MarvelStage01ProductCameraOwner*o=u;
    if(!out||!o||r!=o->room||c!=o->camera||!marvel_stage01_product_camera_verify(o,true))return false;
    *out=o->state;return true;
}
