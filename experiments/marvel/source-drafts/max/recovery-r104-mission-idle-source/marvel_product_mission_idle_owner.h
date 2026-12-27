#ifndef MARVEL_PRODUCT_MISSION_IDLE_OWNER_H
#define MARVEL_PRODUCT_MISSION_IDLE_OWNER_H
#include "marvel_product_mission_ui_owner.h"
#include "marvel_product_mission_message_owner.h"
#include "marvel_product_mission_launch.h"
/* Original #1906 source FSM Idle.Tick before #13929 late Accept.
 * R102 map is sole actual MissionSelectItem dictionary. Flow rows
 * below are borrowed adapter projections for existing R63 Launch,
 * never a second selection/dictionary or a source roster. */
typedef enum MarvelMissionIdlePhase {MARVEL_MISSION_IDLE_MODE_ARCADE=1,MARVEL_MISSION_IDLE_MODE_STORY,MARVEL_MISSION_IDLE_HOST,MARVEL_MISSION_IDLE_DISABLE,MARVEL_MISSION_IDLE_DIRECTION,MARVEL_MISSION_IDLE_ANIMATION,MARVEL_MISSION_IDLE_INFO,MARVEL_MISSION_IDLE_BG,MARVEL_MISSION_IDLE_PACKET,MARVEL_MISSION_IDLE_SOUND,MARVEL_MISSION_IDLE_POSITION,MARVEL_MISSION_IDLE_ACCEPT} MarvelMissionIdlePhase;
typedef struct MarvelProductMissionIdleOwner MarvelProductMissionIdleOwner;
typedef struct MarvelProductMissionIdleOps {
 void*ctx;
 bool(*owns_actual_attach)(void*,const MarvelProductMissionIdleOwner*);
 bool(*owns_actual_idle_tick)(void*,const MarvelProductMissionIdleOwner*,uint64_t,float);
 bool(*read_actual_disable_input)(void*,const MarvelProductMissionIdleOwner*,bool*);
 bool(*read_actual_resolution_x)(void*,float*);
 bool(*read_actual_bg_frame_rect)(void*,const MarvelNativeMenuControl*,bool,int32_t[4]);
 bool(*set_actual_position)(void*,const MarvelNativeMenuControl*,const float[3]);
 bool(*play_actual_move_sound)(void*,const MarvelProductMissionIdleOwner*);
 /* Original #13929 real later source action, after actual GameMenu.Tick
    and DisableInput, same earlier-open physical frame; no rescan/query. */
 bool(*owns_actual_late_accept)(void*,const MarvelProductMissionIdleOwner*,const MarvelSourceMenuButtonSample*);
 bool(*dispatch_actual_launch)(void*,const MarvelProductMissionIdleOwner*,const MarvelFrontendMissionItem*,const MarvelSourceMenuButtonSample*);
 const MarvelProductMissionDirectionOps*direction;
} MarvelProductMissionIdleOps;
struct MarvelProductMissionIdleOwner {
 const MarvelProductMissionIdleOps*ops;
 MarvelProductMissionMapOwner*map;
 MarvelProductMissionUIOwner*ui;
 MarvelProductMissionMessageOwner*message;
 MarvelProductMissionLaunch*launch;
 MarvelFrontendFlow*flow;
 const MarvelProductMissionMapNode*previous,*winner;
 MarvelSourceMenuButtonSample accept_sample;
 uint64_t visit,last_tick,last_accept;
 float dt,timer;
 MarvelMissionIdlePhase phase;
 size_t anim_index;
 bool prepared,attached,anim_selecting,failed;
};
bool marvel_product_mission_idle_prepare(MarvelProductMissionIdleOwner*,MarvelProductMissionMapOwner*,MarvelProductMissionUIOwner*,MarvelProductMissionMessageOwner*,MarvelProductMissionLaunch*,MarvelFrontendFlow*,const MarvelProductMissionIdleOps*);
bool marvel_product_mission_idle_attach_flow(MarvelProductMissionIdleOwner*);
bool marvel_product_mission_idle_tick(MarvelProductMissionIdleOwner*,uint64_t,float);
bool marvel_product_mission_idle_owns_gameinfo_getter(const MarvelProductMissionIdleOwner*);
bool marvel_product_mission_idle_owns_phase(const MarvelProductMissionIdleOwner*,MarvelMissionIdlePhase);
bool marvel_product_mission_idle_owns_animation(const MarvelProductMissionIdleOwner*,const MarvelProductMissionMapNode*);
bool marvel_product_mission_idle_owns_launch(const MarvelProductMissionIdleOwner*,const MarvelSourceMenuButtonSample*);
bool marvel_product_mission_idle_read_selected(void*,const MarvelFrontendMissionItem**,bool*);
/* Optional direct source Flow adapters; require R104 flow helper in
 * the actual same source unit. Root may register these exact callbacks. */
bool marvel_product_mission_idle_play_flow_sound(void*,const MarvelProductMissionIdleOwner*);
bool marvel_product_mission_idle_dispatch_flow_launch(void*,const MarvelProductMissionIdleOwner*,const MarvelFrontendMissionItem*,const MarvelSourceMenuButtonSample*);
/* Actual already queried MenuAccept edge only. Accepted means original
 * #1892 returns true in the supported nonprologue Stage01 branch. */
bool marvel_product_mission_idle_accept(MarvelProductMissionIdleOwner*,const MarvelSourceMenuButtonSample*,bool*accepted);
#endif
