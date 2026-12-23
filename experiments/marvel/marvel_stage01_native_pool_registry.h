#ifndef MARVEL_STAGE01_NATIVE_POOL_REGISTRY_H
#define MARVEL_STAGE01_NATIVE_POOL_REGISTRY_H

#include "marvel_stage01_native_placement.h"

/* Retained record for an original template dictionary key, complete
 * authenticated typed source input and independently live resource lease.
 * The descriptor is borrowed from the actual Asset owner; pointer equality
 * is not a substitute for source provenance or resource lifetime. Pool may
 * be genuinely absent before source growth. */
typedef struct MarvelStage01PoolTemplateRow {
    MarvelSceneIdentity template_id, template_lease;
    MarvelCookedBytes actor_template_key;
    const void *typed_input;
    const ScenePool *native_pool;
} MarvelStage01PoolTemplateRow;

/* Native allocation generation is NOT the room's actor incarnation.
 * One actual stable global pool allocation may be admitted repeatedly
 * with different room-member identities; never zero or move it to
 * create another actor. */
typedef struct MarvelStage01PoolBodyRow {
    const Player *body;
    uint64_t allocation_generation;
    MarvelSceneIdentity template_id, template_lease;
    const void *typed_input;
    int64_t disposed_time;
} MarvelStage01PoolBodyRow;

typedef struct MarvelStage01NativePoolProofOps {
    void *ctx;
    /* Real Asset owner checks the full typed descriptor, template key/id,
     * original effective content and independent live dependency lease. */
    bool (*owns_template_input)(void *, const MarvelStage01PoolTemplateRow *);
    /* Actual Global GameObjectPoolManager dictionary lookup; true with
     * NULL is a genuine absent pool, not an unsupported provider. */
    bool (*read_original_pool)(void *, MarvelSceneIdentity, const ScenePool **);
    /* Actual retained factory allocation generation. Callback first checks
     * the opaque address against real allocator-owned membership, never
     * dereferences an unproved/freed pointer. Pin through the visit. */
    bool (*read_native_allocation_generation)(void *, const Player *, uint64_t *);
    /* Actual completed typed native materializer, matching class and
     * resource-backed Player allocation. Source input decode alone doesn't
     * prove this. Never accept a stock playerInit, generic VT, or fixture. */
    bool (*owns_materialized_body)(void *, const MarvelStage01PoolTemplateRow *,
        const Player *, uint64_t allocation_generation);
    /* Actual source DisposedTime field stored at genuine Disposed=true
     * transition. Local wall-clock source, not frame count, order, or
     * newly sampled arbitrary timestamp at selection time. */
    bool (*read_original_disposed_time)(void *, const Player *, int64_t *);
    /* Actual selected CharacterInfo (or actual beyond-list GameSettings
     * default) owns this exact ActorTemplate key. No recommendation,
     * filename, prefix match, or source catalog ordinal inference. */
    bool (*owns_selected_template_key)(void *, MarvelSceneIdentity character_info,
        MarvelCookedBytes original_key, bool beyond_list_default,
        const MarvelStage01PoolTemplateRow *);
} MarvelStage01NativePoolProofOps;

typedef struct MarvelStage01NativePoolRegistry {
    const MarvelStage01NativePoolProofOps *proof;
    MarvelStage01PoolTemplateRow *templates;
    size_t template_capacity;
    MarvelStage01PoolBodyRow *bodies;
    size_t body_capacity;
} MarvelStage01NativePoolRegistry;

/* Product supplies zeroed retained row storage. Publish only from actual
 * original global pool-manager/template materializer completion paths.
 * Does not allocate Player/ScenePool, invoke source lifecycle or claim
 * readiness from decoded fields. New pool pointer allowed on genuine
 * growth for same template/input/lease; no replacement of live lease. */
bool marvel_stage01_native_pool_publish_template(MarvelStage01NativePoolRegistry *,
    const MarvelStage01PoolTemplateRow *);
bool marvel_stage01_native_pool_publish_body(MarvelStage01NativePoolRegistry *,
    MarvelSceneIdentity template_id, const Player *, uint64_t actual_allocation_generation);
/* At real subsequent original Unspawn/Disposed transition, not scene
 * seat removal or inactive reserve. Retirement time may advance, tie or
 * move backwards according to actual source. */
bool marvel_stage01_native_pool_note_disposed(MarvelStage01NativePoolRegistry *,
    const Player *, uint64_t actual_allocation_generation);
/* Full original pool materializer Uninit/retirement, before allocator
 * releases backing. Exact allocation generation protects reuse. */
bool marvel_stage01_native_pool_retire_body(MarvelStage01NativePoolRegistry *,
    const Player *, uint64_t actual_allocation_generation);
bool marvel_stage01_native_pool_retire_template(MarvelStage01NativePoolRegistry *,
    MarvelSceneIdentity template_id, MarvelSceneIdentity template_lease);

/* Direct fits for placement/read_template_pool, owns_template_body and
 * read_disposed_time (use registry ctx adapter alongside room+roster owner).
 * Revalidate source, native allocation, actual live dictionary/pool and
 * exact retirement generation at each reached original query. Failure is
 * not permission to use first-free or fabricated timestamp. */
bool marvel_stage01_native_pool_view(void *, MarvelSceneIdentity, MarvelStage01PlacementPool *);
bool marvel_stage01_native_pool_owns_body(void *, const MarvelStage01PlacementPool *, const Player *);
bool marvel_stage01_native_pool_disposed_time(void *, const Player *, int64_t *);
/* Direct fit for selected template source provider's resolve_template_identity. */
bool marvel_stage01_native_pool_resolve_selected_template(void *, MarvelSceneIdentity,
    MarvelCookedBytes, bool beyond_list_default, MarvelSceneIdentity *);
#endif
