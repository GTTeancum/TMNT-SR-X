#ifndef MARVEL_PRODUCT_CHARACTER_POOL_BRIDGE_H
#define MARVEL_PRODUCT_CHARACTER_POOL_BRIDGE_H
#include "marvel_product_character_setup.h"
#include "marvel_stage01_source_hero_pool.h"
/* Direct original CharacterManager.PreloadActors -> real source BodyOwner
 * -> actual same native HeroPool/GlobalPool, not isolated class diagnostics. */
typedef struct MarvelProductCharacterPoolBridgeOps {
 void *ctx;
 bool (*read_actual_template)(void*,const MarvelStage01CharacterInfo*,uint64_t*,MarvelCookedBytes*);
 bool (*owns_actual_template)(void*,const MarvelStage01CharacterInfo*,uint64_t,MarvelCookedBytes);
} MarvelProductCharacterPoolBridgeOps;
typedef struct MarvelProductCharacterPoolBridge {
 const MarvelProductCharacterPoolBridgeOps *ops;
 MarvelProductCharacterSetup *setup;
 MarvelStage01BodyOwner *assets;
 MarvelSourceHeroPoolOwner *pools;
 const MarvelProductCharacterRow *active;
 uint64_t templates[15];
 size_t completed;
 bool ready,failed;
} MarvelProductCharacterPoolBridge;
bool marvel_product_character_pool_bridge_prepare(MarvelProductCharacterPoolBridge*,const MarvelProductCharacterPoolBridgeOps*,
 MarvelProductCharacterSetup*,MarvelStage01BodyOwner*,MarvelSourceHeroPoolOwner*);
bool marvel_product_character_pool_bridge_add(void*,const MarvelProductCharacterRow*,int32_t,bool);
bool marvel_product_character_pool_bridge_owns(void*,const MarvelProductCharacterRow*,int32_t,bool);
#endif
