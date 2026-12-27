#ifndef MARVEL_PRODUCT_PROLOGUE_CHARACTER_FACTORY_H
#define MARVEL_PRODUCT_PROLOGUE_CHARACTER_FACTORY_H
#include "marvel_product_prologue_layer.h"
#include "marvel_stage01_native_common_actor.h"
#include "enemy.h"
#include "breakable.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelProloguePhysicalCharacter MarvelProloguePhysicalCharacter;
typedef struct MarvelPrologueCharacterFactory MarvelPrologueCharacterFactory;
typedef struct MarvelProloguePhysicalData {
 const MarvelStage01TypedActor *typed;
 SceneObject *game_object;
 const char *game_object_template,*scene_owner;
 bool saveable,pool_object;
 uint64_t member,incarnation;
 MarvelProloguePhysicalCharacter *character;
} MarvelProloguePhysicalData;
typedef enum MarvelProloguePhysicalVisit {
 MARVEL_PROLOGUE_PHYSICAL_CTOR=1,MARVEL_PROLOGUE_PHYSICAL_APPEND,
 MARVEL_PROLOGUE_PHYSICAL_INIT,MARVEL_PROLOGUE_PHYSICAL_RESET,MARVEL_PROLOGUE_PHYSICAL_POST_RESET,
 MARVEL_PROLOGUE_PHYSICAL_PRETICK,MARVEL_PROLOGUE_PHYSICAL_TICK,MARVEL_PROLOGUE_PHYSICAL_FREEZE,
 MARVEL_PROLOGUE_PHYSICAL_POSTTICK,MARVEL_PROLOGUE_PHYSICAL_VISIBILITY,MARVEL_PROLOGUE_PHYSICAL_MESSAGE,
 MARVEL_PROLOGUE_PHYSICAL_LOSE_FOCUS,MARVEL_PROLOGUE_PHYSICAL_REGAIN_FOCUS,MARVEL_PROLOGUE_PHYSICAL_POST_REGAIN_FOCUS,
 MARVEL_PROLOGUE_PHYSICAL_ADD_LINKS
} MarvelProloguePhysicalVisit;
typedef struct MarvelPrologueCharacterFactoryOps {
 void*ctx;
 bool(*owns_factory)(void*,const MarvelPrologueCharacterFactory*,const MarvelProductPrologueLayer*);
 bool(*retain_identity)(void*,const MarvelPrologueCharacterFactory*,const MarvelStage01TypedActor*,uint64_t*,uint64_t*);
 /* Actual source ctor/virtual/class inputs and resource lease, no stock
    Enemy.init/Breakable.init or LvlEnemy data. The concrete class owner is
    required to populate genuine CharacterVT and original source callback
    authority for this exact allocation. */
 bool(*construct_source)(void*,MarvelProloguePhysicalCharacter*,MarvelStage01NativeCharClassInputs*);
 bool(*owns_source)(void*,const MarvelProloguePhysicalCharacter*,MarvelProloguePhysicalVisit);
 bool(*virtual_visit)(void*,MarvelProloguePhysicalCharacter*,MarvelProloguePhysicalVisit,float,SceneObject*,int,const void*);
 bool(*prepare_distinct)(void*,MarvelProloguePhysicalCharacter*,MarvelProductPrologueDistinctActor*);
 void(*fault)(void*,MarvelProloguePhysicalCharacter*);
} MarvelPrologueCharacterFactoryOps;
struct MarvelProloguePhysicalCharacter {
 union { Character common;Enemy enemy;Breakable breakable; } native;
 MarvelPrologueCharacterFactory *factory;
 MarvelProloguePhysicalData *data;
 const MarvelStage01TypedActor *typed;
 MarvelStage01WireCharClass wire;
 MarvelStage01NativeCommonActorInput input;
 MarvelStage01NativeAnimatedInput animated;
 MarvelStage01NativeCommonActor base;
 const MarvelStage01NativeCommonActorOps *common_ops;
 MarvelProductPrologueDistinctActor distinct;
 char *name;
 const char *class_name;
 void *derived_source_owner;
 bool constructed,appended,failed;
};
struct MarvelPrologueCharacterFactory {
 const MarvelPrologueCharacterFactoryOps *ops;
 MarvelProductPrologueLayer *layer;
 /* Port root owns actual source wrapper list and class allocations. */
 MarvelProloguePhysicalData **wrappers;
 size_t wrapper_capacity;
 bool prepared,failed;
};
bool marvel_product_prologue_character_factory_prepare(MarvelPrologueCharacterFactory*,const MarvelPrologueCharacterFactoryOps*,MarvelProductPrologueLayer*,MarvelProloguePhysicalData**,size_t);
bool marvel_product_prologue_factory_construct_data(MarvelPrologueCharacterFactory*,const MarvelStage01TypedActor*,const void**);
bool marvel_product_prologue_factory_read_character(MarvelPrologueCharacterFactory*,const MarvelStage01TypedActor*,const void*,MarvelPrologueLayerItem*);
bool marvel_product_prologue_factory_set_game_object(MarvelPrologueCharacterFactory*,const MarvelPrologueLayerItem*);
bool marvel_product_prologue_factory_set_empty_template(MarvelPrologueCharacterFactory*,const MarvelPrologueLayerItem*);
bool marvel_product_prologue_factory_append_character(MarvelPrologueCharacterFactory*,const MarvelPrologueLayerItem*);
bool marvel_product_prologue_factory_owns_character(const MarvelPrologueCharacterFactory*,const MarvelPrologueLayerItem*);
bool marvel_product_prologue_factory_read_item(const MarvelPrologueCharacterFactory*,size_t,MarvelPrologueLayerItem*);
bool marvel_product_prologue_character_virtual(MarvelProloguePhysicalCharacter*,MarvelProloguePhysicalVisit,float,SceneObject*,int,const void*);
#endif
#endif
