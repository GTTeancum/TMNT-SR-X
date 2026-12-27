#ifndef MARVEL_PRODUCT_MISSION_MAP_OWNER_H
#define MARVEL_PRODUCT_MISSION_MAP_OWNER_H
#include "marvel_product_mission_direction_owner.h"
#include "marvel_product_stage_data_runtime.h"
#include "marvel_source_save_progress_owner.h"
/* Real original MissionSelectItem dictionary and per-item Next/Previous
 * lists, borrowed actual StageData and authored AnimatedObjectControls.
 * No CurrentStageData write, launch, user decision or Save mutation. */
typedef struct MarvelProductMissionMapOwner MarvelProductMissionMapOwner;
typedef struct MarvelProductMissionMapNode {
 uint64_t identity,next_identity,previous_identity;
 const MarvelStageDataObject*stage;
 MarvelNativeMenuControl*control;
 int32_t zone[4];
 struct MarvelProductMissionMapNode*next[16],*previous[16];
 size_t next_count,previous_count;
 bool live,locked,selected,completed;
} MarvelProductMissionMapNode;
typedef struct MarvelProductMissionMapOps {
 void*ctx;
 bool(*owns_actual_owner)(void*,const MarvelProductMissionMapOwner*);
 bool(*owns_actual_story_request)(void*,const MarvelProductMissionMapOwner*);
 bool(*read_actual_frame_rect)(void*,const MarvelNativeMenuControl*,int32_t rect[4]);
 bool(*set_actual_start_anim_id)(void*,const MarvelProductMissionMapNode*,const char*);
 bool(*set_actual_current_anim)(void*,const MarvelProductMissionMapNode*,const char*);
 bool(*read_actual_cheat51)(void*,const MarvelProductMissionMapOwner*,bool*);
 /* Genuine accepted persisted same host source row, independently
    established before worker starts; actual worker scope read-only. */
 bool(*owns_actual_persisted_host_save)(void*,const MarvelProductMissionMapOwner*,const MarvelSourcePlayer*,const MarvelSourceSaveOwner*);
 bool(*write_actual_timer_value)(void*,const MarvelNativeMenuControl*,float);
 bool(*update_actual_stage_info_tail)(void*,const MarvelProductMissionMapOwner*,const MarvelProductMissionMapNode*);
 bool(*set_actual_bg)(void*,const MarvelProductMissionMapOwner*,bool animated);
 bool(*read_actual_map_music_matches)(void*,const MarvelProductMissionMapOwner*,bool*);
 bool(*play_actual_map_music)(void*,const MarvelProductMissionMapOwner*);
 /* Exact #1882 common timer layout, FSM.SetState(0), MultiDash.Visible,
    actual online-presence source no-op on unavailable local backend.
    Must supply real controls and source receipts; no generic success. */
 bool(*finish_actual_story_reset)(void*,const MarvelProductMissionMapOwner*);
 bool(*owns_actual_story_reset_tail)(void*,const MarvelProductMissionMapOwner*);
} MarvelProductMissionMapOps;
struct MarvelProductMissionMapOwner {
 const MarvelProductMissionMapOps*ops;
 MarvelProductMissionInitOwner*init;
 MarvelProductStageDataRuntime*stage;
 MarvelProductMissionMapNode nodes[16],*current;
 MarvelSourceSaveOwner*profile;
 const MarvelSourcePlayer*host;
 const MarvelStageDataObject*cheat_stage,*completion_stage;
 MarvelProductStageIDValue*stage_id_live;
 size_t count,forward_links,reverse_links;
 uint64_t dictionary_identity;
 float right_most_node,timer;
 unsigned phase,gameinfo_getter,player_getter;
 bool prepared,dictionary_constructed,cleared,initialized,reset_complete,failed;
};
bool marvel_product_mission_map_prepare(MarvelProductMissionMapOwner*,MarvelProductMissionInitOwner*,MarvelProductStageDataRuntime*,const MarvelProductMissionMapOps*);
bool marvel_product_mission_map_construct_dictionary(void*,const MarvelProductMissionInitOwner*,const void**);
bool marvel_product_mission_map_owns_dictionary(void*,const MarvelProductMissionInitOwner*,const void*,bool empty_only);
bool marvel_product_mission_map_reset_story(MarvelProductMissionMapOwner*);
bool marvel_product_mission_map_owns_gameinfo_getter(const MarvelProductMissionMapOwner*);
bool marvel_product_mission_map_owns_player_getter(const MarvelProductMissionMapOwner*);
bool marvel_product_mission_map_owns_completed(const MarvelProductMissionMapOwner*);
/* Direct read-only actual dictionary adapters for the original
 * Mission direction/RenderLines owner. Root proves actual source visit. */
bool marvel_product_mission_map_owns_node(void*,const void*,const void*);
bool marvel_product_mission_map_read_list_count(void*,const void*,const void*,MarvelMissionDirectionList,size_t*);
bool marvel_product_mission_map_read_list_node(void*,const void*,const void*,MarvelMissionDirectionList,size_t,const void**);
bool marvel_product_mission_map_read_locked(void*,const void*,bool*);
bool marvel_product_mission_map_read_position(void*,const void*,float xyz[3]);
#endif
