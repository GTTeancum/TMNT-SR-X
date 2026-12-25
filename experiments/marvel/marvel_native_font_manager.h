#ifndef MARVEL_NATIVE_FONT_MANAGER_H
#define MARVEL_NATIVE_FONT_MANAGER_H
#include "marvel_native_paged_font.h"
typedef struct MarvelNativeFontManager {
 MarvelNativePagedFont *fonts;
 MarvelCookedBytes list_source;
 size_t capacity,prepared_count;
 size_t authored_list_count; /* stable exact typed FontList row count */
 bool debug_added;
 size_t total_cache_budget,allocated_cache_budget;
 uint64_t generation;
 bool initialized,frame_open;
} MarvelNativeFontManager;
/* Actual original FontManager.LoadFonts/AddFont visits every typed FontList
 * row in the source declaration order. Each retained font owns precisely
 * its source font/page and native lazy slice backing. */
bool marvel_native_font_manager_prepare(MarvelNativeFontManager*,MarvelCookedBytes list,uint64_t generation,size_t aggregate_cache_budget);
bool marvel_native_font_manager_prepare_next(MarvelNativeFontManager*,MarvelCookedBytes manifest,MarvelCookedBytes encoded_font,size_t per_font_cache_budget);
bool marvel_native_font_manager_add_debug_commit(MarvelNativeFontManager*,size_t cache_budget);
bool marvel_native_font_manager_source_closure(MarvelNativeFontManager*);
bool marvel_native_font_manager_init(MarvelNativeFontManager*);
bool marvel_native_font_manager_live(const MarvelNativeFontManager*);
size_t marvel_native_font_manager_index(const MarvelNativeFontManager*,MarvelCookedBytes original_font_id);
MarvelNativePagedFont *marvel_native_font_manager_get(MarvelNativeFontManager*,MarvelCookedBytes original_font_id);
bool marvel_native_font_manager_frame_begin(MarvelNativeFontManager*);
bool marvel_native_font_manager_frame_end(MarvelNativeFontManager*);
bool marvel_native_font_manager_release_unloaded(MarvelNativeFontManager*);
void marvel_native_font_manager_release(MarvelNativeFontManager*);
#endif
