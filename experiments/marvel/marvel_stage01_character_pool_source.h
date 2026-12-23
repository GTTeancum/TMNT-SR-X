#ifndef MARVEL_STAGE01_CHARACTER_POOL_SOURCE_H
#define MARVEL_STAGE01_CHARACTER_POOL_SOURCE_H
#include "cooked_stage01_catalog.h"
/* Original Character.Init eager pool AddPool(path,5,true) visits in
 * source order: DeathFXPath, PreDeathFXPath, HealthRegenFXPath. Every
 * reached Character-derived original placed actor; repeated requests
 * retained, never silently collapsed to unique paths. This is exact
 * source request metadata, not actual registered native pool proof. */
typedef struct MarvelStage01CharacterPoolRequest {
    size_t source_ordinal;
    MarvelCookedGuid source_guid;
    unsigned property; /* 0 Death,1 PreDeath,2 HealthRegen */
    MarvelCookedBytes key;
    int size;
    bool persistent;
} MarvelStage01CharacterPoolRequest;
bool marvel_stage01_character_pool_source(const MarvelStage01TypedCatalog *,
    MarvelStage01CharacterPoolRequest *,size_t,size_t *);
#endif
