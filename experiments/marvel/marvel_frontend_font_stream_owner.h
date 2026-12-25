#ifndef MARVEL_FRONTEND_FONT_STREAM_OWNER_H
#define MARVEL_FRONTEND_FONT_STREAM_OWNER_H
#include "marvel_native_font_manager.h"
/* Actual global source font list order. Each provided manifest identity
 * is an independently verified private source conversion, not a name
 * alias or replacement font. Budget includes native tile cache limits. */
typedef struct MarvelFrontendFontManifestSpec {
 const char *native_manifest_key,*approved_sha256_hex;
 size_t source_decoded_capacity,cache_budget;
} MarvelFrontendFontManifestSpec;
typedef struct MarvelFrontendFontSourceReceipt {
 char key[256];
 uint8_t sha256[32];
 size_t source_bytes;
 bool decoded;
} MarvelFrontendFontSourceReceipt;
typedef struct MarvelFrontendFontStreamOwner {
 MarvelNativeFontManager manager;
 MarvelNativeFontSourceAuthority authority;
 MarvelCookedBytes actual_list;
 MarvelFrontendFontSourceReceipt *receipts;
 size_t capacity,count,verified_fonts,verified_pages;
 uint64_t generation;
 uint8_t window[4096];
 char path[512];
 bool preparing,ready,failed;
} MarvelFrontendFontStreamOwner;
/* Real original DVD font order and native manifest files. No source
 * language selection, frontend context or EULA transition is implied. */
bool marvel_frontend_font_stream_prepare(MarvelFrontendFontStreamOwner *,
 MarvelCookedBytes original_font_list_key,uint64_t source_generation,
 const MarvelFrontendFontManifestSpec *,size_t manifest_count,size_t aggregate_cache_budget);
/* Separate source AddGameFont visit, after exact authored list Init. */
bool marvel_frontend_font_stream_add_debug(MarvelFrontendFontStreamOwner*,const MarvelFrontendFontManifestSpec*);
MarvelNativePagedFont *marvel_frontend_font_stream_read(void *,MarvelCookedBytes);
bool marvel_frontend_font_stream_live(const MarvelFrontendFontStreamOwner *);
/* Global original FontManager metadata remains retained on source
 * context transition; after independently verified GPU completion, trim
 * only native texture slices to zero and re-read exact tiles on demand. */
bool marvel_frontend_font_stream_trim_completed(MarvelFrontendFontStreamOwner *,void *,
    uint64_t completed_frame,bool (*owns_completed_frame)(void *,uint64_t));
bool marvel_frontend_font_stream_release(MarvelFrontendFontStreamOwner *);
#endif
