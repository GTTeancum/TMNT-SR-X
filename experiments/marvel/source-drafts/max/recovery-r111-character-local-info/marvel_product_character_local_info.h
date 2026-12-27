#ifndef MARVEL_PRODUCT_CHARACTER_LOCAL_INFO_H
#define MARVEL_PRODUCT_CHARACTER_LOCAL_INFO_H
#include "marvel_product_character_panel_reset.h"
#include "marvel_stage01_source_palette_selection.h"
typedef struct MarvelProductCharacterLocalInfo MarvelProductCharacterLocalInfo;
typedef enum MarvelCharacterLocalInfoOccurrence {
 MARVEL_CHARACTER_LOCAL_SETTINGS=1,MARVEL_CHARACTER_LOCAL_TEAM_RANK_GETTER,
 MARVEL_CHARACTER_LOCAL_TEAM_COUNT,MARVEL_CHARACTER_LOCAL_TEAM_XP,MARVEL_CHARACTER_LOCAL_CHARACTER_GETTER,
 MARVEL_CHARACTER_LOCAL_RESERVE_TEAM_ID,MARVEL_CHARACTER_LOCAL_RESERVE_VAULT_ID,
 MARVEL_CHARACTER_LOCAL_PALETTE_LIST,MARVEL_CHARACTER_LOCAL_HERO_RANK_GETTER,
 MARVEL_CHARACTER_LOCAL_HERO_COUNT,MARVEL_CHARACTER_LOCAL_HERO_XP,MARVEL_CHARACTER_LOCAL_HERO_REWARDS,
 MARVEL_CHARACTER_LOCAL_EARNED_TEAM_ID,MARVEL_CHARACTER_LOCAL_EARNED_VAULT_ID,
 MARVEL_CHARACTER_LOCAL_VAULT_CHEAT,MARVEL_CHARACTER_LOCAL_VAULT_CONTAINS,
 MARVEL_CHARACTER_LOCAL_PALETTE_INDEX,MARVEL_CHARACTER_LOCAL_NAME_OVERRIDE,MARVEL_CHARACTER_LOCAL_NAME_TEXT,
 MARVEL_CHARACTER_LOCAL_LEVEL_VISIBLE,MARVEL_CHARACTER_LOCAL_LEVEL_VALUE
} MarvelCharacterLocalInfoOccurrence;
typedef struct MarvelProductCharacterLocalInfoOps {
 void*ctx;
 bool(*owns_actual_owner)(void*,const MarvelProductCharacterLocalInfo*);
 /* Each original GameSettings.Singleton source visit must read this
    same actual retained object, not a reconstructed settings singleton. */
 bool(*read_actual_game_settings)(void*,const MarvelProductCharacterLocalInfo*,uint64_t*,MarvelCookedBytes*);
 /* Actual typed CharacterID in GameSettings row, preserving the real
    retained wrapper/null and #2405 cached-index semantics (TeamRank
    source checks null then rereads getter before GetCharacterIndex).
    No fresh
    guessed wrapper, cache reset or unconditional CharacterManager read. */
 bool(*read_actual_character_id)(void*,const MarvelProductCharacterLocalInfo*,bool vault,size_t ordinal,MarvelCookedBytes,bool*,int*);
 bool(*read_actual_palette_list)(void*,const MarvelProductCharacterLocalInfo*,const MarvelStage01CharacterInfo*,const void**,size_t*);
 bool(*read_actual_palette_name)(void*,const MarvelProductCharacterLocalInfo*,const void*,size_t,MarvelCookedBytes*);
 bool(*read_actual_cheat54)(void*,const MarvelProductCharacterLocalInfo*,bool*);
 /* Original #413 actual _cosmicVaultUnlocks GUID list membership,
    not _cosmicCubesUnlocked string list, no guessed absent progress. */
 bool(*read_actual_vault_contains)(void*,const MarvelProductCharacterLocalInfo*,const MarvelSourceSaveGame*,MarvelCookedGuid,bool*);
 bool(*set_actual_override)(void*,const MarvelProductCharacterLocalInfo*,const MarvelNativeMenuControl*,MarvelCookedBytes);
 bool(*set_actual_text)(void*,const MarvelProductCharacterLocalInfo*,const MarvelNativeMenuControl*,MarvelCookedBytes);
 bool(*set_actual_visible)(void*,const MarvelProductCharacterLocalInfo*,const MarvelNativeMenuControl*,bool);
 bool(*set_actual_rank_value)(void*,const MarvelProductCharacterLocalInfo*,const MarvelNativeMenuControl*,float);
} MarvelProductCharacterLocalInfoOps;
struct MarvelProductCharacterLocalInfo {
 const MarvelProductCharacterLocalInfoOps*ops;
 MarvelProductCharacterPanelReset*reset;
 MarvelSourcePaletteSettings settings;
 MarvelProductCharacterPanelSource*panel;
 const MarvelSourceSaveOwner*profile;
 const MarvelStage01CharacterInfo*character;
 const void*palette_list;
 size_t palette_count,ordinal,reserved_count,result_count;
 /* Exact order, duplicate names deliberately retained. */
 MarvelCookedBytes reserved[160],result[288];
 uint64_t reserve_identity,result_identity;
 unsigned occurrence,visits;
 int character_index,team_rank,hero_rank;
 bool prepared,live,failed,settings_ready;
};
bool marvel_product_character_local_info_prepare(MarvelProductCharacterLocalInfo*,MarvelProductCharacterPanelReset*,const MarvelProductCharacterLocalInfoOps*);
bool marvel_product_character_local_info_update(void*,const MarvelProductCharacterPanelReset*,MarvelProductCharacterPanelSource*,const MarvelSourceSaveOwner*,const MarvelStage01CharacterInfo*,int);
bool marvel_product_character_local_info_owns_occurrence(const MarvelProductCharacterLocalInfo*,MarvelCharacterLocalInfoOccurrence);
#endif
