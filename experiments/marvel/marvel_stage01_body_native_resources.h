#ifndef MARVEL_STAGE01_BODY_NATIVE_RESOURCES_H
#define MARVEL_STAGE01_BODY_NATIVE_RESOURCES_H

#include "marvel_stage01_body_template_input.h"
#include "animdata.h"
#include "marvel_native_anim_backing.h"

/* One actual retained view from original source-to-native preparation and
 * native load/draw owner. resource_id/lease and source/native artifact and
 * generation IDs are product-owner tokens, not pointer casts or hashes.
 * Exact original requested keys are kept even when the real native
 * resolver's canonical name differs in ASCII case. */
typedef struct MarvelStage01BodyNativeResourceView {
    const MarvelStage01BodyInput *typed_input;
    uint64_t template_id;
    MarvelStage01BodyDependency dependency;
    uint64_t source_artifact, native_artifact, parse_generation;
    const AnimSet *native_anim; /* real native data/draw view for animator roles */
    size_t native_blob_extent;
    const char *actual_native_key; /* exact retained loader key */
    const MarvelNativeAnimBackingExpected *expected_backing; /* actual source-owned receipt */
    int32_t native_clip_ordinal; /* only clip child roles */
    /* Only palette child roles: dependency.palette_index is original
     * PaletteNames.IndexOf, not necessarily a usable physical row.
     * Effective row follows the original Animator2d setter over the actual
     * source texture height; the writer owner proves native row mapping. */
    int32_t source_palette_row_count, effective_source_palette_row, native_palette_row;
    const void *native_object; /* real loaded typed menu/control/attack owner */
    bool paged_metadata; /* explicit original source Init metadata, NOT full sheet residency */
} MarvelStage01BodyNativeResourceView;

typedef struct MarvelStage01BodySelectedRequest {
    uint64_t participant, hero_info, character_info, template_id;
    int32_t original_character_index, original_palette_index;
} MarvelStage01BodySelectedRequest;

typedef struct MarvelStage01BodySelectedView {
    MarvelStage01BodySelectedRequest selected;
    const AnimSet *native_view;
    uint64_t resource, resource_lease, native_artifact, parse_generation;
    int32_t expected_native_variant, expected_native_palette_row;
    bool paged_metadata; /* actual source selected view; reached clip load still required */
} MarvelStage01BodySelectedView;

typedef struct MarvelStage01NativeResourceProof {
    void *ctx;
    /* Actual retained CharacterInfo/body template source, exact effective
     * content owner, whole typed fields and immutable backing. */
    bool (*owns_original_template)(void *, const MarvelStage01BodyInput *);
    bool (*read_original_body_globals)(void *, const MarvelStage01BodyInput *, MarvelStage01BodyGlobals *);
    /* Validate the real retained resource identity, requested source key,
     * exact independent converter/loader provenance and native allocation
     * generation BEFORE any untrusted native pointer is dereferenced.
     * A file receipt, matching filename or host data parse is insufficient.
     * For animator rows this must prove actual original clip semantics,
     * full physical material backing and retained native draw lease. It
     * authenticates exact actual_native_key and independently retained
     * expected_backing source receipt before native checker reads them.
     * For clip/palette rows it must prove exact original-to-native
     * association, not derive a row from ordinal/label resemblance.
     * For normal nonanim rows check the actual typed loaded resource;
     * grab-detection true-null validates the actual original lookup. */
    bool (*owns_native_resource)(void *, const MarvelStage01BodyNativeResourceView *);
    /* Check independently complete actual native resource closure for the
     * same typed template (also source dependencies not individually listed)
     * and pin the retained physical backing through use, no fake test lease. */
    bool (*owns_complete_template_lease)(void *, const MarvelStage01BodyInput *,
        const MarvelStage01BodyGlobals *, const MarvelStage01BodyDependency *, size_t,
        uint64_t template_lease);
    /* Only actual selected fixed HeroInfo / CharacterInfo owner may expose
     * effective authored texture variant + palette and its exact mapped
     * native draw view. Do not compare selected roster index to atlas row
     * or fabricate default if the real material mapping is unavailable.
     * Provider authenticates and pins the real returned native view,
     * including descriptor/backing lifetime, before it returns true.
     * Draw view must use the same exact authenticated artifact and sheets. */
    bool (*read_selected_draw_view)(void *, const MarvelStage01BodySelectedRequest *,
        const MarvelStage01BodyNativeResourceView *primary,
        MarvelStage01BodySelectedView *);
} MarvelStage01NativeResourceProof;

