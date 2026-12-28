#ifndef MARVEL_STAGE01_ORDINARY_SPAWN_SOURCE_H
#define MARVEL_STAGE01_ORDINARY_SPAWN_SOURCE_H
#include "marvel_stage01_product_scene_spawn_players.h"

#ifdef TMNX_MARVEL_SCENE_ORDINARY_SPAWN_SOURCE
/* Exact source #13181 positive continuation. Source references are actual
 * identity tokens from the current source virtual/query owners, never
 * stock native indexes or an independently built list. */
typedef struct {
 void *ctx;
 bool (*owns)(void*,const MarvelStage01ProductSceneSpawnPlayers*,const MarvelSourcePlayer*);
 bool (*read_template0_nonempty)(void*,const MarvelSourcePlayer*,bool*);
 bool (*read_contains_key)(void*,const MarvelSceneParticipants*,const MarvelSourcePlayer*,bool*);
 bool (*read_can_spawn)(void*,const MarvelSourcePlayer*,bool*);
 bool (*read_player_id)(void*,const MarvelSourcePlayer*,unsigned*);
 bool (*read_forced)(void*,Vec3*);
 bool (*read_scene_id)(void*,const Scene*,unsigned*);
 bool (*query_spawn_points)(void*,const Scene*,uint64_t*,size_t*);
 bool (*read_screen_zone)(void*,const Scene*,uint64_t*);
 bool (*read_point)(void*,uint64_t,size_t,uint64_t*);
 bool (*read_point_player_index)(void*,uint64_t,unsigned*);
 bool (*read_point_position)(void*,uint64_t,Vec3*);
 bool (*screen_contains_point_2d)(void*,uint64_t,uint64_t,bool*);
 /* Actual Dictionary.Values and nested list enumeration: do not infer
  * this order from the native sorted participant array. */
 bool (*read_actor_order)(void*,const Scene*,const MarvelSceneParticipants*,uint64_t*,size_t*);
 bool (*read_actor_active)(void*,const Scene*,uint64_t,bool*);
 bool (*read_actor_is_active_player)(void*,const Scene*,uint64_t,bool*);
 bool (*read_actor_position)(void*,const Scene*,uint64_t,Vec3*);
 bool (*read_is_3d)(void*,const Scene*,bool*);
 bool (*read_height_at)(void*,const Scene*,Vec3,float*);
 bool (*read_should_drop)(void*,bool*);
 bool (*read_resolution_y)(void*,float*);
 /* Actual #175 / #18667/#18668 actor template + pool/adopt/SpawnIn
  * same selected room and source participant; cannot reuse explicit
  * Intro marker route. At second Reset requires separate genuine
  * LIFECYCLE_ENTERED authority; no forced publication. */
 bool (*spawn_gameinfo)(void*,MarvelStage01RoomOwner*,MarvelSourcePlayer*,Vec3,bool,bool);
 bool (*send_player_message17)(void*,MarvelStage01RoomOwner*,MarvelSourcePlayer*);
} MarvelStage01OrdinarySpawnSource;
typedef struct MarvelStage01OrdinarySpawnOwner {
 MarvelStage01ProductSceneSpawnPlayers *spawn;
 const MarvelStage01OrdinarySpawnSource *ops;
 bool entered;
} MarvelStage01OrdinarySpawnOwner;
bool marvel_stage01_ordinary_spawn_bind(MarvelStage01OrdinarySpawnOwner*,MarvelStage01ProductSceneSpawnPlayers*,const MarvelStage01OrdinarySpawnSource*);
bool marvel_stage01_ordinary_spawn_visit(MarvelStage01OrdinarySpawnOwner*,MarvelSourcePlayer*,bool,Vec3,bool,bool*);
#endif
#endif
