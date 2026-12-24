#include "marvel_stage01_product_room_session.h"
#include "marvel_stage01_product_collision_session.h"
/* Max R22 exact production source per-actor CP.Init implementation. */
extern bool marvel_stage01_product_cinematics_init_actor(MarvelStage01ProductCinematicOwner*,MarvelStage01Id);
static bool fail(MarvelStage01ProductRoomSession*o){if(o)o->failed=true;return false;}
static bool live(const MarvelStage01ProductRoomSession*o,const MarvelStage01RoomOwner*r)
{
    return o&&o->configured&&!o->failed&&!o->revoked&&r==&o->room&&!r->failed&&r->phase!=MARVEL_STAGE01_ROOM_CLASS_PROOF&&
       o->launch&&o->launch->room==r&&o->common&&!o->common->class_only;
}
static bool source_selection(void*u,MarvelStage01SelectionVisit*v)
{MarvelStage01ProductRoomSession*o=u;return o&&live(o,&o->room)&&marvel_stage01_product_story_launch_selection(o->launch,v);}
static bool launch_ready(void*u,const MarvelStage01SelectionVisit*v)
{MarvelStage01ProductRoomSession*o=u;return o&&live(o,&o->room)&&marvel_stage01_product_story_launch_ready(o->launch,v);}
static bool level_ready(void*u,const MarvelStage01RoomOwner*r,const void*b,size_t n)
{MarvelStage01ProductRoomSession*o=u;return live(o,r)&&marvel_stage01_product_story_launch_level(o->launch,r,b,n);}
static bool scene_identity(void*u,MarvelStage01RoomOwner*r,MarvelStage01Id*out)
{MarvelStage01ProductRoomSession*o=u;return live(o,r)&&o->services->read_scene_identity(o->services->ctx,r,out)&&out&&*out;}
static bool active_scene(void*u,MarvelStage01Id*out)
{MarvelStage01ProductRoomSession*o=u;return o&&live(o,&o->room)&&marvel_stage01_product_common_read_active(o->common,out);}
static bool resources(void*u,MarvelStage01RoomOwner*r)
{
    MarvelStage01ProductRoomSession*o=u;
    if(!live(o,r)||o->resources_bound||r->phase!=MARVEL_STAGE01_ROOM_STAGED||!o->launch->profile_owned||
       !o->launch->settings.admitted||r->scene->objectCount||!o->services->prepare_original_resources(o->services->ctx,o,r))return fail(o);
    if(!o->collision||!o->collision->prepared||o->collision->room!=r||o->collision->common!=o->common||
       &o->collision->logical!=o->invalidation||o->collision->registry!=o->actors->registry||
       !o->actors->prepared||o->actors->room!=r||o->actors->common!=o->common||!o->common->room||o->common->room!=r||
       o->actors->registry->class_proof||!o->wave->configured||o->wave->room!=r||o->wave->registry!=o->actors->registry||
       o->wave->factory!=&o->actors->eager->factory||!o->frame->configured||o->frame->room!=r||o->frame->wave!=o->wave||
       !o->frame_router->prepared||o->frame_router->room!=r||o->frame_router->frame!=o->frame||
       o->frame->source!=marvel_stage01_product_actor_frame_router_ops(o->frame_router)||
       !o->invalidation->prepared||o->invalidation->common!=o->common||o->invalidation->registry!=o->actors->registry||
       r->scene->nativeMembership!=&r->membership||r->membership.originalInvalidationOps!=&o->invalidation->native)return fail(o);
    /* Actual source-only native hooks installed before any physical
       source shell. Source owners, not stock frame/wave substitute. */
    if(r->membership.originalWaveOps!=&o->wave->native&&
       (!sceneInstallOriginalWaveOps(r->scene,&o->wave->native)||r->membership.originalWaveOps!=&o->wave->native))return fail(o);
    if(r->membership.originalFrameOps!=&o->frame->native&&
       (!sceneInstallOriginalFrameOps(r->scene,&o->frame->native)||r->membership.originalFrameOps!=&o->frame->native))return fail(o);
    o->frame_router->collision=o->collision;
    o->resources_bound=true;return true;
}
static bool visual(void*u,MarvelStage01RoomOwner*r,size_t i,const LvlObject*row,SceneObject*b)
{MarvelStage01ProductRoomSession*o=u;return live(o,r)&&o->resources_bound&&o->services->bind_visual(o->services->ctx,r,i,row,b);}
static bool draw_finish(void*u,MarvelStage01RoomOwner*r)
{MarvelStage01ProductRoomSession*o=u;return live(o,r)&&o->resources_bound&&o->services->finish_draw(o->services->ctx,r);}
static bool construct(void*u,MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,const MarvelStage01TypedActor*a,const LvlObject*row,SceneObject**out)
{MarvelStage01ProductRoomSession*o=u;return live(o,r)&&o->resources_bound&&marvel_stage01_product_room_actor_construct(o->actors,r,j,a,row,out);}
static bool qualify(void*u,const MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,const MarvelStage01TypedActor*a,const SceneObject*b)
{MarvelStage01ProductRoomSession*o=u;return live(o,r)&&o->resources_bound&&marvel_stage01_product_room_actor_qualify(o->actors,r,j,a,b);}
static bool typed(void*u,MarvelStage01RoomOwner*r)
{
    MarvelStage01ProductRoomSession*o=u;
    if(!live(o,r)||!o->resources_bound||o->typed_bound||r->phase!=MARVEL_STAGE01_ROOM_FACTORY_BOUND||
       !o->services->prepare_cinematic_backing(o->services->ctx,o->actors->cinematics,r)||
       !marvel_stage01_product_room_actors_bind(o->actors)||
       !marvel_stage01_product_cinematics_prepare(o->actors->cinematics)||
       !marvel_stage01_product_room_phase_prepare(&o->phases,r,o->common,o->actors->registry,o->phase_source))return fail(o);
    o->phases.collision=o->collision;
    o->typed_bound=true;return true;
}
static bool verify_cp(void*u,const MarvelStage01RoomOwner*r,bool ready)
{MarvelStage01ProductRoomSession*o=u;return live(o,r)&&o->typed_bound&&marvel_stage01_product_cinematics_verify(o->actors->cinematics,ready);}
static bool cp_init(void*u,MarvelStage01RoomOwner*r,MarvelSceneIdentity id)
{MarvelStage01ProductRoomSession*o=u;return live(o,r)&&o->typed_bound&&marvel_stage01_product_cinematics_init_actor(o->actors->cinematics,id);}
static bool camera_reset(void*u,MarvelStage01RoomOwner*r,CameraObject*c)
{MarvelStage01ProductRoomSession*o=u;return live(o,r)&&o->typed_bound&&marvel_stage01_product_camera_runtime_reset(o->actors->camera,r,c);}
static bool owns_context(void*u,const MarvelStage01RoomOwner*r)
{MarvelStage01ProductRoomSession*o=u;return live(o,r)&&o->typed_bound&&marvel_stage01_product_room_phase_owns_context(&o->phases,r);}
static bool phase(void*u,MarvelStage01RoomOwner*r,MarvelStage01RoomSourcePhase p)
{
    MarvelStage01ProductRoomSession*o=u;
    if(!owns_context(o,r))return fail(o);
    if(p==MARVEL_ROOM_RESET_DAMAGE_DISPLAY_AND_COLLISIONS&&!marvel_stage01_product_room_actors_verify(o->actors))return fail(o);
    /* Actual camera cleared source target list after source Camera.Reset,
       before original Scene.Reset.SpawnPlayers can call Player.Reset.
       The real selected PlayerManager is the same owner from launch. */
    if(p==MARVEL_ROOM_RESET_SPAWN_PLAYERS&&!marvel_stage01_product_camera_runtime_targets(o->actors->camera,o->target_rows,o->target_capacity))return fail(o);
    return marvel_stage01_product_room_phase_visit(&o->phases,r,p)||fail(o);
}
static bool texture(void*u,MarvelStage01RoomOwner*r,size_t ordinal,const MarvelStage01TypedActor*a,MarvelStage01SourceActorVisit v)
{MarvelStage01ProductRoomSession*o=u;return owns_context(o,r)&&marvel_stage01_product_room_actor_texture(o->actors,r,ordinal,a,v);}
static bool refresh(void*u,MarvelStage01RoomOwner*r,size_t ordinal,const MarvelStage01TypedActor*a,SceneObject*b,MarvelSceneIdentity id)
{MarvelStage01ProductRoomSession*o=u;return owns_context(o,r)&&marvel_stage01_product_room_actor_refresh(o->actors,r,ordinal,a,b,id);}
static bool init(void*u,MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,SceneObject*b,MarvelSceneIdentity id)
{MarvelStage01ProductRoomSession*o=u;return owns_context(o,r)&&marvel_stage01_product_room_actor_init(o->actors,r,j,b,id);}
static bool dispatch(void*u,MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,SceneObject*b,MarvelSceneIdentity id,MarvelStage01SourceActorVisit v,bool*handled)
{MarvelStage01ProductRoomSession*o=u;return owns_context(o,r)&&marvel_stage01_product_room_actor_visit(o->actors,r,j,b,id,v,handled);}
static bool qualify_visit(void*u,MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,const SceneObject*b,MarvelStage01SourceActorVisit v,bool*vt)
{MarvelStage01ProductRoomSession*o=u;return owns_context(o,r)&&marvel_stage01_product_room_actor_qualify_visit(o->actors,r,j,b,v,vt);}
static bool verify_visit(void*u,MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,const SceneObject*b,MarvelStage01SourceActorVisit v)
{MarvelStage01ProductRoomSession*o=u;return owns_context(o,r)&&marvel_stage01_product_room_actor_verify_visit(o->actors,r,j,b,v);}
static bool empty_visit(void*u,MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,const SceneObject*b,MarvelStage01SourceActorVisit v)
{MarvelStage01ProductRoomSession*o=u;return owns_context(o,r)&&marvel_stage01_product_room_actor_empty_visit(o->actors,r,j,b,v);}
static bool classify_dynamic(void*u,MarvelStage01RoomOwner*r,SceneObject*b,uint64_t life,bool*appended)
{MarvelStage01ProductRoomSession*o=u;return owns_context(o,r)&&marvel_stage01_product_room_actor_classify_dynamic(o->actors,r,b,life,appended);}
static bool dynamic_visible(void*u,MarvelStage01RoomOwner*r,SceneObject*b,uint64_t life)
{MarvelStage01ProductRoomSession*o=u;return owns_context(o,r)&&marvel_stage01_product_room_actor_dynamic_visibility(o->actors,r,b,life);}
static bool run_lifecycle(void*u,MarvelStage01RoomOwner*r)
{
    MarvelStage01ProductRoomSession*o=u;
    if(!owns_context(o,r)||o->lifecycle_done||
       !marvel_stage01_original_room_lifecycle_run(&o->original,r,&o->actors->eager->factory,&o->lifecycle_ops)||
       !marvel_stage01_product_room_actors_verify(o->actors)||!o->actors->camera->targets_bound||
       !o->collision||!o->collision->reset_done||!o->original.done||o->original.init_count!=417||o->original.reset_count!=417||
       o->original.postreset_count!=417||o->original.visibility_count!=417)return fail(o);
    o->lifecycle_done=true;return true;
}
static bool publish(void*u,MarvelStage01RoomOwner*r)
{
    MarvelStage01ProductRoomSession*o=u;
    if(!live(o,r)||!o->lifecycle_done||o->published||r->phase!=MARVEL_STAGE01_ROOM_READY||
       !o->services->finish_original_stage(o->services->ctx,r)||
       !marvel_stage01_product_actor_frame_router_ready(o->frame_router,&o->actors->camera->blocks,o->actors->cinematics,o->wave,o->starting_wave)||
       !o->services->publish_original_context(o->services->ctx,r))return fail(o);
    o->published=true;return true;
}
static void revoke(void*u,MarvelStage01RoomOwner*r)
{MarvelStage01ProductRoomSession*o=u;if(o&&r==&o->room&&!o->revoked){o->revoked=true;o->services->revoke_original_context(o->services->ctx,r);}}
bool marvel_stage01_product_room_session_configure(MarvelStage01ProductRoomSession*o,const MarvelStage01RoomPlan*p,const MarvelStage01RoomStorage*s,
    MarvelStage01ProductStoryLaunchOwner*l,MarvelStage01ProductCommonOwner*c,MarvelStage01ProductRoomActors*a,
    MarvelStage01OriginalWaveOwner*w,MarvelStage01OriginalFrameOwner*f,MarvelStage01ProductActorFrameRouter*router,
    MarvelStage01LogicalInvalidationOwner*inv,const MarvelStage01OriginalStartingWaveOps*start,
    const MarvelStage01ProductRoomPhaseHooks*ph,const MarvelStage01ProductRoomSessionServices*h,
    MarvelClassCameraTarget*targets,size_t cap)
{
    if(!o||o->configured||!p||!s||!l||l->room!=&o->room||!c||!a||!w||!f||!router||!inv||!start||!ph||!h||
       !h->read_scene_identity||!h->prepare_original_resources||!h->bind_visual||!h->finish_draw||
       !h->prepare_cinematic_backing||!h->finish_original_stage||!h->publish_original_context||!h->revoke_original_context||!targets||!cap)return false;
    o->launch=l;o->common=c;o->actors=a;o->wave=w;o->frame=f;o->frame_router=router;o->invalidation=inv;o->starting_wave=start;
    o->phase_source=ph;o->services=h;o->target_rows=targets;o->target_capacity=cap;
    o->room_ops=(MarvelStage01RoomOps){.ctx=o,.read_stage_selection=source_selection,.read_original_launch_ready=launch_ready,
       .qualify_native_level=level_ready,.prepare_original_resources=resources,.bind_original_actor_visual=visual,.finish_original_draw=draw_finish,
       .qualify_native_actor=qualify,.construct_original_actor=construct,.read_scene_identity=scene_identity,.read_active_scene=active_scene,
       .prepare_typed_actors=typed,.verify_original_cinematics=verify_cp,.init_original_cinematic_actor=cp_init,.reset_original_camera=camera_reset,
       .run_original_room_lifecycle=run_lifecycle,.publish_original_room=publish,.revoke_original_room=revoke};
    o->lifecycle_ops=(MarvelStage01OriginalRoomLifecycleOps){.ctx=o,.owns_context=owns_context,.phase=phase,.texture_visit=texture,
       .set_original_reset_scene=refresh,.other_init=init,.dispatch_original_actor_visit=dispatch,.qualify_actor_visit=qualify_visit,
       .verify_actor_visit=verify_visit,.prove_original_empty_visit=empty_visit,.classify_dynamic_visibility=classify_dynamic,
       .visit_dynamic_visibility=dynamic_visible};
    if(!marvel_stage01_room_owner_configure(&o->room,p,&o->room_ops,s))return fail(o);
    o->configured=true;return true;
}

bool marvel_stage01_product_room_session_bind_collision(MarvelStage01ProductRoomSession*o,MarvelStage01ProductCollisionSession*c)
{
    if(!o||!o->configured||o->failed||o->resources_bound||o->collision||!c||c->prepared||o->invalidation!=&c->logical||
       o->room.storage.sound_ops==NULL||o->room.storage.sound_ops->body_lifecycle!=&c->triggers.lifecycle)return false;
    o->collision=c;return true;
}
