#ifndef MARVEL_PRODUCT_MISSION_LAUNCH_H
#define MARVEL_PRODUCT_MISSION_LAUNCH_H
#include "marvel_product_postboot_frontend.h"
#include "marvel_product_stage_data_runtime.h"
/* Original #1892 Accept / #1891 Launch / #1894 StartStage. Same accepted
 * physical source action, actual selected MissionSelect item and actual
 * current source GameInfo, no inferred Stage or hero roster. */
typedef enum MarvelProductMissionOccurrence {
 MARVEL_MISSION_ACCEPT_MODE=1,MARVEL_MISSION_ACCEPT_FSM,MARVEL_MISSION_ACCEPT_SELECTION,
 MARVEL_MISSION_ACCEPT_HOST,MARVEL_MISSION_ACCEPT_SOUND,MARVEL_MISSION_LAUNCH_MODE,
 MARVEL_MISSION_LAUNCH_STAGE_STORE,MARVEL_MISSION_START_MODE,MARVEL_MISSION_START_CURRENT_STAGE,
 MARVEL_MISSION_START_SWITCH,MARVEL_MISSION_PACKET_CONTAINER,MARVEL_MISSION_PACKET_MODE,
 MARVEL_MISSION_PACKET_WRITE
} MarvelProductMissionOccurrence;
typedef struct MarvelProductMissionLaunch MarvelProductMissionLaunch;
typedef struct MarvelProductMissionLaunchOps {
 void *ctx;
 bool (*owns_actual_fixed_accept)(void*,const MarvelProductMissionLaunch*,const MarvelSourceMenuButtonSample*);
 /* Each GameInfo getter runs at its actual IL occurrence on same singleton. */
 bool (*read_actual_game_mode)(void*,MarvelProductMissionOccurrence,unsigned*);
 bool (*read_actual_fsm_state)(void*,unsigned*);
 bool (*read_actual_selected_item)(void*,const MarvelFrontendMissionItem**,bool *locked);
 bool (*read_actual_is_host)(void*,bool*);
 bool (*store_actual_current_stage)(void*,const MarvelStageDataObject*,uint64_t);
 bool (*read_actual_current_stage)(void*,MarvelProductMissionOccurrence,const MarvelStageDataObject**);
 /* Original CreateContextMessage(1) after StartStage returns, then Write
    actual selected ID via packet14 reliable=true/recipient=null. */
 bool (*create_actual_context_message)(void*,uint64_t source_context,unsigned, uint64_t*);
 bool (*write_actual_context_message)(void*,uint64_t container,MarvelCookedBytes stage_id);
 bool (*send_actual_packet14)(void*,uint64_t container,uint64_t source_visit);
} MarvelProductMissionLaunchOps;
struct MarvelProductMissionLaunch {
 MarvelProductPostbootFrontend *frontend;
 MarvelFrontendFlow *flow;
 MarvelProductStageDataRuntime *stage_data;
 const MarvelProductMissionLaunchOps *ops;
 const MarvelFrontendMissionItem *selected;
 const MarvelStageDataObject *stage;
 MarvelSourceMenuButtonSample sample;
 MarvelCookedBytes requested_path;
 uint64_t context,visit,ticket,container;
 MarvelProductMissionOccurrence occurrence;
 bool prepared,in_accept,requested,complete,failed;
};
/* Bind the original flow's optional exact MissionAccept hook, before handoff. */
bool marvel_product_mission_launch_prepare(MarvelProductMissionLaunch*,MarvelProductPostbootFrontend*,MarvelFrontendFlow*,MarvelProductStageDataRuntime*,const MarvelProductMissionLaunchOps*);
bool marvel_product_mission_launch_owns_gameinfo_getter(const MarvelProductMissionLaunch*,MarvelProductMissionOccurrence);
bool marvel_product_mission_launch_owns_stage_store(const MarvelProductMissionLaunch*,const MarvelStageDataObject*,uint64_t);
bool marvel_product_mission_launch_owns_occurrence(const MarvelProductMissionLaunch*,MarvelProductMissionOccurrence);
bool marvel_product_mission_launch_owns_switch(void*,const MarvelNYNativeCurrentContext*,const MarvelNYNativeFrontendSwitch*,uint64_t);
bool marvel_product_mission_launch_read_request_path(void*,MarvelNYNativeContextKind,uint64_t,uint64_t,MarvelCookedBytes*);
#endif
