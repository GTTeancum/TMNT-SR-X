#ifndef MARVEL_PRODUCT_STAGE_SELECTION_STORE_H
#define MARVEL_PRODUCT_STAGE_SELECTION_STORE_H
#include "marvel_product_stage_data_runtime.h"
#include "marvel_product_source_singletons.h"
#include "marvel_stage01_source_frontend_flow.h"
/* Actual original GameInfo.CurrentStageData setter, local Story route.
 * Separate exact source occurrences, never a guessed stage/hero choice.
 * Main #1856 No-prologue clear; Mission #1891 Launch current item; actual
 * CharacterSelect.Reset #1638 same selected StageData after modifiers.
 */
typedef enum MarvelProductStageStoreKind {
 MARVEL_STAGE_STORE_MAIN_NO_PROLOGUE,
 MARVEL_STAGE_STORE_MISSION_LAUNCH,
 MARVEL_STAGE_STORE_CHARACTER_RESET,
 MARVEL_STAGE_STORE_COUNT
} MarvelProductStageStoreKind;
typedef struct MarvelProductStageSelectionStoreOps {
 void*ctx;
 /* Independent real source subtype accepted occurrence: actual Popup
    choice, MissionLaunch store scope, or current source Character Reset
    after UpdateModifiers. May not infer from matching stage string. */
 bool(*owns_actual_source_store)(void*,MarvelProductStageStoreKind,const MarvelStageDataObject*,uint64_t);
} MarvelProductStageSelectionStoreOps;
typedef struct MarvelProductStageSelectionStore {
 const MarvelProductStageSelectionStoreOps*source;
 MarvelProductGlobalServices*globals;
 MarvelProductSourceSingletons*singletons;
 MarvelProductStageDataRuntime*runtime;
 MarvelNYNativeContextOwner*contexts;
 MarvelFrontendFlow*flow;
 const MarvelStageDataObject*previous,*target;
 uint64_t context,visit,last_context[MARVEL_STAGE_STORE_COUNT],last_visit[MARVEL_STAGE_STORE_COUNT];
 unsigned kind,phase,previous_uninits,stores;
 bool prepared,failed,previous_done;
} MarvelProductStageSelectionStore;
/* Allocate no source object, select no source stage. Same actual root. */
bool marvel_product_stage_selection_store_prepare(MarvelProductStageSelectionStore*,const MarvelProductStageSelectionStoreOps*,MarvelProductGlobalServices*,MarvelProductSourceSingletons*,MarvelProductStageDataRuntime*,MarvelNYNativeContextOwner*,MarvelFrontendFlow*);
/* Only actual source caller at exact original setter occurrence. */
bool marvel_product_stage_selection_store_write(MarvelProductStageSelectionStore*,MarvelProductStageStoreKind,const MarvelStageDataObject*,uint64_t);
/* Actual root dispatch source GameInfo getter & GlobalData store guards. */
bool marvel_product_stage_selection_store_owns_gameinfo_getter(const MarvelProductStageSelectionStore*);
bool marvel_product_stage_selection_store_owns_write(const MarvelProductStageSelectionStore*,const MarvelStageDataObject*);
#endif
