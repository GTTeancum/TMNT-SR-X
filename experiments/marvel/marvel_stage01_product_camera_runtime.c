#include "marvel_stage01_product_camera_runtime.h"
#include <math.h>
/* Max R22 exact single original camera link implementation. */
extern bool marvel_stage01_cinematic_link_camera_message(MarvelStage01CinematicBus*,CameraObject*,int32_t);
static bool fail(MarvelStage01ProductCameraRuntime*o){if(o)o->failed=true;return false;}
static bool live(const MarvelStage01ProductCameraRuntime*o)
{
    return o&&o->prepared&&!o->failed&&o->room&&!o->room->failed&&o->room->phase>=MARVEL_STAGE01_ROOM_STAGED&&
       o->room->phase<=MARVEL_STAGE01_ROOM_PUBLISHED&&o->room->scene_id&&o->room->selection.original_story_handoff&&
       o->registry&&o->registry->room==o->room&&!o->registry->class_proof&&o->common&&o->common->room==o->room&&
       !o->common->class_only&&o->eager&&o->players&&!o->players->class_empty_only&&o->players->count&&
       o->hooks->owns_selected_players(o->hooks->ctx,o->room,o->players);
}
static bool current(MarvelStage01ProductCameraRuntime*o)
{
    MarvelCommonContext c;
    return live(o)&&o->factory_bound&&marvel_stage01_product_common_read_context(o->common,&c)&&!c.editor&&
       !c.network_connected&&c.active_scene==o->room->scene&&c.room_generation==o->room->room_generation&&
       marvel_stage01_source_registry_active_scene(o->registry,o->room->scene);
}
static bool engine(void*u,int*w,int*h)
{
    MarvelStage01ProductCameraRuntime*o=u;const MarvelCookedBootEngineSettings*e=o?&o->common->common.settings.engine_typed:NULL;
    if(!current(o)||!w||!h||e->logical_resolution[0]!=480.f||e->logical_resolution[1]!=270.f)return false;
    *w=(int)e->logical_resolution[0];*h=(int)e->logical_resolution[1];return true;
}
static bool difficulty(void*u,size_t*n,int*max,bool*custom,int32_t*value)
{
    MarvelStage01ProductCameraRuntime*o=u;
    if(!current(o)||!n||!max||!custom||!value||!o->eager->context.prepared||
       !marvel_source_class_context_custom_active(&o->eager->context,10,custom))return false;
    *n=o->players->count;*max=o->common->common.settings.engine_typed.max_players;
    if(*max<1||*n>MARVEL_SOURCE_MAX_PLAYERS)return false;
    *value=0;return !*custom||(o->hooks->read_custom_wave_value&&o->hooks->read_custom_wave_value(o->hooks->ctx,o->room,value));
}
static bool block_authority(void*u,const SceneObject*b,bool*out)
{
    MarvelStage01ProductCameraRuntime*o=u;const MarvelStage01SourceRegistryRow*r=NULL;
    if(!current(o)||!b||!out||b->kind!=OBJ_CAMBLOCK||!marvel_stage01_source_registry_find_body(o->registry,b,&r)||
       !r||r->source->type!=MARVEL_COOKED_STAGE_CAMERA_BLOCK||r->external||r->pending||r->pooled)return false;
    /* Actual local PacketManager offline host role of CameraBlockTrigger
       is Role1, base RemoteRole0, HasAuthority true. */
    *out=true;return true;
}
static MarvelStage01LiveCharacter*character(MarvelStage01ProductCameraRuntime*o,const MarvelStage01SourceRegistryRow*r)
{
    if(!r||!r->body||!r->source||!o->eager->prepared)return NULL;
    for(size_t i=0;i<o->eager->factory.character_count;++i){
        MarvelStage01LiveCharacter*a=o->eager->factory.characters+i;
        if(&a->native.common.obj!=r->body)continue;
        if(a->source!=r->source||a->native_row!=r->native_row||!a->join||!a->reset_done||a->failed||
           !marvel_stage01_live_character_matches(a,r->body))return NULL;
        return a;
    }
    return NULL;
}
static bool peer_character(MarvelStage01ProductCameraRuntime*o,MarvelStage01LiveCharacter*a)
{return o->post_reset_block&&a&&a->join&&a->join->source_ordinal!=o->post_reset_ordinal&&
    a->post_reset_done==(a->join->source_ordinal>o->post_reset_ordinal);}
