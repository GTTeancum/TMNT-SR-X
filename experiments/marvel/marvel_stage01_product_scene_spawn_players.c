#include "marvel_stage01_product_scene_spawn_players.h"
#include <math.h>
#include <limits.h>
static bool fail(MarvelStage01ProductSceneSpawnPlayers*o){if(o)o->failed=true;return false;}
static bool owner(const MarvelStage01ProductSceneSpawnPlayers*o)
{
 const MarvelStage01RoomOwner*r=o?o->room:NULL;
 return o&&o->prepared&&!o->failed&&r&&!r->failed&&r->scene&&r->selection_observed&&r->selection.original_story_handoff&&
   r->room_generation==o->room_generation&&o->common&&o->common->prepared&&!o->common->failed&&!o->common->class_only&&
   !o->common->pre_context&&o->common->room==r&&o->registry&&o->registry->prepared&&!o->registry->class_proof&&
   !o->registry->failed&&o->registry->room==r&&o->original&&o->players&&!o->players->failed&&!o->players->class_empty_only&&
   o->players->id==o->participants&&o->source&&o->source->owns_original_players(o->source->ctx,r,o->players);
}
static bool phase(const MarvelStage01ProductSceneSpawnPlayers*o,MarvelStage01RoomSourcePhase p,unsigned visit)
{
 MarvelCommonContext c;
 return owner(o)&&o->room->phase==MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED&&o->original->room==o->room&&
   o->original->begun&&!o->original->failed&&marvel_stage01_product_common_read_context(o->common,&c)&&
   !c.editor&&!c.network_connected&&c.active_scene==o->room->scene&&c.room_generation==o->room_generation&&
   marvel_stage01_source_registry_active_scene(o->registry,o->room->scene)&&
   o->source->owns_original_phase(o->source->ctx,o->room,p,visit);
}
static bool spawner(const Scene*s,bool*out)
{
 if(!s||!out||s->spawnDisablerCount<0||s->spawnDisablerCount>SCENE_MAX_SPAWN_DISABLERS||!isfinite(s->delayEnableSpawn))return false;
 *out=!s->spawnerOff&&s->spawnDisablerCount==0&&s->delayEnableSpawn<=0.f;return true;
}
static bool dictionary(const MarvelStage01ProductSceneSpawnPlayers*o)
{
 const MarvelSceneParticipants*m=&o->room->participants;
 if(m->count>MARVEL_SCENE_SEATS||!o->source->owns_original_scene_dictionary(o->source->ctx,o->room,m))return false;
 for(unsigned i=0;i<m->count;i++){
   const MarvelSceneSeat*s=m->seats+i;if(!s->participant||!s->count||s->count>MARVEL_SCENE_HEROES_PER_SEAT)return false;
   for(unsigned j=0;j<i;j++)if(m->seats[j].participant==s->participant)return false;
   for(unsigned j=0;j<s->count;j++){
     SceneObject*b=NULL;const MarvelStage01SourceRegistryRow*r=NULL;
     if(!s->actor[j]||!marvel_scene_identity_resolve(&o->room->identities,s->actor[j],&b)||!b||b->kind!=OBJ_PLAYER||
        ((Player*)b)->c.scene!=o->room->scene||!marvel_stage01_source_registry_find_body(o->registry,b,&r)||
        !r||r->member_id!=s->actor[j]||!r->external)return false;
   }
 }
 return true;
}
bool marvel_stage01_product_scene_spawn_players_prepare(MarvelStage01ProductSceneSpawnPlayers*o,MarvelStage01RoomOwner*r,
 MarvelStage01ProductCommonOwner*c,MarvelStage01SourceRegistry*x,MarvelStage01OriginalRoomLifecycle*l,
 MarvelSourcePlayerManager*p,const MarvelStage01ProductSceneSpawnSource*s)
{
 if(!o||o->prepared||!r||!c||!x||!l||!p||!p->id||!s||!s->ctx||!s->owns_original_phase||
    !s->owns_original_players||!s->owns_original_scene_dictionary||!s->read_joining_network_game||
    !s->read_can_cleanup_removed_players||!s->visit_spawn_after_local_gates||!s->cleanup_removed_players)return false;
 *o=(MarvelStage01ProductSceneSpawnPlayers){.room=r,.common=c,.registry=x,.original=l,.players=p,.source=s,
   .room_generation=r->room_generation,.participants=p->id,.prepared=true};
 return owner(o)||fail(o);
}
bool marvel_stage01_product_scene_spawn_players_begin_reset(MarvelStage01ProductSceneSpawnPlayers*o)
{
 unsigned v=o?o->reset_visit+1u:0;
 if(!v||v>2||!phase(o,MARVEL_ROOM_RESET_BASE_CONTEXT_AND_PLAYERS,v)||
    o->original->original_reset_visits!=v-1||o->room->original_scene_reset_visits!=v-1||
    o->room->repeated_reset_running!=(v==2)||o->source_initialized!=(v==2)||
    o->reset_entered||o->spawn_players_visits!=v-1)return fail(o);
 /* Source #13172 after base Context.Reset, before original dictionary Clear.
    Original native Scene.Started is independent of _initialized backing. */
 o->reset_visit=v;o->attempted_to_spawn_once=false;o->reset_entered=true;o->spawn_done=false;
 return true;
}
bool marvel_stage01_product_scene_spawn_players_init_latch(MarvelStage01ProductSceneSpawnPlayers*o)
{
 if(!phase(o,MARVEL_ROOM_INIT_CAMERAS_AND_SCENE_INFO,1)||o->source_initialized||o->initialization_writes||
    o->reset_visit!=1||o->original->original_reset_visits!=1||o->room->original_scene_reset_visits!=0||
    o->room->repeated_reset_running||!o->room->scene->started||!o->spawn_done||o->spawn_players_visits!=1||
    o->reset_entered||o->cleanup_visits!=1)return fail(o);
 /* Source Scene2d.Init #13169 virtual Reset at 0x271, THEN true at 0x278,
    BEFORE UpdateCameras/SceneInfo.Init. Never derive from Started. */
 o->source_initialized=true;++o->initialization_writes;return true;
}
bool marvel_stage01_product_scene_spawn_players_visit(MarvelStage01ProductSceneSpawnPlayers*o)
{
 unsigned v=o?o->reset_visit:0;
 if(!v||v>2||!phase(o,MARVEL_ROOM_RESET_SPAWN_PLAYERS,v)||!o->reset_entered||o->spawn_done||
    o->source_initialized!=(v==2)||o->original->original_reset_visits!=v-1||
    o->spawn_players_visits!=v-1||o->cleanup_visits!=v-1||o->players->count>MARVEL_SOURCE_MAX_PLAYERS||
    !dictionary(o))return fail(o);
 const Vec3 zero={0};bool any=false;const size_t n=o->players->count;uint64_t ids[MARVEL_SOURCE_MAX_PLAYERS]={0};
 /* Positively observe original actual PlayerManager list in its retained
    insertion order, including a genuine empty list if original has none. */
 for(size_t i=0;i<n;i++){
   MarvelSourcePlayer*p=o->players->rows+i;
   if(!p->id||!p->live||marvel_source_player(o->players,p->id)!=p)return fail(o);
   ids[i]=p->id;
 }
 for(size_t i=0;i<n;i++){
   if(o->players->count!=n||!phase(o,MARVEL_ROOM_RESET_SPAWN_PLAYERS,v))return fail(o);
   for(size_t j=0;j<n;j++)if(o->players->rows[j].id!=ids[j]||!o->players->rows[j].live)return fail(o);
   MarvelSourcePlayer*p=o->players->rows+i;++o->player_visits;
   /* Original SpawnPlayer #13181 returns false before spawner, source
      template or native actor lookup if original _initialized is false. */
   if(!o->source_initialized){++o->early_uninitialized_refusals;continue;}
   bool joining=false;
   if(!o->source->read_joining_network_game(o->source->ctx,o->room,&joining))return fail(o);
   if(joining){++o->joining_refusals;continue;}
   bool enabled=false;
   if(!spawner(o->room->scene,&enabled))return fail(o);
   if(!enabled){++o->disabled_spawner_refusals;continue;}
   /* Actual normal local root; network received-game-sync path has its
      separate source owner, never converted to a local true outcome. */
   if(!p->local)return fail(o);
   bool spawned=false;++o->positive_calls;
   if(!o->source->visit_spawn_after_local_gates(o->source->ctx,o->room,p,true,zero,false,&spawned)||
      !phase(o,MARVEL_ROOM_RESET_SPAWN_PLAYERS,v)||!dictionary(o))return fail(o);
   if(spawned){any=true;++o->spawned;}
 }
 bool enabled=false;
 if(o->players->count!=n||!dictionary(o)||
    (o->source_initialized&&!spawner(o->room->scene,&enabled)))return fail(o);
 for(size_t j=0;j<n;j++)if(o->players->rows[j].id!=ids[j]||!o->players->rows[j].live)return fail(o);
 /* Original SpawnPlayers #13182 tail sets attempt flag only if current
    initialized, actual effective SpawnerEnabled and positive result OR
    actual source Scene._players.Count>0. */
 if(o->source_initialized&&enabled&&(any||o->room->participants.count))o->attempted_to_spawn_once=true;
 bool cleanup=false;
 if(!o->source->read_can_cleanup_removed_players(o->source->ctx,o->room,&cleanup))return fail(o);
 if(cleanup){
   /* Original CleanupRemovedPlayers #13183 calls actual Contains on each
      mapped source participant, then removes collected old keys. The
      already-authenticated stable original manager rows are our exact
      Contains subject. An unavailable catalog lookup is not interpreted
      as an absent source participant. */
   bool stale=false;
   for(unsigned i=0;i<o->room->participants.count;i++){
      bool present=false;for(size_t j=0;j<n;j++)if(ids[j]==o->room->participants.seats[i].participant)present=true;
      if(!present)stale=true;
   }
   if(stale&&!o->source->cleanup_removed_players(o->source->ctx,o->room,&o->room->participants))return fail(o);
   if(!dictionary(o)||o->players->count!=n)return fail(o);
   for(size_t j=0;j<n;j++)if(ids[j]!=o->players->rows[j].id||!o->players->rows[j].live)return fail(o);
   for(unsigned i=0;i<o->room->participants.count;i++){
      bool present=false;for(size_t j=0;j<n;j++)if(ids[j]==o->room->participants.seats[i].participant)present=true;
      if(!present)return fail(o);
   }
 }
 ++o->cleanup_visits;++o->spawn_players_visits;o->spawn_done=true;o->reset_entered=false;
 return phase(o,MARVEL_ROOM_RESET_SPAWN_PLAYERS,v)||fail(o);
}
bool marvel_stage01_product_scene_spawn_players_verify(const MarvelStage01ProductSceneSpawnPlayers*o,MarvelStage01RoomSourcePhase p)
{
 if(!owner(o))return false;
 switch(p){
 case MARVEL_ROOM_RESET_BASE_CONTEXT_AND_PLAYERS:return o->reset_entered&&!o->spawn_done&&!o->attempted_to_spawn_once;
 case MARVEL_ROOM_INIT_CAMERAS_AND_SCENE_INFO:return o->source_initialized&&o->initialization_writes==1&&o->spawn_players_visits==1;
 case MARVEL_ROOM_RESET_SPAWN_PLAYERS:return o->spawn_done&&!o->reset_entered&&o->spawn_players_visits==o->reset_visit&&
     o->cleanup_visits==o->reset_visit&&o->source_initialized==(o->reset_visit==2)&&dictionary(o);
 default:return false;
 }
}
