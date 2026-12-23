#ifndef MARVEL_STAGE01_ENGINE_SHARED_SETTINGS_H
#define MARVEL_STAGE01_ENGINE_SHARED_SETTINGS_H
#include "marvel_stage01_product_level_format.h"
#include "cooked_boot_settings.h"
#ifndef MARVEL_SETTING_ENGINE_FIELD
#define MARVEL_SETTING_ENGINE_FIELD 0x80000000u
#endif

/* Exact same-name original EngineSettings native common settings,
 * ordered by original typed visitor ordinal (high bit distinguishes
 * EngineSettings from GameSettings). No unsupported legacy mapping. */
bool marvel_stage01_engine_shared_settings_project(MarvelCookedBytes,
    MarvelProductSharedSetting *,size_t capacity,size_t *count);
bool marvel_stage01_engine_shared_settings_matches(MarvelCookedBytes,
    const MarvelProductSharedSetting *,size_t count);
#endif
