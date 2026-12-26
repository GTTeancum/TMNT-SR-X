#include "marvel_stage01_product_hero_room_binding.h"

static bool fail(MarvelStage01ProductHeroRoomBinding*b){if(b)b->failed=true;return false;}
static bool live(const MarvelStage01ProductHeroRoomBinding*b,const MarvelStage01RoomOwner*r)
{
 const MarvelStage01ProductRoomResources*x=b?b->resources:NULL;
 const MarvelStage01ProductStageContextOwner*a=x?x->stage_context:NULL;
 const MarvelProductHeroPreloadSession*s=b?b->preload:NULL;
 return b&&!b->failed&&b->source&&s&&s->finished&&s->catalog_only&&s->player_manager_attached&&s->receipt.completed&&
    s->receipt.body_count==60&&s->receipt.template_count==15&&s->data&&s->data->players_ready&&
    s->assets.players==&s->data->players&&s->runtime.roster.players==&s->data->players&&
    x&&x->configured&&!x->failed&&x->session&&r==&x->session->room&&!r->failed&&r->scene&&r->scene_id&&
    r->phase>=MARVEL_STAGE01_ROOM_STAGED&&r->phase<=MARVEL_STAGE01_ROOM_PUBLISHED&&
    r->selection_observed&&r->selection.original_story_handoff&&b->room_generation==r->room_generation&&
    x->authority&&x->authority->global==s->data&&x->authority->pools==s->global&&
    x->session->common==s->common&&s->common&&s->common->room==r&&!s->common->failed&&
    !s->common->class_only&&!s->common->class_local_scene&&!s->common->pre_context&&x->registry&&x->registry->prepared&&!x->registry->failed&&
    !x->registry->class_proof&&x->registry->room==r&&a&&a->prepared&&!a->failed&&(a->entering||a->mounted)&&
    a->session==x->session&&a->global==s->data&&a->registry==x->registry&&a->context&&a->ticket&&
    s->common->contexts==a->contexts&&s->common->catalog==&s->data->stage_catalog&&s->common->cinematics==x->cinematic_bus&&
    a->source&&a->source->owns_actual_stage_context&&
    a->source->owns_actual_stage_context(a->source->ctx,a->contexts,a->story,a->context)&&
    b->source->owns_original_stage(b->source->ctx,r,&s->data->players);
}
static bool stage(void*u,const MarvelStage01RoomOwner*r,const MarvelSourcePlayerManager*p)
{MarvelStage01ProductHeroRoomBinding*b=u;return live(b,r)&&p==&b->preload->data->players;}
static bool selected(void*u,const MarvelStage01RoomOwner*r,const MarvelSourcePlayer*p)
{MarvelStage01ProductHeroRoomBinding*b=u;return live(b,r)&&p&&p==marvel_source_player(&b->preload->data->players,p->id)&&b->source->owns_started_selection(b->source->ctx,r,p);}
static bool phase(void*u,const MarvelStage01RoomOwner*r,MarvelStage01RoomSourcePhase p,unsigned visit)
{MarvelStage01ProductHeroRoomBinding*b=u;return live(b,r)&&b->source->owns_original_phase(b->source->ctx,r,p,visit);}
static bool players(void*u,const MarvelStage01RoomOwner*r,const MarvelSourcePlayerManager*p)
{MarvelStage01ProductHeroRoomBinding*b=u;return stage(b,r,p)&&b->source->owns_original_players(b->source->ctx,r,p);}
static bool dictionary(void*u,const MarvelStage01RoomOwner*r,const MarvelSceneParticipants*p)
{MarvelStage01ProductHeroRoomBinding*b=u;return live(b,r)&&p==&r->participants&&b->source->owns_original_scene_dictionary(b->source->ctx,r,p);}
static bool joining(void*u,const MarvelStage01RoomOwner*r,bool*out)
{MarvelStage01ProductHeroRoomBinding*b=u;return live(b,r)&&out&&b->source->read_joining_network_game(b->source->ctx,r,out);}
static bool can_cleanup(void*u,const MarvelStage01RoomOwner*r,bool*out)
{MarvelStage01ProductHeroRoomBinding*b=u;return live(b,r)&&out&&b->source->read_can_cleanup_removed_players(b->source->ctx,r,out);}
static bool cleanup(void*u,MarvelStage01RoomOwner*r,const MarvelSceneParticipants*p)
{MarvelStage01ProductHeroRoomBinding*b=u;return live(b,r)&&p==&r->participants&&b->source->cleanup_removed_players(b->source->ctx,r,p);}
static bool notice(void*u,const MarvelStage01RoomOwner*r,const MarvelSourcePlayer*p,bool network,bool reliable)
{
 MarvelStage01ProductHeroRoomBinding*b=u;
 return live(b,r)&&b->prepared&&marvel_original_product_messages_player_spawned17(b->messages,&b->placement,r,p,network,reliable);
}
static bool source_initialized(void*u,const MarvelStage01RoomOwner*r,bool*out)
{MarvelStage01ProductHeroRoomBinding*b=u;return live(b,r)&&marvel_stage01_product_scene_spawn_players_read_initialized(&b->spawns,r,out);}
static bool current_request(void*u,const MarvelStage01RoomOwner*r,const MarvelSourcePlayer*p,MarvelNYPosition v,bool at,bool force)
{
 MarvelStage01ProductHeroRoomBinding*b=u;
 return live(b,r)&&marvel_stage01_product_scene_spawn_players_owns_current(&b->spawns,r,p,(Vec3){v.x,v.y,v.z},at,force);
}
static bool read_room(void*u,const MarvelStage01RoomOwner*r,MarvelStage01PlacementRoom*out)
{
 MarvelStage01ProductHeroRoomBinding*b=u;bool initialized=false;
 if(!out||!source_initialized(b,r,&initialized)||!initialized||
    r->phase<MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||
    r->prepared.native_scene!=r->scene||r->prepared.native_stage!=r->stage||!r->marker_id)return false;
 MarvelStage01RoomOwner*actual=&b->resources->session->room;
 if(actual!=r)return false;
 if(r->phase==MARVEL_STAGE01_ROOM_PUBLISHED)
    return marvel_stage01_room_active_placement(actual,out);
 /* Only actual source second Reset SpawnPlayers occurrence before publish.
  * Actual initialized latch and retained source room active phase proved
  * by source_initialized; no independently invented room/Scene. */
 if(r->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||!r->repeated_reset_running||r->original_scene_reset_visits!=1)return false;
 /* Scene.Started remains false until the later original camera/update
  * tail. Distinct original Scene._initialized latch controls this. */
 *out=(MarvelStage01PlacementRoom){.scene_id=actual->scene_id,.player0spawn=actual->marker_id,.generation=actual->room_generation,
   .scene=actual->scene,.stage=actual->stage,.stage_extent=actual->stage_extent,.prepared=&actual->prepared,
   .ids=&actual->identities,.participants=&actual->participants};
 return true;
}
static bool visit_after_gates(void*u,MarvelStage01RoomOwner*r,MarvelSourcePlayer*p,bool at,Vec3 v,bool force,bool*spawned)
{
 MarvelStage01ProductHeroRoomBinding*b=u;
 if(!spawned||!live(b,r)||!b->prepared||!marvel_stage01_product_scene_spawn_players_owns_current(&b->spawns,r,p,v,at,force))return false;
 const MarvelNYCutSpawnVisit result=marvel_stage01_product_hero_placement_spawn_general(&b->placement,r->scene_id,p->id,(MarvelNYPosition){v.x,v.y,v.z},at,force);
 if(result!=MARVEL_NY_CUT_SPAWN_ORIGINAL_REFUSED&&result!=MARVEL_NY_CUT_SPAWN_ORIGINAL_RETURNED)return false;
 *spawned=result==MARVEL_NY_CUT_SPAWN_ORIGINAL_RETURNED;return true;
}
bool marvel_stage01_product_hero_room_bind(MarvelStage01ProductHeroRoomBinding*b,MarvelStage01ProductRoomResources*x,MarvelStage01RoomOwner*r)
{
 if(!b||b->prepared||b->resources||!x||!r||!b->source||!b->source->ctx||!b->preload||!b->preload->data||!b->room_hooks||
    !b->messages||!b->messages->prepared||b->messages->failed||!b->messages->globals||!b->messages->globals->constructed||
    !b->messages->ops||!b->messages->ops->owns_actual_stage_spawn17_link||
    !b->messages->boot||!b->messages->boot->handed_off||
    b->messages->globals->data!=b->preload->data||b->messages->generation!=b->preload->data->generation||
    !b->spawn_position||b->spawn_position->room!=r||b->spawn_position->registry!=x->registry||
    b->spawn_position->common!=b->preload->common||b->spawn_position->bodies!=&b->preload->bodies||
    b->spawn_position->players!=&b->preload->data->players||!b->spawn_position->source||
    !b->source->owns_original_stage||!b->source->owns_started_selection||!b->source->owns_original_phase||
    !b->source->owns_original_players||!b->source->owns_original_scene_dictionary||!b->source->read_joining_network_game||
    !b->source->read_can_cleanup_removed_players||!b->source->cleanup_removed_players||
    r->phase!=MARVEL_STAGE01_ROOM_STAGED||!r->scene||r->scene->objectCount)return fail(b);
 b->resources=x;b->room_generation=r->room_generation;
 if(!live(b,r))return fail(b);
 b->placement_ops=(MarvelStage01ProductHeroPlacementSource){.ctx=b,.owns_original_stage=stage,.owns_started_selection=selected,
   .read_joining_network_game=joining,.send_original_player_spawned17=notice,
   .read_actual_source_spawn_room=read_room,.read_original_scene_initialized=source_initialized,
   .owns_actual_source_spawn_player=current_request,.spawn_position=b->spawn_position};
 b->spawn_ops=(MarvelStage01ProductSceneSpawnSource){.ctx=b,.owns_original_phase=phase,.owns_original_players=players,
   .owns_original_scene_dictionary=dictionary,.read_joining_network_game=joining,.read_can_cleanup_removed_players=can_cleanup,
   .visit_spawn_after_local_gates=visit_after_gates,.cleanup_removed_players=cleanup};
 if(!marvel_stage01_product_hero_placement_prepare(&b->placement,b->preload,r,x->registry,b->room_hooks,&b->placement_ops)||
    !marvel_stage01_product_scene_spawn_players_prepare(&b->spawns,r,x->session->common,x->registry,&x->session->original,
       &b->preload->data->players,&b->spawn_ops))return fail(b);
 b->prepared=true;return true;
}
bool marvel_stage01_product_hero_room_prepare_cast(MarvelStage01ProductHeroRoomBinding*b,MarvelStage01ProductCinematicOwner*c)
{
 MarvelStage01ProductCastOwner*a=c?c->cast_owner:NULL;
 if(!b||!b->prepared||b->cast_prepared||!c||!a||!live(b,c->room)||c!=b->resources->cinematics||
    c->room->phase!=MARVEL_STAGE01_ROOM_FACTORY_BOUND||a->bound||a->failed||a->room!=c->room||
    (a->placement&&a->placement!=&b->placement.native)||(a->selected&&a->selected!=&b->placement.selected)||
    (a->body_owner&&a->body_owner!=&b->preload->bodies))return fail(b);
 a->placement=&b->placement.native;a->selected=&b->placement.selected;a->body_owner=&b->preload->bodies;
 b->cast_prepared=true;return true;
}
bool marvel_stage01_product_hero_room_verify_cast(MarvelStage01ProductHeroRoomBinding*b,const MarvelStage01ProductCinematicOwner*c)
{
 const MarvelStage01ProductCastOwner*a=c?c->cast_owner:NULL;
 if(!b||!b->prepared||!b->cast_prepared||b->cast_verified||!a||!live(b,c->room)||c!=b->resources->cinematics||
    !c->source||!c->source->spawn_players_scoped||!a->bound||a->failed||a->room!=c->room||
    a->placement!=&b->placement.native||a->selected!=&b->placement.selected||a->body_owner!=&b->preload->bodies)return fail(b);
 b->cast_verified=true;return true;
}
bool marvel_stage01_product_hero_room_spawn_frame(MarvelStage01ProductHeroRoomBinding*b,const MarvelStage01OriginalFrameOwner*f,float dt)
{
 return b&&b->prepared&&b->cast_verified&&f&&live(b,f->room)&&f==b->resources->session->frame&&
    marvel_stage01_product_scene_spawn_players_frame(&b->spawns,f,dt);
}
bool marvel_stage01_product_hero_room_spawn_cinematic(void*u,const MarvelStage01NativeRoomCinematic*d,const MarvelNYCutProgram*p,size_t action,const float xyz[3],bool at,bool force)
{
 MarvelStage01ProductHeroRoomBinding*b=u;
 const MarvelStage01ProductCinematicOwner*c=b&&b->resources?b->resources->cinematics:NULL;
 if(!b||!b->prepared||!b->cast_verified||!c||!d||!live(b,c->room)||!c->bound||c->failed)return false;
 bool found=false;
 for(size_t i=0;i<c->count;++i)if(&c->actors[i].driver==d){if(found||c->actors[i].retired)return false;found=true;}
 return found&&marvel_stage01_product_scene_spawn_players_cinematic(&b->spawns,d,p,action,xyz,at,force);
}
