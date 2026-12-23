#ifndef MARVEL_STAGE01_NATIVE_PLACEMENT_OWNER_H
#define MARVEL_STAGE01_NATIVE_PLACEMENT_OWNER_H

#include "marvel_stage01_native_pool_registry.h"
#include "marvel_stage01_selected_template_provider.h"

struct MarvelStage01RoomOwner;

/* Product supplies actual remaining source-native lifecycle services
 * for its real materialized Player and PlayerInfo. Uses the equivalent
 * members of MarvelStage01PlacementOps; its room, marker, selected
 * template, pool view/proof and DisposedTime callbacks are NOT consumed.
 * These are bound directly to the actual owners below. */
typedef struct MarvelStage01NativePlacementOwner {
    struct MarvelStage01RoomOwner *room;
    const MarvelStage01SelectedTemplateOwner *roster_source;
    MarvelStage01NativePoolRegistry *global_pools;
    const MarvelStage01PlacementOps *native_lifecycle;
    MarvelStage01SelectedTemplateOwner selected;
    MarvelStage01PlacementOps placement_ops;
    MarvelStage01NativePlacement placement;
} MarvelStage01NativePlacementOwner;

/* Call with fresh stable owner storage, actual Mission room owner, real
 * retained selected roster source, exact global native pool proof owner
 * and genuine actor lifecycle callbacks. Bind only one adapter; no
 * gameplay action, template allocation, or room publication here.
 * Keep all sources and this owner retained; no copying or rebinding. */
bool marvel_stage01_native_placement_owner_configure(
    MarvelStage01NativePlacementOwner *, struct MarvelStage01RoomOwner *,
    const MarvelStage01SelectedTemplateOwner *, MarvelStage01NativePoolRegistry *,
    const MarvelStage01PlacementOps *native_lifecycle);

/* Direct fits for Max's actual routed Intro cast source context.
 * Active scene is the actual Mission owner; no staged-room fallback. */
bool marvel_stage01_native_owner_active_scene(void *, MarvelStage01Id *);
MarvelNYCutSpawnVisit marvel_stage01_native_owner_visit_spawn(
    void *, MarvelStage01Id, MarvelStage01Id, MarvelNYPosition, bool, bool);
bool marvel_stage01_native_owner_floor(void *, MarvelSceneIdentity, float *);
bool marvel_stage01_native_owner_fixed_index(void *, MarvelSceneIdentity, unsigned *);
#endif
