#include "marvel_stage01_product_room_phase_owner.h"
#include "marvel_stage01_product_story_join.h"
#include "marvel_stage01_product_collision_session.h"
#include <math.h>
#include <string.h>
static bool fail(MarvelStage01ProductRoomPhaseOwner*o){if(o)o->failed=true;return false;}
static bool selection(const MarvelStage01ProductRoomPhaseOwner*o)
{
    MarvelStage01SelectionVisit v={0};
    return o&&o->room&&o->common&&o->common->catalog&&
        marvel_stage01_product_story_selection(o->common->catalog,&v)&&v.original_story_handoff&&
        o->selection.original_story_handoff&&v.stage_data==o->selection.stage_data&&v.catalog_generation==o->selection.catalog_generation&&
        o->room->selection_observed&&o->room->selection.original_story_handoff&&
        o->room->selection.stage_data==v.stage_data&&o->room->selection.catalog_generation==v.catalog_generation;
}
bool marvel_stage01_product_room_phase_prepare(MarvelStage01ProductRoomPhaseOwner*o,
    MarvelStage01RoomOwner*r,MarvelStage01ProductCommonOwner*c,MarvelStage01SourceRegistry*g,const MarvelStage01ProductRoomPhaseHooks*h)
{
    if(!o||o->prepared||!r||r->failed||!r->scene||!r->scene_id||!r->room_generation||!r->selection_observed||
       !r->selection.original_story_handoff||r->receipt_count!=412||!r->plan||!r->plan->original||!r->plan->catalog||
       (r->phase!=MARVEL_STAGE01_ROOM_FACTORY_BOUND&&r->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED)||
       !c||!c->prepared||c->failed||c->class_only||c->class_local_scene||c->room!=r||!c->contexts||!c->catalog||!c->cinematics||
       c->active_scene_stores||
       (c->constructor_active_stores?!marvel_stage01_product_common_constructor_active_owns(c,r):
          (c->active||c->constructor_active_room_generation))||
       !g||!g->prepared||g->failed||g->class_proof||g->room!=r||g->count||g->generation||
       !h||!h->ctx||!h->open_original_scene||!h->owns_original_open_scene||!h->reset_original_object_cache||
       !h->read_level_start_cutscene_disabled||!h->reset_source_active_fields||!h->owns_original_first_virtual_reset||!h->reset_original_damage_display||!h->verify_original_damage_display||!h->visit_actual_remaining||!h->verify_actual_remaining)return false;
    *o=(MarvelStage01ProductRoomPhaseOwner){.room=r,.common=c,.registry=g,.hooks=h,.selection=r->selection,.room_generation=r->room_generation,.prepared=true};
    return selection(o)||fail(o);
}
bool marvel_stage01_product_room_phase_owns_context(void*ctx,const MarvelStage01RoomOwner*r)
{
    MarvelStage01ProductRoomPhaseOwner*o=ctx;MarvelCommonContext current={0};
    if(!o||!o->prepared||o->failed||o->room!=r||!r||r->failed||r->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||
       !r->scene||!r->scene_id||r->room_generation!=o->room_generation||r->scene->nativeMembership!=&r->membership||r->membership.fault||
       !o->registry||o->registry->room!=r||o->registry->failed||!selection(o)||
       !marvel_stage01_product_common_read_context(o->common,&current)||current.editor||!gContextLoading)return false;
    /* Before actual Init, the ordinary top-level source Scene2d.ctor
       already added itself and stored Active. Only the exact retained
       constructor receipt permits this same source room. Legacy actual
       suppressed constructor scope retains null/zero checks. */
    if(!o->common->active_scene_stores){
       if(o->phase_count)return false;
       if(o->common->constructor_active_stores)return
          marvel_stage01_product_common_constructor_active_owns(o->common,r)&&current.active_scene==r->scene&&
          current.room_generation==o->room_generation&&o->hooks->owns_original_open_scene(o->hooks->ctx,r);
       return !current.active_scene&&!current.room_generation&&!o->common->constructor_active_room_generation;
    }
    return current.active_scene==r->scene&&current.room_generation==o->room_generation&&
       o->hooks->owns_original_open_scene(o->hooks->ctx,r);
}
bool marvel_stage01_product_room_phase_begin_repeat(MarvelStage01ProductRoomPhaseOwner*o,const MarvelStage01RepeatRegistryOps*ops,
    MarvelStage01SourceRegistryRow*scratch,size_t cap,void*ctx,bool(*owns)(void*,const MarvelStage01RoomOwner*,unsigned))
{
    if(!o||!marvel_stage01_product_room_phase_owns_context(o,o->room)||!o->room->repeated_reset_running||
       o->room->original_scene_reset_visits!=1||o->reset_visits!=1||o->phase_count!=MARVEL_ROOM_INIT_DIFFICULTY_MODE_FILTER+1||
       !o->reset_registry_generation||o->reset_registry_generation!=o->registry->generation||
       !o->hooks->repeat_original_layer_base_reset||!o->hooks->verify_repeat_original_layer_base_reset||
       !ops||!scratch||cap<o->registry->count||!ctx||!owns||!owns(ctx,o->room,2))return false;
    o->first_phase_count=o->phase_count;o->phase_count=MARVEL_ROOM_RESET_SCENE_FLAGS_AND_CACHE;
    o->prior_reset_registry_generation=o->reset_registry_generation;
    o->repeat_scratch=scratch;o->repeat_capacity=cap;o->repeat_ops=ops;o->repeat_ctx=ctx;o->owns_repeat=owns;return true;
}
static bool collision_reached(void*u,const Scene*s,uint64_t gen,uint64_t visit)
{
    MarvelStage01ProductRoomPhaseOwner*o=u;
    return o&&marvel_stage01_product_room_phase_owns_context(o,o->room)&&o->room->scene==s&&gen==o->room_generation&&
       o->phase_count==MARVEL_ROOM_RESET_DAMAGE_DISPLAY_AND_COLLISIONS&&o->damage_reset_current&&
       visit==o->reset_visits+1&&o->hooks->verify_original_damage_display(o->hooks->ctx,o->room);
}
static bool remaining(MarvelStage01ProductRoomPhaseOwner*o,MarvelStage01RoomSourcePhase p)
{
    return o->hooks->visit_actual_remaining(o->hooks->ctx,o->room,p)&&
        o->hooks->verify_actual_remaining(o->hooks->ctx,o->room,p);
}
bool marvel_stage01_product_room_phase_visit(void*ctx,MarvelStage01RoomOwner*r,MarvelStage01RoomSourcePhase p)
{
    MarvelStage01ProductRoomPhaseOwner*o=ctx;
    if(!o||o->phase_count!=(size_t)p||!marvel_stage01_product_room_phase_owns_context(o,r)||
       (r->repeated_reset_running&&(!o->owns_repeat||!o->owns_repeat(o->repeat_ctx,r,2))))return fail(o);
    Scene*s=r->scene;bool skipped=false;
    switch(p){
    case MARVEL_ROOM_INIT_OPEN_ACTIVE_CONTEXT:
        /* Original Scene2d.Init exact order: Started=false, snapshot
         * effective SpawnerEnabled, lock/openScenes.Add, Active store. */
        if(s->spawnerOff==r->plan->original->scene.spawner_requested_enabled||
           s->spawnDisablerCount<0||s->spawnDisablerCount>SCENE_MAX_SPAWN_DISABLERS||
           !isfinite(s->delayEnableSpawn))return fail(o);
        s->started=false;
        s->spawnerOffOnStart=s->spawnerOff||s->spawnDisablerCount!=0||s->delayEnableSpawn>0.f;
        if(!o->hooks->open_original_scene(o->hooks->ctx,r)||!o->hooks->owns_original_open_scene(o->hooks->ctx,r)||
           !marvel_stage01_product_common_phase(o->common,r,p))return fail(o);
        break;
    case MARVEL_ROOM_INIT_BIND_ALL_SOURCE_SCENE:
        if(o->registry->count||o->registry->generation||
           !marvel_stage01_source_registry_rebuild_authored(o->registry)||o->registry->count!=417)return fail(o);
        o->init_registry_generation=o->registry->generation;
        break;
    case MARVEL_ROOM_RESET_SCENE_FLAGS_AND_CACHE:
        /* Original Scene2d.Reset exact source order: request flag, source
         * AnimationMessagesDisabled setter, Started=false, ResetCache. */
        o->request_spawner_enabled_check=false;
        if(!marvel_stage01_product_common_phase(o->common,r,p))return fail(o);
        s->started=false;
        if(!o->hooks->reset_original_object_cache(o->hooks->ctx,r))return fail(o);
        break;
    case MARVEL_ROOM_RESET_SPAWNER_POLICY:
        if(s->spawnDisablerCount<0||s->spawnDisablerCount>SCENE_MAX_SPAWN_DISABLERS)return fail(o);
        s->spawnerOff=s->spawnerOffOnStart;
        memset(s->spawnDisablers,0,(size_t)s->spawnDisablerCount*sizeof *s->spawnDisablers);
        s->spawnDisablerCount=0;
        if(!o->hooks->read_level_start_cutscene_disabled(o->hooks->ctx,r,&skipped))return fail(o);
        if(skipped)s->spawnerOff=false;
        break;
    case MARVEL_ROOM_RESET_ACTIVE_SCENE_AND_REGISTRY:
        /* Same actual source Active store, then source-owned fields.
         * ClearAll + next contiguous same-scene source bind is one
         * synchronous explicit registry rebuild, never duplicate Init. */
        if(!marvel_stage01_product_common_phase(o->common,r,p)||
           !o->hooks->reset_source_active_fields(o->hooks->ctx,r))return fail(o);
        break;
    case MARVEL_ROOM_RESET_BIND_ALL_SOURCE_SCENE:
        if(r->repeated_reset_running){
           if(o->registry->generation!=o->prior_reset_registry_generation||
              !marvel_stage01_repeat_registry_rebind(&o->repeat_registry,o->registry,o->repeat_scratch,o->repeat_capacity,o->repeat_ops)||
              !o->repeat_registry.done||o->registry->generation==o->prior_reset_registry_generation)return fail(o);
        }else if(!o->init_registry_generation||o->registry->generation!=o->init_registry_generation||
           !marvel_stage01_source_registry_rebuild_authored(o->registry)||o->registry->count!=417||
           o->registry->generation==o->init_registry_generation)return fail(o);
        o->reset_registry_generation=o->registry->generation;
        break;
    case MARVEL_ROOM_RESET_GO_LAYER_BASE_AND_REMOVE_TRANSIENTS:
        if(r->repeated_reset_running){
           if(!o->hooks->repeat_original_layer_base_reset(o->hooks->ctx,r)||
              !o->hooks->verify_repeat_original_layer_base_reset(o->hooks->ctx,r))return fail(o);
        }else if(!remaining(o,p))return fail(o);
        break;
    case MARVEL_ROOM_INIT_BASE_CONTEXT_RESET:
        if(o->reset_visits||!o->hooks->owns_original_first_virtual_reset(o->hooks->ctx,r))return fail(o);
        break;
    case MARVEL_ROOM_INIT_CAMERAS_AND_SCENE_INFO:
        /* Original source Init resumed after true first virtual Reset:
           _initialized=true, UpdateCameras, then actual already attached StageRoom.Init. */
        if(!o->scene_info||!remaining(o,p)||!marvel_stage01_product_scene_info_init(o->scene_info))return fail(o);
        break;
    case MARVEL_ROOM_RESET_SCENE_INFO_AND_GAME_INFO:
        /* Original get_SceneInfo nullable virtual before GameInfo.SceneReset.
           Stage.Init already attached the same StageRoom before the first visit. */
        if(!o->scene_info||!marvel_stage01_product_scene_info_reset(o->scene_info,(unsigned)o->reset_visits+1)||!remaining(o,p))return fail(o);
        break;
    case MARVEL_ROOM_RESET_DAMAGE_DISPLAY_AND_COLLISIONS:
        /* Full original CollisionManager.Reset after actual DamageDisplay
         * includes source body cache clear/rebuild and TestBodyCollisions
         * (noneditor), not merely clearing attack/defender lists. */
        if(!o->collision||o->collision->room!=r||o->collision->common!=o->common||
           !o->hooks->reset_original_damage_display(o->hooks->ctx,r)||
           !o->hooks->verify_original_damage_display(o->hooks->ctx,r))return fail(o);
        o->damage_reset_current=true;
        if(!marvel_stage01_product_collision_reset_visit(o->collision,o,collision_reached))return fail(o);
        o->damage_reset_current=false;
        break;
    default:if(!remaining(o,p))return fail(o);break;
    }
    ++o->phase_count;if(p==MARVEL_ROOM_RESET_HUD_POSTRESET)++o->reset_visits;
    return marvel_stage01_product_room_phase_owns_context(o,r)||fail(o);
}
