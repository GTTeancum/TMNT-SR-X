#ifndef MARVEL_NATIVE_ANIM_BACKING_H
#define MARVEL_NATIVE_ANIM_BACKING_H
#include "animdata.h"

typedef struct MarvelNativeAnimSheetExpected {
    const char *canonical_key; /* native loader path, no alias */
    uint32_t width,height,format,decoded_bytes;
} MarvelNativeAnimSheetExpected;
typedef struct MarvelNativeAnimBackingExpected {
    const char *canonical_key;
    size_t blob_bytes;
    const MarvelNativeAnimSheetExpected *sheets;
    size_t sheet_count;
} MarvelNativeAnimBackingExpected;

/* Complement the product source owner/typed table/lease check with the
 * real resident texture backing. Caller must supply independently accepted
 * exact artifact key, extent and sheet receipt, and hold the actual data and
 * sheet owner alive throughout the visit. This does not authenticate the
 * caller's lease, load missing sheets, dispatch handlers or prove drawing. */
bool marvel_native_anim_backing_live(const AnimSet *,size_t actual_owned_blob_bytes,
    const char *actual_artifact_key,const MarvelNativeAnimBackingExpected *,uint32_t *texture_bytes);
#endif
