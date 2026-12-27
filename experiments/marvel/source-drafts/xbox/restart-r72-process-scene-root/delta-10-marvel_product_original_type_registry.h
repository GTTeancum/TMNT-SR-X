#ifndef MARVEL_PRODUCT_ORIGINAL_TYPE_REGISTRY_H
#define MARVEL_PRODUCT_ORIGINAL_TYPE_REGISTRY_H
#include "marvel_stage01_product_global_services.h"
/* Paris.ctor source static Type assignments. These are genuine source
 * metadata slots, NOT managed Type objects or an assertion that every
 * original class constructor is implemented. Later CreateInstance sites
 * require the exact corresponding native constructor and ownership. */
typedef enum MarvelProductOriginalTypeSlot {
    MARVEL_TYPE_PLAYER_INFO,MARVEL_TYPE_SAVE_GAME,MARVEL_TYPE_LOCAL_CONTROLLER,
    MARVEL_TYPE_NETWORK_CONTROLLER,MARVEL_TYPE_SCENE_INFO,MARVEL_TYPE_DAMAGE_INFO,
    MARVEL_TYPE_ATTACK_RESULT,MARVEL_TYPE_SLOT_COUNT
} MarvelProductOriginalTypeSlot;
typedef struct MarvelProductOriginalType {
    MarvelProductOriginalTypeSlot slot;
    uint32_t game_typedef,engine_backing_field;
    uint32_t engine_setter;
    const char *qualified_name;
} MarvelProductOriginalType;
typedef struct MarvelProductOriginalTypeFactory {
    void *ctx;
    /* Source CreateInstance is never inferred from a metadata store;
       actual constructor call site and arguments are independently owned. */
    bool (*owns_reached_create)(void*,const MarvelProductOriginalType*,const void*);
    bool (*construct)(void*,const MarvelProductOriginalType*,const void*,void**);
    bool (*owns_instance)(void*,const MarvelProductOriginalType*,const void*);
} MarvelProductOriginalTypeFactory;
typedef struct MarvelProductOriginalTypeRegistry MarvelProductOriginalTypeRegistry;
typedef struct MarvelProductSceneTypeStaticOps {
    void*ctx;
    /* Actual original Paris .ctor #36 0x2a1 first direct static write
       to Scene2d.SceneInfoType. CLR .cctor #13252 must complete first. */
    bool(*initialize)(void*,MarvelProductOriginalTypeRegistry*);
    bool(*owns)(void*,const MarvelProductOriginalTypeRegistry*);
} MarvelProductSceneTypeStaticOps;
struct MarvelProductOriginalTypeRegistry {
    MarvelProductGlobalServices*globals;
    const MarvelProductOriginalType*slots[MARVEL_TYPE_SLOT_COUNT];
    MarvelProductOriginalTypeFactory factories[MARVEL_TYPE_SLOT_COUNT];
    uint64_t generation,*serial,player_type_visit,scene_type_visit;
    size_t stores;
    bool prepared,failed;
    const MarvelProductSceneTypeStaticOps*scene_static;
    bool scene_static_inflight,scene_static_complete;
};
bool marvel_product_original_types_prepare(MarvelProductOriginalTypeRegistry*,MarvelProductGlobalServices*,uint64_t,uint64_t*);
/* Direct MarvelProductCtorLeaf visit/owns for actual PLAYER_TYPES/SCENE_TYPES. */
bool marvel_product_original_types_bind_scene_static(MarvelProductOriginalTypeRegistry*,const MarvelProductSceneTypeStaticOps*);
/* Exact original .cctor default TypeDef ParisEngine SceneInfo into the
   SAME source static slot later replaced by GameSceneInfo setter. */
bool marvel_product_original_types_scene_default(MarvelProductOriginalTypeRegistry*);
bool marvel_product_original_types_owns_scene_default(const MarvelProductOriginalTypeRegistry*);
bool marvel_product_original_types_ctor(void*,MarvelProductCtorStep,MarvelCookedBytes,uint64_t*);
bool marvel_product_original_types_owns(void*,MarvelProductCtorStep,uint64_t);
/* Native registry lookup of same actual static type slot. */
bool marvel_product_original_types_lookup(const MarvelProductOriginalTypeRegistry*,MarvelProductOriginalTypeSlot,const MarvelProductOriginalType**);
/* Bind concrete factory when native implementation is available, no generic
 * fallback for unimplemented classes. Binding does not construct. */
bool marvel_product_original_types_bind_factory(MarvelProductOriginalTypeRegistry*,MarvelProductOriginalTypeSlot,const MarvelProductOriginalTypeFactory*);
bool marvel_product_original_types_construct(MarvelProductOriginalTypeRegistry*,MarvelProductOriginalTypeSlot,const void*,void**);
#endif
