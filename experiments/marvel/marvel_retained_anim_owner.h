#ifndef MARVEL_RETAINED_ANIM_OWNER_H
#define MARVEL_RETAINED_ANIM_OWNER_H
#include "cooked_scene_read.h"
#include "marvel_native_anim_backing.h"

/* Optional actual ProcessCtor recursive asset registry synchronization.
 * Bound once before any master/physical view becomes live. It is the
 * SAME lock used by product source ContentManager, not another mutex. */
typedef struct MarvelRetainedAnimSharedLock {
 void *ctx;
 bool (*begin)(void*);
 bool (*end)(void*);
} MarvelRetainedAnimSharedLock;
typedef struct MarvelRetainedAnimSheet {
    MarvelNativeAnimSheetExpected expected;
    uint8_t file_sha[32];
    size_t file_bytes;
    char *key;
} MarvelRetainedAnimSheet;
typedef struct MarvelRetainedAnimView MarvelRetainedAnimView;
typedef struct MarvelRetainedAnimAsset {
    char *source_key,*native_key;
    char **source_palette_names;
    size_t source_palette_name_count;
    uint8_t source_sha[32],native_sha[32];
    size_t source_palette_rows,variant_count,sheet_count;
    MarvelRetainedAnimSheet *sheet;
    MarvelNativeAnimSheetExpected *expected_sheets;
    MarvelNativeAnimBackingExpected backing;
    MarvelCookedBytes source_data;
    uint64_t source_generation,source_artifact,native_artifact,resource,lease,parse_generation;
    AnimSet parsed,base;
    uint64_t *clip_resources,*palette_resources;
    MarvelRetainedAnimView *active_views;
    bool live,paged;
    const MarvelRetainedAnimSharedLock *shared_lock;
} MarvelRetainedAnimAsset;
typedef struct MarvelRetainedAnimOwner {
    MarvelRetainedAnimAsset *assets;
    size_t count;
    uint64_t next_identity;
    bool accepted_manifest;
    const MarvelRetainedAnimSharedLock *shared_lock;
} MarvelRetainedAnimOwner;
struct MarvelRetainedAnimView {
    const MarvelRetainedAnimAsset *asset;
    AnimSet native_view; /* caller-owned stable shared palette draw view */
    int32_t requested_source_palette,effective_source_palette,variant;
    uint64_t resource,lease,parse_generation;
    bool live;
    MarvelRetainedAnimAsset *registered_master;
    MarvelRetainedAnimView *next_active;
    const MarvelRetainedAnimSharedLock *shared_lock;
};
/* Exact private generated source-to-native owner receipt. Source bytes
 * come from user original resolver; no stock name alias. Actual native
 * source and physical artifact bytes are checked before parse/load. */
bool marvel_retained_anim_manifest_read(MarvelRetainedAnimOwner *,MarvelCookedBytes);
bool marvel_retained_anim_bind_shared_lock(MarvelRetainedAnimOwner*,const MarvelRetainedAnimSharedLock*);
bool marvel_retained_anim_load(MarvelRetainedAnimOwner *,MarvelCookedBytes original_key,
    MarvelCookedBytes actual_decoded_animator,uint64_t actual_source_generation);
/* Frontend-only source metadata owner; verified exact native artifact
 * files but genuine texture residency deferred until reached drawing.
 * Strict gameplay owner APIs continue to require all physical sheets. */
