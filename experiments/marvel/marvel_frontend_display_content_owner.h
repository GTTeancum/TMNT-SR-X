#ifndef MARVEL_FRONTEND_DISPLAY_CONTENT_OWNER_H
#define MARVEL_FRONTEND_DISPLAY_CONTENT_OWNER_H
#include "cooked_boot_settings.h"
#include "marvel_stage01_frontend_scope_display.h"
#include "marvel_frontend_font_stream_owner.h"
#include "marvel_frontend_raw_content_owner.h"
#include "marvel_original_localization.h"
/* Independent actual original source/frame authority. Scoped readonly
 * display can use actual OS language without claiming global Loc.Init;
 * no selected player, source navigation, consent or save mutation. */
typedef struct MarvelFrontendDisplayContentOps {
 void *ctx;
 bool (*owns_cooked)(void *,const char *exact_original_key,MarvelCookedBytes,uint64_t generation);
 bool (*read_scope_language)(void *,const MarvelOriginalLocOwner *,int *);
 bool (*read_original_alpha_blend)(void *,bool *);
 bool (*read_button_keep_in_view)(void *,bool *,float *,float *);
 bool (*draw_actual_source_line)(void *,float,float,float,float,unsigned,uint32_t,float);
} MarvelFrontendDisplayContentOps;
typedef struct MarvelFrontendDisplayContentOwner {
 const MarvelFrontendDisplayContentOps *ops;
 const MarvelFrontendRenderScope *scope;
 MarvelFrontendFontStreamOwner *font_stream;
 MarvelFrontendRawContentOwner *raw;
 const MarvelOriginalLocOwner *loc;
 MarvelCookedEngineUISettings engine_ui;
 MarvelCookedEngineUIColor colors[64];
 MarvelCookedBytes engine,priorities;
 uint64_t generation;
 int language;
 char missing_loc[512];
 MarvelFrontendScopeDisplayResources resources;
 bool character,ready,failed;
} MarvelFrontendDisplayContentOwner;
bool marvel_frontend_display_content_prepare(MarvelFrontendDisplayContentOwner *,
 const MarvelFrontendRenderScope *actual_scope,const MarvelFrontendDisplayContentOps *,
 uint64_t actual_global_source_generation,MarvelCookedBytes engine,MarvelCookedBytes priorities,
 const MarvelOriginalLocOwner *,MarvelFrontendFontStreamOwner *,MarvelFrontendRetainedAnimOwner *,
 MarvelFrontendRawContentOwner *,MarvelNativeMenuTextureOwner *,const MarvelNativeControllerOwner *);
const MarvelFrontendScopeDisplayResources *marvel_frontend_display_content_resources(MarvelFrontendDisplayContentOwner *);
#endif
