#ifndef MARVEL_PRODUCT_NATIVE_ACHIEVEMENT_H
#define MARVEL_PRODUCT_NATIVE_ACHIEVEMENT_H
#include "marvel_product_native_core_services.h"
#include "marvel_product_achievement_owner.h"
/* Same genuine SaveSystem list and earlier Message9-created AchievementManager. */
typedef struct MarvelProductNativeAchievement {
 MarvelProductNativeCoreServices *core;
 MarvelProductAchievementOwner *owner;
 MarvelProductLocalServices *local;
 MarvelProductAchievementOps ops;
 uint64_t callbacks[2],manager;
 SDL_mutex *source_lock;
 size_t save_count;
 bool prepared;
} MarvelProductNativeAchievement;
bool marvel_product_native_achievement_prepare(MarvelProductNativeAchievement*,MarvelProductNativeCoreServices*,MarvelProductAchievementOwner*,MarvelProductLocalServices*);
#endif
