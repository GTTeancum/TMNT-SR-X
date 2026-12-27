#ifndef MARVEL_PRODUCT_PROLOGUE_LAYER_H
#define MARVEL_PRODUCT_PROLOGUE_LAYER_H
#include "marvel_product_prologue_distinct_actor.h"
#include "marvel_prologue_scene_content_load.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelProductPrologueLayer MarvelProductPrologueLayer;
typedef struct MarvelPrologueLayerItem {
 const void *data; /* actual GameObjectData occurrence, not authored GUID */
 SceneObject *body;
 const MarvelStage01TypedActor *typed; /* NULL for genuine runtime-only row */
 MarvelProductPrologueDistinctActor *distinct;
 uint64_t member,incarnation;
 bool saveable,pool_object;
} MarvelPrologueLayerItem;
typedef enum MarvelPrologueLayerVisit {
 MARVEL_PROLOGUE_LAYER_EMIT=1,MARVEL_PROLOGUE_LAYER_REGISTER,
 MARVEL_PROLOGUE_LAYER_INIT,MARVEL_PROLOGUE_LAYER_RESET
} MarvelPrologueLayerVisit;
typedef struct MarvelProductPrologueLayerOps {
 void *ctx;
 bool (*owns_visit)(void*,const MarvelProductPrologueLayer*,MarvelPrologueLayerVisit,unsigned);
 /* Prove actual concrete GameObject2d source type and native virtual dispatch,
    not merely an ObjectKind or the supplied typed row pointer. */
 bool (*owns_concrete_class)(void*,const MarvelProductPrologueLayer*,const MarvelPrologueLayerItem*);
 bool (*owns_item)(void*,const MarvelProductPrologueLayer*,const MarvelPrologueLayerItem*);
 bool (*read_count)(void*,const MarvelProductPrologueLayer*,size_t*);
 bool (*read_item)(void*,const MarvelProductPrologueLayer*,size_t,MarvelPrologueLayerItem*);
 /* #2159: actual data ctor, base reader, concrete reader and two setters;
    #2307 actual list Add. Storage/constructors are real source providers.
    No source GUID or native role substitution may be chosen here. */
 bool (*construct_data)(void*,MarvelProductPrologueLayer*,const MarvelStage01TypedActor*,const void**);
 bool (*read_concrete)(void*,MarvelProductPrologueLayer*,const MarvelStage01TypedActor*,const void*,MarvelPrologueLayerItem*);
 bool (*read_enemy_grabber)(void*,MarvelProductPrologueLayer*,const MarvelStage01TypedActor*,const void*,MarvelPrologueLayerItem*);
 bool (*read_breakable_spawner)(void*,MarvelProductPrologueLayer*,const MarvelStage01TypedActor*,const void*,MarvelPrologueLayerItem*);
 bool (*set_game_object)(void*,MarvelProductPrologueLayer*,const MarvelPrologueLayerItem*);
 bool (*set_empty_template)(void*,MarvelProductPrologueLayer*,const MarvelPrologueLayerItem*);
 bool (*append_data)(void*,MarvelProductPrologueLayer*,const MarvelPrologueLayerItem*);
 bool (*read_actual_scene_tail)(void*,MarvelProductPrologueLayer*); /* groups + scene tail */
 bool (*clear_registry)(void*,MarvelProductPrologueLayer*);
 bool (*set_scene)(void*,MarvelProductPrologueLayer*,const MarvelPrologueLayerItem*);
 bool (*attach_distinct)(void*,MarvelProductPrologueLayer*,const MarvelPrologueLayerItem*);
 bool (*owns_registered_item)(void*,const MarvelProductPrologueLayer*,const MarvelPrologueLayerItem*);
 bool (*base_init)(void*,MarvelProductPrologueLayer*);
 bool (*virtual_init)(void*,MarvelProductPrologueLayer*,const MarvelPrologueLayerItem*);
 bool (*base_reset)(void*,MarvelProductPrologueLayer*);
 bool (*clear_names_and_collision_bounds)(void*,MarvelProductPrologueLayer*);
 bool (*virtual_unspawn)(void*,MarvelProductPrologueLayer*,const MarvelPrologueLayerItem*);
 bool (*virtual_uninit)(void*,MarvelProductPrologueLayer*,const MarvelPrologueLayerItem*);
 bool (*remove_at)(void*,MarvelProductPrologueLayer*,size_t,const MarvelPrologueLayerItem*);
 bool (*virtual_reset)(void*,MarvelProductPrologueLayer*,const MarvelPrologueLayerItem*);
 bool (*virtual_post_reset)(void*,MarvelProductPrologueLayer*,const MarvelPrologueLayerItem*);
 bool (*read_needs_visibility)(void*,MarvelProductPrologueLayer*,const MarvelPrologueLayerItem*,bool*);
 bool (*update_visibility)(void*,MarvelProductPrologueLayer*,const MarvelPrologueLayerItem*);
 /* Actual #13169 source _goListMutex Monitor after Registry.ClearAll
    and before forward set_Scene. Both optional together for old fixtures. */
 bool (*begin_actual_registry_list)(void*,MarvelProductPrologueLayer*);
 bool (*end_actual_registry_list)(void*,MarvelProductPrologueLayer*);

} MarvelProductPrologueLayerOps;
struct MarvelProductPrologueLayer {
 const MarvelProductPrologueLayerOps *ops;
 const MarvelStage01TypedCatalog *catalog;
 const MarvelCookedSceneData *source_scene;
 const void *stage_owner,*scene_list,*gameobject_layer;
 const MarvelPrologueSceneContentLoad*diagnostic_content;const void*diagnostic_scene_object;
 Scene *scene;
 uint64_t context,stage_ticket,scene_id;
 size_t emitted;
 const MarvelStage01TypedActor *constructing_row;
 const MarvelPrologueLayerItem *current_item;
 size_t current_index;
 MarvelPrologueDistinctVisit distinct_visit;
 unsigned reset_round;
 MarvelPrologueLayerVisit phase;
 bool prepared,serialized,registered,initialized,failed,diagnostic;
};
bool marvel_product_prologue_layer_prepare(MarvelProductPrologueLayer*,const MarvelProductPrologueLayerOps*,const MarvelStage01TypedCatalog*,const MarvelCookedSceneData*,const void*,const void*,Scene*,uint64_t,uint64_t,uint64_t);
/* Exact standalone genuine R57 reader emission only, never register/
   Init/Reset or Stage ownership. Missing concrete rows stop source read. */
bool marvel_product_prologue_layer_prepare_diagnostic(MarvelProductPrologueLayer*,const MarvelProductPrologueLayerOps*,const MarvelStage01TypedCatalog*,const MarvelCookedSceneData*,const MarvelPrologueSceneContentLoad*,const void*,const void*,Scene*);
bool marvel_product_prologue_layer_bind_gameobject_layer(MarvelProductPrologueLayer*,const void*);
bool marvel_product_prologue_layer_owns_distinct_visit(const MarvelProductPrologueLayer*,const MarvelProductPrologueDistinctActor*,MarvelPrologueDistinctVisit,unsigned);
bool marvel_product_prologue_layer_emit(MarvelProductPrologueLayer*);
bool marvel_product_prologue_layer_register(MarvelProductPrologueLayer*);
bool marvel_product_prologue_gameobject_layer_init(MarvelProductPrologueLayer*);
bool marvel_product_prologue_gameobject_layer_reset(MarvelProductPrologueLayer*,unsigned);
#endif
#endif
