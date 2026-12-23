#ifndef MARVEL_CHARACTER_PALETTE_OWNER_H
#define MARVEL_CHARACTER_PALETTE_OWNER_H
#include "marvel_stage01_source_players.h"
#include "marvel_cooked_animator_palette_source.h"
/* Original CharacterInfo.get_Palettes obtains actual retained
 * Animator2dData.PaletteNames. Menu palette label access does not require
 * all 15 heroes' native gameplay textures to be resident. */
typedef struct MarvelCharacterPaletteSourceOps {
 void *ctx;
 bool (*owns_catalog)(void *,const MarvelSourceCharacterCatalog *);
 bool (*owns_character)(void *,const MarvelStage01CharacterInfo *);
 bool (*owns_animator_source)(void *,MarvelCookedBytes exact_original_path,MarvelCookedBytes decoded,uint64_t source_generation);
} MarvelCharacterPaletteSourceOps;
typedef struct MarvelCharacterPaletteSourceRow {
 const MarvelStage01CharacterInfo *character;
 MarvelCookedAnimatorPaletteSource animator;
 uint64_t source_generation;
 bool live;
} MarvelCharacterPaletteSourceRow;
typedef struct MarvelCharacterPaletteOwner {
 const MarvelSourceCharacterCatalog *catalog;
 const MarvelCharacterPaletteSourceOps *ops;
 MarvelCharacterPaletteSourceRow rows[MARVEL_SOURCE_MAX_CHARACTERS];
 size_t count;
 bool ready,failed;
} MarvelCharacterPaletteOwner;
bool marvel_character_palette_owner_prepare(MarvelCharacterPaletteOwner *,const MarvelSourceCharacterCatalog *,const MarvelCharacterPaletteSourceOps *);
/* Caller supplies actual retained decoded source for CharacterInfo's exact
 * AnimationSetPath. The real resolver must independently authenticate path,
 * buffer and generation; no source path or digest echo. */
bool marvel_character_palette_owner_load(MarvelCharacterPaletteOwner *,const MarvelStage01CharacterInfo *,MarvelCookedBytes,uint64_t);
const MarvelCharacterPaletteSourceRow *marvel_character_palette_owner_read(const MarvelCharacterPaletteOwner *,const MarvelStage01CharacterInfo *);
bool marvel_character_palette_owner_complete(const MarvelCharacterPaletteOwner *);
void marvel_character_palette_owner_release(MarvelCharacterPaletteOwner *);
#endif
