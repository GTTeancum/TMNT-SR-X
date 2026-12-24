#ifndef MARVEL_STAGE01_PRODUCT_ROOM_ACTORS_H
#define MARVEL_STAGE01_PRODUCT_ROOM_ACTORS_H
#include "marvel_stage01_product_camera_runtime.h"
#include "marvel_stage01_source_reset_registry.h"
/* Actual placed native SourceActor dispatcher. Source Basic and static
 * Texture carriers belong to Wave's already-authenticated Stage owner,
 * and current source dynamic births have independent lifetime owners. */
typedef struct MarvelStage01ProductActorSourceOps {
    void*ctx;
    bool(*owns_basic_shell)(void*,const MarvelStage01RoomOwner*,const MarvelStage01ActorJoin*,const SceneObject*);
    bool(*init_basic)(void*,MarvelStage01RoomOwner*,const MarvelStage01ActorJoin*,SceneObject*);
    bool(*reset_basic)(void*,MarvelStage01RoomOwner*,const MarvelStage01ActorJoin*,SceneObject*);
    bool(*post_reset_basic)(void*,MarvelStage01RoomOwner*,const MarvelStage01ActorJoin*,SceneObject*);
    bool(*verify_basic)(void*,const MarvelStage01RoomOwner*,const MarvelStage01ActorJoin*,const SceneObject*,MarvelStage01SourceActorVisit);
    bool(*texture_visit)(void*,MarvelStage01RoomOwner*,size_t,const MarvelStage01TypedActor*,MarvelStage01SourceActorVisit);
    /* Original source virtual visibility of actual active objects. The
     * caller handles exact active/NeedsVisibilityCheck predicates; this
     * method must execute/readback actual source visible/audible state. */
    bool(*visibility)(void*,MarvelStage01RoomOwner*,const MarvelStage01ActorJoin*,SceneObject*);
    bool(*verify_visibility)(void*,const MarvelStage01RoomOwner*,const MarvelStage01ActorJoin*,const SceneObject*);
    bool(*classify_dynamic_visibility)(void*,MarvelStage01RoomOwner*,SceneObject*,uint64_t,bool*);
    bool(*visit_dynamic_visibility)(void*,MarvelStage01RoomOwner*,SceneObject*,uint64_t);
} MarvelStage01ProductActorSourceOps;
typedef struct MarvelStage01ProductRoomActors {
    MarvelStage01RoomOwner*room;
    MarvelStage01SourceRegistry*registry;
    MarvelStage01ProductCommonOwner*common;
    MarvelStage01EagerSession*eager;
    MarvelStage01ProductCameraRuntime*camera;
    MarvelStage01ProductCinematicOwner*cinematics;
    const MarvelStage01ProductActorSourceOps*source;
    MarvelStage01ProductResetRegistryOwner refresh;
    bool init[412],reset[412],post_reset[412],visibility[412];
    size_t stage_texture[4],init_count,reset_count,post_reset_count,visibility_count,dynamic_count;
    uint64_t reset_registry_generation;
    size_t reset_visits,first_reset_count,first_post_reset_count,first_visibility_count,first_dynamic_count;
    bool prepared,factory_bound,failed;
} MarvelStage01ProductRoomActors;
bool marvel_stage01_product_room_actors_prepare(MarvelStage01ProductRoomActors*,MarvelStage01RoomOwner*,MarvelStage01SourceRegistry*,
    MarvelStage01ProductCommonOwner*,MarvelStage01EagerSession*,MarvelStage01ProductCameraRuntime*,MarvelStage01ProductCinematicOwner*,
    const MarvelStage01ProductActorSourceOps*);
/* Actual RoomOps physical constructor/qualifier. Plain roles remain
 * concrete RoomOwner-controlled native shell classes. */
bool marvel_stage01_product_room_actor_construct(void*,MarvelStage01RoomOwner*,const MarvelStage01ActorJoin*,
    const MarvelStage01TypedActor*,const LvlObject*,SceneObject**);
bool marvel_stage01_product_room_actor_qualify(void*,const MarvelStage01RoomOwner*,const MarvelStage01ActorJoin*,
    const MarvelStage01TypedActor*,const SceneObject*);
bool marvel_stage01_product_room_actors_bind(MarvelStage01ProductRoomActors*);
bool marvel_stage01_product_room_actor_init(void*,MarvelStage01RoomOwner*,const MarvelStage01ActorJoin*,SceneObject*,MarvelSceneIdentity);
bool marvel_stage01_product_room_actor_visit(void*,MarvelStage01RoomOwner*,const MarvelStage01ActorJoin*,SceneObject*,MarvelSceneIdentity,
    MarvelStage01SourceActorVisit,bool*);
bool marvel_stage01_product_room_actor_qualify_visit(void*,MarvelStage01RoomOwner*,const MarvelStage01ActorJoin*,const SceneObject*,
    MarvelStage01SourceActorVisit,bool*);
bool marvel_stage01_product_room_actor_verify_visit(void*,MarvelStage01RoomOwner*,const MarvelStage01ActorJoin*,const SceneObject*,MarvelStage01SourceActorVisit);
bool marvel_stage01_product_room_actor_empty_visit(void*,MarvelStage01RoomOwner*,const MarvelStage01ActorJoin*,const SceneObject*,MarvelStage01SourceActorVisit);
bool marvel_stage01_product_room_actors_begin_repeat(MarvelStage01ProductRoomActors*,void*,bool(*)(void*,const MarvelStage01RoomOwner*,unsigned));
bool marvel_stage01_product_room_actor_refresh(void*,MarvelStage01RoomOwner*,size_t,const MarvelStage01TypedActor*,SceneObject*,MarvelSceneIdentity);
bool marvel_stage01_product_room_actor_texture(void*,MarvelStage01RoomOwner*,size_t,const MarvelStage01TypedActor*,MarvelStage01SourceActorVisit);
bool marvel_stage01_product_room_actor_classify_dynamic(void*,MarvelStage01RoomOwner*,SceneObject*,uint64_t,bool*);
bool marvel_stage01_product_room_actor_dynamic_visibility(void*,MarvelStage01RoomOwner*,SceneObject*,uint64_t);
bool marvel_stage01_product_room_actors_verify(MarvelStage01ProductRoomActors*);
#endif
