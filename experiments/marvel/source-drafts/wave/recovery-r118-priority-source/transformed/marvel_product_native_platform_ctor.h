#ifndef MARVEL_PRODUCT_NATIVE_PLATFORM_CTOR_H
#define MARVEL_PRODUCT_NATIVE_PLATFORM_CTOR_H
#include "marvel_stage01_product_global_services.h"
#include "marvel_product_settings_display.h"
#include "marvel_product_platform_controllers.h"
#ifdef TMNX_MARVEL_PROLOGUE_PRIORITY_SOURCE
#include "marvel_product_render_priority_source.h"
#endif
/* Actual DVD/direct dashboard launch and native Renderer.CreateSingleton
 * source constructor legs. Unimplemented constructor enums are not claimed. */
typedef struct MarvelProductNativePlatformCtor {
 MarvelProductGlobalServices *globals;
 MarvelProductSettingsDisplay settings;
#ifdef TMNX_MARVEL_PROLOGUE_PRIORITY_SOURCE
 MarvelProductPrioritySource priority_source;
#endif
 MarvelProductSettingsDisplayOps params;
 uint64_t generation,*serial,renderer,flags,platform_init;
 MarvelProductPlatformController *controllers;
 unsigned long launch_type;
 unsigned device_width,device_height;
 bool no_startup_args,vsync,disable_mouse_hiding,has_no_mouse,is_mouse_visible;
 bool prepared,failed,platform_initialized;
} MarvelProductNativePlatformCtor;
bool marvel_product_native_platform_ctor_prepare(MarvelProductNativePlatformCtor*,MarvelProductGlobalServices*);
bool marvel_product_native_platform_ctor_supports(MarvelProductCtorStep);
bool marvel_product_native_platform_ctor_visit(void*,MarvelProductCtorStep,MarvelCookedBytes,uint64_t*);
bool marvel_product_native_platform_ctor_owns(void*,MarvelProductCtorStep,uint64_t);
bool marvel_product_native_platform_read_display(void*,uint64_t settings,int*mode);
bool marvel_product_native_platform_owns_fullscreen(void*,int mode,unsigned width,unsigned height);
/* Actual source Paris.InitPlatform: native controller backend is already
 * initialized by native Renderer constructor; original desktop-only NT VC
 * check skipped on Xbox. Unsupported execution-state API takes source
 * catch branch, then exactly actual InitControllers call. */
bool marvel_product_native_platform_init(MarvelProductNativePlatformCtor*,MarvelProductPlatformController*,uint64_t*);
bool marvel_product_native_platform_owns_init(const MarvelProductNativePlatformCtor*,uint64_t);
#endif
