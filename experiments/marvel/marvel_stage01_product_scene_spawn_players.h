#ifndef MARVEL_STAGE01_PRODUCT_SCENE_SPAWN_PLAYERS_H
#define MARVEL_STAGE01_PRODUCT_SCENE_SPAWN_PLAYERS_H
#include "marvel_stage01_product_room_phase_owner.h"
#include "marvel_stage01_source_players.h"

/* Original Scene2d.Init/Reset SpawnPlayers source occurrence for actual
 * normal Story only. Distinct source _initialized backing, not native
 * Started (which is reset each Reset), and exact current _players map.
 * General positive SpawnPlayer after local gates has its own source owner. */
typedef struct MarvelStage01ProductSceneSpawnSource {
    void *ctx;
    bool (*owns_original_phase)(void*,const MarvelStage01RoomOwner*,MarvelStage01RoomSourcePhase,unsigned reset_visit);
    bool (*owns_original_players)(void*,const MarvelStage01RoomOwner*,const MarvelSourcePlayerManager*);
    bool (*owns_original_scene_dictionary)(void*,const MarvelStage01RoomOwner*,const MarvelSceneParticipants*);
    bool (*read_joining_network_game)(void*,const MarvelStage01RoomOwner*,bool*);
    bool (*read_can_cleanup_removed_players)(void*,const MarvelStage01RoomOwner*,bool*);
    /* Reached after actual initialized/joining/SpawnerEnabled/local gates.
     * Actual GetActorTemplate/ContainsKey/CanCurrentlySpawn, authored
     * GetSpawnPosition on zero requested vector, genuine AddPlayer and
     * source Message17. True+spawned=false is genuine source refusal;
     * false means unavailable or incomplete current native effect. */
    bool (*visit_spawn_after_local_gates)(void*,MarvelStage01RoomOwner*,MarvelSourcePlayer*,bool at_spawn_point,Vec3 requested,bool force,bool*spawned);
    /* Source CleanupRemovedPlayers first collects old keys in actual
     * original dictionary enumeration order, then RemovePlayer for each.
     * Never use stock scene players or infer an empty map. */
    bool (*cleanup_removed_players)(void*,MarvelStage01RoomOwner*,const MarvelSceneParticipants*);
} MarvelStage01ProductSceneSpawnSource;
typedef struct MarvelStage01ProductSceneSpawnPlayers {
    MarvelStage01RoomOwner *room;
    MarvelStage01ProductCommonOwner *common;
    MarvelStage01SourceRegistry *registry;
    MarvelStage01OriginalRoomLifecycle *original;
    MarvelSourcePlayerManager *players;
    const MarvelStage01ProductSceneSpawnSource *source;
    uint64_t room_generation,participants;
    unsigned reset_visit,spawn_players_visits,initialization_writes,cleanup_visits;
    size_t player_visits,early_uninitialized_refusals,joining_refusals,disabled_spawner_refusals,positive_calls,spawned;
    bool source_initialized,attempted_to_spawn_once,reset_entered,spawn_done,prepared,failed;
} MarvelStage01ProductSceneSpawnPlayers;
bool marvel_stage01_product_scene_spawn_players_prepare(MarvelStage01ProductSceneSpawnPlayers*,MarvelStage01RoomOwner*,
    MarvelStage01ProductCommonOwner*,MarvelStage01SourceRegistry*,MarvelStage01OriginalRoomLifecycle*,
    MarvelSourcePlayerManager*,const MarvelStage01ProductSceneSpawnSource*);
/* Source Reset after base Context.Reset, before original Players.Clear. */
bool marvel_stage01_product_scene_spawn_players_begin_reset(MarvelStage01ProductSceneSpawnPlayers*);
/* Source first Scene2d.Init AFTER complete virtual Reset, BEFORE
 * UpdateCameras and actual SceneInfo.Init. Exactly one source write. */
bool marvel_stage01_product_scene_spawn_players_init_latch(MarvelStage01ProductSceneSpawnPlayers*);
bool marvel_stage01_product_scene_spawn_players_visit(MarvelStage01ProductSceneSpawnPlayers*);
bool marvel_stage01_product_scene_spawn_players_verify(const MarvelStage01ProductSceneSpawnPlayers*,MarvelStage01RoomSourcePhase);
#endif