bool marvel_retained_anim_load_paged(MarvelRetainedAnimOwner *,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
const MarvelRetainedAnimAsset *marvel_retained_anim_read_paged(MarvelRetainedAnimOwner *,MarvelCookedBytes);
/* Promote an existing exact paged source master to all-sheet residency
 * without duplicating its native blob or changing source/resource/parse IDs.
 * The actual content/context owner proves the SAME retained source lifetime,
 * and exclusive promotion boundary (old context renderer retired, no raw
 * master users or tracked views, actual completed GPU frame). Never use this
 * when ContextManager retired/replaced the original source buffer.
 * Failed native admission rolls back only new allocation attempts; prior
 * paged content remains unchanged. No claim of actor/source Init. */
bool marvel_retained_anim_promote_paged(MarvelRetainedAnimOwner *,MarvelCookedBytes,
    MarvelCookedBytes actual_source,uint64_t actual_source_generation,
    void *content_authority,bool (*owns_transition)(void *,const MarvelRetainedAnimAsset *,MarvelCookedBytes,uint64_t),
    void *renderer,uint64_t completed_frame,bool (*owns_completed_frame)(void *,uint64_t));

bool marvel_retained_anim_owns_paged(const MarvelRetainedAnimOwner *,const MarvelRetainedAnimAsset *);
bool marvel_retained_anim_create_paged_view(const MarvelRetainedAnimOwner *,const MarvelRetainedAnimAsset *,int32_t,int32_t,MarvelRetainedAnimView *);
bool marvel_retained_anim_owns_paged_view(const MarvelRetainedAnimOwner *,const MarvelRetainedAnimView *);
bool marvel_retained_anim_prepare_paged_clip(const MarvelRetainedAnimOwner *,MarvelRetainedAnimView *,unsigned);
/* Actual renderer independently proves completed GPU frame before
 * trimming only paged texture cache; shared views remain valid. */
bool marvel_retained_anim_trim_paged_after_frame(MarvelRetainedAnimOwner *,uint64_t,void *,uint64_t,bool (*)(void *,uint64_t));
const MarvelRetainedAnimAsset *marvel_retained_anim_read(MarvelRetainedAnimOwner *,MarvelCookedBytes original_key);
bool marvel_retained_anim_owns(const MarvelRetainedAnimOwner *,const MarvelRetainedAnimAsset *);
/* Caller independently authenticates the retained original source and
 * visual material occurrence; this resolves the unique actual strict
 * native master only when its exact canonical key and actual blob bytes/
 * extent and physical native backing all agree. Borrowed, not a lease. */
const AnimSet *marvel_retained_anim_resolve_native_exact(const MarvelRetainedAnimOwner *,
    const char *canonical_native_key,const void *authenticated_native_blob,size_t actual_extent);
/* Exact original PaletteNames.IndexOf returns raw label index, possibly
 * beyond physical source palette height; source setter maps out-of-range
 * to row zero. This API does not select a HeroInfo or body. */
int32_t marvel_retained_anim_source_palette_index(const MarvelRetainedAnimAsset *,MarvelCookedBytes label);
bool marvel_retained_anim_clip(const MarvelRetainedAnimAsset *,MarvelCookedBytes exact_source_label,
    int32_t *ordinal,uint64_t *actual_resource);
bool marvel_retained_anim_palette(const MarvelRetainedAnimAsset *,MarvelCookedBytes exact_source_label,
    int32_t *raw_index,int32_t *effective,uint64_t *actual_resource);
/* Actual selected HeroInfo/CharacterInfo owner supplies original source
 * requested palette and exact texture variant. Create separate shared
 * native draw view; do not modify retained base or other actor's view. */
bool marvel_retained_anim_create_view(const MarvelRetainedAnimOwner *,
    const MarvelRetainedAnimAsset *,int32_t source_palette,int32_t variant,
    MarvelRetainedAnimView *);
bool marvel_retained_anim_owns_view(const MarvelRetainedAnimOwner *,const MarvelRetainedAnimView *);
bool marvel_retained_anim_release_view_checked(MarvelRetainedAnimView *);
void marvel_retained_anim_release_view(MarvelRetainedAnimView *);
/* Actual unique resident master allocation lower-bound accounting. The
 * original source bytes are borrowed and reported separately, not counted
 * as native allocations. Shared per-actor draw views must not multiply
 * master texture bytes. No claim about process heap or global free RAM. */
typedef struct MarvelRetainedAnimResidency {
    size_t manifest_assets, live_assets,live_sheets;
    uint64_t native_blob_bytes,native_texture_bytes,borrowed_source_bytes;
} MarvelRetainedAnimResidency;
bool marvel_retained_anim_residency(const MarvelRetainedAnimOwner *,MarvelRetainedAnimResidency *);
/* Actual source ContextManager-exclusive retirement, not a raw path
 * claim: independently prove context Uninit/Dispose and no other global,
 * shared or raw master users. Stable tracked views must be absent. */
bool marvel_retained_anim_unload_retired(MarvelRetainedAnimOwner *,MarvelCookedBytes,void *,bool (*)(void *,const MarvelRetainedAnimAsset *));
bool marvel_retained_anim_owner_release_checked(MarvelRetainedAnimOwner *);
/* Only after all real actor/resource leases/views are retired. */
void marvel_retained_anim_owner_release(MarvelRetainedAnimOwner *);
/* Source-only receipt parse tests/preload abort, refuses any loaded native allocation. */
bool marvel_retained_anim_release_unloaded(MarvelRetainedAnimOwner *);
#endif
