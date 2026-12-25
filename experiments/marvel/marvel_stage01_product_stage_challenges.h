#ifndef MARVEL_STAGE01_PRODUCT_STAGE_CHALLENGES_H
#define MARVEL_STAGE01_PRODUCT_STAGE_CHALLENGES_H
#include "marvel_stage01_product_stage_context.h"
#include "marvel_stage01_product_global_services.h"
/* Retained actual original StageData.Challenges children, constructed at
 * the real global StageList source Load, then mutable current source
 * GameInfo.OnBeforeResetStage challenge reset/check. No gameplay
 * completion may be invented from a native actor/attack fixture. */
typedef struct MarvelStage01ProductChallenge {
 const MarvelStageDataObject*stage;
 MarvelCookedStageChallenge source;
 MarvelCookedGuid constructor_guid; /* actual Guid.NewGuid before authored id replaces it */
 uint64_t allocation;
 size_t ordinal,tracked_count;
 int32_t count,remaining,last_damage,last_special;
 unsigned reset_visits,save_check_visits;
 bool completed,failed,went_desired_path;
} MarvelStage01ProductChallenge;
typedef struct MarvelStage01ProductChallengeOps {
 void*ctx;
 /* Actual original ChallengeInfo ctor source native Guid.NewGuid. */
 bool(*new_actual_constructor_guid)(void*,size_t stage,size_t challenge,MarvelCookedGuid*);
 /* Exact current GameInfo.OnBeforeResetStage after base StartLevel
    source traversal/actual EnemiesDefeated and LevelCompletionInfo reset. */
 bool(*owns_actual_reset_stage)(void*,const MarvelStage01ProductStageContextOwner*);
 /* Actual source PlayerManager.LocalHostPlayer?.Save as SaveGame,
    not fabricated from first row or a default source player slot. */
 bool(*read_actual_local_host_save)(void*,const MarvelSourcePlayerManager*,const MarvelSourceSaveGame**);
 bool(*owns_actual_host_save)(void*,const MarvelSourcePlayerManager*,const MarvelSourceSaveGame*);
 /* Executes original SaveGame.GetOrCreateStageCompletionInfo(Name)
    then its actual ChallengesCompleted.Contains(authored GUID). */
 bool(*check_actual_save_completion)(void*,const MarvelSourceSaveGame*,const MarvelStageDataObject*,MarvelCookedGuid,bool*);
 /* Reached source ChallengeInfo.UnlockCosmicCube only on actual prior
    save completion; no new completion flag or save write is synthesized. */
 bool(*unlock_actual_cube_reward)(void*,const MarvelSourceSaveGame*,MarvelCookedBytes);
} MarvelStage01ProductChallengeOps;
typedef struct MarvelStage01ProductChallengeOwner {
 const MarvelStage01ProductChallengeOps *source;
 MarvelProductGlobalServices *globals;
 const MarvelStageDataCatalogOwner*catalog;
 MarvelStage01ProductChallenge*rows;
 size_t count,capacity;
 uint64_t generation,stage_generation;
 unsigned stage_load_visits,reset_stage_visits;
 bool prepared,captured,failed;
} MarvelStage01ProductChallengeOwner;
bool marvel_stage01_product_challenges_prepare(MarvelStage01ProductChallengeOwner*,MarvelProductGlobalServices*,const MarvelStage01ProductChallengeOps*);
bool marvel_stage01_product_challenges_capture(MarvelStage01ProductChallengeOwner*);
bool marvel_stage01_product_challenges_owns(const MarvelStage01ProductChallengeOwner*);
bool marvel_stage01_product_challenges_reset_stage(MarvelStage01ProductChallengeOwner*,const MarvelStage01ProductStageContextOwner*);
#endif
