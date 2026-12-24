#ifndef MARVEL_STAGE01_SOURCE_RESET_REGISTRY_H
#define MARVEL_STAGE01_SOURCE_RESET_REGISTRY_H
#include "marvel_stage01_source_registry.h"
/* Actual original same-scene Unregister(false)/Register source operation.
 * Native physical member incarnation is independent and retained; static
 * source Texture carrier remains its real native Stage identity. */
bool marvel_stage01_source_registry_refresh_authored(MarvelStage01SourceRegistry*,SceneObject*,size_t*source_ordinal);
bool marvel_stage01_source_registry_refresh_texture(MarvelStage01SourceRegistry*,size_t);
typedef struct {
    MarvelStage01RoomOwner *room;
    MarvelStage01SourceRegistry *registry;
    size_t visits,actors,textures;
    uint64_t room_generation,registry_generation;
    size_t reset_visits,first_visits;
    bool prepared,failed;
} MarvelStage01ProductResetRegistryOwner;
/* Production-only actual original lifecycle callback. Never authorize
 * from CLASS_PROOF, synthetic Scene ID or standalone metadata. */
bool marvel_stage01_product_reset_registry_prepare(MarvelStage01ProductResetRegistryOwner*,MarvelStage01RoomOwner*,MarvelStage01SourceRegistry*);
bool marvel_stage01_product_reset_registry_begin_repeat(MarvelStage01ProductResetRegistryOwner*,void*,bool(*)(void*,const MarvelStage01RoomOwner*,unsigned));
bool marvel_stage01_product_reset_registry_visit(void*,MarvelStage01RoomOwner*,size_t,const MarvelStage01TypedActor*,SceneObject*,MarvelSceneIdentity);
bool marvel_stage01_product_reset_registry_complete(const MarvelStage01ProductResetRegistryOwner*);
#endif
