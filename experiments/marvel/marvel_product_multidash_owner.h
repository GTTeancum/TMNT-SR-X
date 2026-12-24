#ifndef MARVEL_PRODUCT_MULTIDASH_OWNER_H
#define MARVEL_PRODUCT_MULTIDASH_OWNER_H
#include "marvel_stage01_native_menu_owner.h"
#include "marvel_product_local_network.h"
typedef struct MarvelProductDashItem {
 uint64_t id,control;
 const char *loc,*choice[2];
 unsigned source_index,value,callback;
 bool notification,option,select_callback;
} MarvelProductDashItem;
typedef struct MarvelProductMultiDashOwnerOps {
 void *ctx;
 bool (*owns_actual_context)(void*,uint64_t,const MarvelNativeMenuTree*);
 bool (*owns_base_menu_init)(void*,uint64_t,const MarvelNativeMenuTree*);
 bool (*setup_button_style)(void*,uint64_t);
 bool (*read_actual_network_settings)(void*,bool *supported,bool *crossplay,bool *lobby_codes,bool *platform_crossplay,char *lobby_start);
 bool (*set_override)(void*,uint64_t,const char*);
 bool (*set_button_status)(void*,uint64_t,unsigned source_case,const char *loc,const char *override);
 bool (*menu_context_reset)(void*,uint64_t,MarvelNativeMenuTree*);
 bool (*read_actual_edit_value)(void*,uint64_t,const char**);
 bool (*set_actual_edit_value)(void*,uint64_t,const char*);
 bool (*read_actual_frame_rect)(void*,uint64_t,int32_t *width);
 bool (*set_actual_position)(void*,uint64_t,float,float,float);
 bool (*set_active_buttons_none)(void*,uint64_t);
 bool (*clear_menu_focus)(void*,uint64_t);
 /* Actual full reached source MenuContext.Tick/Reset now registered
  * with source FSM state0 and real native UI/input; no fake user edge. */
 bool (*read_freeze_context)(void*,bool*);
 bool (*menu_context_tick_closed)(void*,uint64_t,float,bool *still_closed);
 bool (*read_actual_popup_visible)(void*,bool*);
 bool (*owns_original_dlc_focus)(void*,bool*);
 bool (*owns_actual_derived_visit)(void*,uint64_t,float);
} MarvelProductMultiDashOwnerOps;
typedef struct MarvelProductMultiDashOwner {
 const MarvelProductMultiDashOwnerOps *ops;
 MarvelProductLocalNetwork *network;
 MarvelNativeMenuTree *tree;
 uint64_t context,*serial;
 MarvelNativeMenuControl *dash,*fade,*online,*invite_icon,*input,*main,*share,*lobby,*players;
 MarvelProductDashItem items[16];
 const char *report_reason[6],*online_status[4];
 size_t count,report_count,status_count;
 unsigned state,source_state_delegates;
 uint64_t last_visit;
 char lobby_value[6];
 bool prepared,failed,initialized,reset,visible,disabled,disable_game_creation,need_save_settings,popup_was_visible;
} MarvelProductMultiDashOwner;
bool marvel_product_multidash_init(MarvelProductMultiDashOwner*,const MarvelProductMultiDashOwnerOps*,MarvelProductLocalNetwork*,uint64_t,MarvelNativeMenuTree*,uint64_t*);
bool marvel_product_multidash_reset(MarvelProductMultiDashOwner*,float game_height);
bool marvel_product_multidash_owns(const MarvelProductMultiDashOwner*);
bool marvel_product_multidash_disable_game_creation(MarvelProductMultiDashOwner*,bool);
bool marvel_product_multidash_tick_closed(MarvelProductMultiDashOwner*,uint64_t,float);
bool marvel_product_multidash_render_closed(MarvelProductMultiDashOwner*);
#endif
