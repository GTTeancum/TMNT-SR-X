
#ifndef MARVEL_PRODUCT_RENDER_PRIORITY_SOURCE_H
#define MARVEL_PRODUCT_RENDER_PRIORITY_SOURCE_H
#include "cooked_scene_read.h"
#ifdef TMNX_MARVEL_PROLOGUE_PRIORITY_SOURCE
struct MarvelProductNativePlatformCtor;
struct MarvelProductBootRenderer;
struct MarvelProductBootRendererPriority;
struct MarvelPrologueRenderList;
struct Scene;
typedef struct MarvelProductPrioritySource MarvelProductPrioritySource;
typedef struct MarvelProductPrioritySourceOps {
 void *ctx;
 /* Real source #15537 after ButtonRender.Init and before #18628 Load;
    actual ContextManager.Load<Paris.Engine.Data.RenderPriorityList>(true,false). */
 bool (*owns_load_current)(void*,const MarvelProductPrioritySource*);
 /* Read existing actual source typed list/cached ObjectCacheItem and its
    retained RenderPriorityInfo objects, not a second file read or fake list. */
 bool (*read_loaded_list)(void*,const MarvelProductPrioritySource*,MarvelCookedBytes,const void**,uint64_t*);
 bool (*owns_loaded_list)(void*,const MarvelProductPrioritySource*,const void*,uint64_t,MarvelCookedBytes,const struct MarvelProductBootRendererPriority*,size_t);
} MarvelProductPrioritySourceOps;
struct MarvelProductPrioritySource {
 const MarvelProductPrioritySourceOps *ops;
 const void *typed_list;
 uint64_t cache_item;
 struct MarvelProductNativePlatformCtor *platform;
 struct MarvelProductBootRenderer *renderer;
 /* Actual source #18626 List and Dictionary native backings are distinct,
    both retain the same already-loaded RenderPriorityInfo rows. */
 const struct MarvelProductBootRendererPriority *list[256],*dictionary[256],*default_info;
 float values[256],step;
 MarvelCookedBytes source,engine_shadow;
 uint64_t generation,identity,list_identity,dictionary_identity,renderer_identity;
 size_t count,dict_count,assignments;
 bool constructed,bound,load_current_seen,ready,failed;
};
typedef enum {MPSP_REF_CTOR=1,MPSP_REF_SET_ID,MPSP_REF_GET_INFO} MarvelPriorityRefVisit;
typedef struct MarvelProductPriorityRef MarvelProductPriorityRef;
typedef struct MarvelProductPriorityRefOps {
 void *ctx;
 bool (*owns_visit)(void*,const MarvelProductPriorityRef*,MarvelPriorityRefVisit);
 /* Source property setter #18610 / #9158, actual retained ID value,
    exact source RaisePropertyChanged("ID") including actual null normalization. */
 bool (*publish_id)(void*,MarvelProductPriorityRef*,MarvelCookedBytes);
} MarvelProductPriorityRefOps;
struct MarvelProductPriorityRef {
 const MarvelProductPriorityRefOps *ops;
 const void *owner;
 const MarvelProductPrioritySource *manager;
 MarvelCookedBytes id;
 const struct MarvelProductBootRendererPriority *info;
 uint64_t incarnation,identity;
 bool constructed,cached,failed;
};
typedef enum {MPSP_ACTOR_NORMAL=1,MPSP_ACTOR_FLAT,MPSP_TILE_NORMAL,MPSP_TILE_FLAT,MPSP_SHADOW} MarvelPriorityQueryKind;
typedef struct MarvelProductPriorityQuery {
 const struct MarvelPrologueRenderList *list;
 const void *owner;
 uint64_t incarnation;
 MarvelPriorityQueryKind kind;
} MarvelProductPriorityQuery;
typedef struct MarvelProductPriorityQueryOps {
 void *ctx;
 /* Exact original virtual method occurrence for this current source sublayer,
    #9512/#9513 or #16646/#16647; no wrong-class base dispatch. */
 bool (*owns_query)(void*,const MarvelProductPrioritySource*,const MarvelProductPriorityQuery*);
 /* Real Renderer.GetSingleton.PriorityManager getter, same process owner. */
 bool (*manager_getter)(void*,const MarvelProductPriorityQuery*,const MarvelProductPrioritySource**);
 bool (*actor_priority)(void*,const MarvelProductPriorityQuery*,bool override,MarvelProductPriorityRef**);
 bool (*tile_priority)(void*,const MarvelProductPriorityQuery*,MarvelProductPriorityRef**);
 bool (*inside_pit)(void*,const MarvelProductPriorityQuery*,bool*);
 bool (*active_scene)(void*,const MarvelProductPriorityQuery*,const struct Scene**);
 bool (*disable_pit)(void*,const MarvelProductPriorityQuery*,const struct Scene*,bool*);
 bool (*actor_scene)(void*,const MarvelProductPriorityQuery*,const struct Scene**);
 bool (*scene_is3d)(void*,const MarvelProductPriorityQuery*,const struct Scene*,bool*);
 bool (*render_y)(void*,const MarvelProductPriorityQuery*,float*);
 bool (*playfield_height)(void*,const MarvelProductPriorityQuery*,const struct Scene*,float*);
 /* Actual EngineSettings.ShadowPriority source getter in #16373. */
 bool (*shadow_key)(void*,const MarvelProductPriorityQuery*,MarvelCookedBytes*);
} MarvelProductPriorityQueryOps;
bool marvel_product_priority_source_ctor(MarvelProductPrioritySource*,struct MarvelProductNativePlatformCtor*);
bool marvel_product_priority_source_owns_ctor(const MarvelProductPrioritySource*,const struct MarvelProductNativePlatformCtor*);
bool marvel_product_priority_source_bind(MarvelProductPrioritySource*,struct MarvelProductBootRenderer*,const MarvelProductPrioritySourceOps*);
bool marvel_product_priority_source_load_current(MarvelProductPrioritySource*);
bool marvel_product_priority_source_init(MarvelProductPrioritySource*,MarvelCookedBytes);
bool marvel_product_priority_source_ready(const MarvelProductPrioritySource*);
bool marvel_product_priority_ref_ctor(MarvelProductPriorityRef*,const MarvelProductPriorityRefOps*,const MarvelProductPrioritySource*,const void*,uint64_t,uint64_t,MarvelCookedBytes);
bool marvel_product_priority_ref_set_id(MarvelProductPriorityRef*,MarvelCookedBytes);
bool marvel_product_priority_query(MarvelProductPrioritySource*,const MarvelProductPriorityQueryOps*,const MarvelProductPriorityQuery*,float*);
#endif
#endif
