#ifndef MARVEL_SOURCE_SAVE_PROGRESS_OWNER_H
#define MARVEL_SOURCE_SAVE_PROGRESS_OWNER_H
#include "marvel_stage01_source_save_owner.h"
struct MarvelSourceSaveProgressOwner;
/* Actual source SaveGame.StoryStageProgress and _cosmicCubesUnlocked.
 * StageList is immutable source registry, NOT the progress dictionary.
 * The current authorized native persistence path is independent; these
 * original in-memory mutations never fake an encrypted disk write. */
typedef struct MarvelSourceStageCompletion {
 const MarvelStageDataObject *stage;
 uint64_t identity;
 int32_t completion_count,best_score;
 float best_time;
 MarvelCookedGuid *challenges_completed;
 size_t challenge_count,challenge_capacity;
} MarvelSourceStageCompletion;
typedef struct MarvelSourceSaveProgressOps {
 void *ctx;
 bool (*owns_actual_fresh_dictionary)(void*,const MarvelSourceSaveOwner*);
 bool (*owns_game_settings)(void*,uint64_t,MarvelCookedBytes);
 bool (*owns_actual_stage_visit)(void*,const MarvelSourceSaveOwner*,const MarvelStageDataObject*,uint64_t,MarvelCookedGuid);
 bool (*owns_actual_reward)(void*,const MarvelStageDataObject*,MarvelCookedGuid,MarvelCookedBytes);
 bool (*owns_actual_unlock_visit)(void*,const MarvelSourceSaveOwner*,const MarvelStageDataObject*,uint64_t,MarvelCookedGuid);
 bool (*next_actual_identity)(void*,uint64_t*);
} MarvelSourceSaveProgressOps;
typedef struct MarvelSourceSaveProgressOwner {
 const MarvelSourceSaveProgressOps *ops;
 MarvelSourceSaveOwner *save_owner;
 const MarvelStageDataCatalogOwner *stages;
 uint64_t save_identity,generation;
 MarvelCookedBytes game_source,cube_catalog[64],unlocked_cubes[64];
 size_t cube_count,cubes_unlocked;
 MarvelSourceStageCompletion *dictionary[64];
 size_t dictionary_count;
 SDL_mutex *source_save_lock;
 bool prepared,failed;
} MarvelSourceSaveProgressOwner;
/* Bind only genuine actual fresh source ctor/ResetStory (after actual
 * missing-source Load and same StageList; existing nonempty/protected save
 * is unsupported). Same actual native SaveSystem lock retained. */
bool marvel_source_save_progress_prepare(MarvelSourceSaveProgressOwner*,const MarvelSourceSaveProgressOps*,MarvelSourceSaveOwner*,SDL_mutex*actual_save_lock);
/* Actual source ChallengeInfo.CheckAlreadyCompleted. GetOrCreate may
 * allocate the genuine original empty StageCompletionInfo even if no
 * challenge completed; completed is independent from StageList presence. */
bool marvel_source_save_progress_check(MarvelSourceSaveProgressOwner*,const MarvelStageDataObject*,uint64_t source_visit,MarvelCookedGuid,bool*completed);
/* Called only after original ChallengeInfo.CheckAlreadyCompleted has
 * actually set Completed=true and RemainingCount=0. */
bool marvel_source_save_progress_unlock_checked(MarvelSourceSaveProgressOwner*,const MarvelStageDataObject*,uint64_t source_visit,MarvelCookedGuid,MarvelCookedBytes actual_reward);
const MarvelSourceStageCompletion *marvel_source_save_progress_find(const MarvelSourceSaveProgressOwner*,const MarvelStageDataObject*);
#endif
