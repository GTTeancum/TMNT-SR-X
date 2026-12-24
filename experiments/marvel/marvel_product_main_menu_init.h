#ifndef MARVEL_PRODUCT_MAIN_MENU_INIT_H
#define MARVEL_PRODUCT_MAIN_MENU_INIT_H
#include "marvel_stage01_native_menu_owner.h"
enum {MARVEL_MAIN_DYNAMIC_ITEMS=30,MARVEL_MAIN_OPTIONS_MAX=17,MARVEL_MAIN_OPTIONS_VALUES=32};
typedef enum MarvelProductSelectionKind {MARVEL_MAIN_TEXT_ITEM,MARVEL_MAIN_NOTIFICATION_ITEM,MARVEL_MAIN_OPTION_ITEM} MarvelProductSelectionKind;
typedef struct MarvelProductMenuOptionValue {const char *loc;char raw[32];} MarvelProductMenuOptionValue;
typedef struct MarvelProductMainMenuItem {
 uint64_t id,control;
 const char *loc;
 MarvelProductSelectionKind type;
 unsigned source_index,value_count,value,callback;
 MarvelProductMenuOptionValue choices[MARVEL_MAIN_OPTIONS_VALUES];
 bool enabled,hidden,values_wrap,select_callback;
 unsigned width;uint64_t tag; /* original WindowMode tag points to resolution */
} MarvelProductMainMenuItem;
typedef struct MarvelProductMainMenuStyle {
 const char *font;
 uint32_t selected,unselected,disabled,outline;
 float shadow_x,shadow_y;
 unsigned source_case;
} MarvelProductMainMenuStyle;
typedef struct MarvelProductMainMenuSettings {
 unsigned language,language_count,filter,display_mode,display_width,display_height;
 float game_width,game_height,game_scale,volume[4];
 bool subtitles,vibration,shaking,damage_numbers,vsync;
} MarvelProductMainMenuSettings;
typedef struct MarvelProductMainMenuInitOps {
 void *ctx;
 bool (*owns_actual_context)(void*,uint64_t,const MarvelNativeMenuTree*);
 /* Original MenuContext.Init completed actual GameMenu.Init, ButtonDisplay
  * style/action loc IDs, controller reset, FSM/AddStates and shader setup. */
 bool (*owns_menu_context_init)(void*,uint64_t,const MarvelNativeMenuTree*);
 bool (*disable_game_creation)(void*,uint64_t,bool);
 bool (*load_arrow_texture)(void*,uint64_t,const char*,uint64_t*);
 bool (*owns_arrow_texture)(void*,uint64_t,const char*,uint64_t);
 bool (*read_actual_option_state)(void*,MarvelProductMainMenuSettings*);
 bool (*read_actual_language_name)(void*,size_t,const char**);
 bool (*owns_actual_selection_style)(void*,const MarvelProductMainMenuStyle*);
 bool (*owns_button_display_style)(void*,uint64_t,const char*,uint32_t,uint32_t,uint32_t,float,float,unsigned);
 /* Actual source MenuContext.Reset executes native menu reset and source
  * ButtonDisplay.RefreshLayout, clears DisableInput. */
 bool (*menu_context_reset)(void*,uint64_t,MarvelNativeMenuTree*);
 bool (*read_main_save_state)(void*,unsigned*);
 bool (*read_actual_version_text)(void*,const char**);
 bool (*set_version_text)(void*,uint64_t,const char*);
 bool (*set_fade_color)(void*,uint64_t,uint32_t);
 bool (*set_press_colors)(void*,uint64_t,float,float);
} MarvelProductMainMenuInitOps;
typedef struct MarvelProductMainMenuInit {
 const MarvelProductMainMenuInitOps *ops;
 MarvelNativeMenuTree *tree;
 uint64_t context,*serial;
 MarvelProductMainMenuItem items[MARVEL_MAIN_DYNAMIC_ITEMS];
 MarvelProductMainMenuStyle style;
 MarvelProductMainMenuSettings settings;
 MarvelNativeMenuControl *title,*press,*main_group,*main_selection,*story_selection,*extras_selection,*options_selection,*fade,*version,*right_panel;
 uint64_t arrow[2];
 size_t count,main_count,story_count,extras_count,options_count;
 float title_timer;
 bool prepared,failed,initialized,reset,title_entered,delay_tick;
} MarvelProductMainMenuInit;
bool marvel_product_main_menu_init(MarvelProductMainMenuInit*,const MarvelProductMainMenuInitOps*,uint64_t,MarvelNativeMenuTree*,uint64_t*);
bool marvel_product_main_menu_reset_title(MarvelProductMainMenuInit*);
bool marvel_product_main_menu_title_visual_tick(MarvelProductMainMenuInit*,float,bool*allow_input);
bool marvel_product_main_menu_title_press_visual(MarvelProductMainMenuInit*);
bool marvel_product_main_menu_init_owns(const MarvelProductMainMenuInit*);
#endif
