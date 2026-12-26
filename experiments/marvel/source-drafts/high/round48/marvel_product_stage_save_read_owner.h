#ifndef MARVEL_PRODUCT_STAGE_SAVE_READ_OWNER_H
#define MARVEL_PRODUCT_STAGE_SAVE_READ_OWNER_H
#include "marvel_product_stage_data_runtime.h"
#include "marvel_product_late_save_worker.h"
#include "marvel_product_main_boot_owner.h"
#include "marvel_source_save_progress_owner.h"
/* Mandatory original ChallengeInfo.Init noncreating existing progress read.
 * One stable native sidecar for each of the four real SaveGame objects,
 * joined at genuine completed Main before Story selection, never a new
 * source SaveGame or arbitrary default dictionary. Actual Stage reset,
 * GetOrCreate, rewards, progression and achievement paths are not admitted.
 */
typedef struct MarvelProductStageSaveReadOwner {
 MarvelProductGlobalServices *globals;
 MarvelProductInitialSaveOwner *system;
 MarvelProductPlayerSaveRegistry *saves;
 MarvelProductLateSaveWorker *late;
 MarvelProductStageDataRuntime *stage;
 MarvelStage01NativeBootRuntime *boot;
 MarvelProductMainBootOwner *main;
 MarvelSourceSaveProgressOwner progress[4];
 MarvelSourceSaveProgressOps ops;
 unsigned bound,preparing;
 uint64_t main_context,main_ticket,generation;
 bool preparing_now,prepared,failed;
} MarvelProductStageSaveReadOwner;
/* Called at genuine loaded/faded current Main, after actual four-save
 * Load worker join and before global_prepare_story/selection. */
bool marvel_product_stage_save_read_prepare(MarvelProductStageSaveReadOwner*,MarvelProductGlobalServices*,MarvelProductInitialSaveOwner*,MarvelProductPlayerSaveRegistry*,MarvelProductLateSaveWorker*,MarvelProductStageDataRuntime*,MarvelStage01NativeBootRuntime*,MarvelProductMainBootOwner*);
/* Direct actual ChallengeOps.check_existing_save_completion adapter.
 * Requires current authentic selected StageData.Init child source visit
 * and actual same host save. Never reports absent for unavailable owner. */
bool marvel_product_stage_save_read_existing(void*,const MarvelSourceSaveGame*,const MarvelStageDataObject*,uint64_t,MarvelCookedGuid,bool*);
#endif
