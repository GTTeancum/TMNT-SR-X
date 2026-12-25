#ifndef MARVEL_PRODUCT_NATIVE_MAIN_SERVICES_H
#define MARVEL_PRODUCT_NATIVE_MAIN_SERVICES_H
#include "marvel_product_native_main_state.h"
#include "marvel_product_native_boot_router.h"
#include "marvel_product_source_reflection_cache.h"
/* Actual normal source MainMenu.Init, bound to existing global Settings,
 * AudioManager, MultiDash, Renderer and loader CurrentContextInfo. */
typedef struct MarvelNativeMainArrow {
 struct MarvelProductNativeMainServices *root;
 MarvelBootRawTextureContent raw;
 MarvelBootTextureId id;
 MarvelProductContentContext actual_manager;
 uint64_t resource;
 bool opened,ready;
} MarvelNativeMainArrow;
typedef struct MarvelProductNativeMainServices {
 MarvelProductNativeOverlayBoot *overlays;
 MarvelProductNativeBootRouter *router;
 MarvelProductMainBootOwner *main;
 MarvelOriginalProductAudioAppRoot *audio;
 MarvelProductSourceReflectionCache *reflection;
 MarvelProductNativeMainState state;
 MarvelProductNativeMainSourceOps state_ops;
 MarvelProductMainBootOps boot_ops;
 MarvelNativeMainArrow arrows[2];
 uint64_t last_tick,raw_scan;
 bool prepared,failed,subtitles_read;
} MarvelProductNativeMainServices;
bool marvel_product_native_main_services_prepare(MarvelProductNativeMainServices*,MarvelProductNativeOverlayBoot*,MarvelProductNativeBootRouter*,MarvelProductMainBootOwner*,MarvelOriginalProductAudioAppRoot*,MarvelProductSourceReflectionCache*,MarvelFrontendFlow*);
bool marvel_product_native_main_services_title_press(void*,uint64_t,uint64_t,MarvelFrontendTitlePress*);
bool marvel_product_native_main_services_music(void*,const char*);
bool marvel_product_native_main_services_sound(void*,const char*);
#endif
