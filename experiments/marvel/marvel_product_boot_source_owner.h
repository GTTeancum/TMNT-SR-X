#ifndef MARVEL_PRODUCT_BOOT_SOURCE_OWNER_H
#define MARVEL_PRODUCT_BOOT_SOURCE_OWNER_H
#include "marvel_stage01_native_boot_runtime.h"
#include "marvel_product_boot_worker_owner.h"
#include "marvel_product_boot_overlays.h"
#include "marvel_product_achievement_owner.h"
/* Strict actual product composition. Caller first executes source ctor
 * through GlobalServices.construct and prepares actual retained service
 * owners. This function never supplies dummy debug, renderer, save, input,
 * MainMenu, network, or source worker callbacks. */
typedef struct MarvelProductBootSourceOwner {
 MarvelProductGlobalServices *globals;
 MarvelProductBootWorkerOwner *workers;
 MarvelProductPreloadLeaves *leaves;
 MarvelProductLocalServices *local;
 MarvelProductBootOverlays *overlays;
 MarvelProductAchievementOwner *achievements;
 MarvelStage01NativeBootRuntime runtime;
 MarvelStage01NativeBootRuntimeOps ops;
 bool prepared,started,failed;
} MarvelProductBootSourceOwner;
bool marvel_product_boot_source_prepare(MarvelProductBootSourceOwner*,MarvelProductGlobalServices*,
 MarvelProductBootWorkerOwner*,MarvelProductPreloadLeaves*,MarvelProductLocalServices*,MarvelProductBootOverlays*,MarvelProductAchievementOwner*,
 const MarvelStage01NativeBootRuntimeOps*,const MarvelStage01NativeBootRuntimeConfig*);
bool marvel_product_boot_source_start(MarvelProductBootSourceOwner*);
bool marvel_product_boot_source_finish_init(MarvelProductBootSourceOwner*,bool*);
bool marvel_product_boot_source_tick(MarvelProductBootSourceOwner*,uint64_t,float);
#endif
