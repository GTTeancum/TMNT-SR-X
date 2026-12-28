#include "marvel_stage01_prepub_placement_scope.h"
#ifdef TMNX_MARVEL_SCENE_PREPUB_PHYSICAL_SOURCE
#include "marvel_stage01_product_collision_session.h"
bool marvel_stage01_prepub_placement_read(const MarvelStage01PrepubPlacementScope*x,MarvelStage01PlacementRoom*out)
{
 const MarvelStage01ProductStageContextOwner*t=x?x->stage:NULL;
 const MarvelStage01ProductRoomSession*s=t?t->session:NULL;
 MarvelStage01ProductHeroPlacement*h=x?x->hero:NULL;
 MarvelStage01OrdinarySpawnOwner*o=x?x->ordinary:NULL;
 MarvelStage01ProductSceneSpawnPlayers*sp=o?o->spawn:NULL;
 MarvelStage01RoomOwner*r=s?&x->stage->session->room:NULL;
 MarvelCommonContext c;
 if(!x||!out||!t||!s||!h||!o||!sp||!r||!x->player||!x->at||x->force||
    h->prepub!=x||h->native.placement.prepub!=x||h->room!=r||h->registry!=t->registry||
    !h->preload||!h->preload->data||t->global!=h->preload->data||sp->players!=&t->global->players||
    sp->room!=r||sp->common!=s->common||sp->registry!=t->registry||sp->original!=&s->original||
    !t->registry||!s->actors||s->actors->registry!=t->registry||t->registry->generation!=x->registry_generation||
    !s->configured||s->failed||s->revoked||!s->resources_bound||!s->typed_bound||!s->lifecycle_done||s->published||s->repeat_done||
    r->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||!r->repeated_reset_running||r->original_scene_reset_visits!=1||
    r->room_generation!=x->generation||!r->scene||r->scene->started||
    !r->scene_id||!r->stage||!r->marker_id||r->scene->nativeMembership!=&r->membership||r->membership.fault||r->membership.inOriginalFrame||
    !marvel_stage01_product_stage_owns_repeat(x->stage,r,2)||!s->repeat_source||!s->repeat_source->owns_outer_stage_reset||
    !s->repeat_source->owns_outer_stage_reset(s->repeat_source->ctx,r,2)||
    s->original.room!=r||!s->original.begun||s->original.failed||s->original.done||
    s->original.original_reset_visits!=1||s->original.source_phase_count!=MARVEL_ROOM_RESET_SPAWN_PLAYERS||
    s->phases.room!=r||s->phases.reset_visits!=1||s->phases.phase_count!=MARVEL_ROOM_RESET_SPAWN_PLAYERS||
    !s->phases.repeat_registry.done||s->phases.repeat_registry.registry!=t->registry||
    s->phases.repeat_registry.generation!=x->registry_generation||s->phases.reset_registry_generation!=x->registry_generation||
    !marvel_stage01_product_room_phase_owns_context((void*)&s->phases,r)||
    !s->collision||s->collision->failed||!s->collision->reset_done||s->collision->reset_visits!=2||
    s->collision->reset_generation!=x->generation||!s->collision->reset_receipt.completed||
    s->collision->registry!=t->registry||s->collision->common!=s->common||
    !s->actors||!s->actors->camera||!s->actors->camera->targets_bound||
    s->actors->camera->targets.reset_generation!=x->camera_generation||
    s->actors->camera->targets.room!=r||s->actors->camera->targets.registry!=t->registry||
    !marvel_stage01_product_camera_runtime_verify(s->actors->camera)||
    !s->scene_info||!marvel_stage01_product_scene_info_owns(s->scene_info,r,2)||
    !sp->source_initialized||sp->initialization_writes!=1||sp->reset_visit!=2||!sp->reset_entered||sp->spawn_done||
    sp->spawn_players_visits!=1||sp->cleanup_visits!=1||
    !marvel_stage01_product_common_read_context(s->common,&c)||c.active_scene!=r->scene||
    c.room_generation!=x->generation||c.editor||c.network_connected||
    !marvel_stage01_source_registry_active_scene(t->registry,r->scene)||
    !marvel_stage01_ordinary_positive_current(o,x->player,x->pos,x->at,x->force)||
    r->prepared.native_stage!=r->stage||r->prepared.native_scene!=r->scene||r->prepared.floor.map!=r->scene->map||
    r->scene->map==&r->stage->map||r->identities.scene!=r->scene)return false;
 *out=(MarvelStage01PlacementRoom){.scene_id=r->scene_id,.player0spawn=r->marker_id,.generation=r->room_generation,
    .scene=r->scene,.stage=r->stage,.stage_extent=r->stage_extent,.prepared=&r->prepared,.ids=&r->identities,
    .participants=&r->participants};
 return true;
}
bool marvel_stage01_product_hero_placement_prepub(MarvelStage01ProductHeroPlacement*h,MarvelStage01ProductStageContextOwner*t,
 MarvelStage01OrdinarySpawnOwner*o,MarvelSourcePlayer*p,Vec3 pos,bool at,bool force)
{
 if(!h||!t||!t->registry||!t->session||!t->session->actors||!t->session->actors->camera||
    !o||!p||!h->configured||h->failed||h->prepub||h->native.placement.prepub||
    h->native.placement.visiting||h->room!=&t->session->room)return false;
 MarvelStage01PrepubPlacementScope x={.stage=t,.hero=h,.ordinary=o,.player=p,.pos=pos,
    .generation=h->room->room_generation,.registry_generation=t->registry->generation,
    .camera_generation=t->session->actors->camera->targets.reset_generation,.at=at,.force=force};
 if(!x.generation||!x.registry_generation||!x.camera_generation)return false;
 h->prepub=&x;h->native.placement.prepub=&x;
 MarvelStage01PlacementRoom r={0};
 bool ok=marvel_stage01_prepub_placement_read(&x,&r)&&marvel_stage01_product_hero_placement_ordinary(h,o,p,pos,at,force);
 h->native.placement.prepub=NULL;h->prepub=NULL;
 return ok;
}
#endif
