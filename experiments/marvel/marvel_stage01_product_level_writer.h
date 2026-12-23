#ifndef MARVEL_STAGE01_PRODUCT_LEVEL_WRITER_H
#define MARVEL_STAGE01_PRODUCT_LEVEL_WRITER_H
#include "marvel_stage01_product_level_format.h"
#include "marvel_stage01_common_settings.h"
#include "marvel_stage01_paired_stage_metadata_gate.h"
#include "cooked_stage_list.h"
#include "cooked_attack_list.h"
#include "marvel_stage01_native_camblock_writer.h"
#include "marvel_stage01_native_cinematic_writer.h"
typedef struct MarvelProductLevelSources {
    MarvelCookedBytes engine,game,stages,scene,playfield,priorities,attacks,native_stage;
    const MarvelCookedAttackCatalog *attack_catalog; /* actual complete typed source occurrences */
    size_t stage_ordinal,raw_room_ordinal;
} MarvelProductLevelSources;
/* Source-owned metadata artifact, not a runtime load receipt. All native
 * present tables are actual same transaction emitted source rows. Tables
 * not native are explicitly qualified through actual source catalog/class
 * topology and source asset authority, not fake stock default records. */
typedef struct MarvelProductMetadataBuild {
    const MarvelStage01PairedStageInput *stage;
    const MarvelStage01PlacedWriter *placed;
    const MarvelStage01BasicWriter *basics;
    const MarvelStage01CamBlockWriter *camera;
    const MarvelStage01CinematicWriter *cinematics;
    const MarvelStage01StageAppend *stage_appends;
    size_t stage_append_count;
    const MarvelStage01NativeSections *native_sections;
    const MarvelProductLevelSources *sources;
    const MarvelProductSettingsProjection *settings;
    const MarvelProductSharedSetting *engine_settings;
    size_t engine_setting_count;
} MarvelProductMetadataBuild;
typedef struct MarvelProductMetadataArtifact {
    const void *bytes;size_t extent;
    MarvelProductLevelView view;
} MarvelProductMetadataArtifact;
bool marvel_stage01_write_product_metadata_level(const MarvelProductMetadataBuild *,
    void *,size_t,MarvelProductMetadataArtifact *);
/* Same actual source inputs and same actual emitted metadata/Stage
 * receipt. Reverify exact immutable source fingerprints and table bytes
 * against this source conversion; does not bind actual native context. */
bool marvel_stage01_verify_product_metadata_level(const MarvelProductMetadataBuild *,
    const void *,size_t);
#endif
