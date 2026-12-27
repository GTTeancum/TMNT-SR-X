#ifndef MARVEL_PRODUCT_CHARACTER_PANEL_SOURCE_H
#define MARVEL_PRODUCT_CHARACTER_PANEL_SOURCE_H
#include "marvel_product_character_container_owner.h"
typedef struct MarvelProductCharacterPanelSources MarvelProductCharacterPanelSources;
typedef struct MarvelProductCharacterPanelSource MarvelProductCharacterPanelSource;
typedef enum MarvelCharacterPanelOccurrence {
 MARVEL_CHARACTER_PANEL_EDITOR_CTOR=1,MARVEL_CHARACTER_PANEL_LOOKUP,MARVEL_CHARACTER_PANEL_VISIBLE,
 MARVEL_CHARACTER_PANEL_BUTTON_RETURN,MARVEL_CHARACTER_PANEL_CAPSULE_READ,MARVEL_CHARACTER_PANEL_CAPSULE_SET,
 MARVEL_CHARACTER_PANEL_DOT,MARVEL_CHARACTER_PANEL_FIRST_CHILD,MARVEL_CHARACTER_PANEL_CLEAR,
 MARVEL_CHARACTER_PANEL_CHARACTERS,MARVEL_CHARACTER_PANEL_ICON_MAIN_NEW,MARVEL_CHARACTER_PANEL_ICON_SECONDARY_NEW,
 MARVEL_CHARACTER_PANEL_ICON_DISPLAY_NEW,MARVEL_CHARACTER_PANEL_ICON_NAME,MARVEL_CHARACTER_PANEL_ICON_POSITION,
 MARVEL_CHARACTER_PANEL_HUD_PATH,MARVEL_CHARACTER_PANEL_HUD_START,MARVEL_CHARACTER_PANEL_DISPLAY_PATH,
 MARVEL_CHARACTER_PANEL_DISPLAY_PLAY,MARVEL_CHARACTER_PANEL_ICON_APPEND,MARVEL_CHARACTER_PANEL_KEEP_SAFE,
 MARVEL_CHARACTER_PANEL_INITIAL_COUNT,MARVEL_CHARACTER_PANEL_INITIAL_SELECTION,MARVEL_CHARACTER_PANEL_SELECTION_READ,MARVEL_CHARACTER_PANEL_SELECTED_CHARACTER,
 MARVEL_CHARACTER_PANEL_INFO_CHARACTER,MARVEL_CHARACTER_PANEL_PALETTES,MARVEL_CHARACTER_PANEL_PALETTE_INDEX,
 MARVEL_CHARACTER_PANEL_NAME_TEXT,MARVEL_CHARACTER_PANEL_ICON_COUNT,MARVEL_CHARACTER_PANEL_ICON_VISIBLE,MARVEL_CHARACTER_PANEL_ICON_VISIBLE_READ,
 MARVEL_CHARACTER_PANEL_ICON_PALETTE,MARVEL_CHARACTER_PANEL_LOCK_CHARACTER,MARVEL_CHARACTER_PANEL_LOCK_CHEAT,
 MARVEL_CHARACTER_PANEL_DELEGATE,MARVEL_CHARACTER_PANEL_FSM_STATE,MARVEL_CHARACTER_PANEL_EDITOR_INIT,
 MARVEL_CHARACTER_PANEL_FLASH_INDEXED,MARVEL_CHARACTER_PANEL_FLASH_NEW,MARVEL_CHARACTER_PANEL_FLASH_INIT,
 MARVEL_CHARACTER_PANEL_FLASH_SMOOTH
} MarvelCharacterPanelOccurrence;
typedef struct MarvelCharacterPanelIconRow {
 const MarvelStage01CharacterInfo*character;
 const void*main_icon,*secondary_icon,*display;
} MarvelCharacterPanelIconRow;
typedef struct MarvelProductCharacterPanelSourceOps {
 void*ctx;
 bool(*owns_actual_group)(void*,const MarvelProductCharacterPanelSources*);
 bool(*owns_actual_panel)(void*,const MarvelProductCharacterPanelSource*);
 bool(*read_actual_editor_mode)(void*,const MarvelProductCharacterPanelSource*,bool*);
 bool(*lookup_actual)(void*,const MarvelProductCharacterPanelSource*,const MarvelNativeMenuControl*,const char*,MarvelNativeMenuControl**);
 bool(*set_actual_visible)(void*,const MarvelProductCharacterPanelSource*,const MarvelNativeMenuControl*,bool);
 bool(*set_actual_button_return)(void*,const MarvelProductCharacterPanelSource*,const MarvelNativeMenuControl*,bool);
 bool(*read_actual_anim_path)(void*,const MarvelProductCharacterPanelSource*,const MarvelNativeMenuControl*,MarvelCookedBytes*);
 bool(*set_actual_anim_path)(void*,const MarvelProductCharacterPanelSource*,const MarvelNativeMenuControl*,MarvelCookedBytes);
 bool(*set_actual_dot)(void*,const MarvelProductCharacterPanelSource*,const MarvelNativeMenuControl*,float);
 bool(*read_actual_first_child)(void*,const MarvelProductCharacterPanelSource*,const MarvelNativeMenuControl*,MarvelNativeMenuControl**);
 bool(*read_actual_position)(void*,const MarvelProductCharacterPanelSource*,const MarvelNativeMenuControl*,float[3]);
 bool(*clear_actual_children)(void*,const MarvelProductCharacterPanelSource*,const MarvelNativeMenuControl*);
 bool(*new_actual_icon)(void*,const MarvelProductCharacterPanelSource*,const void**);
 bool(*set_actual_icon_name)(void*,const MarvelProductCharacterPanelSource*,const void*,MarvelCookedBytes);
 bool(*set_actual_icon_position)(void*,const MarvelProductCharacterPanelSource*,const void*,const float[3]);
 bool(*set_actual_icon_path)(void*,const MarvelProductCharacterPanelSource*,const void*,MarvelCookedBytes);
 /* StartAnim.ID setter is distinct from actual PlayAnimation. */
 bool(*set_actual_icon_start)(void*,const MarvelProductCharacterPanelSource*,const void*,const char*);
 bool(*play_actual_icon)(void*,const MarvelProductCharacterPanelSource*,const void*,const char*);
 bool(*append_actual_icon)(void*,const MarvelProductCharacterPanelSource*,const MarvelNativeMenuControl*,const void*);
 bool(*owns_actual_icon_row)(void*,const MarvelProductCharacterPanelSource*,const MarvelCharacterPanelIconRow*,size_t);
 bool(*set_actual_keep_safe)(void*,const MarvelProductCharacterPanelSource*,const MarvelNativeMenuControl*,bool);
 /* Actual empty MultiDirection Items (initial cursor only, no player).
    #14138 setter and readback distinguish null SelectedItem from a real
    row and never synthesize Controller input or cursor positioning. */
 bool(*set_actual_initial_selection)(void*,const MarvelProductCharacterPanelSource*,const MarvelNativeMenuControl*,int);
 bool(*read_actual_initial_selection)(void*,const MarvelProductCharacterPanelSource*,const MarvelNativeMenuControl*,int*,bool*,size_t*,const void**);
 /* Original CharacterInfo.Palettes is retained AnimatorData.PaletteNames.
    Read actual list identity and count, then source names by actual row. */
 bool(*read_actual_palette_list)(void*,const MarvelProductCharacterPanelSource*,const MarvelStage01CharacterInfo*,const void**,size_t*);
 bool(*read_actual_palette_name)(void*,const MarvelProductCharacterPanelSource*,const void*,size_t,MarvelCookedBytes*);
 bool(*set_actual_name_override)(void*,const MarvelProductCharacterPanelSource*,const MarvelNativeMenuControl*,MarvelCookedBytes);
 bool(*set_actual_name_text)(void*,const MarvelProductCharacterPanelSource*,const MarvelNativeMenuControl*,MarvelCookedBytes);
 bool(*set_actual_icon_visible)(void*,const MarvelProductCharacterPanelSource*,const void*,bool);
 bool(*read_actual_icon_visible)(void*,const MarvelProductCharacterPanelSource*,const void*,bool*);
 bool(*set_actual_icon_palette)(void*,const MarvelProductCharacterPanelSource*,const void*,unsigned);
 bool(*read_actual_cheat52)(void*,const MarvelProductCharacterPanelSource*,bool*);
 /* Source actual delegate target/method and FSM registration, not
    hidden input or fake selected player. */
 bool(*bind_actual_delegate)(void*,const MarvelProductCharacterPanelSource*,const MarvelProductCharacterContainerOwner*,unsigned,uint64_t*);
 bool(*owns_actual_delegate)(void*,const MarvelProductCharacterPanelSource*,const MarvelProductCharacterContainerOwner*,unsigned,uint64_t);
 bool(*register_actual_state)(void*,const MarvelProductCharacterPanelSource*,unsigned,unsigned,uint64_t*);
 bool(*owns_actual_state)(void*,const MarvelProductCharacterPanelSource*,unsigned,unsigned,uint64_t);
 bool(*read_actual_has_indexed_shader)(void*,const MarvelProductCharacterPanelSource*,const MarvelNativeMenuControl*,const void*,bool*);
 /* Actual GameContextManager.Singleton corresponding shader getter,
    exact IndexedTintedFlashFX or StandardTintedFlashFX ctor. */
 bool(*new_actual_tinted_flash)(void*,const MarvelProductCharacterPanelSource*,bool,const void**);
 bool(*init_actual_tinted_flash)(void*,const MarvelProductCharacterPanelSource*,const void*);
 bool(*create_actual_smooth_flash)(void*,const MarvelProductCharacterPanelSource*,unsigned,uint32_t,uint32_t,uint32_t,uint32_t,float,int,float,int,float,float,int,int,const void**);
 bool(*owns_actual_flash)(void*,const MarvelProductCharacterPanelSource*,const void*,const void*);
} MarvelProductCharacterPanelSourceOps;
struct MarvelProductCharacterPanelSource {
 MarvelProductCharacterPanelSources*group;
 const MarvelProductCharacterPanelMenu*nested;
 uint64_t identity,fsm,palettes,temp_palette_list,delegates[6],states[8];
 unsigned index,mode,occurrence,delegate_count,state_count;
 unsigned fsm_state,fsm_next,fsm_previous,capsule_swaps;
 int last_update_score;
 float dlc_check_timer;
 MarvelNativeMenuControl *panel,*press_to_join,*select_group,*main_icons,*secondary_icons,*panel_bg,*join_button;
 MarvelNativeMenuControl *ok,*palette,*palette_arrows,*selection,*main_selection,*secondary_selection,*level,*level_secondary;
 MarvelNativeMenuControl *display_group,*hero_name,*online_name;
 MarvelNativeMenuControl *main_template,*secondary_template,*display_template;
 const MarvelNativeMenuControl*lookup_parent,*pending_control;
 const char*lookup_name;
 const void*pending_icon;
 MarvelCookedBytes pending_path,pending_animation;
 float main_pos[3],secondary_pos[3],display_pos[3];
 MarvelCharacterPanelIconRow icons[15],*pending;
 const MarvelStage01CharacterInfo*selected_character;
 const MarvelSourcePlayer*player;
 int cursor;
 size_t icon_count,available_count;
 unsigned available[128];
 const void*tinted_flash,*smooth_flash,*last_hero_update_bar;
 bool constructed,initialized,failed,current_selection_locked,showing_selection_animation,has_changed,disabled,is_in_boss_intro,used_continue,how_to_play_active,fsm_has_changed;
};
struct MarvelProductCharacterPanelSources {
 const MarvelProductCharacterPanelSourceOps*ops;
 MarvelProductCharacterContainerOwner*container;
 MarvelProductCharacterPanelSource panel[4],*active;
 unsigned constructed,initialized;
 bool prepared,failed;
};
bool marvel_product_character_panel_sources_prepare(MarvelProductCharacterPanelSources*,MarvelProductCharacterContainerOwner*,const MarvelProductCharacterPanelSourceOps*);
bool marvel_product_character_panel_source_construct(void*,const MarvelProductCharacterContainerOwner*,unsigned,const MarvelProductCharacterPanelMenu*,const void**);
bool marvel_product_character_panel_source_owns_ctor(void*,const MarvelProductCharacterContainerOwner*,unsigned,const void*);
bool marvel_product_character_panel_source_delegate(void*,const MarvelProductCharacterContainerOwner*,const void*,unsigned);
bool marvel_product_character_panel_source_init(void*,const MarvelProductCharacterContainerOwner*,const void*);
bool marvel_product_character_panel_source_owns_init(void*,const MarvelProductCharacterContainerOwner*,unsigned,const void*);
bool marvel_product_character_panel_source_owns_occurrence(const MarvelProductCharacterPanelSource*,MarvelCharacterPanelOccurrence);
bool marvel_product_character_panel_source_owns_asset(const MarvelProductCharacterPanelSource*,const void*,MarvelCookedBytes,bool animation);
#endif
