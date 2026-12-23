#ifndef MARVEL_STAGE01_PRODUCT_SETTINGS_JOIN_H
#define MARVEL_STAGE01_PRODUCT_SETTINGS_JOIN_H
#include "marvel_stage_data_catalog_owner.h"
#include "marvel_stage01_common_settings.h"
#include "viewers.h"

typedef struct MarvelStage01ProductSettingsOps {
    void *ctx;
    /* Actual retained original global authority's generation, no
     * allocation/name hash or metadata-only surrogate. */
    bool (*owns_global_source)(void *,MarvelCookedBytes engine,MarvelCookedBytes game,uint64_t generation);
    /* Actual complete runtime profile/pair owner verifies the exact
     * admitted native Level allocation, not metadata-only artifact. */
    bool (*read_admitted_runtime_profile)(void *,const void *,size_t,MarvelProductLevelView *);
    /* Immutable metadata accepted only through actual external runtime
     * disposition/class/provider authority, not the metadata flag. */
    bool (*owns_runtime_dispositions)(void *,const MarvelProductLevelView *);
    /* Source-equivalent shared native consumer coverage for this real
     * product session. Unsupported fields stay with actual original
     * typed owners, not stock fallback/poison consumption. */
    bool (*owns_reached_consumers)(void *,const MarvelProductCombinedSettings *);
} MarvelStage01ProductSettingsOps;
typedef struct MarvelStage01ProductSettingsOwner {
    const MarvelStageDataCatalogOwner *catalog;
    const MarvelStage01ProductSettingsOps *ops;
    const void *level;
    size_t extent;
    uint64_t generation;
    MarvelProductLevelView profile;
    MarvelProductCombinedSettings combined;
    LvlSettings projection;
    bool admitted;
} MarvelStage01ProductSettingsOwner;

/* Use inside actual GameRunProductSessionOps.read_original_common_settings.
 * Only emits native common settings when actual entered original context,
 * actual global source owner, qualified full runtime profile and genuine
 * consumer coverage are simultaneously retained. Immutable metadata alone never
 * materializes runtime common settings. */
bool marvel_stage01_product_settings_attach(MarvelStage01ProductSettingsOwner *,
    const MarvelStageDataCatalogOwner *,const MarvelStage01ProductSettingsOps *,
    const GameRunProductLaunchView *,const void *admitted_level,size_t extent,const LvlSettings **);
bool marvel_stage01_product_settings_still_owned(const MarvelStage01ProductSettingsOwner *,
    const GameRunProductLaunchView *);
void marvel_stage01_product_settings_retire(MarvelStage01ProductSettingsOwner *);
#endif
