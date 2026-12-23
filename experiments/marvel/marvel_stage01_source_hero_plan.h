#ifndef MARVEL_STAGE01_SOURCE_HERO_PLAN_H
#define MARVEL_STAGE01_SOURCE_HERO_PLAN_H
#include "marvel_stage01_source_hero_runtime.h"
#include "marvel_stage01_body_owner.h"
/* Original common source-only class carrier inputs. Legacy TMNT-only
 * geometry/juggle/autoscroll/vehicle values are inactive compatibility
 * fields only while the actual source product owner has diverted native
 * stock frame/combat/class consumers. Do not claim source equivalents. */
bool marvel_stage01_original_initial_class_inputs(const MarvelCommonRuntimeSettings *,
    uint64_t actual_original_class_owner,bool actual_source_player,bool actual_stock_consumers_inaccessible,
    MarvelStage01NativeCharClassInputs *);
typedef struct MarvelStage01SourceHeroPlan {
    MarvelSourceHeroRuntime *runtime;
    MarvelStage01BodyOwner *assets;
    const MarvelStage01BodyOwnerSlot *slot;
    MarvelStage01NativeCharClassInputs inputs;
    MarvelStage01NativeCharClassProof proof;
    MarvelGrabMenuSceneOps menu_scene;
    MarvelStage01HeroInitialPlan initial;
    MarvelStage01NativeBodyPlan body;
    bool configured;
    volatile uint32_t *diagnostic_stage; /* optional observation, no source gate */
} MarvelStage01SourceHeroPlan;
/* Actual canonical loaded BodyOwner slot, not character recommendation or
 * configured default. Plan retained through all actual source pool bodies. */
bool marvel_stage01_source_hero_plan_prepare(MarvelStage01SourceHeroPlan *,MarvelSourceHeroRuntime *,
    MarvelStage01BodyOwner *,uint64_t actual_character_info,uint64_t actual_template_id);
#endif
