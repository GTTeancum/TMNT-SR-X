#ifndef MARVEL_STAGE01_TITLE_CONTENT_OWNER_H
#define MARVEL_STAGE01_TITLE_CONTENT_OWNER_H
#include "marvel_owned_files.h"
#include "cooked_boot_settings.h"
#include "cooked_stage01_frontend_menu.h"
#include "marvel_frontend_retained_anim_owner.h"
#include "marvel_native_paged_font.h"
#include "marvel_original_localization.h"
enum { MARVEL_TITLE_SOURCE_CAPACITY=64,MARVEL_TITLE_FONT_COUNT=3 };
typedef struct MarvelTitleSourceFile {char key[160];MarvelCookedBytes bytes;uint8_t sha256[32];bool raw,immutable,released;} MarvelTitleSourceFile;
typedef struct MarvelTitleContentOwner {
    uint64_t generation;
    MarvelTitleSourceFile files[MARVEL_TITLE_SOURCE_CAPACITY];
    size_t count;
    uint8_t window[4096];
    char path[512];
    MarvelCookedBootEngineSettings engine;
    MarvelCookedBootMenuSettings menu_settings;
    MarvelCookedBytes priorities,engine_bytes,menu_bytes,main_menu_bytes;
    MarvelFrontendMenu main_menu;
    MarvelRetainedAnimOwner assets;
    MarvelFrontendRetainedAnimOwner frontend_assets;
    MarvelNativePagedFont fonts[MARVEL_TITLE_FONT_COUNT];
    MarvelNativeFontSourceAuthority font_authority;
    MarvelOriginalLocOwner loc;
    int language;uint32_t native_language;
    uint32_t step,assets_loaded,fonts_initialized,localized_tables;
    bool prepared,failed;
} MarvelTitleContentOwner;
/* Actual scoped source title dependencies only: no source SaveGame
 * acceptance, selected players, global FontManager/AudioManager Init or
 * fake original context. All source and native bytes stay privately owned. */
bool marvel_stage01_title_content_prepare(MarvelTitleContentOwner *,uint64_t *source_serial,
    const char *approved_anim_manifest_sha,const char *const approved_font_manifest_sha[MARVEL_TITLE_FONT_COUNT]);
bool marvel_stage01_title_content_owns(void *,MarvelCookedBytes canonical,MarvelCookedBytes decoded,uint64_t source_generation);
bool marvel_stage01_title_content_lookup(MarvelTitleContentOwner *,MarvelCookedBytes loc_id,MarvelCookedBytes *);
MarvelNativePagedFont *marvel_stage01_title_content_font(MarvelTitleContentOwner *,MarvelCookedBytes font_name);
bool marvel_stage01_title_content_read_cooked(MarvelTitleContentOwner *,MarvelCookedBytes,size_t capacity,MarvelCookedBytes *);
bool marvel_stage01_title_content_raw_read(void *,const char *,MarvelCookedBytes *,uint64_t *);
bool marvel_stage01_title_content_raw_owns(void *,const char *,MarvelCookedBytes,uint64_t);
#endif
