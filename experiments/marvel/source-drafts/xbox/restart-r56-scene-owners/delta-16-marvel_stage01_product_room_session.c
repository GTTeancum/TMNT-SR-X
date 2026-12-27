#include "marvel_stage01_product_room_session.h"
#include "marvel_stage01_product_collision_session.h"
#include "marvel_stage01_product_stage_context.h"
#include "marvel_stage01_product_stage_info_owner.h"
/* Max R22 exact production source per-actor CP.Init implementation. */
extern bool marvel_stage01_product_cinematics_init_actor(MarvelStage01ProductCinematicOwner*,MarvelStage01Id);
extern bool marvel_stage01_product_cinematics_begin_repeat(MarvelStage01ProductCinematicOwner*,uint64_t,void*,bool(*)(void*,const MarvelStage01RoomOwner*,uint64_t));
extern bool marvel_stage01_product_cinematics_finish_repeat(MarvelStage01ProductCinematicOwner*);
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
    if(!o->scene_info||!marvel_stage01_original_frame_bind_scene_info(o->frame,o->scene_info))return fail(o);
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
static bool owns_scene_info_occurrence(void*u,const MarvelStage01RoomOwner*r,MarvelStage01SceneInfoOccurrence occurrence,uint64_t visit,float dt)
{
    MarvelStage01ProductRoomSession*o=u;
    if(!live(o,r)||!o->scene_info||!o->phases.prepared||o->phases.scene_info!=o->scene_info)return false;
    if(occurrence==MARVEL_SCENE_INFO_POSTTICK)return o->published&&o->frame&&visit==o->frame->frames_completed+1&&
       marvel_stage01_original_frame_phase_current(o->frame,r->scene,MARVEL_FRAME_SCENE_INFO_POSTTICK,dt);
    if(dt!=0||!marvel_stage01_product_room_phase_owns_context(&o->phases,r))return false;
    if(occurrence==MARVEL_SCENE_INFO_INIT)return visit==1&&o->phases.phase_count==MARVEL_ROOM_INIT_CAMERAS_AND_SCENE_INFO&&
       o->phases.reset_visits==1&&o->original.original_reset_visits==1;
    return occurrence==MARVEL_SCENE_INFO_RESET&&o->phases.phase_count==MARVEL_ROOM_RESET_SCENE_INFO_AND_GAME_INFO&&
       visit==o->phases.reset_visits+1;
}
bool marvel_stage01_product_room_session_owns_stage_room_visit(void*u,const MarvelStage01RoomOwner*r,unsigned occurrence,unsigned visit)
{
    MarvelStage01ProductRoomSession*o=u;
    if(!o||!o->stage_room_info||!o->scene_info||o->scene_info->stage_room!=o->stage_room_info)return false;
    if(occurrence==MARVEL_SOURCE_SCENE_INFO_RESET)
       return owns_scene_info_occurrence(o,r,MARVEL_SCENE_INFO_RESET,visit,0);
    if(occurrence==MARVEL_SOURCE_SCENE_INFO_INIT)
       return owns_scene_info_occurrence(o,r,MARVEL_SCENE_INFO_INIT,visit,0);
    return false; /* actual StageContext focus source tail owns other visits */
}
static bool owns_scene_info_players(void*u,const MarvelStage01ProductGlobalData*g,const MarvelSourcePlayerManager*m)
{
    MarvelStage01ProductRoomSession*o=u;
    return o&&live(o,&o->room)&&g&&g==o->scene_info_global&&m==&g->players&&g->players_ready&&
       m->id==g->player_manager&&m->catalog==&g->catalog&&marvel_source_players_owns_constructor(m,m->id,false);
}
static bool typed(void*u,MarvelStage01RoomOwner*r)
{
    MarvelStage01ProductRoomSession*o=u;
    if(!live(o,r)||!o->resources_bound||o->typed_bound||r->phase!=MARVEL_STAGE01_ROOM_FACTORY_BOUND||!o->scene_info||!o->stage_room_info||
       !o->services->prepare_cinematic_backing(o->services->ctx,o->actors->cinematics,r)||
       !marvel_stage01_product_room_actors_bind(o->actors)||
       !marvel_stage01_product_cinematics_prepare(o->actors->cinematics)||
       !marvel_stage01_product_room_phase_prepare(&o->phases,r,o->common,o->actors->registry,o->phase_source)||
       !marvel_stage01_product_scene_info_prepare_stage_room(o->scene_info,r,o->scene_info_global,o->stage_room_info,&o->scene_info_source))return fail(o);
    o->phases.collision=o->collision;o->phases.scene_info=o->scene_info;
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
static bool owns_outer_repeat(void*u,const MarvelStage01RoomOwner*r,unsigned visit)
{
    MarvelStage01ProductRoomSession*o=u;
    return live(o,r)&&o->repeat_source&&visit==2&&o->lifecycle_done&&!o->published&&!o->repeat_done&&
      o->repeat_source->owns_outer_stage_reset(o->repeat_source->ctx,r,visit);
}
static bool owns_inner_repeat(void*u,const MarvelStage01RoomOwner*r,uint64_t visit)
{return visit==2&&owns_outer_repeat(u,r,2)&&r->repeated_reset_running;}
static bool owns_lifecycle_repeat(void*u,const MarvelStage01RoomOwner*r,size_t visit)
{return visit==2&&owns_inner_repeat(u,r,2);}
static bool remove_actual_transients(MarvelStage01ProductRoomSession*o)
{
    MarvelStage01RoomOwner*r=&o->room;Scene*s=r->scene;MarvelStage01SourceRegistry*g=o->actors->registry;
    const MarvelStage01ProductRoomRepeatSource*h=o->repeat_source;
    if(!owns_inner_repeat(o,r,2)||!h->owns_layer_base_reset(h->ctx,r)||!o->phases.repeat_registry.done)return false;
    for(int i=s->objectCount;i-->0;){
        SceneObject*b=s->objects[i];const MarvelStage01SourceRegistryRow*v=NULL;bool saveable=false;
        if(!marvel_stage01_source_registry_find_body(g,b,&v)||!v||!h->read_saveable(h->ctx,r,v,&saveable))return false;
        if(saveable){if(v->external||v->pooled||b->transient)return false;continue;}
        if(!v->external&&!v->pooled)return false;
        const MarvelStage01SourceRegistryRow old=*v;
        const int previous=s->objectCount;SceneObject*again=NULL;
        /* External registry tag identifies owner; source PoolObject is
           the actual body's retained source field, not registry row category. */
        const bool pooled=b->pooled;
        if(old.pooled&&!pooled)return false;
        bool ok=pooled?h->unspawn_pooled(h->ctx,r,&old):h->uninit_nonpooled(h->ctx,r,&old);
        if(!ok||s->objectCount!=previous-1||marvel_scene_identity_resolve(&r->identities,old.member_id,&again)||
           marvel_stage01_source_registry_find_body(g,b,&v))return false;
        if(pooled){if(b->index!=-1||!b->disposed||b->active)return false;++o->repeated_unspawns;}
        else ++o->repeated_uninits;
    }
    return g->count==417&&s->objectCount==412&&marvel_stage01_source_registry_ready(g)&&h->finish_transient_removal(h->ctx,r);
}
static bool phase(void*u,MarvelStage01RoomOwner*r,MarvelStage01RoomSourcePhase p)
{
    MarvelStage01ProductRoomSession*o=u;
    if(!owns_context(o,r))return fail(o);
    if(p==MARVEL_ROOM_RESET_DAMAGE_DISPLAY_AND_COLLISIONS&&!marvel_stage01_product_room_actors_verify(o->actors))return fail(o);
    /* Actual camera cleared source target list after source Camera.Reset,
       before original Scene.Reset.SpawnPlayers can call Player.Reset.
       The real selected PlayerManager is the same owner from launch. */
    if(p==MARVEL_ROOM_RESET_SPAWN_PLAYERS&&!marvel_stage01_product_camera_runtime_targets(o->actors->camera,o->target_rows,o->target_capacity))return fail(o);
    if(!marvel_stage01_product_room_phase_visit(&o->phases,r,p))return fail(o);
    if(r->repeated_reset_running){
        if(p==MARVEL_ROOM_RESET_GO_LAYER_BASE_AND_REMOVE_TRANSIENTS){
            if(!remove_actual_transients(o)||!marvel_stage01_product_room_actors_begin_repeat(o->actors,o,owns_outer_repeat)||
               !marvel_stage01_product_camera_runtime_begin_repeat(o->actors->camera,o,owns_outer_repeat)||
               !marvel_stage01_product_cinematics_begin_repeat(o->actors->cinematics,2,o,owns_inner_repeat))return fail(o);
        }else if(p==MARVEL_ROOM_RESET_GO_LAYER_RESET_OVERLAYS&&
           !marvel_stage01_product_cinematics_finish_repeat(o->actors->cinematics))return fail(o);
    }
    return true;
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
       !o->collision||!o->collision->reset_done||!o->original.done||!marvel_stage01_product_scene_info_owns(o->scene_info,r,1)||o->original.init_count!=417||o->original.reset_count!=417||
       o->original.postreset_count!=417||o->original.visibility_count!=417)return fail(o);
    o->lifecycle_done=true;return true;
}
static bool publish(void*u,MarvelStage01RoomOwner*r)
{
    MarvelStage01ProductRoomSession*o=u;
    if(!live(o,r)||!o->lifecycle_done||o->repeat_done||r->original_scene_reset_visits!=1||o->published||r->phase!=MARVEL_STAGE01_ROOM_READY||
       !o->services->finish_original_stage(o->services->ctx,r)||!o->repeat_done||r->original_scene_reset_visits!=2||
       r->phase!=MARVEL_STAGE01_ROOM_READY||r->repeated_reset_running||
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

bool marvel_stage01_product_room_session_bind_scene_info(MarvelStage01ProductRoomSession*o,MarvelStage01ProductSceneInfoOwner*s,
    MarvelStage01ProductGlobalData*g,MarvelProductOriginalTypeRegistry*t,uint64_t*serial)
{
    if(!o||!o->configured||o->failed||o->resources_bound||o->scene_info||!s||s->prepared||!g||!t||!serial||
       !t->globals||t->globals->data!=g||t->serial!=serial||g->generation!=t->generation)return false;
    o->scene_info=s;o->scene_info_global=g;o->scene_info_types=t;o->scene_info_serial=serial;
    o->scene_info_source=(MarvelStage01ProductSceneInfoSource){o,owns_scene_info_occurrence,owns_scene_info_players};
    return true;
}

bool marvel_stage01_product_room_session_bind_stage_room_info(MarvelStage01ProductRoomSession*o,MarvelStage01ProductSceneInfoOwner*s,
    MarvelStage01ProductStageInfoOwner*t,MarvelStage01ProductGlobalData*g)
{
    if(!o||!o->configured||o->failed||o->resources_bound||o->scene_info||o->stage_room_info||!s||s->prepared||
       !t||!t->prepared||t->failed||t->attached||!t->stage||t->stage->session!=o||!g||
       !t->globals||t->globals->data!=g||t->stage->global!=g||o->launch->global!=g)return false;
    o->scene_info=s;o->stage_room_info=t;o->scene_info_global=g;
    o->scene_info_source=(MarvelStage01ProductSceneInfoSource){o,owns_scene_info_occurrence,owns_scene_info_players};
    return true;
}
bool marvel_stage01_product_room_session_bind_repeat(MarvelStage01ProductRoomSession*o,const MarvelStage01ProductRoomRepeatSource*h)
{
    if(!o||!live(o,&o->room)||o->repeat_source||o->lifecycle_done||!h||!h->ctx||!h->owns_outer_stage_reset||
       !h->owns_layer_base_reset||!h->read_saveable||!h->unspawn_pooled||!h->uninit_nonpooled||!h->finish_transient_removal||
       !h->read_overlay_visits||!h->registry_ops||!h->registry_scratch||h->registry_capacity<417)return false;
    o->repeat_source=h;return true;
}
static bool run_second(void*u,MarvelStage01RoomOwner*r)
{
    MarvelStage01ProductRoomSession*o=u;const MarvelStage01ProductRoomRepeatSource*h=o->repeat_source;
    return owns_inner_repeat(o,r,2)&&marvel_stage01_product_room_phase_begin_repeat(&o->phases,h->registry_ops,
       h->registry_scratch,h->registry_capacity,o,owns_outer_repeat)&&
       marvel_stage01_original_room_lifecycle_repeat(&o->original,o,owns_lifecycle_repeat)&&
       o->original.done&&o->original.original_reset_visits==2&&o->phases.reset_visits==2&&marvel_stage01_product_scene_info_owns(o->scene_info,r,2)&&
       marvel_stage01_product_room_actors_verify(o->actors)&&o->collision->reset_visits==2&&o->actors->camera->targets_bound;
}
bool marvel_stage01_product_room_session_repeat_context_reset(void*u,MarvelStage01RoomOwner*r,MarvelStage01ProductRepeatResetReceipt*out)
{
    MarvelStage01ProductRoomSession*o=u;size_t overlay_reset=0,overlay_post=0,overlay_vis=0;
    if(!out||!owns_outer_repeat(o,r,2)||r->phase!=MARVEL_STAGE01_ROOM_READY||!o->collision||
       !marvel_stage01_room_run_original_second_reset(r,o,owns_outer_repeat,run_second))return fail(o);
    const MarvelStage01ProductRoomRepeatSource*h=o->repeat_source;
    uint64_t gen=o->actors->registry->generation;
    if(!h->read_overlay_visits(h->ctx,r,gen,&overlay_reset,&overlay_post,&overlay_vis)||overlay_reset!=2||overlay_post!=2||overlay_vis!=2||
       !o->phases.repeat_registry.done||o->original.reset_count!=417||o->original.postreset_count!=417||o->original.visibility_count!=417||
       r->original_scene_reset_visits!=2)return fail(o);
    *out=(MarvelStage01ProductRepeatResetReceipt){.room_generation=r->room_generation,
       .previous_registry_generation=o->phases.prior_reset_registry_generation,.registry_generation=gen,
       .set_scene_visits=o->phases.repeat_registry.visits,.authored_resets=o->original.reset_count,
       .authored_postresets=o->original.postreset_count,.overlay_resets=overlay_reset,.overlay_postresets=overlay_post,
       .transient_unspawns=o->repeated_unspawns,.transient_uninits=o->repeated_uninits,
       .visibility_visits=o->original.visibility_count+o->original.dynamic_visibility_count+overlay_vis,
       .original_collision_reset_visits=o->collision->reset_visits,.actual_complete=true};
    o->repeat_done=true;return true;
}
bool marvel_stage01_product_room_session_verify_repeat(void*u,const MarvelStage01RoomOwner*r,const MarvelStage01ProductRepeatResetReceipt*v)
{
    MarvelStage01ProductRoomSession*o=u;
    return live(o,r)&&o->repeat_done&&v&&v->actual_complete&&r->original_scene_reset_visits==2&&r->phase==MARVEL_STAGE01_ROOM_READY&&
       v->room_generation==r->room_generation&&v->registry_generation==o->actors->registry->generation&&
       v->previous_registry_generation==o->phases.prior_reset_registry_generation&&v->set_scene_visits==o->phases.repeat_registry.visits&&
       v->authored_resets==o->original.reset_count&&v->authored_postresets==o->original.postreset_count&&
       v->transient_unspawns==o->repeated_unspawns&&v->transient_uninits==o->repeated_uninits&&
       v->original_collision_reset_visits==o->collision->reset_visits&&o->collision->reset_receipt.completed&&
       marvel_stage01_product_cinematics_verify(o->actors->cinematics,true)&&cameraObjectProductResetReady(r->camera,r->scene);
}
