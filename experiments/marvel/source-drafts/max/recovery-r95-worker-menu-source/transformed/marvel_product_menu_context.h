#ifndef MARVEL_PRODUCT_MENU_CONTEXT_H
#define MARVEL_PRODUCT_MENU_CONTEXT_H
#include "marvel_stage01_product_global_services.h"
#include "marvel_stage01_native_menu_owner.h"
typedef enum MarvelProductMenuContextKind {MARVEL_PRODUCT_MENU_POPUP,MARVEL_PRODUCT_MENU_DLC,MARVEL_PRODUCT_MENU_MULTIDASH,MARVEL_PRODUCT_MENU_MAIN} MarvelProductMenuContextKind;
typedef struct MarvelProductButtonDisplay {
 uint64_t controller;
 float origin[2],start[2],size[2];
 const char *loc[28],*font;
 uint32_t text,outline,gradient,shadow;
 float shadow_offset[2],held_button_timer[28];
 unsigned active,text_case;
 bool layout_dirty;
} MarvelProductButtonDisplay;
typedef struct MarvelProductMenuControlState {
 const MarvelNativeMenuControl *control;
 bool active,visible,has_focus,initialized;
 float render_offset[2];
 bool disable_flash,forced_color;
 unsigned resets;
} MarvelProductMenuControlState;
struct MarvelProductMenuContext;
typedef struct MarvelProductMenuContextOps {
 void *ctx;
 bool (*owns_actual_context)(void*,const struct MarvelProductMenuContext*);
 bool (*owns_actual_constructor)(void*,const struct MarvelProductMenuContext*);
 bool (*owns_actual_init)(void*,const struct MarvelProductMenuContext*);
 bool (*read_actual_noneditor_no_scene)(void*,bool*);
 bool (*shared_menu_native)(void*,uint64_t,uint64_t*);
 bool (*owns_shared_menu_native)(void*,uint64_t);
 bool (*context_base_init)(void*,const struct MarvelProductMenuContext*);
 bool (*context_base_reset)(void*,const struct MarvelProductMenuContext*);
 bool (*read_button_renderer_controller)(void*,uint64_t*);
 bool (*source_set_player_active_menu)(void*,const MarvelSourcePlayer*);
 bool (*source_button_layout)(void*,struct MarvelProductMenuContext*);
 bool (*source_register_state)(void*,struct MarvelProductMenuContext*,unsigned,const char*,uint64_t*);
 bool (*source_owns_state)(void*,const struct MarvelProductMenuContext*,unsigned,const char*,uint64_t);
 /* Actual source virtual subtype Reset after children, actual resources. */
 bool (*reset_control_subtype)(void*,struct MarvelProductMenuContext*,MarvelNativeMenuControl*);
 bool (*source_tick_actual_state)(void*,struct MarvelProductMenuContext*,float);
 bool (*source_tick_actual_menu)(void*,struct MarvelProductMenuContext*,float);
 bool (*source_regain_focus_reset_menu_actions)(void*,struct MarvelProductMenuContext*);
 /* Actual synchronous original Message0 occurrence. Only ButtonControl
  * and DialogControl override source OnLanguageChanged. */
 bool (*owns_actual_language_notice)(void*,const struct MarvelProductMenuContext*);
 bool (*source_language_control)(void*,struct MarvelProductMenuContext*,MarvelNativeMenuControl*,bool dialog);
 bool (*source_owns_logical_keyboard_idle)(void*,uint64_t);
} MarvelProductMenuContextOps;
enum {MARVEL_MENU_RESET_GET_COUNT=1,MARVEL_MENU_RESET_GET_CONTROLLER=2,
 MARVEL_MENU_RESET_GET_ENUM=3,MARVEL_MENU_RESET_SET_ACTIVE=4};
typedef struct MarvelProductMenuContext {
 const MarvelProductMenuContextOps *ops;
 MarvelProductGlobalServices *globals;
 MarvelNativeMenuTree *tree;
 const MarvelNativeMenuArtOps *art;
 MarvelProductMenuContextKind kind;
 uint64_t context,shared_receipt,controller,game_menu_controller,focus;
 MarvelProductButtonDisplay button;
 MarvelProductMenuControlState controls[MARVEL_NATIVE_MENU_NODES];
 uint64_t states[13];
 unsigned state_count,state,reset_visits,language_notices,language_controls;
 bool prepared,failed,prefix,initialized,disable_input,regained_focus,constructor_live,visible;
 bool reset_controller_live; /* actual source ResetController getter visits */
 bool fsm_has_changed; /* actual source FSM.HasChanged backing field */
    unsigned reset_controller_phase,reset_controller_getters;
    const MarvelSourcePlayer *reset_controller_player;
} MarvelProductMenuContext;
bool marvel_product_menu_context_construct(MarvelProductMenuContext*,const MarvelProductMenuContextOps*,MarvelProductGlobalServices*,MarvelProductMenuContextKind,uint64_t,MarvelNativeMenuTree*,const MarvelNativeMenuArtOps*);
bool marvel_product_menu_context_init_prefix(MarvelProductMenuContext*);
bool marvel_product_menu_context_init_finish(MarvelProductMenuContext*);
bool marvel_product_menu_context_attach_dlc_menu(MarvelProductMenuContext*,MarvelNativeMenuTree*,const MarvelNativeMenuArtOps*);
bool marvel_product_menu_context_reset_controls(MarvelProductMenuContext*);
bool marvel_product_menu_context_reset(MarvelProductMenuContext*);
bool marvel_product_menu_context_tick_no_controller(MarvelProductMenuContext*,float);
bool marvel_product_menu_context_regain_focus(MarvelProductMenuContext*);
bool marvel_product_menu_context_owns(const MarvelProductMenuContext*,bool reset);
bool marvel_product_menu_context_language_changed(MarvelProductMenuContext*);
bool marvel_product_menu_context_set_visible(MarvelProductMenuContext*,MarvelNativeMenuControl*,bool);
bool marvel_product_menu_context_reset_controller_actual(MarvelProductMenuContext*);
bool marvel_product_menu_context_set_button_controller(MarvelProductMenuContext*,uint64_t);
bool marvel_product_menu_context_refresh_button_layout(MarvelProductMenuContext*);
bool marvel_product_menu_context_render_empty_buttons(MarvelProductMenuContext*);
bool marvel_product_menu_context_set_controller(MarvelProductMenuContext*,uint64_t);
bool marvel_product_menu_context_set_focus(MarvelProductMenuContext*,uint64_t);
#endif
