#ifndef MARVEL_STAGE01_HERO_CLASS_INPUTS_H
#define MARVEL_STAGE01_HERO_CLASS_INPUTS_H
#include "marvel_stage01_hero_class_proof.h"
#define MARVEL_HERO_CLASS_CHARACTER_ROWS 15
typedef struct MarvelHeroClassOwnedFile {
 MarvelCookedBytes key,decoded;
 uint64_t owner_generation;
} MarvelHeroClassOwnedFile;
typedef struct MarvelHeroClassSourceOps {
 void *ctx;
 /* Exact real retained source ContentManager entries, not hashes alone.
  * Complete directory enumeration returned by actual owned-source reader. */
 bool (*owns_file)(void *,const MarvelHeroClassOwnedFile *);
 bool (*owns_character_folder)(void *,const MarvelHeroClassOwnedFile *,size_t);
} MarvelHeroClassSourceOps;
typedef struct MarvelHeroClassInputs {
 const MarvelHeroClassSourceOps *source;
 MarvelHeroClassOwnedFile files[MARVEL_HERO_CLASS_CHARACTER_ROWS],body_file,menu_file;
 MarvelStage01CharacterInfo characters[MARVEL_HERO_CLASS_CHARACTER_ROWS];
 const MarvelStage01CharacterInfo *rows[MARVEL_HERO_CLASS_CHARACTER_ROWS];
 MarvelCookedRoleField *character_fields[MARVEL_HERO_CLASS_CHARACTER_ROWS];
 MarvelSourceCharacterCatalog catalog;
 MarvelSourcePlayerManager players;
 MarvelSourcePlayerOps player_ops;
 MarvelStage01BodyOwnerSourceOps body_ops;
 MarvelStage01BodyOwner assets;
 MarvelGrabMenuRuntime menu;
 uint64_t character_manager,player_manager,source_generation,character_id,template_id,*serial;
 bool prepared,failed;
} MarvelHeroClassInputs;
/* Scoped detached class prerequisite owner. Body key is actual ActorTemplate
 * (Player\\Nova / Player\\Spiderman), not a selected user or default. */
bool marvel_hero_class_inputs_prepare(MarvelHeroClassInputs *,const MarvelHeroClassSourceOps *,
 const MarvelHeroClassOwnedFile *,size_t,MarvelHeroClassOwnedFile body,MarvelHeroClassOwnedFile menu,
 MarvelRetainedAnimOwner *,MarvelAttackFXRuntime *,uint64_t *durable_serial);
#endif
