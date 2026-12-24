#ifndef MARVEL_STAGE01_SOURCE_PALETTE_SELECTION_H
#define MARVEL_STAGE01_SOURCE_PALETTE_SELECTION_H
#include "marvel_stage01_source_save_owner.h"
#include "marvel_character_palette_owner.h"
typedef struct MarvelSourceTeamPaletteRank {
 int32_t reward,xp;MarvelCookedBytes character,palette;unsigned seen;
} MarvelSourceTeamPaletteRank;
typedef struct MarvelSourceVaultPaletteItem {
 int32_t type;MarvelCookedGuid id;MarvelCookedBytes character,palette;unsigned seen;
} MarvelSourceVaultPaletteItem;
typedef struct MarvelSourcePaletteSettings {
 MarvelCookedBytes source;MarvelSourceTeamPaletteRank team[128];MarvelSourceVaultPaletteItem vault[512];
 size_t team_count,vault_count;bool ready,failed;
} MarvelSourcePaletteSettings;
typedef struct MarvelSourcePaletteList {
 const MarvelStage01CharacterInfo *character;const MarvelCharacterPaletteSourceRow *animator;
 int32_t indices[64];size_t count,current_rank,team_rank;
} MarvelSourcePaletteList;
typedef struct MarvelSourcePaletteListOps {
 void *ctx;
 bool (*owns_actual_save)(void *,const MarvelSourceSaveOwner *);
 bool (*read_vault_unlocked)(void *,const MarvelSourceSaveOwner *,MarvelCookedGuid,bool *);
} MarvelSourcePaletteListOps;
bool marvel_source_palette_settings_read(MarvelCookedBytes,MarvelSourcePaletteSettings *);
bool marvel_source_palette_get(const MarvelSourcePaletteSettings *,const MarvelCharacterPaletteOwner *,
 MarvelSourceSaveOwner *,const MarvelSourcePaletteListOps *,int32_t character_index,MarvelSourcePaletteList *);
bool marvel_source_palette_next(const MarvelSourcePaletteList *,int32_t current,int delta,int32_t *next,bool *changed);
#endif
