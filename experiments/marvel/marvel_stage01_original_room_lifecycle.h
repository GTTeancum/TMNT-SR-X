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
    MARVEL_ROOM_INIT_BASE_CONTEXT_RESET, /* actual callvirt Scene.Reset dispatch entry, no duplicate Context.Reset */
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
    MARVEL_ROOM_RESET_HUD_POSTRESET,
    /* Scene2d.Init resumes after its genuine virtual Context.Reset. */
    MARVEL_ROOM_INIT_CAMERAS_AND_SCENE_INFO, /* initialized=true; actual UpdateCameras; original SceneInfo.Init */
    MARVEL_ROOM_INIT_DIFFICULTY_MODE_FILTER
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
    /* Original GameObjectLayer.Reset reassigns actual source Scene to
     * every Saveable authored object immediately before virtual Reset.
     * Actual source registry unregister/register is mandatory for both
     * real native actor and source-owned texture carrier. */
    bool (*set_original_reset_scene)(void*,MarvelStage01RoomOwner*,size_t,const MarvelStage01TypedActor*,SceneObject*,MarvelSceneIdentity);
    /* Actual source class base/subclass Init for non-dispatch classes,
     * including native constructor state and real CutscenePlayer source
     * setter; generic driver resolve is separately invoked at that visit. */
    bool (*other_init)(void *,MarvelStage01RoomOwner *,const MarvelStage01ActorJoin *,SceneObject *,MarvelSceneIdentity);
    /* Explicit source-class dispatcher for concrete typed Reset/PostReset/
     * Visibility implementations whose native VT remains a stock carrier.
     * A handled visit is a real source effect, never an empty method proof. */
    bool (*dispatch_original_actor_visit)(void*,MarvelStage01RoomOwner*,const MarvelStage01ActorJoin*,SceneObject*,MarvelSceneIdentity,MarvelStage01SourceActorVisit,bool *handled);
    /* Validate the actual source owner of this operation before invoking
     * an actual native class VT; exact source-proven absence of a base
     * method is explicit, never inferred from a NULL pointer. */
    bool (*qualify_actor_visit)(void *,MarvelStage01RoomOwner *,const MarvelStage01ActorJoin *,const SceneObject *,
        MarvelStage01SourceActorVisit,bool *native_vt_reached);
    bool (*verify_actor_visit)(void *,MarvelStage01RoomOwner *,const MarvelStage01ActorJoin *,const SceneObject *,
        MarvelStage01SourceActorVisit);
    /* Source virtual no-op must be proved independently of the native
     * stock VT table. Source visibility gate may also be false. */
    bool (*prove_original_empty_visit)(void*,MarvelStage01RoomOwner*,const MarvelStage01ActorJoin*,const SceneObject*,MarvelStage01SourceActorVisit);
    /* Original final forward visibility includes non-Saveable members
     * appended by actual source Reset custom Spawn. Physical native
     * source membership present; provider independently owns source
     * dynamic GUID/physical class and exact NeedsVisibilityCheck. */
    /* Distinguish an original appended non-Saveable member from an
     * actual source overlay already visited at the front. A physical
     * native transient flag alone does not authorize either route. */
    bool (*classify_dynamic_visibility)(void*,MarvelStage01RoomOwner*,SceneObject*,uint64_t native_incarnation,bool *source_appended);
    bool (*visit_dynamic_visibility)(void*,MarvelStage01RoomOwner*,SceneObject*,uint64_t native_incarnation);
} MarvelStage01OriginalRoomLifecycleOps;
typedef struct MarvelStage01OriginalRoomLifecycle {
    MarvelStage01RoomOwner *room;
    MarvelStage01LiveFactoryOwner *factory;
    const MarvelStage01OriginalRoomLifecycleOps *ops;
    size_t source_phase_count,init_count,reset_count,postreset_count,visibility_count,reset_scene_count,dynamic_visibility_count;
    bool begun,done,failed;
    size_t original_reset_visits;
    size_t first_dynamic_visibility_count;
    void *repeat_ctx;
    bool (*owns_repeat_source)(void*,const MarvelStage01RoomOwner*,size_t);
} MarvelStage01OriginalRoomLifecycle;
bool marvel_stage01_original_room_lifecycle_run(MarvelStage01OriginalRoomLifecycle *,MarvelStage01RoomOwner *,
    MarvelStage01LiveFactoryOwner *,const MarvelStage01OriginalRoomLifecycleOps *);
/* Actual outer Stage.Reset virtual Scene.Context.Reset, never an Init replay.
 * Room lifecycle must have been reopened by the native retained RoomOwner
 * at the actual source phase; concrete phase owner must arm its services. */
bool marvel_stage01_original_room_lifecycle_repeat(MarvelStage01OriginalRoomLifecycle*,void*,
    bool(*)(void*,const MarvelStage01RoomOwner*,size_t));
#endif
