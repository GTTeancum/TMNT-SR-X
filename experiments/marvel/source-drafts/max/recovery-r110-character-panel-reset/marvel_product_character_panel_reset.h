#ifndef MARVEL_PRODUCT_CHARACTER_PANEL_RESET_H
#define MARVEL_PRODUCT_CHARACTER_PANEL_RESET_H
#include "marvel_product_character_panel_source.h"
#include "marvel_product_character_reset_owner.h"
typedef struct MarvelProductCharacterPanelReset MarvelProductCharacterPanelReset;
typedef enum MarvelCharacterPanelResetOccurrence {
 MARVEL_CHARACTER_PANEL_RESET_ADJUST_GETTER=1,MARVEL_CHARACTER_PANEL_RESET_ENABLED,
 MARVEL_CHARACTER_PANEL_RESET_EDITOR,MARVEL_CHARACTER_PANEL_RESET_FLASH,
 MARVEL_CHARACTER_PANEL_RESET_PLAYER_FIRST,MARVEL_CHARACTER_PANEL_RESET_PLAYER_IN_GAME,MARVEL_CHARACTER_PANEL_RESET_PLAYER_AGAIN,
 MARVEL_CHARACTER_PANEL_RESET_FSM_ENTER,MARVEL_CHARACTER_PANEL_RESET_BUTTON_FLASH,MARVEL_CHARACTER_PANEL_RESET_VISIBLE,
 MARVEL_CHARACTER_PANEL_RESET_ITEM_COUNT,MARVEL_CHARACTER_PANEL_RESET_ITEM_ENABLED,MARVEL_CHARACTER_PANEL_RESET_ENTER_CHARACTER,MARVEL_CHARACTER_PANEL_RESET_SAVE_READ,
 MARVEL_CHARACTER_PANEL_RESET_CURSOR,MARVEL_CHARACTER_PANEL_RESET_UPDATE_CHARACTER,
 MARVEL_CHARACTER_PANEL_RESET_UPDATE_INFO_GETTER,MARVEL_CHARACTER_PANEL_RESET_UPDATE_INFO,MARVEL_CHARACTER_PANEL_RESET_ICON_COUNT,
 MARVEL_CHARACTER_PANEL_RESET_ICON_VISIBLE,MARVEL_CHARACTER_PANEL_RESET_ICON_PALETTE,
 MARVEL_CHARACTER_PANEL_RESET_LOCK_CHARACTER,MARVEL_CHARACTER_PANEL_RESET_LOCK,
 MARVEL_CHARACTER_PANEL_RESET_NAME_COLOR
} MarvelCharacterPanelResetOccurrence;
typedef struct MarvelProductCharacterPanelResetOps {
 void*ctx;
 bool(*owns_actual_owner)(void*,const MarvelProductCharacterPanelReset*);
 bool(*read_actual_editor)(void*,const MarvelProductCharacterPanelReset*,bool*);
 bool(*reset_actual_flash)(void*,const MarvelProductCharacterPanelReset*,const MarvelProductCharacterPanelSource*,const void*);
 bool(*owns_actual_fsm_enter)(void*,const MarvelProductCharacterPanelReset*,const MarvelProductCharacterPanelSource*,uint64_t,unsigned,unsigned,float);
 bool(*set_actual_disable_button_flash)(void*,const MarvelProductCharacterPanelReset*,const MarvelProductCharacterPanelSource*,bool);
 bool(*set_actual_visible)(void*,const MarvelProductCharacterPanelReset*,const MarvelProductCharacterPanelSource*,const MarvelNativeMenuControl*,bool);
 /* Same shared SelectionItem identities across all four actual lists,
    no copied lock/save flags. */
 bool(*read_actual_item_count)(void*,const MarvelProductCharacterPanelReset*,const MarvelProductCharacterPanelSource*,size_t*);
 bool(*set_actual_item_disabled)(void*,const MarvelProductCharacterPanelReset*,const MarvelProductCharacterPanelSource*,const void*,bool);
 bool(*read_actual_cursor)(void*,const MarvelProductCharacterPanelReset*,const MarvelProductCharacterPanelSource*,int*,size_t*,const void**);
 /* Exact original #1745 local Save.GetUnlockedPalettes #412, actual
    retained data/rank/name/level. No new earned progression, no fake
    current selection or accepted Save. */
 bool(*update_actual_local_info)(void*,const MarvelProductCharacterPanelReset*,MarvelProductCharacterPanelSource*,const MarvelSourceSaveOwner*,const MarvelStage01CharacterInfo*,int);
 bool(*owns_actual_persisted_host)(void*,const MarvelProductCharacterPanelReset*,const MarvelSourcePlayer*,const MarvelSourceSaveOwner*);
 bool(*set_actual_icon_visible)(void*,const MarvelProductCharacterPanelReset*,const MarvelProductCharacterPanelSource*,const void*,bool);
 bool(*read_actual_icon_visible)(void*,const MarvelProductCharacterPanelReset*,const MarvelProductCharacterPanelSource*,const void*,bool*);
 bool(*set_actual_icon_palette)(void*,const MarvelProductCharacterPanelReset*,const MarvelProductCharacterPanelSource*,const void*,int32_t);
 /* Actual #2760 Cheat52/DLC/same present Save root; read only. */
 bool(*read_actual_locked)(void*,const MarvelProductCharacterPanelReset*,const MarvelProductCharacterPanelSource*,const MarvelSourceSaveOwner*,const MarvelStage01CharacterInfo*,bool*);
 /* Original name named-color IDs and exact selected icon Animator color:
    locked LightGrey/DarkGrey/.5RGB or YellowGradient/OrangeGradient/White.
    This is UI tint, never selected HeroInfo. */
 bool(*apply_actual_selection_color)(void*,const MarvelProductCharacterPanelReset*,const MarvelProductCharacterPanelSource*,const void*,bool);
} MarvelProductCharacterPanelResetOps;
struct MarvelProductCharacterPanelReset {
 const MarvelProductCharacterPanelResetOps*ops;
 MarvelProductCharacterResetOwner*reset;
 MarvelProductCharacterContainerOwner*container;
 MarvelProductCharacterPanelSources*panels;
 MarvelProductCharacterPanelSource*active,*adjusting;
 const MarvelSourcePlayer*host;
 MarvelSourceSaveOwner*profile;
 unsigned occurrence,reset_count,adjust_count;
 bool prepared,max_set,reset_complete,failed;
};
bool marvel_product_character_panel_reset_prepare(MarvelProductCharacterPanelReset*,MarvelProductCharacterResetOwner*,MarvelProductCharacterContainerOwner*,MarvelProductCharacterPanelSources*,const MarvelProductCharacterPanelResetOps*);
bool marvel_product_character_panel_reset_set_max(void*,const MarvelProductCharacterResetOwner*,const void*,unsigned);
bool marvel_product_character_panel_reset_container(void*,const MarvelProductCharacterResetOwner*,const void*);
bool marvel_product_character_panel_reset_owns_container(void*,const MarvelProductCharacterResetOwner*,const void*);
bool marvel_product_character_panel_reset_owns_occurrence(const MarvelProductCharacterPanelReset*,MarvelCharacterPanelResetOccurrence);
#endif
