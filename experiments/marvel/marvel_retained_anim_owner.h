#ifndef MARVEL_RETAINED_ANIM_OWNER_H
#define MARVEL_RETAINED_ANIM_OWNER_H
#include "cooked_scene_read.h"
#include "marvel_native_anim_backing.h"

typedef struct MarvelRetainedAnimSheet {
    MarvelNativeAnimSheetExpected expected;
    uint8_t file_sha[32];
    size_t file_bytes;
    char *key;
} MarvelRetainedAnimSheet;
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
    bool live;
} MarvelRetainedAnimAsset;
typedef struct MarvelRetainedAnimOwner {
    MarvelRetainedAnimAsset *assets;
    size_t count;
    uint64_t next_identity;
    bool accepted_manifest;
} MarvelRetainedAnimOwner;
typedef struct MarvelRetainedAnimView {
    const MarvelRetainedAnimAsset *asset;
    AnimSet native_view; /* caller-owned stable shared palette draw view */
    int32_t requested_source_palette,effective_source_palette,variant;
    uint64_t resource,lease,parse_generation;
    bool live;
} MarvelRetainedAnimView;
/* Exact private generated source-to-native owner receipt. Source bytes
 * come from user original resolver; no stock name alias. Actual native
 * source and physical artifact bytes are checked before parse/load. */
bool marvel_retained_anim_manifest_read(MarvelRetainedAnimOwner *,MarvelCookedBytes);
bool marvel_retained_anim_load(MarvelRetainedAnimOwner *,MarvelCookedBytes original_key,
    MarvelCookedBytes actual_decoded_animator,uint64_t actual_source_generation);
const MarvelRetainedAnimAsset *marvel_retained_anim_read(MarvelRetainedAnimOwner *,MarvelCookedBytes original_key);
bool marvel_retained_anim_owns(const MarvelRetainedAnimOwner *,const MarvelRetainedAnimAsset *);
/* Exact original PaletteNames.IndexOf returns raw label index, possibly
 * beyond physical source palette height; source setter maps out-of-range
 * to row zero. This API does not select a HeroInfo or body. */
int32_t marvel_retained_anim_source_palette_index(const MarvelRetainedAnimAsset *,MarvelCookedBytes label);
/* Actual selected HeroInfo/CharacterInfo owner supplies original source
 * requested palette and exact texture variant. Create separate shared
 * native draw view; do not modify retained base or other actor's view. */
bool marvel_retained_anim_create_view(const MarvelRetainedAnimOwner *,
    const MarvelRetainedAnimAsset *,int32_t source_palette,int32_t variant,
    MarvelRetainedAnimView *);
bool marvel_retained_anim_owns_view(const MarvelRetainedAnimOwner *,const MarvelRetainedAnimView *);
void marvel_retained_anim_release_view(MarvelRetainedAnimView *);
/* After all real actor/resource leases/views are retired. */
void marvel_retained_anim_owner_release(MarvelRetainedAnimOwner *);
#endif
