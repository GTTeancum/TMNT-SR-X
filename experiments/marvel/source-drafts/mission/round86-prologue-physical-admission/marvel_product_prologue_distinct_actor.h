#ifndef MARVEL_PRODUCT_PROLOGUE_DISTINCT_ACTOR_H
#define MARVEL_PRODUCT_PROLOGUE_DISTINCT_ACTOR_H
#include "marvel_product_enemy_grabber_source.h"
#include "marvel_breakable_spawner_source.h"
#include "scene.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelProductPrologueDistinctActor MarvelProductPrologueDistinctActor;
typedef enum MarvelPrologueDistinctVisit {
 MARVEL_PROLOGUE_DISTINCT_CONSTRUCTED=1,MARVEL_PROLOGUE_DISTINCT_ATTACH,
 MARVEL_PROLOGUE_DISTINCT_INIT,MARVEL_PROLOGUE_DISTINCT_RESET,MARVEL_PROLOGUE_DISTINCT_POST_RESET
} MarvelPrologueDistinctVisit;
typedef struct MarvelProductPrologueDistinctOps {
 void*ctx;
 /* Independent genuine R79 Stage/Scene source owner, actual selected
    source Prologue row and actual installed native Scene. No Stage01
    plan or path-only assertion. */
 bool(*owns_real_scene)(void*,const MarvelProductPrologueDistinctActor*);
 /* Actual source ReadWriter constructed original distinct class, same
    already allocated physical native Enemy/Breakable base and product
    virtual owner. No call to stock class fallback, no clone. */
 bool(*owns_distinct_constructor)(void*,const MarvelProductPrologueDistinctActor*);
 /* Shared native ObjectVT may be a source-specific dispatcher; provider
    must independently prove exact subtype/source virtual routing. */
 bool(*owns_distinct_dispatch)(void*,const MarvelProductPrologueDistinctActor*);
 bool(*owns_actual_layer_visit)(void*,const MarvelProductPrologueDistinctActor*,MarvelPrologueDistinctVisit,unsigned round);
 bool(*owns_actual_registry_member)(void*,const MarvelProductPrologueDistinctActor*);
 /* Exact existing actual inherited Enemy base virtual execution, not
    a second stock vtable or generic actor. R70 owns BreakableSpawner Init
    and Reset including the actual base calls; its provider must not
    re-enter this adapter through the same virtual method. */
 bool(*enemy_init)(void*,MarvelProductPrologueDistinctActor*);
 bool(*enemy_reset)(void*,MarvelProductPrologueDistinctActor*);
 bool(*inherited_post_reset)(void*,MarvelProductPrologueDistinctActor*);
} MarvelProductPrologueDistinctOps;
struct MarvelProductPrologueDistinctActor {
 const MarvelProductPrologueDistinctOps*ops;
 const MarvelStage01TypedCatalog*catalog;
 const MarvelStage01TypedActor*typed;
 const void*actual_stage_owner;
 Scene*scene;
 SceneObject*body;
 const ObjectVT*vt;
 MarvelProductEnemyGrabberSource*grabber;
 MarvelBreakableSpawnerSource*spawner;
 uint64_t context,stage_ticket,scene_id,member,incarnation;
 size_t source_ordinal;
 unsigned resets,post_resets;
 MarvelPrologueDistinctVisit phase;
 bool prepared,attached,initialized,failed;
};
bool marvel_product_prologue_distinct_prepare(MarvelProductPrologueDistinctActor*,const MarvelProductPrologueDistinctOps*,const MarvelStage01TypedCatalog*,size_t,const void*,Scene*,SceneObject*,uint64_t,uint64_t,uint64_t,uint64_t,uint64_t);
bool marvel_product_prologue_distinct_attach_enemy(MarvelProductPrologueDistinctActor*,MarvelProductEnemyGrabberSource*,const MarvelProductEnemyGrabberOps*);
bool marvel_product_prologue_distinct_attach_spawner(MarvelProductPrologueDistinctActor*,MarvelBreakableSpawnerSource*,const MarvelBreakableSpawnerOps*,MarvelBreakableSpawnRef*,size_t,uint8_t(*)[16],size_t,MarvelBreakableSpawnRef*,size_t);
bool marvel_product_prologue_distinct_init(MarvelProductPrologueDistinctActor*);
bool marvel_product_prologue_distinct_reset(MarvelProductPrologueDistinctActor*,unsigned);
bool marvel_product_prologue_distinct_post_reset(MarvelProductPrologueDistinctActor*,unsigned);
#endif
#endif