static MarvelStage01ProductCinematicActor*cp(MarvelStage01ProductCameraRuntime*o,const SceneObject*b,MarvelSceneIdentity id)
{
    if(!o->cinematics||o->cinematics->room!=o->room||!o->cinematics->bound||o->cinematics->failed)return NULL;
    for(size_t i=0;i<o->cinematics->count;++i){
        MarvelStage01ProductCinematicActor*a=o->cinematics->actors+i;
        if(!a->driver.controller||&a->driver.controller->proxy.obj!=b)continue;
        if(a->driver.controller_id!=id||a->retired||!a->has_focus||!a->driver.resolved||a->effects.failed||a->casts.failed||
           !marvel_stage01_native_room_cinematic_matches(&a->driver,a->driver.controller,o->room->scene))return NULL;
        return a;
    }
    return NULL;
}
static bool block_active(void*u,SceneObject*b,bool value)
{
    MarvelStage01ProductCameraRuntime*o=u;const MarvelStage01SourceRegistryRow*r=NULL;
    if(!current(o)||!o->post_reset_block||!b||value||!b->initialized||b->disposed||
       !marvel_stage01_source_registry_find_body(o->registry,b,&r)||!r||r->external||r->pooled||r->pending)return false;
    if(b->kind==OBJ_CUTSCENE){
        if(!cp(o,b,r->member_id)||!marvel_stage01_product_cast_actor_active(o->cinematics->cast_owner,r->member_id,b,value))return false;
    }else{
        MarvelStage01LiveCharacter*a=character(o,r);
        if(!peer_character(o,a)||!marvel_stage01_common_actor_set_active(&a->base,value))return false;
    }
    if(b->active!=value)return false;++o->active_writes;return true;
}
static bool block_message(void*u,SceneObject*sender,SceneObject*b,int32_t id)
{
    MarvelStage01ProductCameraRuntime*o=u;const MarvelStage01SourceRegistryRow*r=NULL;
    if(!current(o)||sender!=o->post_reset_block||id!=35||!b||!b->initialized||b->disposed||
       !marvel_stage01_source_registry_find_body(o->registry,b,&r)||!r||r->external||r->pooled||r->pending)return false;
    if(b->kind==OBJ_CUTSCENE){if(!cp(o,b,r->member_id))return false;}
    else if(!peer_character(o,character(o,r)))return false;
    /* Exact actual original typed receivers from original full class
       source proof: GameObject2d/Enemy/Breakable/CP chains do not handle
       source message35; no stock message, no generic no-op inference. */
    switch(r->source->type){
    case MARVEL_COOKED_STAGE_CUTSCENE_PLAYER:
    case MARVEL_COOKED_STAGE_ENEMY:case MARVEL_COOKED_STAGE_ENEMY_RUSHER:
    case MARVEL_COOKED_STAGE_TROOPER_SHIELD:case MARVEL_COOKED_STAGE_BEETLE:
    case MARVEL_COOKED_STAGE_BREAKABLE:case MARVEL_COOKED_STAGE_CUBE_BREAKABLE:
        ++o->message35_visits;return true;
    default:return false;
    }
}
static bool link_camera(void*u,CameraObject*c,MarvelSceneIdentity id,int32_t message)
{MarvelStage01ProductCameraRuntime*o=u;return current(o)&&marvel_stage01_product_camera_message_link(&o->messages,c,id,message);}
static bool base_renderer(void*u,const Scene*s,const MarvelCookedBootEngineSettings*e,float*w,float*h)
{MarvelStage01ProductCameraRuntime*o=u;return current(o)&&s==o->room->scene&&o->base_source->read_renderer(o->base_source->ctx,s,e,w,h);}
static bool base_forced(void*u,const MarvelStage01RoomOwner*r,Vec3*out)
{MarvelStage01ProductCameraRuntime*o=u;return current(o)&&r==o->room&&o->base_source->read_forced_spawn_position(o->base_source->ctx,r,out);}
static bool base_clear_targets(void*u,const MarvelStage01RoomOwner*r,CameraObject*c,uint64_t prior)
{
    MarvelStage01ProductCameraRuntime*o=u;
    return current(o)&&r==o->room&&o->targets_bound&&c==o->camera.camera&&
       marvel_stage01_product_camera_targets_clear_for_reset(&o->targets,r,c,prior);
}
static bool reset_base(void*u,CameraObject*c,Scene*s,MarvelStage01ClassCameraState*x)
{MarvelStage01ProductCameraRuntime*o=u;return current(o)&&marvel_stage01_product_camera_base_reset(&o->base,c,s,x);}
static bool owns_base(void*u,const CameraObject*c,const Scene*s,const MarvelStage01ClassCameraState*x)
{MarvelStage01ProductCameraRuntime*o=u;return current(o)&&marvel_stage01_product_camera_base_owns(&o->base,c,s,x);}
static bool permission(void*u,SceneObject*b,MarvelSceneIdentity id)
{
    MarvelStage01ProductCameraRuntime*o=u;const MarvelStage01SourceRegistryRow*r=NULL;
    if(!current(o)||o->starting_permission_visits!=o->camera.camera->productResetCount||id!=o->room->intro_id||b!=&o->room->intro->proxy.obj||
       !marvel_stage01_source_registry_find_body(o->registry,b,&r)||!r||r->source!=o->room->plan->catalog->objects+74)return false;
    MarvelStage01ProductCinematicActor*a=cp(o,b,id);if(!a||a->driver.controller->authoredResetCount!=o->camera.camera->productResetCount+1u||!a->driver.controller->authoredOwner||
       !cutscenePlayerSourceAllowStartWithoutAuthority(a->driver.controller,o->room->scene,a->driver.controller->authoredOwner))return false;
    ++o->starting_permission_visits;return true;
}
static bool owns_players(void*u,const MarvelStage01RoomOwner*r,const MarvelSourcePlayerManager*p)
{MarvelStage01ProductCameraRuntime*o=u;return current(o)&&r==o->room&&p==o->players&&o->hooks->owns_selected_players(o->hooks->ctx,r,p);}
static bool target_state(void*u,const MarvelStage01RoomOwner*r,const CameraObject*c,MarvelClassCameraState*x)
{
    MarvelStage01ProductCameraRuntime*o=u;
    if(!current(o)||r!=o->room||c!=o->camera.camera||!x)return false;
    if(o->hooks->read_current_camera_state)return o->hooks->read_current_camera_state(o->hooks->ctx,r,c,x);
    return marvel_stage01_product_camera_target_initial_state(&o->camera,r,c,x);
}
static bool target_update(void*u,const MarvelStage01RoomOwner*r,CameraObject*c,float dt)
{MarvelStage01ProductCameraRuntime*o=u;return current(o)&&r==o->room&&c==o->camera.camera&&o->hooks->update_original_position&&o->hooks->update_original_position(o->hooks->ctx,r,c,dt);}
bool marvel_stage01_product_camera_runtime_prepare(MarvelStage01ProductCameraRuntime*o,MarvelStage01RoomOwner*r,
    MarvelStage01SourceRegistry*reg,MarvelStage01ProductCommonOwner*common,MarvelStage01EagerSession*eager,
    MarvelStage01ProductCinematicOwner*cinematics,MarvelSourcePlayerManager*p,const MarvelStage01ProductCameraBaseSource*source,
    const MarvelStage01ProductCameraRuntimeHooks*h,uint64_t*serial)
{
    if(!o||o->prepared||!r||!reg||!common||!eager||!cinematics||!p||!source||!source->read_renderer||!source->read_forced_spawn_position||!h||!h->owns_selected_players||!serial||
       r->phase!=MARVEL_STAGE01_ROOM_STAGED||cinematics->room!=r)return false;
    *o=(MarvelStage01ProductCameraRuntime){.room=r,.registry=reg,.common=common,.eager=eager,.cinematics=cinematics,
       .players=p,.hooks=h,.base_source=source,.serial=serial,.prepared=true};
    o->block_ops=(MarvelStage01ClassCamBlockOps){.ctx=o,.read_engine_geometry=engine,.read_original_difficulty_inputs=difficulty,
       .read_original_authority=block_authority,.set_original_active=block_active,.send_original_message=block_message};
    o->actual_base_ops=(MarvelStage01ProductCameraBaseSource){.ctx=o,.read_renderer=base_renderer,
       .read_forced_spawn_position=base_forced,.clear_original_targets=base_clear_targets};
    o->camera_ops=(MarvelStage01ClassCameraOps){.ctx=o,.link_original_camera=link_camera,.reset_original_base=reset_base,
       .owns_original_base_reset=owns_base,.allow_start_without_authority=permission};
    o->target_ops=(MarvelStage01ProductCameraTargetSource){.ctx=o,.owns_players=owns_players,.read_camera=target_state,.update_original_position=target_update};
    return (live(o)&&marvel_stage01_product_camblocks_prepare(&o->blocks,r,reg,common,&o->block_ops,serial))||fail(o);
}
bool marvel_stage01_product_camera_runtime_construct(MarvelStage01ProductCameraRuntime*o,MarvelStage01RoomOwner*r,
    const MarvelStage01ActorJoin*j,const MarvelStage01TypedActor*a,const LvlObject*row,SceneObject**out,bool*handled)
{
    if(!live(o)||r!=o->room||!a||!handled)return false;
    *handled=a->type==MARVEL_COOKED_STAGE_CAMERA_BLOCK;
    return !*handled||marvel_stage01_product_camblocks_construct(&o->blocks,r,j,a,row,out);
}
bool marvel_stage01_product_camera_runtime_qualify(MarvelStage01ProductCameraRuntime*o,const MarvelStage01RoomOwner*r,
    const MarvelStage01ActorJoin*j,const MarvelStage01TypedActor*a,const SceneObject*b,bool*handled)
{
    if(!live(o)||r!=o->room||!a||!handled)return false;
    *handled=true;
    if(a->type==MARVEL_COOKED_STAGE_CAMERA_BLOCK)return marvel_stage01_product_camblocks_qualify(&o->blocks,r,j,a,b);
    if(a->type==MARVEL_COOKED_STAGE_BEATEMUP_CAMERA)return marvel_stage01_product_camera_qualify_shell(r,j,a,b);
    *handled=false;return true;
}
bool marvel_stage01_product_camera_runtime_bind(MarvelStage01ProductCameraRuntime*o)
{
    if(!live(o)||o->factory_bound||o->room->phase!=MARVEL_STAGE01_ROOM_FACTORY_BOUND||!o->cinematics->bus||
       !marvel_stage01_product_camera_prepare(&o->camera,o->room,o->registry,&o->blocks,&o->camera_ops)||
       !marvel_stage01_product_camera_base_prepare(&o->base,&o->camera,o->common,&o->actual_base_ops,o->serial)||
       !marvel_stage01_product_camera_messages_prepare(&o->messages,&o->camera,o->common,o->cinematics->bus,
          o->serial,marvel_stage01_cinematic_link_camera_message))return fail(o);
    o->lifecycle=(MarvelStage01ProductCameraLifecycle){&o->camera,&o->blocks};o->factory_bound=true;return true;
}
bool marvel_stage01_product_camera_runtime_init(MarvelStage01ProductCameraRuntime*o,MarvelStage01RoomOwner*r,
    const MarvelStage01ActorJoin*j,SceneObject*b,MarvelSceneIdentity id,bool*handled)
{return current(o)&&r==o->room&&marvel_stage01_product_camera_lifecycle_init(&o->lifecycle,r,j,b,id,handled);}
bool marvel_stage01_product_camera_runtime_visit(MarvelStage01ProductCameraRuntime*o,MarvelStage01RoomOwner*r,
    const MarvelStage01ActorJoin*j,SceneObject*b,MarvelSceneIdentity id,MarvelStage01SourceActorVisit v,bool*handled)
{
    if(!current(o)||r!=o->room||!j||!b||!handled)return fail(o);
    if(b->kind==OBJ_CAMBLOCK&&v==MARVEL_SOURCE_ACTOR_POSTRESET){
        if(o->post_reset_block)return fail(o);
        o->post_reset_block=b;o->post_reset_ordinal=j->source_ordinal;
        bool ok=marvel_stage01_product_camera_lifecycle_visit(&o->lifecycle,r,j,b,id,v,handled);
        o->post_reset_block=NULL;if(!ok||!*handled)return fail(o);
        ++o->post_reset_blocks;return true;
    }
    return marvel_stage01_product_camera_lifecycle_visit(&o->lifecycle,r,j,b,id,v,handled);
}
bool marvel_stage01_product_camera_runtime_begin_repeat(MarvelStage01ProductCameraRuntime*o,void*ctx,bool(*owns)(void*,const MarvelStage01RoomOwner*,unsigned))
{
    if(!current(o)||!o->room->repeated_reset_running||o->post_reset_block||o->post_reset_blocks!=16||
       o->starting_permission_visits!=1||o->camera.camera->productResetCount!=1||o->first_post_reset_blocks||
       !ctx||!owns||!owns(ctx,o->room,2)||
       !marvel_stage01_product_camera_begin_repeat(&o->camera,ctx,owns))return fail(o);
    o->first_post_reset_blocks=o->post_reset_blocks;o->first_active_writes=o->active_writes;o->first_message35_visits=o->message35_visits;
    o->post_reset_blocks=o->post_reset_ordinal=o->active_writes=o->message35_visits=0;return true;
}
bool marvel_stage01_product_camera_runtime_reset(void*u,MarvelStage01RoomOwner*r,CameraObject*c)
{MarvelStage01ProductCameraRuntime*o=u;return current(o)&&r==o->room&&marvel_stage01_product_camera_reset(&o->camera,r,c);}
bool marvel_stage01_product_camera_runtime_verify(MarvelStage01ProductCameraRuntime*o)
{return current(o)&&o->post_reset_blocks==16&&o->starting_permission_visits==o->camera.camera->productResetCount&&
    marvel_stage01_product_camblocks_verify(&o->blocks,true)&&marvel_stage01_product_camera_verify(&o->camera,true)&&
    marvel_stage01_product_camera_messages_ready(&o->messages);}
