#ifndef MARVEL_PRODUCT_CHARACTER_INIT_OWNER_H
#define MARVEL_PRODUCT_CHARACTER_INIT_OWNER_H
#include "marvel_product_mission_character_receipt.h"
#include "marvel_product_postboot_character_panels.h"
/* #1628 ctor and #1632 Init tail, source-only actual new CharacterSelect.
   No participant HeroInfo selected or legal state changed here. */
typedef struct MarvelProductCharacterInitOwner MarvelProductCharacterInitOwner;
typedef enum MarvelCharacterInitOccurrence {
 MARVEL_CHARACTER_INIT_CONTAINER=1,MARVEL_CHARACTER_INIT_LOOKUP,MARVEL_CHARACTER_INIT_LAYOUT,MARVEL_CHARACTER_INIT_UNLOCK_FIRST,MARVEL_CHARACTER_INIT_UNLOCK_CLEAR,
 MARVEL_CHARACTER_INIT_CHARACTER_GETTER,MARVEL_CHARACTER_INIT_ICON_NEW,MARVEL_CHARACTER_INIT_ICON_PATH,
 MARVEL_CHARACTER_INIT_ICON_PLAY,MARVEL_CHARACTER_INIT_ICON_APPEND,MARVEL_CHARACTER_INIT_ICON_POSITION,
 MARVEL_CHARACTER_INIT_ICON_INIT,MARVEL_CHARACTER_INIT_ICON_NAME,MARVEL_CHARACTER_INIT_ICON_PALETTE,
 MARVEL_CHARACTER_INIT_OPTION,MARVEL_CHARACTER_INIT_MODE
} MarvelCharacterInitOccurrence;
typedef struct MarvelProductCharacterInitOps {
 void*ctx;
 bool(*owns_actual_owner)(void*,const MarvelProductCharacterInitOwner*);
 /* #2090 actual four panel source ctor/Init and shared grid, not static
    nested menu or readonly hero-grid projection. */
 bool(*construct_actual_container)(void*,const MarvelProductCharacterInitOwner*,const MarvelNativeMenuTree*,unsigned,const void**);
 bool(*owns_actual_container)(void*,const MarvelProductCharacterInitOwner*,const void*);
 /* Actual normal recursive source GetMenuObjectByName/GetChildObject;
    compare exact existing native typed row after the actual lookup. */
 bool(*lookup_actual)(void*,const MarvelProductCharacterInitOwner*,const MarvelNativeMenuControl*,const char*,MarvelNativeMenuControl**);
 bool(*read_actual_selection_zone)(void*,const MarvelNativeMenuControl*,int32_t[4]);
 bool(*read_actual_position)(void*,const MarvelNativeMenuControl*,float[3]);
 bool(*set_actual_position)(void*,MarvelNativeMenuControl*,const float[3]);
 bool(*read_actual_first_child)(void*,const MarvelNativeMenuControl*,MarvelNativeMenuControl**);
 bool(*clear_actual_children)(void*,const MarvelProductCharacterInitOwner*,MarvelNativeMenuControl*);
 bool(*construct_actual_icon)(void*,const MarvelProductCharacterInitOwner*,const void**);
 bool(*set_actual_icon_path)(void*,const MarvelProductCharacterInitOwner*,const void*,MarvelCookedBytes);
 bool(*play_actual_icon)(void*,const MarvelProductCharacterInitOwner*,const void*,const char*);
 bool(*append_actual_icon)(void*,const MarvelProductCharacterInitOwner*,MarvelNativeMenuControl*,const void*);
 bool(*set_actual_icon_position)(void*,const MarvelProductCharacterInitOwner*,const void*,const float[3]);
 bool(*init_actual_icon)(void*,const MarvelProductCharacterInitOwner*,const void*);
 bool(*set_actual_icon_name)(void*,const MarvelProductCharacterInitOwner*,const void*,MarvelCookedBytes);
 bool(*set_actual_icon_palette)(void*,const MarvelProductCharacterInitOwner*,const void*,unsigned);
 bool(*owns_actual_icon)(void*,const MarvelProductCharacterInitOwner*,const void*,const MarvelStage01CharacterInfo*,size_t);
 /* Original mandatory #1634 constructor/setup of all 11 items (even
    Story), no actual value change or modifier unlock/earning. */
 bool(*add_actual_option)(void*,const MarvelProductCharacterInitOwner*,MarvelNativeMenuControl*,unsigned,const char*,int,int,uint32_t,const void**);
 bool(*owns_actual_option)(void*,const MarvelProductCharacterInitOwner*,const void*,unsigned);
} MarvelProductCharacterInitOps;
struct MarvelProductCharacterInitOwner {
 const MarvelProductCharacterInitOps*ops;
 MarvelProductPostbootFrontend*frontend;
 const MarvelProductPostbootCharacterPanels*panels;
 const MarvelProductMissionCharacterReceipt*receipt;
 const void*container;
 MarvelNativeMenuControl *everyone_ready,*title,*custom_group,*custom_bg,*custom_button,*custom_selection;
 MarvelNativeMenuControl *unlock_popup,*unlock_group,*unlock_template,*unlock_message,*description,*palette_button;
 const void*icons[15],*options[11],*pending_icon;
 const MarvelStage01CharacterInfo*icon_characters[15],*pending_character;
 const MarvelNativeMenuControl *lookup_parent;
 const char*lookup_name;
 size_t unlock_count,option_count;
 unsigned occurrence;
 float dash_start[3],custom_width;
 bool prepared,ctor_prefix,init_complete,failed;
};
bool marvel_product_character_init_prepare(MarvelProductCharacterInitOwner*,MarvelProductPostbootFrontend*,const MarvelProductPostbootCharacterPanels*,const MarvelProductMissionCharacterReceipt*,const MarvelProductCharacterInitOps*);
bool marvel_product_character_init_ctor_prefix(MarvelProductCharacterInitOwner*,MarvelProductPostbootFrontend*);
bool marvel_product_character_init_tail(MarvelProductCharacterInitOwner*,MarvelProductPostbootFrontend*);
bool marvel_product_character_init_owns_occurrence(const MarvelProductCharacterInitOwner*,MarvelCharacterInitOccurrence);
bool marvel_product_character_init_owns_completed(const MarvelProductCharacterInitOwner*);
#endif
