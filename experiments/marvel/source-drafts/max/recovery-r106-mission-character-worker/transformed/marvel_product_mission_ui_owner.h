#ifndef MARVEL_PRODUCT_MISSION_UI_OWNER_H
#define MARVEL_PRODUCT_MISSION_UI_OWNER_H
#include "marvel_product_mission_map_owner.h"
#include "marvel_product_mission_arcade_ctor.h"
#include "marvel_product_mission_float_owner.h"
typedef enum MarvelMissionUIVisit {MARVEL_MISSION_UI_STAGE_INFO=1,MARVEL_MISSION_UI_BG,MARVEL_MISSION_UI_RESET_TAIL,MARVEL_MISSION_UI_TICK_TAIL,MARVEL_MISSION_UI_RENDER_LINES,MARVEL_MISSION_UI_UNINIT} MarvelMissionUIVisit;
typedef struct MarvelProductMissionUIOwner MarvelProductMissionUIOwner;
struct MarvelProductMissionLateTail;
typedef struct MarvelProductMissionUIOps {
 void*ctx;
 /* Independent actual original occurrence: Reset worker phase, true
    later direction StageInfo/BG, post-base current Context.Tick,
    RenderStep delegate dispatch or post-base Uninit. */
 bool(*owns_actual_visit)(void*,const MarvelProductMissionUIOwner*,MarvelMissionUIVisit,uint64_t,float);
 bool(*set_actual_stage_name_id)(void*,const MarvelNativeMenuControl*,const MarvelStageDataObject*,MarvelCookedBytes);
 bool(*set_actual_location_text)(void*,const MarvelNativeMenuControl*,const MarvelStageDataObject*,const MarvelProductStageDataInit*);
 bool(*set_actual_animation)(void*,const MarvelNativeMenuControl*,const char*);
 bool(*read_actual_animation_color)(void*,const MarvelNativeMenuControl*,uint32_t*);
 bool(*set_actual_animation_alpha)(void*,const MarvelNativeMenuControl*,uint32_t,float);
 bool(*set_actual_active_buttons)(void*,MarvelProductMenuContext*,unsigned);
 /* Existing original read-only map labels only. No Challenge reset,
    completion, reward, allocation, Save write or earning. */
 bool(*read_actual_challenge_title)(void*,const MarvelStage01ProductChallenge*,unsigned,MarvelCookedBytes*);
 bool(*play_actual_challenge_dialog)(void*,const MarvelNativeMenuControl*,MarvelCookedBytes);
 bool(*end_actual_challenge_block)(void*,const MarvelNativeMenuControl*);
 /* Original Rectangle and recursive/nonrecursive Position setters. */
 bool(*read_actual_position)(void*,const MarvelNativeMenuControl*,bool recursive,float[3]);
 bool(*write_actual_position)(void*,const MarvelNativeMenuControl*,bool recursive,const float[3]);
 bool(*read_actual_dimensions)(void*,const MarvelNativeMenuControl*,int32_t[4]);
 bool(*write_actual_dimensions)(void*,const MarvelNativeMenuControl*,const int32_t[4]);
 bool(*read_actual_resolution_x)(void*,float*);
 bool(*set_actual_fsm_state0)(void*,const MarvelProductMissionUIOwner*);
 bool(*set_actual_dash_visible)(void*,const MarvelProductMissionUIOwner*,bool);
 bool(*set_actual_online_presence)(void*,const MarvelProductMissionUIOwner*,unsigned,unsigned,float);
 bool(*owns_actual_reset_receipt)(void*,const MarvelProductMissionUIOwner*);
 bool(*read_actual_renderer)(void*,const MarvelProductMissionUIOwner*,uint64_t*);
 bool(*draw_actual_line)(void*,const MarvelProductMissionUIOwner*,uint64_t,const float[2],const float[2],int32_t,uint32_t,float);
} MarvelProductMissionUIOps;
struct MarvelProductMissionUIOwner {
 const MarvelProductMissionUIOps*ops;
 MarvelProductMissionMapOwner*map;
 MarvelProductMissionArcadeCtorO*arcade;
 MarvelProductMissionFloatOwner*time;
 const MarvelProductMissionMapNode*info_node;
 const MarvelStage01ProductChallenge*challenge;
 uint64_t visit;
 float dt,fade_timer;
 unsigned phase,player_getter;
 bool prepared,reset_tail,gameinfo_getter,snapshot_live,retired,failed;
};
bool marvel_product_mission_ui_prepare(MarvelProductMissionUIOwner*,MarvelProductMissionMapOwner*,MarvelProductMissionArcadeCtorO*,MarvelProductMissionFloatOwner*,const MarvelProductMissionUIOps*);
bool marvel_product_mission_ui_update_info(MarvelProductMissionUIOwner*,const MarvelProductMissionMapOwner*,const MarvelProductMissionMapNode*);
bool marvel_product_mission_ui_set_bg(MarvelProductMissionUIOwner*,const MarvelProductMissionMapOwner*,bool);
/* Later genuine direction callback requires exact same new Mission fixed
 * visit and actual source currentSelection already updated by its owner. */
bool marvel_product_mission_ui_update_info_at(MarvelProductMissionUIOwner*,const MarvelProductMissionMapOwner*,const MarvelProductMissionMapNode*,uint64_t,float);
bool marvel_product_mission_ui_set_bg_at(MarvelProductMissionUIOwner*,const MarvelProductMissionMapOwner*,uint64_t,float);
bool marvel_product_mission_ui_finish_reset(MarvelProductMissionUIOwner*,const MarvelProductMissionMapOwner*);
bool marvel_product_mission_ui_owns_reset(const MarvelProductMissionUIOwner*,const MarvelProductMissionMapOwner*);
bool marvel_product_mission_ui_owns_player_getter(const MarvelProductMissionUIOwner*);
bool marvel_product_mission_ui_owns_gameinfo_getter(const MarvelProductMissionUIOwner*);
bool marvel_product_mission_ui_tick_tail(MarvelProductMissionUIOwner*,uint64_t,float);
bool marvel_product_mission_ui_tick_tail_after_launch(MarvelProductMissionUIOwner*,const struct MarvelProductMissionLateTail*,uint64_t,float);
bool marvel_product_mission_ui_render_lines(MarvelProductMissionUIOwner*,uint64_t);
bool marvel_product_mission_ui_uninit_after_base(MarvelProductMissionUIOwner*);
#endif
