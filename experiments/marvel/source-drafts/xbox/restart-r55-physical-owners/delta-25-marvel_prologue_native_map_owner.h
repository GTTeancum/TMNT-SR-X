#ifndef MARVEL_PROLOGUE_NATIVE_MAP_OWNER_H
#define MARVEL_PROLOGUE_NATIVE_MAP_OWNER_H
#include "marvel_prologue_playfield_runtime.h"
#include "marvel_tstg_world_floor.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelPrologueNativeMapOwner MarvelPrologueNativeMapOwner;
typedef struct MarvelPrologueNativeMapStorage MarvelPrologueNativeMapStorage;
typedef struct MarvelPrologueNativeMapOwnerOps {
 void*ctx;
 /* Real same Stage/Scene/Playfield/source owner and registry, not
    synthetic scope. Prepare before first original Playfield.Init. */
 bool(*owns_prepare)(void*,const MarvelPrologueNativeMapOwner*,const MarvelProloguePlayfieldRuntime*);
 /* Independent current original #16550 source generation and retained
    named Playfield/heightmap identity; called in exact publish occurrence. */
 bool(*owns_generated_source)(void*,const MarvelPrologueNativeMapOwner*,const MarvelProloguePlayfieldRuntime*,const MarvelCookedTileLayer*,const MarvelCookedHeight*,size_t);
 /* Actual root durable allocation ID (not address cast or static counter).
    Ownership proof covers registered storage BEFORE installation and all
    later reads; it must not require Scene.map already installed during
    the actual pre-publication storage receipt. */
 bool(*retain_native_allocation)(void*,const MarvelPrologueNativeMapOwner*,const CollisionMap*,const MarvelPrologueNativeMapStorage*,uint64_t*);
 bool(*owns_native_allocation)(void*,const MarvelPrologueNativeMapOwner*,const CollisionMap*,const MarvelPrologueNativeMapStorage*,uint64_t);
 /* Source Scene2d.Uninit after Playfield.Uninit/null and CollisionManager
    actual Uninit, no remaining native consumers. Root owns current visit. */
 bool(*owns_retirement)(void*,const MarvelPrologueNativeMapOwner*);
 bool(*retire_native_allocation)(void*,const MarvelPrologueNativeMapOwner*,uint64_t);
} MarvelPrologueNativeMapOwnerOps;
struct MarvelPrologueNativeMapOwner {
 const MarvelPrologueNativeMapOwnerOps*ops;
 MarvelProloguePlayfieldRuntime*playfield;
 Scene*scene;const void*stage_owner,*registry,*actual_playfield;
 uint64_t context,ticket,scene_id,incarnation,allocation;
 const MarvelCookedTileLayer*source_layer;const MarvelCookedHeight*source_heights;size_t count;
 CollisionMap map;MarvelPrologueNativeMapStorage*storage;
 MarvelPrologueNativeMapLease lease;
 bool prepared,published,retired,failed;
};
bool marvel_prologue_native_map_prepare(MarvelPrologueNativeMapOwner*,const MarvelPrologueNativeMapOwnerOps*,MarvelProloguePlayfieldRuntime*);
bool marvel_prologue_native_map_publish(MarvelPrologueNativeMapOwner*,const MarvelProloguePlayfieldRuntime*,const MarvelCookedTileLayer*,const MarvelCookedHeight*,size_t);
bool marvel_prologue_native_map_read(const MarvelPrologueNativeMapOwner*,const MarvelProloguePlayfieldRuntime*,MarvelPrologueNativeMapLease*);
bool marvel_prologue_native_map_owns(const MarvelPrologueNativeMapOwner*,const MarvelProloguePlayfieldRuntime*,const MarvelPrologueNativeMapLease*);
/* Exact original world-floor source coordinate rule; do not call stock
   physicsHeightAt/physicsPitHeightAt on this source product path. */
bool marvel_prologue_native_map_read_floor_view(const MarvelPrologueNativeMapOwner*,const MarvelProloguePlayfieldRuntime*,MarvelTstgFloorView*);
bool marvel_prologue_native_map_retire(MarvelPrologueNativeMapOwner*);
#endif
#endif
