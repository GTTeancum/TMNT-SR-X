#ifndef MARVEL_PRODUCT_CHARACTER_RESET_OWNER_H
#define MARVEL_PRODUCT_CHARACTER_RESET_OWNER_H
#include "marvel_product_character_init_owner.h"
#include "marvel_product_late_save_worker.h"
typedef struct MarvelProductCharacterResetOwner MarvelProductCharacterResetOwner;
typedef enum MarvelCharacterResetOccurrence {
 MARVEL_CHARACTER_RESET_PERSISTENCE_ROUTE=1,MARVEL_CHARACTER_RESET_CONTAINER_MAX,MARVEL_CHARACTER_RESET_CONTAINER_RESET,
 MARVEL_CHARACTER_RESET_STAGE_FIRST,MARVEL_CHARACTER_RESET_STAGE_SECOND,MARVEL_CHARACTER_RESET_HOST_FIRST,MARVEL_CHARACTER_RESET_HOST_SECOND,
 MARVEL_CHARACTER_RESET_SAVE_ACCEPTED,MARVEL_CHARACTER_RESET_SAVE_MODE,MARVEL_CHARACTER_RESET_MODIFIER_HOST,MARVEL_CHARACTER_RESET_MODIFIER,
 MARVEL_CHARACTER_RESET_STAGE_SET_GETTER,MARVEL_CHARACTER_RESET_STAGE_SET,MARVEL_CHARACTER_RESET_DASH_VISIBLE,MARVEL_CHARACTER_RESET_VISIBILITY_MODE,MARVEL_CHARACTER_RESET_BG_POSITION,
 MARVEL_CHARACTER_RESET_MUSIC,MARVEL_CHARACTER_RESET_FSM,MARVEL_CHARACTER_RESET_UNLOCK_HOST,MARVEL_CHARACTER_RESET_PRESENCE_FIRST,
 MARVEL_CHARACTER_RESET_PRESENCE_STAGE,MARVEL_CHARACTER_RESET_PRESENCE,MARVEL_CHARACTER_RESET_BG_STAGE,MARVEL_CHARACTER_RESET_BG_ANIM
} MarvelCharacterResetOccurrence;
/* Actual #1638 on the new registered CharacterSelect worker only.
   Save route must support genuine previously accepted port-native data
   and future requested write, not the currently unaccepted-only codec. */
typedef struct MarvelProductCharacterResetOps {
 void*ctx;
 bool(*owns_actual_owner)(void*,const MarvelProductCharacterResetOwner*);
 bool(*owns_actual_persistence_route)(void*,const MarvelProductCharacterResetOwner*,const MarvelProductMissionCharacterReceipt*);
 bool(*owns_actual_persisted_host)(void*,const MarvelProductCharacterResetOwner*,const MarvelSourcePlayer*,const MarvelSourceSaveOwner*);
 bool(*set_actual_max_players)(void*,const MarvelProductCharacterResetOwner*,const void*,unsigned);
 bool(*reset_actual_container)(void*,const MarvelProductCharacterResetOwner*,const void*);
 bool(*owns_actual_reset_container)(void*,const MarvelProductCharacterResetOwner*,const void*);
 bool(*read_actual_modifier_unlocked)(void*,const MarvelProductCharacterResetOwner*,const MarvelSourceSaveGame*,unsigned,bool*);
 bool(*set_actual_option_disabled)(void*,const MarvelProductCharacterResetOwner*,const void*,bool);
 bool(*read_actual_option_value)(void*,const MarvelProductCharacterResetOwner*,const void*,bool*);
 /* Original #18650 setter always Uninit old nonnull StageData even
    when same object, calls actual #626; then sets real same backing. */
 bool(*set_actual_current_stage)(void*,const MarvelProductCharacterResetOwner*,const MarvelStageDataObject*);
 bool(*set_actual_dash_visible)(void*,const MarvelProductCharacterResetOwner*,bool);
 bool(*read_actual_music_matches)(void*,const MarvelProductCharacterResetOwner*,bool*);
 bool(*play_actual_map_music)(void*,const MarvelProductCharacterResetOwner*);
 bool(*set_actual_fsm_state)(void*,const MarvelProductCharacterResetOwner*,unsigned);
 bool(*set_actual_presence)(void*,const MarvelProductCharacterResetOwner*,unsigned,int32_t,float);
 /* Exact #1639 MainBG recursive lookup, then actual same Animator set. */
 bool(*set_actual_bg)(void*,const MarvelProductCharacterResetOwner*,const MarvelNativeMenuControl*,const char*);
} MarvelProductCharacterResetOps;
struct MarvelProductCharacterResetOwner {
 const MarvelProductCharacterResetOps*ops;
 MarvelProductCharacterInitOwner*init;
 MarvelProductLateSaveWorker*save_worker;
 const MarvelStageDataObject*stage;
 const MarvelSourcePlayer*host;
 MarvelSourceSaveOwner*profile;
 unsigned occurrence,modifier_index;
 bool prepared,request_issued,reset_complete,failed;
};
bool marvel_product_character_reset_prepare(MarvelProductCharacterResetOwner*,MarvelProductCharacterInitOwner*,MarvelProductLateSaveWorker*,const MarvelProductCharacterResetOps*);
bool marvel_product_character_reset_story(MarvelProductCharacterResetOwner*,MarvelProductPostbootFrontend*);
bool marvel_product_character_reset_owns_occurrence(const MarvelProductCharacterResetOwner*,MarvelCharacterResetOccurrence);
bool marvel_product_character_reset_owns_completed(const MarvelProductCharacterResetOwner*);
#endif
