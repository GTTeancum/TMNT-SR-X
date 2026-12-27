#include "marvel_stage01_product_scene_info.h"
#include "marvel_stage01_product_stage_info_owner.h"
#include <math.h>
/* Original ParisEngine SceneInfo #12850 Init/#12852 Reset/#12855
 * PostTick literal ret; ctor #12856 only Object..ctor.
 * Game.exe GameSceneInfo #130 Reset -> base, _spawnedPlayer=TrySpawnPlayer;
 * #131 only first actual PlayerInfo, StartGame if !StartedGame else StartLevel;
 * #132 PostTick base then if !_spawnedPlayer repeat same original TrySpawnPlayer.
 * #133 ctor only base. Scene2d.Init #13169 constructs registered type
 * with Activator.CreateInstance only when current SceneInfo property null. */
static bool failed(MarvelStage01ProductSceneInfoOwner*o){if(o)o->failed=true;return false;}
static bool current(const MarvelStage01ProductSceneInfoOwner*o)
{
    if(o&&o->stage_room){
        /* StageRoom is the actual source SceneInfo property; generic
           typed GameSceneInfo must not be allocated or consulted. */
        return o->prepared&&!o->failed&&o->room&&o->global&&o->source&&
          o->source->owns_original_occurrence&&!o->types&&!o->serial&&!o->scene_info&&!o->storage.identity&&!o->constructing&&
          o->room->room_generation==o->room_generation&&o->global->generation==o->source_generation&&
          o->stage_room->globals&&o->stage_room->globals->data==o->global&&
          marvel_stage01_product_stage_info_owns_attached(o->stage_room,o->room);
    }
    return o&&o->prepared&&!o->failed&&o->room&&!o->room->failed&&o->room->scene&&o->room->scene_id&&
       o->room->selection_observed&&o->room->selection.original_story_handoff&&
       o->room->room_generation==o->room_generation&&
       o->room->phase>=MARVEL_STAGE01_ROOM_STAGED&&o->room->phase<=MARVEL_STAGE01_ROOM_PUBLISHED&&
       o->global&&o->global->prepared&&!o->global->failed&&o->global->generation==o->source_generation&&
       o->global->players_ready&&o->global->player_manager==o->global->players.id&&
       o->global->players.id&&!o->global->players.failed&&o->types&&o->types->globals&&
       o->types->globals->data==o->global&&o->types->generation==o->source_generation&&o->serial==o->types->serial&&
       o->source&&o->source->owns_actual_players(o->source->ctx,o->global,&o->global->players);
}
static bool initialized(const MarvelStage01ProductSceneInfoOwner*o)
{
    const MarvelProductOriginalType*t=NULL;
    if(o&&o->stage_room)return current(o)&&o->stage_room->inits==1;
    return current(o)&&o->scene_info==&o->storage&&o->storage.owner==o&&o->storage.identity&&o->storage.initialized&&
       marvel_product_original_types_lookup(o->types,MARVEL_TYPE_SCENE_INFO,&t)&&o->storage.source_type==t;
}
static bool create_reached(void*u,const MarvelProductOriginalType*t,const void*arg)
{
    MarvelProductOriginalTypeRegistry*r=u;const MarvelStage01ProductSceneInfoOwner*o=arg;
    return current(o)&&o->types==r&&o->constructing&&!o->scene_info&&!o->storage.identity&&
       o->room->phase==MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED&&o->scene_reset_visits==1&&o->null_reset_visits==1&&t&&t->slot==MARVEL_TYPE_SCENE_INFO&&
       o->source->owns_original_occurrence(o->source->ctx,o->room,MARVEL_SCENE_INFO_INIT,1,0);
}
static bool create(void*u,const MarvelProductOriginalType*t,const void*arg,void**out)
{
    MarvelStage01ProductSceneInfoOwner*o=(MarvelStage01ProductSceneInfoOwner*)arg;
    if(!out||!create_reached(u,t,arg)||*o->serial==UINT64_MAX)return false;
    /* Genuine source ctor: actual stable native storage, base constructor
       no additional source fields, derived _spawnedPlayer default false. */
    o->storage=(MarvelStage01ProductSceneInfo){.owner=o,.source_type=t,.identity=++*o->serial};
    *out=&o->storage;return true;
}
static bool instance(void*u,const MarvelProductOriginalType*t,const void*body)
{
    const MarvelStage01ProductSceneInfo*b=body;
    return b&&b->owner&&b==&b->owner->storage&&current(b->owner)&&b->owner->types==u&&
       b->identity&&b->source_type==t&&t->slot==MARVEL_TYPE_SCENE_INFO;
}
bool marvel_stage01_product_scene_info_bind_type(MarvelProductOriginalTypeRegistry*r)
{
    const MarvelProductOriginalTypeFactory f={r,create_reached,create,instance};
    return r&&marvel_product_original_types_bind_factory(r,MARVEL_TYPE_SCENE_INFO,&f);
}
bool marvel_stage01_product_scene_info_prepare(MarvelStage01ProductSceneInfoOwner*o,MarvelStage01RoomOwner*r,
    MarvelStage01ProductGlobalData*g,MarvelProductOriginalTypeRegistry*t,const MarvelStage01ProductSceneInfoSource*s,uint64_t*serial)
{
    if(!o||o->prepared||!r||!g||!t||!s||!s->ctx||!s->owns_original_occurrence||!s->owns_actual_players||
       !serial||t->factories[MARVEL_TYPE_SCENE_INFO].ctx!=t||
       t->factories[MARVEL_TYPE_SCENE_INFO].construct!=create)return false;
    *o=(MarvelStage01ProductSceneInfoOwner){.room=r,.global=g,.types=t,.source=s,.room_generation=r->room_generation,
       .source_generation=g->generation,.serial=serial,.prepared=true};
    return current(o)||failed(o);
}
bool marvel_stage01_product_scene_info_prepare_stage_room(MarvelStage01ProductSceneInfoOwner*o,MarvelStage01RoomOwner*r,
    MarvelStage01ProductGlobalData*g,MarvelStage01ProductStageInfoOwner*t,const MarvelStage01ProductSceneInfoSource*s)
{
    if(!o||o->prepared||!r||!g||!t||!s||!s->ctx||!s->owns_original_occurrence||
       r->phase!=MARVEL_STAGE01_ROOM_FACTORY_BOUND||!t->globals||t->globals->data!=g||
       !marvel_stage01_product_stage_info_owns_attached(t,r)||t->inits||t->resets||t->registered_first)return false;
    *o=(MarvelStage01ProductSceneInfoOwner){.room=r,.global=g,.source=s,.stage_room=t,
       .room_generation=r->room_generation,.source_generation=g->generation,.prepared=true};
    return current(o)||failed(o);
}
bool marvel_stage01_product_scene_info_init(MarvelStage01ProductSceneInfoOwner*o)
{
    if(o&&o->stage_room){
        /* #13169 source property nonnull skips Activator. StageRoom.Init
           #10793 calls literal inherited SceneInfo.Init #12850. */
        if(!current(o)||o->scene_reset_visits!=1||o->reset_visits!=1||o->null_reset_visits||
           o->stage_room->inits||o->stage_room->resets!=1||o->room->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||
           !o->source->owns_original_occurrence(o->source->ctx,o->room,MARVEL_SCENE_INFO_INIT,1,0)||
           !marvel_stage01_product_stage_info_visit(o->stage_room,o->room,MARVEL_SOURCE_SCENE_INFO_INIT,1))return failed(o);
        return initialized(o)||failed(o);
    }
    if(!current(o)||o->constructing||o->scene_info||o->storage.identity||o->scene_reset_visits!=1||o->null_reset_visits!=1||o->reset_visits||o->room->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||
       !o->source->owns_original_occurrence(o->source->ctx,o->room,MARVEL_SCENE_INFO_INIT,1,0))return failed(o);
    void*source_type_instance=NULL;o->constructing=true;
    bool ok=marvel_product_original_types_construct(o->types,MARVEL_TYPE_SCENE_INFO,o,&source_type_instance);
    o->constructing=false;
    if(!ok||source_type_instance!=&o->storage||o->storage.initialized)return failed(o);
    o->scene_info=source_type_instance; /* actual source set_SceneInfo */
    o->storage.initialized=true; /* inherited source SceneInfo.Init empty */
    return initialized(o)||failed(o);
}
static bool try_first(MarvelStage01ProductSceneInfoOwner*o)
{
    if(!initialized(o)||o->try_visits==SIZE_MAX)return failed(o);
    MarvelSourcePlayerManager*m=&o->global->players;
    if(m->count>MARVEL_SOURCE_MAX_PLAYERS)return failed(o);
    ++o->try_visits;
    if(!m->count){o->storage.spawned_player=false;o->last_first_player=0;return true;}
    /* Source list index 0, not PlayerID0 and not an invented participant. */
    MarvelSourcePlayer*p=m->rows;const uint64_t id=p->id;
    if(!id||!p->live||marvel_source_player(m,id)!=p)return failed(o);
    bool started=p->started;
    if(started){if(!marvel_source_player_start_level(m,p))return failed(o);++o->start_levels;}
    else {if(!marvel_source_player_start_game(m,p))return failed(o);++o->start_games;}
    if(!initialized(o)||marvel_source_player(m,id)!=p||!p->started||m->rows!=p)return failed(o);
    o->storage.spawned_player=true;o->last_first_player=id;return true;
}
bool marvel_stage01_product_scene_info_reset(MarvelStage01ProductSceneInfoOwner*o,unsigned visit)
{
    if(!current(o)||o->room->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||
       visit!=o->scene_reset_visits+1||visit!=o->room->original_scene_reset_visits+1||
       !o->source->owns_original_occurrence(o->source->ctx,o->room,MARVEL_SCENE_INFO_RESET,visit,0))return failed(o);
    if(o->stage_room){
        /* Stage.Init #10668 IL0080 assigned this same source StageRoom
           prior to Scene.Init IL00f9: both actual Reset virtual calls
           reach StageRoom.Reset #10795 and literal SceneInfo.Reset. */
        if(visit>2||o->null_reset_visits||o->reset_visits+1!=visit||
           o->stage_room->resets+1!=visit||(visit==1?o->stage_room->inits!=0:!initialized(o))||
           !marvel_stage01_product_stage_info_visit(o->stage_room,o->room,MARVEL_SOURCE_SCENE_INFO_RESET,visit))return failed(o);
        ++o->reset_visits;++o->scene_reset_visits;return true;
    }
    /* Scene2d.Init #13169 callvirt Context.Reset dispatches virtual
       Scene2d.Reset before SceneInfo property's Activator.CreateInstance.
       Original first Reset's get_SceneInfo null branch skips this virtual,
       not GameInfo.SceneReset or any other source Reset operation. */
    if(visit==1){
       if(o->scene_info||o->storage.identity||o->null_reset_visits||o->reset_visits)return failed(o);
       ++o->scene_reset_visits;++o->null_reset_visits;return true;
    }
    if(!initialized(o)||o->null_reset_visits!=1||o->reset_visits+1!=visit-1)return failed(o);
    /* Base SceneInfo.Reset empty, then actual GameSceneInfo.TrySpawnPlayer. */
    if(!try_first(o))return failed(o);
    ++o->reset_visits;++o->scene_reset_visits;return true;
}
bool marvel_stage01_product_scene_info_posttick(MarvelStage01ProductSceneInfoOwner*o,uint64_t visit,float dt)
{
    if(!initialized(o)||o->room->phase!=MARVEL_STAGE01_ROOM_PUBLISHED||!visit||visit<=o->last_post_tick||!isfinite(dt)||dt<0||
       !o->scene_reset_visits||!o->source->owns_original_occurrence(o->source->ctx,o->room,MARVEL_SCENE_INFO_POSTTICK,visit,dt))return failed(o);
    if(o->stage_room){
        /* StageRoom inherits literal SceneInfo.PostTick #12855.
           No GameSceneInfo.TrySpawnPlayer/StartGame/StartLevel. */
        if(!marvel_stage01_product_stage_info_owns_registered(o->stage_room,o->room)||o->scene_reset_visits!=2||
           o->reset_visits!=2||o->null_reset_visits||o->try_visits||o->start_games||o->start_levels)return failed(o);
        o->last_post_tick=visit;++o->post_ticks;return true;
    }
    /* Base PostTick empty; source retries only while _spawnedPlayer false. */
    if(!o->storage.spawned_player&&!try_first(o))return failed(o);
    o->last_post_tick=visit;++o->post_ticks;return true;
}
bool marvel_stage01_product_scene_info_owns(const MarvelStage01ProductSceneInfoOwner*o,const MarvelStage01RoomOwner*r,unsigned visit)
{
 if(!initialized(o)||r!=o->room||!visit||o->scene_reset_visits!=visit)return false;
 return o->stage_room?visit<=2&&!o->null_reset_visits&&o->reset_visits==visit&&o->stage_room->resets==visit&&
   !o->try_visits&&!o->start_games&&!o->start_levels:
   o->null_reset_visits==1&&o->reset_visits==visit-1;
}
