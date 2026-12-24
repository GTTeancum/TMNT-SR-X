#ifndef MARVEL_STAGE01_PRODUCT_ROOM_VISUALS_H
#define MARVEL_STAGE01_PRODUCT_ROOM_VISUALS_H
#include "marvel_stage01_product_room_actors.h"
#include "marvel_level01_product_texture_owner.h"
#include "marvel_original_animated_visibility.h"
typedef struct MarvelStage01ProductRoomVisuals {
    MarvelStage01RoomOwner*room;
    MarvelStage01SourceRegistry*registry;
    MarvelStage01ProductCommonOwner*common;
    MarvelStage01ProductCameraRuntime*camera;
    MarvelStage01EagerSession*eager;
    MarvelLevel01LiveDrawBridge*draw;
    MarvelLevel01ProductTextureOwner*textures;
    void *dynamic_ctx;
    bool(*read_dynamic_particle)(void*,const SceneObject*,const MarvelParticleFXNative**);
    bool(*owns_inserted_overlay)(void*,const SceneObject*,uint64_t);
    MarvelStage01ProductActorSourceOps ops;
    bool updated[412],visible[412],audible[412],prepared,failed;
} MarvelStage01ProductRoomVisuals;
bool marvel_stage01_product_room_visuals_prepare(MarvelStage01ProductRoomVisuals*,MarvelStage01RoomOwner*,MarvelStage01SourceRegistry*,
    MarvelStage01ProductCommonOwner*,MarvelStage01ProductCameraRuntime*,MarvelStage01EagerSession*,MarvelLevel01LiveDrawBridge*,
    MarvelLevel01ProductTextureOwner*,void*,bool(*)(void*,const SceneObject*,const MarvelParticleFXNative**),
    bool(*)(void*,const SceneObject*,uint64_t));
#endif
