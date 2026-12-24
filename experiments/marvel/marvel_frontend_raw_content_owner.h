#ifndef MARVEL_FRONTEND_RAW_CONTENT_OWNER_H
#define MARVEL_FRONTEND_RAW_CONTENT_OWNER_H
#include "marvel_native_menu_texture_owner.h"
/* Stable original raw ContentManager occurrence for actual controller and
 * menu source texture owners. Source whitelist is the independently
 * approved MCBT/MMTX metadata, never a filename search/fallback. */
typedef struct MarvelFrontendRawContentRow {
    char *key;
    uint8_t source_sha[32];
    MarvelCookedBytes bytes;
    bool controller_key,loaded;
} MarvelFrontendRawContentRow;
typedef struct MarvelFrontendRawContentOwner {
    const MarvelNativeControllerOwner *controller;
    const MarvelNativeMenuTextureOwner *menu;
    MarvelFrontendRawContentRow *rows;
    size_t capacity,count,loaded,source_bytes,visits;
    uint64_t generation;
    const char *source_root; /* actual retained D:/Marvel on Xbox */
    MarvelControllerOriginalContent content;
    bool ready,failed;
} MarvelFrontendRawContentOwner;
bool marvel_frontend_raw_content_prepare(MarvelFrontendRawContentOwner *,
    const MarvelNativeControllerOwner *,const MarvelNativeMenuTextureOwner *,
    const char *actual_original_source_root,uint64_t actual_generation);
bool marvel_frontend_raw_content_read(void *,const char *,MarvelCookedBytes *,uint64_t *);
bool marvel_frontend_raw_content_owns(void *,const char *,MarvelCookedBytes,uint64_t);
/* Only after actual native controller/menu owners have retired their
 * loaded backing. Never revoke a raw source still borrowed by one. */
bool marvel_frontend_raw_content_release(MarvelFrontendRawContentOwner *);
#endif
