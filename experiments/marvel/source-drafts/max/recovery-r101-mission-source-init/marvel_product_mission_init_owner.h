#ifndef MARVEL_PRODUCT_MISSION_INIT_OWNER_H
#define MARVEL_PRODUCT_MISSION_INIT_OWNER_H
#include "marvel_product_postboot_frontend.h"
#include "marvel_product_menu_control_runtime.h"
/* Exact original #1879 ctor prefix, #1881 subtype Init. The original
 * Stage dictionary is still empty here. Reset/StageSetup owns its nodes,
 * links, lock state and currentSelection; this owner never selects one. */
typedef struct MarvelProductMissionInitOwner MarvelProductMissionInitOwner;
typedef struct MarvelProductMissionInitOps {
 void*ctx;
 bool(*owns_actual_owner)(void*,const MarvelProductMissionInitOwner*);
 bool(*construct_actual_empty_node_dictionary)(void*,const MarvelProductMissionInitOwner*,const void**);
 bool(*owns_actual_node_dictionary)(void*,const MarvelProductMissionInitOwner*,const void*,bool empty_only);
 bool(*read_actual_position)(void*,const MarvelNativeMenuControl*,float xyz[3]);
 bool(*read_actual_selection_zone)(void*,const MarvelNativeMenuControl*,int32_t zone[4]);
 /* Original #1661 ArcadeVotePanel ctor is mandatory even in Story. */
 bool(*construct_actual_arcade_panel)(void*,const MarvelProductMissionInitOwner*,unsigned,const MarvelNativeMenuControl*,uint64_t*);
 bool(*owns_actual_arcade_panel)(void*,const MarvelProductMissionInitOwner*,unsigned,const MarvelNativeMenuControl*,uint64_t);
 const MarvelProductMissionRenderStepOps*render_step;
} MarvelProductMissionInitOps;
struct MarvelProductMissionInitOwner {
 const MarvelProductMissionInitOps*ops;
 MarvelProductPostbootFrontend*frontend;
 MarvelProductMenuControlRuntime*controls;
 MarvelNativeMenuControl *story,*arcade,*stages,*cursor,*bg,*bg_fade,*stage_name,*stage_info,*location,*location_icon;
 MarvelNativeMenuControl *arrow_left,*arrow_right,*docked,*active,*player_ids[4],*player_details[4],*player_names[4];
 MarvelNativeMenuControl *timer_shadow,*timer_box,*time_left,*time_left_text,*challenges,*challenge_icons[3],*panel_icons[3],*panel_desc[3],*cube;
 MarvelNativeMenuControl *arcade_base[2],*render_lines;
 uint64_t arcade_panel[2];
 uint32_t path_complete,path_incomplete;
 float transition_start[2],left_most_node,name_to_id_offset_x;
 const void*node_dictionary;
 unsigned player_ids_count,player_details_count,player_names_count,player_selection_count;
 uint8_t player_selection[4];
 bool prepared,ctor_prefix,constructing_dictionary,init_tail_completed,installing,failed;
};
bool marvel_product_mission_init_prepare(MarvelProductMissionInitOwner*,MarvelProductPostbootFrontend*,MarvelProductMenuControlRuntime*,const MarvelProductMissionInitOps*);
bool marvel_product_mission_init_ctor_prefix(MarvelProductMissionInitOwner*,MarvelProductPostbootFrontend*);
bool marvel_product_mission_init_owns_dictionary_ctor(const MarvelProductMissionInitOwner*);
bool marvel_product_mission_init_tail(MarvelProductMissionInitOwner*,MarvelProductPostbootFrontend*);
bool marvel_product_mission_init_owns_render_step_install(const MarvelProductMissionInitOwner*,const MarvelNativeMenuControl*);
bool marvel_product_mission_init_owns_completed(const MarvelProductMissionInitOwner*);
#endif
