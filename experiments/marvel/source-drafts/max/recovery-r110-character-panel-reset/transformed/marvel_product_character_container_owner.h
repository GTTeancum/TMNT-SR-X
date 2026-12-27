#ifndef MARVEL_PRODUCT_CHARACTER_CONTAINER_OWNER_H
#define MARVEL_PRODUCT_CHARACTER_CONTAINER_OWNER_H
#include "marvel_product_character_init_owner.h"
typedef struct MarvelProductCharacterContainerOwner MarvelProductCharacterContainerOwner;
typedef enum MarvelCharacterContainerPhase {
 MARVEL_CHARACTER_CONTAINER_PANEL_CTOR=1,MARVEL_CHARACTER_CONTAINER_PANEL_DELEGATE,MARVEL_CHARACTER_CONTAINER_PANEL_INIT,
 MARVEL_CHARACTER_CONTAINER_ZONE,MARVEL_CHARACTER_CONTAINER_COUNT1,MARVEL_CHARACTER_CONTAINER_COUNT2,
 MARVEL_CHARACTER_CONTAINER_HOST,MARVEL_CHARACTER_CONTAINER_HOST_SAVE,MARVEL_CHARACTER_CONTAINER_STAGE,MARVEL_CHARACTER_CONTAINER_MODE,MARVEL_CHARACTER_CONTAINER_CHARACTERS,
 MARVEL_CHARACTER_CONTAINER_BG_NEW,MARVEL_CHARACTER_CONTAINER_BG_NAME,MARVEL_CHARACTER_CONTAINER_BG_PATH,MARVEL_CHARACTER_CONTAINER_BG_POSITION,
 MARVEL_CHARACTER_CONTAINER_BG_INIT,MARVEL_CHARACTER_CONTAINER_BG_ANIM,MARVEL_CHARACTER_CONTAINER_HERO_NEW,MARVEL_CHARACTER_CONTAINER_HERO_NAME,
 MARVEL_CHARACTER_CONTAINER_HERO_PATH,MARVEL_CHARACTER_CONTAINER_HERO_PLAY,MARVEL_CHARACTER_CONTAINER_HERO_POSITION,
 MARVEL_CHARACTER_CONTAINER_BG_APPEND,MARVEL_CHARACTER_CONTAINER_HERO_APPEND,MARVEL_CHARACTER_CONTAINER_CHEAT52,
 MARVEL_CHARACTER_CONTAINER_LOCK_CHARACTER_GETTER,MARVEL_CHARACTER_CONTAINER_HERO_LOCK_ANIM,MARVEL_CHARACTER_CONTAINER_LOCK_NEW,
 MARVEL_CHARACTER_CONTAINER_LOCK_NAME,MARVEL_CHARACTER_CONTAINER_LOCK_PATH,MARVEL_CHARACTER_CONTAINER_LOCK_POSITION,
 MARVEL_CHARACTER_CONTAINER_LOCK_INIT,MARVEL_CHARACTER_CONTAINER_LOCK_VISIBLE,MARVEL_CHARACTER_CONTAINER_LOCK_APPEND,
 MARVEL_CHARACTER_CONTAINER_ITEM_NEW,MARVEL_CHARACTER_CONTAINER_ITEM_POSITION,MARVEL_CHARACTER_CONTAINER_ITEM_DISABLED,
 MARVEL_CHARACTER_CONTAINER_ITEM_TAG,MARVEL_CHARACTER_CONTAINER_ITEM_APPEND,MARVEL_CHARACTER_CONTAINER_ITEMS_COUNT
} MarvelCharacterContainerPhase;
typedef struct MarvelProductCharacterGridRow {
 const MarvelStage01CharacterInfo*character;
 const void *bg,*hero,*lock,*item;
 float pos[2];
 bool recommended,locked;
} MarvelProductCharacterGridRow;
typedef struct MarvelProductCharacterContainerOps {
 void*ctx;
 bool(*owns_actual_owner)(void*,const MarvelProductCharacterContainerOwner*);
 /* Actual #1716 mode0, each distinct authored/forced nested panel and
    45 new dynamic icon controls with 15 exact primary/HUD joins. */
 bool(*construct_actual_panel)(void*,const MarvelProductCharacterContainerOwner*,unsigned,const MarvelProductCharacterPanelMenu*,const void**);
 bool(*owns_actual_panel_ctor)(void*,const MarvelProductCharacterContainerOwner*,unsigned,const void*);
 bool(*set_actual_panel_delegate)(void*,const MarvelProductCharacterContainerOwner*,const void*,unsigned method);
 bool(*init_actual_panel)(void*,const MarvelProductCharacterContainerOwner*,const void*);
 bool(*owns_actual_panel_init)(void*,const MarvelProductCharacterContainerOwner*,unsigned,const void*);
 bool(*read_actual_zone)(void*,const MarvelProductCharacterContainerOwner*,MarvelNativeMenuControl**,int32_t[4]);
 bool(*owns_actual_persisted_host)(void*,const MarvelProductCharacterContainerOwner*,const MarvelSourcePlayer*,const MarvelSourceSaveOwner*);
 bool(*read_actual_cheat52)(void*,const MarvelProductCharacterContainerOwner*,bool*);
 /* Exact #2090 native grid source operations: independently identify
    each new object, source animations, position, real children Add and
    actual shared SelectionItem. No generic visual-grid fallback. */
 bool(*new_actual_grid_object)(void*,const MarvelProductCharacterContainerOwner*,const void**);
 bool(*set_actual_grid_name)(void*,const MarvelProductCharacterContainerOwner*,const void*,MarvelCookedBytes);
 bool(*set_actual_grid_path)(void*,const MarvelProductCharacterContainerOwner*,const void*,const char*);
 bool(*read_actual_grid_position)(void*,const MarvelProductCharacterContainerOwner*,const void*,float[2]);
 bool(*set_actual_grid_position)(void*,const MarvelProductCharacterContainerOwner*,const void*,const float[2]);
 bool(*init_actual_grid_control)(void*,const MarvelProductCharacterContainerOwner*,const void*);
 bool(*set_actual_grid_animation)(void*,const MarvelProductCharacterContainerOwner*,const void*,MarvelCookedBytes);
 bool(*append_actual_grid_child)(void*,const MarvelProductCharacterContainerOwner*,const void*,const void*,int);
 bool(*set_actual_grid_visible)(void*,const MarvelProductCharacterContainerOwner*,const void*,bool);
 bool(*set_actual_item_disabled)(void*,const MarvelProductCharacterContainerOwner*,const void*,bool);
 bool(*set_actual_item_tag)(void*,const MarvelProductCharacterContainerOwner*,const void*,const void*);
 bool(*append_actual_panel_item)(void*,const MarvelProductCharacterContainerOwner*,const void*,const void*);
 bool(*read_actual_panel_items_count)(void*,const MarvelProductCharacterContainerOwner*,const void*,size_t*);
 bool(*owns_actual_grid_row)(void*,const MarvelProductCharacterContainerOwner*,const MarvelProductCharacterGridRow*,size_t);
} MarvelProductCharacterContainerOps;
struct MarvelProductCharacterContainerOwner {
 const MarvelProductCharacterContainerOps*ops;
 MarvelProductCharacterInitOwner*init;
 uint64_t identity,queue[4],panel_array,recommendation_array;
 size_t queue_count[4];
 const void*panel[4];
 unsigned delegates[4][6],panel_count,phase,panel_ordinal,mode,max_player_allowed;
 bool message_from_hud,how_to_play_active;
 MarvelNativeMenuControl*zone;
 const MarvelSourcePlayer*host;
 MarvelSourceSaveOwner*profile;
 const MarvelStageDataObject*stage;
 MarvelCookedBytes recommendations[32];
 size_t recommendation_count,grid_count,source_count;
 MarvelProductCharacterGridRow rows[15];
 MarvelProductCharacterGridRow*pending;
 int zone_rect[4],columns,lines;
 bool prepared,constructed,failed;
};
bool marvel_product_character_container_prepare(MarvelProductCharacterContainerOwner*,MarvelProductCharacterInitOwner*,const MarvelProductCharacterContainerOps*);
bool marvel_product_character_container_construct(void*,const MarvelProductCharacterInitOwner*,const MarvelNativeMenuTree*,unsigned,const void**);
bool marvel_product_character_container_owns(void*,const MarvelProductCharacterInitOwner*,const void*);
bool marvel_product_character_container_owns_phase(const MarvelProductCharacterContainerOwner*,MarvelCharacterContainerPhase);
#endif
