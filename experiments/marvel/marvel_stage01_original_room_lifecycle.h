#ifndef MARVEL_STAGE01_ORIGINAL_ROOM_LIFECYCLE_H
#define MARVEL_STAGE01_ORIGINAL_ROOM_LIFECYCLE_H
#include "marvel_stage01_live_actor_dispatch.h"
/* Native source controller executes exact original component order. Native
 * metadata parse does not qualify any phase; actual retained subsystem
 * owner must run/verify each reached original visit. */
typedef enum MarvelStage01RoomSourcePhase {
    MARVEL_ROOM_INIT_OPEN_ACTIVE_CONTEXT,
    MARVEL_ROOM_INIT_FLATTEN_OWNED_ALREADY_COOKED,
    MARVEL_ROOM_INIT_HUD_RENDER_TARGETS,
    MARVEL_ROOM_INIT_CONTEXT,
    MARVEL_ROOM_INIT_COLLISION_MANAGER,
    MARVEL_ROOM_INIT_GLOBAL_POOL_MANAGER,
    MARVEL_ROOM_INIT_PLAYFIELD_AND_REGISTRY,
    MARVEL_ROOM_INIT_BIND_ALL_SOURCE_SCENE,
    MARVEL_ROOM_INIT_PLAYFIELD_PRE_GO_LAYER,
    MARVEL_ROOM_INIT_GO_LAYER_BASE_AND_OVERLAYS, /* source inserts both color overlays */
    MARVEL_ROOM_INIT_PLAYFIELD_POST_GO_LAYER,
    MARVEL_ROOM_INIT_HUD,
    MARVEL_ROOM_INIT_MINIMAP_AND_DEVICE,
    MARVEL_ROOM_INIT_BASE_CONTEXT_RESET,
    MARVEL_ROOM_INIT_CAMERAS_AND_SCENE_INFO,
    MARVEL_ROOM_INIT_DIFFICULTY_MODE_FILTER,
    MARVEL_ROOM_RESET_SCENE_FLAGS_AND_CACHE,
    MARVEL_ROOM_RESET_PLAYER_INFO,
    MARVEL_ROOM_RESET_SPAWNER_POLICY,
    MARVEL_ROOM_RESET_BASE_CONTEXT_AND_PLAYERS,
    MARVEL_ROOM_RESET_ACTIVE_SCENE_AND_REGISTRY,
    MARVEL_ROOM_RESET_BIND_ALL_SOURCE_SCENE,
    MARVEL_ROOM_RESET_GROUP_INFO_AND_HUD,
    MARVEL_ROOM_RESET_START_GAME_IF_REQUIRED,
    MARVEL_ROOM_RESET_PLAYFIELD_PRE_GO_LAYER,
    MARVEL_ROOM_RESET_GO_LAYER_BASE_AND_REMOVE_TRANSIENTS,
    MARVEL_ROOM_RESET_GO_LAYER_RESET_OVERLAYS,
    MARVEL_ROOM_RESET_GO_LAYER_POSTRESET_OVERLAYS,
    MARVEL_ROOM_RESET_GO_LAYER_VISIBILITY_OVERLAYS,
    MARVEL_ROOM_RESET_PLAYFIELD_POST_GO_LAYER,
    MARVEL_ROOM_RESET_DAMAGE_DISPLAY_AND_COLLISIONS,
    MARVEL_ROOM_RESET_SOUND_AND_SPEED,
    MARVEL_ROOM_RESET_SHADER_AMBIENT_AND_AUDIO,
    MARVEL_ROOM_RESET_SCENE_INFO_AND_GAME_INFO,
    MARVEL_ROOM_RESET_SPAWN_PLAYERS,
    MARVEL_ROOM_RESET_FORCE_CAMERA_POSITION,
    MARVEL_ROOM_RESET_UPDATE_CAMERAS_AND_STARTED,
    MARVEL_ROOM_RESET_HUD_POSTRESET
} MarvelStage01RoomSourcePhase;
typedef enum MarvelStage01SourceActorVisit {
    MARVEL_SOURCE_ACTOR_INIT,MARVEL_SOURCE_ACTOR_RESET,MARVEL_SOURCE_ACTOR_POSTRESET,
    MARVEL_SOURCE_ACTOR_VISIBILITY
} MarvelStage01SourceActorVisit;
typedef struct MarvelStage01OriginalRoomLifecycleOps {
    void *ctx;
    bool (*owns_context)(void *,const MarvelStage01RoomOwner *);
    bool (*phase)(void *,MarvelStage01RoomOwner *,MarvelStage01RoomSourcePhase);
    /* Exact source TextureGameObject row is represented by its Stage
     * actual static owner, not silently skipped at Layer.Init/Reset. */
    bool (*texture_visit)(void *,MarvelStage01RoomOwner *,size_t,const MarvelStage01TypedActor *,MarvelStage01SourceActorVisit);
    /* Actual source class base/subclass Init for non-dispatch classes,
     * including native constructor state and real CutscenePlayer source
     * setter; generic driver resolve is separately invoked at that visit. */
    bool (*other_init)(void *,MarvelStage01RoomOwner *,const MarvelStage01ActorJoin *,SceneObject *,MarvelSceneIdentity);
    /* Validate the actual source owner of this operation before invoking
     * an actual native class VT; exact source-proven absence of a base
     * method is explicit, never inferred from a NULL pointer. */
    bool (*qualify_actor_visit)(void *,MarvelStage01RoomOwner *,const MarvelStage01ActorJoin *,const SceneObject *,
        MarvelStage01SourceActorVisit,bool *native_vt_reached);
    bool (*verify_actor_visit)(void *,MarvelStage01RoomOwner *,const MarvelStage01ActorJoin *,const SceneObject *,
        MarvelStage01SourceActorVisit);
} MarvelStage01OriginalRoomLifecycleOps;
typedef struct MarvelStage01OriginalRoomLifecycle {
    MarvelStage01RoomOwner *room;
    MarvelStage01LiveFactoryOwner *factory;
    const MarvelStage01OriginalRoomLifecycleOps *ops;
    size_t source_phase_count,init_count,reset_count,postreset_count,visibility_count;
    bool begun,done,failed;
} MarvelStage01OriginalRoomLifecycle;
bool marvel_stage01_original_room_lifecycle_run(MarvelStage01OriginalRoomLifecycle *,MarvelStage01RoomOwner *,
    MarvelStage01LiveFactoryOwner *,const MarvelStage01OriginalRoomLifecycleOps *);
#endif
