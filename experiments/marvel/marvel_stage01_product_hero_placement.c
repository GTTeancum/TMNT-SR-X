#include "marvel_stage01_product_hero_placement.h"
#include <math.h>

static bool owned(const MarvelStage01ProductHeroPlacement*o)
{
    const MarvelProductHeroPreloadSession*s=o?o->preload:NULL;
    const MarvelStage01RoomOwner*r=o?o->room:NULL;
    return o&&o->configured&&!o->failed&&o->source&&s&&s->finished&&s->receipt.completed&&
      s->receipt.body_count==60&&s->receipt.template_count==15&&s->catalog_only&&s->player_manager_attached&&
      s->data&&s->data->players_ready&&s->data->catalog.sealed&&s->runtime.roster.players==&s->data->players&&
      s->assets.players==&s->data->players&&s->runtime.product==s->common&&!s->common->class_only&&!s->common->pre_context&&
      !s->common->failed&&s->common->room==r&&r&&!r->failed&&r->selection_observed&&r->selection.original_story_handoff&&
      o->registry&&o->registry->room==r&&!o->registry->class_proof&&!o->registry->failed&&s->runtime.registry==o->registry&&
      s->runtime.room_hooks==o->room_hooks&&s->pools.runtime==&s->runtime&&s->pools.assets==&s->assets&&
      s->pools.global==s->global&&s->global->hero_ctx==&s->pools&&
      o->source->owns_original_stage(o->source->ctx,r,&s->data->players);
}
static bool current(MarvelStage01ProductHeroPlacement*o,MarvelStage01PlacementRoom*v)
{
    MarvelCommonContext c;
    return v&&owned(o)&&marvel_stage01_room_active_placement(o->room,v)&&
      marvel_stage01_product_common_read_context(o->preload->common,&c)&&!c.editor&&!c.network_connected&&
      c.active_scene==v->scene&&c.room_generation==v->generation&&
      marvel_stage01_source_registry_active_scene(o->registry,v->scene);
}
static MarvelSourcePlayer*actual_player(MarvelStage01ProductHeroPlacement*o,uint64_t id)
{
    MarvelStage01PlacementRoom v={0};
    if(!id||!current(o,&v))return NULL;
    MarvelStage01ProductGlobalData*d=o->preload->data;
    MarvelSourcePlayer*p=marvel_source_player(&d->players,id);
    bool ready=false,accepted=false;
    if(!p||!p->local||!p->live||!p->started||p->hero_limit!=MARVEL_SOURCE_HERO_LIMIT||p->current_hero>=p->hero_limit||
       !marvel_source_save_read_ready(&d->save,p->save,&ready,&accepted)||!ready||!accepted||
       !o->source->owns_started_selection(o->source->ctx,o->room,p))return NULL;
    for(unsigned i=0;i<p->hero_limit;++i)
      if(!p->heroes[i].id||p->heroes[i].owner!=p->id||p->heroes[i].character_index<0||
         p->heroes[i].palette_index<0||!marvel_source_player_character(&d->players,p,i))return NULL;
    return p;
}
static bool earlier(void*u,uint64_t scene,uint64_t participant,MarvelStage01EarlierSpawnView*out)
{
    MarvelStage01ProductHeroPlacement*o=u;MarvelStage01PlacementRoom v={0};
    if(!out||!current(o,&v)||scene!=v.scene_id)return false;
    MarvelSourcePlayer*p=actual_player(o,participant);bool joining;
    if(!p||!o->source->read_joining_network_game(o->source->ctx,o->room,&joining)||
       v.scene->spawnDisablerCount<0||!isfinite(v.scene->delayEnableSpawn))return false;
    /* Original Scene2d.SpawnerEnabled #13047 reads all three live fields.
       PUBLISHED exact original Init plus two Reset visits prove _initialized. */
    if(o->room->original_scene_reset_visits!=2||!v.scene->started)return false;
    *out=(MarvelStage01EarlierSpawnView){scene,participant,true,joining,
        !v.scene->spawnerOff&&v.scene->spawnDisablerCount==0&&v.scene->delayEnableSpawn<=0.f,p->local,p->hero_limit};
    return true;
}
static const MarvelStage01SelectedTemplateOwner*original_roster(MarvelStage01ProductHeroPlacement*o)
{return owned(o)?&o->preload->data->players.selected:NULL;}
static bool shape(void*u,uint64_t id,MarvelStage01RosterShape*out)
{
    MarvelStage01ProductHeroPlacement*o=u;const MarvelStage01SelectedTemplateOwner*r=original_roster(o);
    return r&&actual_player(o,id)&&r->read_roster_shape(r->ctx,id,out);
}
static bool slot(void*u,uint64_t id,size_t i,MarvelStage01RosterSlot*out)
{
    MarvelStage01ProductHeroPlacement*o=u;const MarvelStage01SelectedTemplateOwner*r=original_roster(o);
    return r&&actual_player(o,id)&&r->read_fixed_hero(r->ctx,id,i,out);
}
static bool character(void*u,const MarvelStage01RosterSlot*s,MarvelStage01SelectedCharacter*out)
{
    MarvelStage01ProductHeroPlacement*o=u;const MarvelStage01SelectedTemplateOwner*r=original_roster(o);
    return r&&s&&actual_player(o,s->participant)&&r->read_fixed_character_info(r->ctx,s,out);
}
static bool retain(void*u,const MarvelStage01RosterShape*s)
{
    MarvelStage01ProductHeroPlacement*o=u;const MarvelStage01SelectedTemplateOwner*r=original_roster(o);
    return r&&s&&actual_player(o,s->participant)&&r->retains_roster(r->ctx,s);
}
static bool fallback(void*u,MarvelCookedBytes*out)
{
    MarvelStage01ProductHeroPlacement*o=u;const MarvelStage01SelectedTemplateOwner*r=original_roster(o);
    return r&&r->read_default_template&&r->read_default_template(r->ctx,out);
}
static bool can_spawn(void*u,uint64_t scene,uint64_t id,bool*out)
{
    MarvelStage01ProductHeroPlacement*o=u;MarvelStage01PlacementRoom v={0};
    if(!out||!current(o,&v)||scene!=v.scene_id)return false;
    const MarvelSourcePlayer*p=actual_player(o,id);if(!p)return false;
    /* Both source fixed HeroInfo dispatches must be available before
       original AddPlayer produces the first body. All 15 native Init
       classes are retained, but only Nova/Spider virtual Reset is
       currently implemented; do not partially materialize a different
       actual selected hero or replace the user's second fixed slot. */
    for(unsigned i=0;i<p->hero_limit;i++){
      const MarvelStage01CharacterInfo*c=marvel_source_player_character(&o->preload->data->players,p,i);uint64_t template_id=0;
      if(!c||!marvel_stage01_native_pool_resolve_selected_template(&o->preload->pools.registry,c->character_info,c->actor_template,false,&template_id))return false;
      const MarvelStage01BodyOwnerSlot*slot=marvel_stage01_body_owner_find(&o->preload->assets,c->character_info,template_id);
      if(!slot||(slot->input.type!=MARVEL_BODY_TEMPLATE_NOVA&&slot->input.type!=MARVEL_BODY_TEMPLATE_SPIDERMAN))return false;
    }
    /* Original PlayerInfo.CanCurrentlySpawn #10256 literal ldarg absent,
       ldc.i4.1 ret. Actual GamePlayerInfo has no virtual override. */
    *out=true;return true;
}
static bool player_id(void*u,uint64_t p,int32_t*out)
{MarvelSourcePlayer*x=actual_player(u,p);if(!x||!out||x->player_id>=MARVEL_SOURCE_MAX_PLAYERS)return false;*out=(int32_t)x->player_id;return true;}
static bool current_hero(void*u,uint64_t p,unsigned*out)
{MarvelSourcePlayer*x=actual_player(u,p);if(!x||!out)return false;*out=x->current_hero;return true;}
static bool enter(void*u)
{MarvelStage01ProductHeroPlacement*o=u;return owned(o)&&marvel_source_hero_pool_enter(&o->preload->pools);}
static void leave(void*u)
{MarvelStage01ProductHeroPlacement*o=u;if(!o||!o->preload||!marvel_source_hero_pool_leave(&o->preload->pools)){if(o)o->failed=true;}}
static bool pool_max(void*u,uint64_t t,bool*known,int32_t*out)
{MarvelStage01ProductHeroPlacement*o=u;return owned(o)&&marvel_source_hero_pool_max(&o->preload->pools,t,known,out);}
static bool grow(void*u,uint64_t t,int32_t n,bool ctor,bool existing)
{MarvelStage01ProductHeroPlacement*o=u;return owned(o)&&marvel_source_hero_pool_grow(&o->preload->pools,t,n,ctor,existing);}
#define BODY_1(name,method) static bool name(void*u,Player*p) {MarvelStage01ProductHeroPlacement*o=u;return owned(o)&&method(&o->preload->bodies,p);}
#define BODY_2(name,method,arg) static bool name(void*u,Player*p,arg v) {MarvelStage01ProductHeroPlacement*o=u;return owned(o)&&method(&o->preload->bodies,p,v);}
BODY_2(attach,marvel_stage01_native_body_attach_scene,Scene*)
BODY_2(base,marvel_stage01_native_body_base_scene,bool)
BODY_2(disposed,marvel_stage01_native_body_set_disposed,bool)
BODY_1(creator,marvel_stage01_native_body_clear_creator)
BODY_1(reset,marvel_stage01_native_body_reset)
BODY_1(postreset,marvel_stage01_native_body_post_reset)
BODY_1(load,marvel_stage01_native_body_load)
BODY_1(just_spawned,marvel_stage01_native_body_just_spawned)
BODY_2(active,marvel_stage01_native_body_active,bool)
#undef BODY_1
#undef BODY_2
static bool ordinary_spawn(void*u,const Player*p,uint64_t t)
{
    MarvelStage01ProductHeroPlacement*o=u;MarvelStage01DetachedBody*b=NULL;
    /* Actual source CosmicGhostRider.SetPlayerInfo overrides base and has
       a separate ammo tail. Do not silently use base-only virtual dispatch. */
    return owned(o)&&marvel_stage01_native_materialized_body(&o->preload->bodies,p,&b)&&
      b&&b->plan&&b->plan->lease&&b->plan->lease->input&&(b->plan->lease->input->type==MARVEL_BODY_TEMPLATE_NOVA||b->plan->lease->input->type==MARVEL_BODY_TEMPLATE_SPIDERMAN)&&
      marvel_stage01_native_body_owns_ordinary_spawn(&o->preload->bodies,p,t);
}
static bool notice(void*u,uint64_t scene,uint64_t id,bool network,bool reliable)
{
    MarvelStage01ProductHeroPlacement*o=u;MarvelStage01PlacementRoom v={0};
    if(network||reliable||!current(o,&v)||scene!=v.scene_id)return false;
    const MarvelSourcePlayer*p=actual_player(o,id);
    return p&&o->source->send_original_player_spawned17(o->source->ctx,o->room,p,network,reliable);
}
bool marvel_stage01_product_hero_placement_prepare(MarvelStage01ProductHeroPlacement*o,
    MarvelProductHeroPreloadSession*s,MarvelStage01RoomOwner*r,MarvelStage01SourceRegistry*x,
    const MarvelSourceHeroRuntimeHooks*h,const MarvelStage01ProductHeroPlacementSource*source)
{
    if(!o||o->configured||!s||!s->finished||!s->player_manager_attached||!s->catalog_only||!s->data||
       !r||r->failed||!r->selection_observed||!r->selection.original_story_handoff||!x||x->room!=r||
       !source||!source->owns_original_stage||!source->owns_started_selection||!source->read_joining_network_game||
       !source->send_original_player_spawned17||!source->owns_original_stage(source->ctx,r,&s->data->players)||
       !marvel_source_hero_runtime_bind_product_room_hooks(&s->runtime,x,h))return false;
    *o=(MarvelStage01ProductHeroPlacement){.preload=s,.room=r,.registry=x,.source=source,.room_hooks=h,.configured=true};
    o->selected=(MarvelStage01SelectedTemplateOwner){.ctx=o,.read_earlier_spawn_view=earlier,.read_roster_shape=shape,
       .read_fixed_hero=slot,.read_fixed_character_info=character,.read_default_template=fallback,.retains_roster=retain};
    o->notice=(MarvelSpawnNoticeOps){.ctx=o,.visit_original_spawn_notice=notice};
    if(!owned(o)||!marvel_stage01_native_body_spawn_services_configure(&o->spawn,&s->bodies,&o->native))goto fail;
    o->lifecycle=(MarvelStage01PlacementOps){.ctx=o,.can_currently_spawn=can_spawn,.read_original_player_id=player_id,
       .read_current_hero_index=current_hero,.enter_original_pool_lock=enter,.leave_original_pool_lock=leave,
       .read_registered_pool_max=pool_max,.grow_original_pool=grow,.attach_scene=attach,.set_original_base_scene_object=base,
       .set_original_disposed=disposed,.clear_original_creator=creator,.reset_original=reset,.post_reset_original=postreset,
       .load_original=load,.just_spawned_original=just_spawned,.owns_ordinary_spawn_in=ordinary_spawn,.typed_spawn_in=&o->spawn.spawn_in,
       .post_spawn=&o->spawn.post_body,.set_original_virtual_active=active,.notice=&o->notice};
    if(!marvel_stage01_native_placement_owner_configure(&o->native,r,&o->selected,&s->pools.registry,&o->lifecycle))goto fail;
    return true;
fail:o->failed=true;return false;
}
bool marvel_stage01_product_hero_placement_active_scene(void*u,MarvelStage01Id*out)
{MarvelStage01ProductHeroPlacement*o=u;return owned(o)&&marvel_stage01_native_owner_active_scene(&o->native,out);}
MarvelNYCutSpawnVisit marvel_stage01_product_hero_placement_spawn(void*u,MarvelStage01Id scene,MarvelStage01Id participant,MarvelNYPosition p,bool at,bool force)
{MarvelStage01ProductHeroPlacement*o=u;return owned(o)?marvel_stage01_native_owner_visit_spawn(&o->native,scene,participant,p,at,force):MARVEL_NY_CUT_SPAWN_UNAVAILABLE;}
bool marvel_stage01_product_hero_placement_floor(void*u,MarvelSceneIdentity id,float*out)
{MarvelStage01ProductHeroPlacement*o=u;return owned(o)&&marvel_stage01_native_owner_floor(&o->native,id,out);}
bool marvel_stage01_product_hero_placement_fixed_index(void*u,MarvelSceneIdentity id,unsigned*out)
{MarvelStage01ProductHeroPlacement*o=u;return owned(o)&&marvel_stage01_native_owner_fixed_index(&o->native,id,out);}