bool marvel_stage01_product_camera_runtime_rebind_targets(MarvelStage01ProductCameraRuntime*o)
{
    if(!current(o)||!o->room->repeated_reset_running||!o->targets_bound||
       !marvel_stage01_product_camera_verify(&o->camera,true)||o->camera.camera->productResetCount!=2)return false;
    return marvel_stage01_product_camera_targets_rebind_after_reset(&o->targets,o->room,o->camera.camera,o->targets.reset_generation)||fail(o);
}
bool marvel_stage01_product_camera_runtime_targets(MarvelStage01ProductCameraRuntime*o,MarvelClassCameraTarget*rows,size_t cap)
{
    if(o&&o->room->repeated_reset_running)
      return current(o)&&o->targets_bound&&o->targets.rows==rows&&o->targets.capacity==cap&&
        o->targets.reset_generation==o->camera.state.reset_generation&&marvel_stage01_product_camera_runtime_verify(o);
    if(!current(o)||o->targets_bound||!marvel_stage01_product_camera_runtime_verify(o)||
       !marvel_stage01_product_camera_targets_prepare(&o->targets,o->room,o->registry,o->common,o->players,&o->target_ops,rows,cap))return fail(o);
    o->targets_bound=true;return true;
}
bool marvel_stage01_product_camera_runtime_visible(void*u,const Scene*s,Rect z,bool*out)
{
    MarvelStage01ProductCameraRuntime*o=u;MarvelClassCameraState x;
    if(!current(o)||!out||s!=o->room->scene)return false;
    if(o->targets_bound)return marvel_stage01_product_camera_visible_rect(&o->targets,s,z,out);
    if(!target_state(o,o->room,o->camera.camera,&x)||!s->camera)return false;
    const StageCamera*k=s->camera;if(k->forceReset){*out=false;return true;}
    Rect r={(int)k->x,(int)k->y,(int)(x.width/x.zoom),(int)(x.height/x.zoom)};
    *out=(int64_t)r.x<(int64_t)z.x+z.w&&(int64_t)z.x<(int64_t)r.x+r.w&&
       (int64_t)r.y<(int64_t)z.y+z.h&&(int64_t)z.y<(int64_t)r.y+r.h;return true;
}
