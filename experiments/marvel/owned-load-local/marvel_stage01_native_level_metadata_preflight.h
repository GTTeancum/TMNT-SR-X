#ifndef MARVEL_STAGE01_NATIVE_LEVEL_METADATA_PREFLIGHT_H
#define MARVEL_STAGE01_NATIVE_LEVEL_METADATA_PREFLIGHT_H
#include "marvel_stage01_native_stage_preflight.h"
#include "marvel_stage01_attack_preflight.h"
#include "marvel_stage01_product_level_format.h"

typedef struct {
    const MarvelStage01SourceAdmission *source;
    const MarvelStage01TypedCatalog *catalog;
    const MarvelStage01NativeStagePreflight *stage;
    const MarvelNativeAttackOwner *attacks;
    MarvelCookedBytes priorities,attack_source;
    uint32_t step,bytes,version,sections,matched_stamps,matched_joins,matched_settings,matched_pool_requests;
    uint32_t native_tables,source_owner_tables,no_local_tables;
    uint8_t level_sha256[32];
    bool metadata_only,accepted;
} MarvelStage01LevelMetadataPreflight;

/* Actual native product TLVL file read, distinct-version profile parse,
 * independent same-source stamp/settings/actor/AttackList request joins.
 * Metadata is explicitly not a native Level/Scene/actor mount. */
bool marvel_stage01_native_level_metadata_preflight(MarvelStage01LevelMetadataPreflight *);
#endif
