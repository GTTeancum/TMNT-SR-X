#ifndef MARVEL_PRODUCT_MISSION_GAMEINFO_BRIDGE_H
#define MARVEL_PRODUCT_MISSION_GAMEINFO_BRIDGE_H
#include "marvel_product_stage_selection_store.h"
#include "marvel_product_mission_launch.h"
/* Exact MissionSelect #1892/#1891/#1894 source getter/store callbacks only.
 * Bind same retained original global GameInfo and R58 StageData setter to
 * a real R63 MissionLaunch. Preparation itself selects nothing. */
typedef struct MarvelProductMissionGameInfoBridge {
 MarvelProductMissionLaunch *launch;
 MarvelProductStageSelectionStore *store;
 uint64_t context,visit;
 unsigned occurrence,seen;
 bool prepared,failed;
} MarvelProductMissionGameInfoBridge;
bool marvel_product_mission_gameinfo_bridge_prepare(MarvelProductMissionGameInfoBridge*,MarvelProductMissionLaunch*,MarvelProductStageSelectionStore*);
/* Root source callbacks pass the same bridge retained by the actual App. */
bool marvel_product_mission_gameinfo_read_mode(void*,MarvelProductMissionOccurrence,unsigned*);
bool marvel_product_mission_gameinfo_store(void*,const MarvelStageDataObject*,uint64_t);
bool marvel_product_mission_gameinfo_read_current(void*,MarvelProductMissionOccurrence,const MarvelStageDataObject**);
/* Independent actual root dispatch for StageStore's caller scope and the
 * separate GameInfo.Singleton getter occurrences (not the setter getter). */
bool marvel_product_mission_gameinfo_owns_source_store(const MarvelProductMissionGameInfoBridge*,MarvelProductStageStoreKind,const MarvelStageDataObject*,uint64_t);
bool marvel_product_mission_gameinfo_owns_getter(const MarvelProductMissionGameInfoBridge*);
#endif
