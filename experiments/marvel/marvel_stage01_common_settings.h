#ifndef MARVEL_STAGE01_COMMON_SETTINGS_H
#define MARVEL_STAGE01_COMMON_SETTINGS_H
#include "marvel_stage01_product_level_format.h"
#include "cooked_game_settings.h"
/* Sparse source settings map: only same-named, representable original
 * typed GameSettings values. Native unsupported/stock-only fields are
 * not serialized, mapped to zero, or filled from stock. */
typedef struct MarvelProductSettingsProjection {
    MarvelCookedBytes original;
    MarvelCookedStage01Globals globals;
    MarvelProductSharedSetting *records;
    size_t count,capacity;
    size_t original_visitor_count;
} MarvelProductSettingsProjection;
bool marvel_stage01_shared_settings_project(MarvelCookedBytes,MarvelProductSharedSetting *,size_t,
                                            MarvelProductSettingsProjection *);
bool marvel_stage01_shared_settings_matches(MarvelCookedBytes,const MarvelProductSharedSetting *,size_t);
/* Actual native runtime settings are not a wire table. Actual product
 * owner must prove every reached stock common setting consumer is in
 * these explicit mapped records; original non-equivalent consumers are
 * redirected through genuine source-owned typed globals. Refuse if not. */
typedef struct MarvelSharedSettingsOps {
    void *ctx;
    bool (*owns_reached_consumers)(void *,const MarvelProductSettingsProjection *);
} MarvelSharedSettingsOps;
bool marvel_stage01_shared_settings_materialize(const MarvelProductSettingsProjection *,
    const MarvelSharedSettingsOps *,LvlSettings *);
typedef struct MarvelProductCombinedSettings {
    MarvelCookedBytes game,engine;
    const MarvelProductSharedSetting *records;
    size_t count;
    const MarvelProductLevelView *profile;
} MarvelProductCombinedSettings;
typedef struct MarvelCombinedSettingsOps {
    void *ctx;
    bool (*owns_reached_consumers)(void *,const MarvelProductCombinedSettings *);
} MarvelCombinedSettingsOps;
/* Exact actual metadata trailer and retained source Game/Engine accepted
 * bytes. Verifies both fingerprints and both complete typed map reads. */
bool marvel_stage01_combined_settings_match(const MarvelProductLevelView *,MarvelCookedBytes game,
    MarvelCookedBytes engine,MarvelProductCombinedSettings *);
bool marvel_stage01_combined_settings_materialize(const MarvelProductCombinedSettings *,
    const MarvelCombinedSettingsOps *,LvlSettings *);
#endif
