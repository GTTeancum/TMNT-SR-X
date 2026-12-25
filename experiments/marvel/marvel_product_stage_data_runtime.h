#ifndef MARVEL_PRODUCT_STAGE_DATA_RUNTIME_H
#define MARVEL_PRODUCT_STAGE_DATA_RUNTIME_H
#include "marvel_stage01_product_global_services.h"
#include "marvel_stage01_product_stage_challenges.h"
#include "marvel_product_postboot_loader.h"
/* Mutable original StageData fields alongside the SAME exact immutable
 * source StageData objects. Original lists are replaced on Init; old list
 * objects are retained after the actual Clear, not dangling borrowed views. */
typedef struct MarvelProductStageIDValue {
 uint64_t identity;
 MarvelCookedBytes id;
 int32_t index; /* Original CollectionIDStringIndexed ctor = -1 */
} MarvelProductStageIDValue;
typedef struct MarvelProductStageIDList {
 uint64_t identity;
 MarvelProductStageIDValue*rows;
 size_t count,allocated; /* old list.Clear count0, storage retained */
} MarvelProductStageIDList;
typedef struct MarvelProductStageDataInit {
 uint64_t visit;
 char*loc_id;
 size_t loc_length;
 int32_t loc_index;
 MarvelProductStageIDList next,prerequisites;
} MarvelProductStageDataInit;
typedef struct MarvelProductStageDataRuntimeRow {
 const MarvelStageDataObject*actual;
 MarvelProductStageDataInit init[2]; /* initial source Load and first real Stage entry */
 uint64_t initial_next_list,initial_prerequisite_list,setup_visit;
 int32_t episode_number;
 unsigned init_visits,setup_visits;
 bool is_debug_only,is_prologue;
} MarvelProductStageDataRuntimeRow;
typedef struct MarvelProductStageDataRuntime {
 MarvelProductGlobalServices*globals;
 MarvelStage01ProductChallengeOwner*children;
 MarvelProductStageDataRuntimeRow rows[16];
 size_t count,debug_checks,initial_inits,initial_setups;
 uint64_t catalog_generation,current_visit;
 const MarvelStageDataObject*current;
 unsigned phase; /* 1=data Init,2=data Setup; synchronous actual source */
 bool prepared,first_complete,failed,initial;
} MarvelProductStageDataRuntime;
/* Actual original StageList Load after source catalog/ChallengeInfo read. */
bool marvel_product_stage_data_runtime_prepare(MarvelProductStageDataRuntime*,MarvelProductGlobalServices*,MarvelStage01ProductChallengeOwner*);
bool marvel_product_stage_data_runtime_load_setup(MarvelProductStageDataRuntime*);
bool marvel_product_stage_data_runtime_owns_loaded(const MarvelProductStageDataRuntime*);
/* Original source Stage target SwitchToContext before ResetReady and before
   any actual loader thread starts. Real selected StageData only. */
bool marvel_product_stage_data_runtime_switch_init(MarvelProductStageDataRuntime*,const MarvelProductPostbootLoader*,const MarvelNYNativeCurrentContext*,MarvelNYNativeContextKind,uint64_t ticket);
/* Independent source child Init/Setup callbacks authenticate exact reached
   same StageData and original order; never arbitrary source enum request. */
bool marvel_product_stage_data_runtime_owns_init(void*,const MarvelStageDataObject*,uint64_t,bool initial_stage_list);
bool marvel_product_stage_data_runtime_owns_setup(void*,const MarvelStageDataObject*,uint64_t);
/* Read actual source runtime fields by exact retained StageData pointer. */
const MarvelProductStageDataRuntimeRow*marvel_product_stage_data_runtime_find(const MarvelProductStageDataRuntime*,const MarvelStageDataObject*);
/* Exact original ChallengeInfo.Init singleton occurrences. Bind these
   occurrence predicates into real process PlayerManager/GameInfo getter
   routers; use read adapters only at reached source Init child. */
bool marvel_product_stage_data_runtime_owns_player_getter(void*);
bool marvel_product_stage_data_runtime_owns_gameinfo_getter(void*);
bool marvel_product_stage_data_runtime_read_local_host_save(void*,const MarvelSourcePlayerManager*,const MarvelSourceSaveGame**);
bool marvel_product_stage_data_runtime_owns_init_host_save(void*,const MarvelSourcePlayerManager*,const MarvelSourceSaveGame*);
bool marvel_product_stage_data_runtime_read_current_stage_data(void*,const MarvelStageDataObject**);
/* Actual StageID.GetStage reached in caller's source UI/StageData read,
   lazy cached original authored Index; no invented fallback. */
bool marvel_product_stage_data_runtime_get_stage(MarvelProductStageDataRuntime*,MarvelProductStageIDValue*,void*,bool(*owns_actual_get)(void*,const MarvelProductStageIDValue*),const MarvelStageDataObject**);
#endif