typedef struct MarvelStage01BodyNativeRegistry {
    const MarvelStage01BodyInput *input;
    uint64_t template_lease;
    const MarvelStage01NativeResourceProof *proof;
    MarvelStage01BodyNativeResourceView *rows;
    size_t count, capacity;
    uint64_t revision; /* increment on real publish/revoke */
    bool allow_paged_metadata; /* actual product source original detached Init only */
    MarvelStage01BodyResourceOps adapter; /* ctx points to this stable registry */
} MarvelStage01BodyNativeRegistry;

/* Stable zeroed owner storage, not a new asset loader or template lease
 * generator. Keep all source, native views and row storage alive through
 * synchronous original materializer/pool/render visits. */
bool marvel_stage01_body_native_registry_init(MarvelStage01BodyNativeRegistry *,
    const MarvelStage01BodyInput *, uint64_t actual_template_lease,
    const MarvelStage01NativeResourceProof *,
    MarvelStage01BodyNativeResourceView *storage, size_t capacity);

/* Explicit actual product original metadata owner mode. Existing strict
 * class diagnostics still require every physical sheet. The source proof
 * callback must authenticate actual paged master and loaded sheets; this
 * registry grants no draw readiness or GPU residency from metadata. */
bool marvel_stage01_body_native_registry_init_source_metadata(MarvelStage01BodyNativeRegistry *,
    const MarvelStage01BodyInput *,uint64_t,const MarvelStage01NativeResourceProof *,
    MarvelStage01BodyNativeResourceView *,size_t);

/* Actual native asset completion path only. Checks exact current proof and
 * native table/physical sheet readiness; rejects duplicates and stale
 * replacement generations until the old lease is genuinely revoked. */
bool marvel_stage01_body_native_resource_publish(MarvelStage01BodyNativeRegistry *,
    const MarvelStage01BodyNativeResourceView *);
bool marvel_stage01_body_native_resource_revoke(MarvelStage01BodyNativeRegistry *,
    MarvelStage01BodyResourceRole, MarvelCookedBytes exact_requested_key,
    uint64_t parent_resource, uint64_t resource, uint64_t lease, uint64_t generation);

/* Expose actual retained native resource view to High's materializer only
 * under the same actual BodyLease verified through current owner. Actual
 * selected HeroInfo and native allocator remain separate owners. */
bool marvel_stage01_body_native_resource_view(MarvelStage01BodyNativeRegistry *,
    const MarvelStage01BodyLease *, MarvelStage01BodyResourceRole,
    MarvelCookedBytes exact_requested_key, uint64_t parent_resource,
    MarvelStage01BodyNativeResourceView *);

/* Synchronous source actor Init resource visits: complete actual lease
 * validation at start/end, exact per-request current native row and
 * backing checks on every visit. No stale receipt reuse across publish,
 * revoke, thread/actor lifecycle or source owner change. */
typedef struct MarvelStage01BodyNativeReadBatch {
    MarvelStage01BodyNativeRegistry *registry;
    const MarvelStage01BodyLease *lease;
    uint64_t revision;
    bool open;
} MarvelStage01BodyNativeReadBatch;
bool marvel_stage01_body_native_batch_begin(MarvelStage01BodyNativeReadBatch*,MarvelStage01BodyNativeRegistry*,const MarvelStage01BodyLease*);
/* Source identity/revision only within already fully checked synchronous
 * batch; each real requested resource still needs its exact live row check. */
bool marvel_stage01_body_native_batch_live(const MarvelStage01BodyNativeReadBatch*);
bool marvel_stage01_body_native_batch_view(MarvelStage01BodyNativeReadBatch*,MarvelStage01BodyResourceRole,MarvelCookedBytes,uint64_t,MarvelStage01BodyNativeResourceView*);
bool marvel_stage01_body_native_batch_end(MarvelStage01BodyNativeReadBatch*);

/* Actual post-selection view for hero animator draw mapping, not merely
 * source directory palette availability. No native Player allocation. */
bool marvel_stage01_body_native_selected_view(MarvelStage01BodyNativeRegistry *,
    const MarvelStage01BodyLease *, const MarvelStage01BodySelectedRequest *,
    MarvelStage01BodySelectedView *);

/* Pure supplementary structural check for an already-authenticated,
 * retained native AnimSet allocation. It requires actual ready sheets;
 * never call before real owning pointer/extent proof. A host data-only
 * parsed .anm is intentionally refused. This is not source parity or
 * material backing provenance by itself. */
bool marvel_stage01_body_native_anim_structure(const AnimSet *, size_t actual_blob_extent);
/* Actual already source-qualified paged metadata structure; no texture claim. */
bool marvel_stage01_body_native_anim_metadata_structure(const AnimSet *, size_t actual_blob_extent);

#endif
