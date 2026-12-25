#ifndef MARVEL_PRODUCT_NATIVE_MAIN_STATE_H
#define MARVEL_PRODUCT_NATIVE_MAIN_STATE_H
#include "marvel_product_native_overlay_boot.h"
typedef struct MarvelProductNativeMainSourceOps {
 void *ctx;
 /* Source exact reached Main.Init MultiDash.DisableGameCreation setter,
  * actual arrow raw source owner, real options/settings/audio source state. */
 bool (*set_multidash_creation_disabled)(void*,uint64_t,bool);
 bool (*load_actual_arrow)(void*,uint64_t,const char*,uint64_t*);
 bool (*owns_actual_arrow)(void*,uint64_t,const char*,uint64_t);
 bool (*read_actual_options)(void*,MarvelProductMainMenuSettings*);
 bool (*read_actual_version)(void*,const char**);
} MarvelProductNativeMainSourceOps;
typedef struct MarvelProductNativeMainState {
 const MarvelProductNativeMainSourceOps *source;
 MarvelProductNativeOverlayBoot *overlays;
 MarvelProductMainBootOwner *boot;
 MarvelProductMainMenuInitOps ops;
 MarvelProductMainMenuStyle style;
 bool prepared,style_set;
} MarvelProductNativeMainState;
bool marvel_product_native_main_state_prepare(MarvelProductNativeMainState*,const MarvelProductNativeMainSourceOps*,MarvelProductNativeOverlayBoot*,MarvelProductMainBootOwner*);
#endif
