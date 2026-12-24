#ifndef MARVEL_STAGE01_HERO_CLASS_LOAD_PREFLIGHT_H
#define MARVEL_STAGE01_HERO_CLASS_LOAD_PREFLIGHT_H
#include "marvel_owned_files.h"
#include "marvel_stage01_hero_class_inputs.h"
#include "marvel_stage01_particle_pool_preflight.h"
typedef struct MarvelHeroClassSourceRecord {
    char key[128],physical[160];
    MarvelHeroClassOwnedFile owned;
    const MarvelRetainedAnimAsset *borrowed;
    const MarvelRetainedAnimOwner *borrowed_owner;
} MarvelHeroClassSourceRecord;
typedef struct {
    uint64_t generation,serial,verified_folder_generation;
    MarvelHeroClassSourceRecord records[32];
    MarvelHeroClassOwnedFile folder[MARVEL_HERO_CLASS_CHARACTER_ROWS];
    size_t count,folder_count;
    MarvelRetainedAnimOwner animations;
    MarvelHeroClassSourceOps source_ops;
    MarvelHeroClassInputs inputs;
    MarvelStage01HeroClassProof proof;
    uint8_t window[4096];
    char path[512];
    uint32_t step;
    volatile uint32_t *guest_progress; /* optional diagnostic milestone words: step, actual typed folder count */
    bool folder_verified,prepared,passed;
} MarvelStage01HeroClassLoadPreflight;
/* Actual XISO folder enumeration, original loose Nova class (not user
 * hero selection), strict typed source assets and independent native
 * source-to-native Animator receipt; genuine detached source Player.Init. */
bool marvel_stage01_hero_class_load_preflight(MarvelStage01HeroClassLoadPreflight *,
    const MarvelStage01SourceAdmission *,MarvelAttackFXRuntime *,MarvelParticleRuntimeOwner *,
    const char *approved_room_anim_manifest_sha);
bool marvel_stage01_hero_class_prepare_inputs(MarvelStage01HeroClassLoadPreflight *,const MarvelStage01SourceAdmission*,MarvelAttackFXRuntime*,MarvelRetainedAnimOwner*);
bool marvel_stage01_class_character_catalog_only(MarvelStage01HeroClassLoadPreflight*,uint64_t);
#endif
