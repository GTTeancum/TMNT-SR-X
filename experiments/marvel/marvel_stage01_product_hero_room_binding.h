#ifndef MARVEL_STAGE01_PRODUCT_HERO_ROOM_BINDING_H
#define MARVEL_STAGE01_PRODUCT_HERO_ROOM_BINDING_H
#include "marvel_stage01_product_room_resources.h"
#include "marvel_stage01_product_hero_placement.h"
#include "marvel_stage01_product_scene_spawn_players.h"
#include "marvel_original_product_message_system.h"

/* The still-external true Stage source phase/selection and owner callbacks.
 * Existing RoomResources owns its original Scene and registry; this
 * binder links the same pre-context physical60 to it, never creates a
 * new PlayerManager, Stage/Scene, source participant or consent. */
typedef struct MarvelStage01ProductHeroRoomSource {
 void*ctx;
 bool (*owns_original_stage)(void*,const MarvelStage01RoomOwner*,const MarvelSourcePlayerManager*);
 bool (*owns_started_selection)(void*,const MarvelStage01RoomOwner*,const MarvelSourcePlayer*);
 bool (*owns_original_phase)(void*,const MarvelStage01RoomOwner*,MarvelStage01RoomSourcePhase,unsigned);
 bool (*owns_original_players)(void*,const MarvelStage01RoomOwner*,const MarvelSourcePlayerManager*);
 bool (*owns_original_scene_dictionary)(void*,const MarvelStage01RoomOwner*,const MarvelSceneParticipants*);
 bool (*read_joining_network_game)(void*,const MarvelStage01RoomOwner*,bool*);
 bool (*read_can_cleanup_removed_players)(void*,const MarvelStage01RoomOwner*,bool*);
 bool (*cleanup_removed_players)(void*,MarvelStage01RoomOwner*,const MarvelSceneParticipants*);
} MarvelStage01ProductHeroRoomSource;

struct MarvelStage01ProductHeroRoomBinding {
 MarvelProductHeroPreloadSession *preload;
 MarvelOriginalProductMessageSystem *messages;
 const MarvelSourceHeroRuntimeHooks *room_hooks;
 const MarvelStage01ProductSpawnPositionOwner *spawn_position;
 const MarvelStage01ProductHeroRoomSource *source;
 /* Bound only from actual RoomResources.prepare after common and
  * registry exist; these actual owned wrappers survive into original
  * factory-bound CP Init/Reset and natural Stage frame. */
 MarvelStage01ProductRoomResources *resources;
 MarvelStage01ProductHeroPlacement placement;
 MarvelStage01ProductSceneSpawnPlayers spawns;
 MarvelStage01ProductHeroPlacementSource placement_ops;
 MarvelStage01ProductSceneSpawnSource spawn_ops;
 uint64_t room_generation;
 bool prepared,cast_prepared,cast_verified,failed;
};
bool marvel_stage01_product_hero_room_bind(MarvelStage01ProductHeroRoomBinding*,MarvelStage01ProductRoomResources*,MarvelStage01RoomOwner*);
bool marvel_stage01_product_hero_room_prepare_cast(MarvelStage01ProductHeroRoomBinding*,MarvelStage01ProductCinematicOwner*);
bool marvel_stage01_product_hero_room_verify_cast(MarvelStage01ProductHeroRoomBinding*,const MarvelStage01ProductCinematicOwner*);
/* Exact reached actual frame and null-cast callback. Root forwards
 * existing actual phase/cinematic source occurrence; no synthetic Tick. */
bool marvel_stage01_product_hero_room_spawn_frame(MarvelStage01ProductHeroRoomBinding*,const MarvelStage01OriginalFrameOwner*,float);
bool marvel_stage01_product_hero_room_spawn_cinematic(void*,const MarvelStage01NativeRoomCinematic*,const MarvelNYCutProgram*,size_t,const float[3],bool,bool);
#endif
