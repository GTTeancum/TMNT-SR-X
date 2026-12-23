#ifndef MARVEL_STAGE01_NATIVE_LEVEL_METADATA_PREFLIGHT_H
#define MARVEL_STAGE01_NATIVE_LEVEL_METADATA_PREFLIGHT_H
#include "marvel_stage01_native_stage_preflight.h"
#include "marvel_stage01_attack_preflight.h"
#include "marvel_stage01_product_level_format.h"
#ifdef MARVEL_VISUAL_PACKAGE_GATE_BUILD
#include "marvel_stage01_visual_package_preflight.h"
#endif
#ifdef MARVEL_DIRECT_PARTICLE_GATE_BUILD
#include "marvel_stage01_direct_particle_preflight.h"
#endif
#ifdef MARVEL_PLAIN_CLASS_GATE_BUILD
#include "marvel_stage01_plain_class_preflight.h"
#endif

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
#ifdef MARVEL_VISUAL_PACKAGE_GATE_BUILD
    MarvelStage01VisualPackagePreflight *visual;
    uint64_t *visual_serial;
    const char *approved_visual_sha,*approved_art_sha;
#endif
#ifdef MARVEL_DIRECT_PARTICLE_GATE_BUILD
    MarvelStage01DirectParticlePreflight *direct_particle;
    MarvelStage01ParticlePoolPreflight *particle_pool;
    uint64_t *particle_serial;
#endif
#ifdef MARVEL_PLAIN_CLASS_GATE_BUILD
    MarvelStage01PlainClassPreflight *plain_classes;
    const MarvelOriginalAudioCatalog *actual_audio_catalog;
#endif
} MarvelStage01LevelMetadataPreflight;

/* Actual native product TLVL file read, distinct-version profile parse,
 * independent same-source stamp/settings/actor/AttackList request joins.
 * Metadata is explicitly not a native Level/Scene/actor mount. */
bool marvel_stage01_native_level_metadata_preflight(MarvelStage01LevelMetadataPreflight *);
#endif
