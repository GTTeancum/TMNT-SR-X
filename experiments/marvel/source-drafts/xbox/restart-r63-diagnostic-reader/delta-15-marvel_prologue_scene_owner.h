#ifndef MARVEL_PROLOGUE_SCENE_OWNER_H
#define MARVEL_PROLOGUE_SCENE_OWNER_H
#include "marvel_product_scene_open_owner.h"
#include "marvel_product_prologue_layer.h"
#include "marvel_prologue_collision_manager.h"
#include "marvel_prologue_native_map_owner.h"
#include "marvel_prologue_character_body_domain.h"
#include "marvel_prologue_scene_content_load.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelPrologueSceneOwner MarvelPrologueSceneOwner;
typedef enum MarvelPrologueSceneVisit {
 MPS_CTOR=1,MPS_READ_EMIT,MPS_REGISTRY_CLEAR,MPS_SET_SCENE,MPS_READ_COLLECTION,MPS_HUD_TYPE,MPS_HUD_INIT,MPS_COLLISION_INIT,MPS_MAP_BIND,MPS_INVALID_HEIGHT,MPS_INVALIDATE_OBJECT,MPS_COLLISION_LOGICAL_RESET,MPS_BODY_CTOR,MPS_BODY_LINK,MPS_TYPE_QUERY,MPS_RESET_TYPE_CACHE
} MarvelPrologueSceneVisit;
/* Original separate source ctor allocations. Actual native list objects
   are embedded stable owners; backing storage grows only on real Add. */
typedef enum MarvelPrologueSceneCollectionKind {
 MPS_SPAWN_DISABLERS=1,MPS_GO_LIST,MPS_PLAYERS,MPS_GET_OBJECT_CACHE,MPS_SPAWN_FAILSAFE,MPS_GO_FOLDER,MPS_REGISTRY,MPS_UNTAGGED,MPS_GAME_CAMERAS,MPS_GROUPS,MPS_GROUPS_BY_TYPES,
 MPS_COLLISION_MANAGER,MPS_ACTIVE_RIGID,MPS_INVALID_RIGID,MPS_ATTACKER_CACHE,MPS_DEFENDER_CACHE,MPS_ENEMY_CACHE,MPS_FRIENDLY_CACHE,MPS_INVALID_OBJECTS,MPS_VICTIM_BOXES,MPS_NEED_TEST,MPS_COLLISION_TYPES
} MarvelPrologueSceneCollectionKind;
typedef struct MarvelPrologueSceneList {
 void *rows;size_t count,capacity,element_size;uint64_t identity;
} MarvelPrologueSceneList;
typedef struct MarvelPrologueSceneRegistryEntry {
 const void *object; /* actual source GameObject2d carrier, not authored id */
 SceneObject *native; /* null for actual separately owned logical object */
 uint64_t incarnation;
 MarvelCookedGuid id;
} MarvelPrologueSceneRegistryEntry;
typedef struct MarvelPrologueSceneObjectRef {
 const void *object;
 SceneObject *native;
 uint64_t incarnation;
} MarvelPrologueSceneObjectRef;
typedef struct MarvelPrologueSceneTypeCache {
 const void *actual_type;
 MarvelPrologueSceneList objects;
 bool updated;
} MarvelPrologueSceneTypeCache;
typedef struct MarvelPrologueSceneBodyEntry {
 const MarvelProloguePhysicalCharacter*actor;
 const MarvelStage01NativeCommonActor*body;
 MarvelPrologueSceneObjectRef owner;
 uint64_t allocation,linked_children_identity;
 MarvelPrologueSceneList linked_children;
} MarvelPrologueSceneBodyEntry;
typedef struct MarvelPrologueSceneOwnerOps {
 void*ctx;
 /* Genuine original #2307 LoadContent of the exact named Prologue Scene,
    during actual R79 Stage source Init and same Load ticket. Callback
    checks current real source root, not native shape or selected hero. */
 bool(*owns_visit)(void*,const MarvelPrologueSceneOwner*,MarvelPrologueSceneVisit);
 bool(*retain_scene_allocation)(void*,MarvelPrologueSceneOwner*,Scene*,uint64_t*,uint64_t*);
 bool(*owns_scene_allocation)(void*,const MarvelPrologueSceneOwner*,const Scene*,uint64_t,uint64_t);
 bool(*retain_collection)(void*,MarvelPrologueSceneOwner*,MarvelPrologueSceneCollectionKind,const void*,uint64_t*);
 bool(*owns_collection)(void*,const MarvelPrologueSceneOwner*,MarvelPrologueSceneCollectionKind,const void*,uint64_t);
 /* True source external constructors in original order; no guessed
    ContextObject channel/GOFolder or DefaultHUD type. */
 bool(*construct_go_folder)(void*,MarvelPrologueSceneOwner*,const void**);
 bool(*construct_context_base)(void*,MarvelPrologueSceneOwner*,uint64_t*);
 bool(*read_default_hud)(void*,MarvelPrologueSceneOwner*,MarvelCookedBytes*);
 bool(*construct_hud)(void*,MarvelPrologueSceneOwner*,MarvelCookedBytes,const void**,uint64_t*);
 bool(*owns_hud)(void*,const MarvelPrologueSceneOwner*,const void*,uint64_t,MarvelCookedBytes);
 bool(*uninit_hud)(void*,MarvelPrologueSceneOwner*,const void*);
 bool(*init_hud)(void*,MarvelPrologueSceneOwner*,const void*);
 bool(*read_editor)(void*,bool*);
 bool(*read_static_empty_pixel)(void*,const void**,uint64_t*);
 bool(*load_static_empty_pixel)(void*,MarvelCookedBytes,bool,bool,const void**,uint64_t*);
 bool(*owns_empty_pixel)(void*,const void*,uint64_t);
 /* Actual source object identity and current #9360 getter/setter, not
    port Character.scene pointer set during native append. */
 bool(*read_item_source)(void*,const MarvelPrologueSceneOwner*,const MarvelPrologueLayerItem*,MarvelPrologueSceneObjectRef*);
 bool(*owns_source_object)(void*,const MarvelPrologueSceneOwner*,const MarvelPrologueSceneObjectRef*);
 bool(*read_source_scene)(void*,const MarvelPrologueSceneObjectRef*,const Scene**);
 bool(*store_source_scene)(void*,const MarvelPrologueSceneObjectRef*,Scene*);
 bool(*read_source_id)(void*,const MarvelPrologueSceneObjectRef*,MarvelCookedGuid*); /* actual #9344, no fabricated guid */
 bool(*store_source_id)(void*,const MarvelPrologueSceneObjectRef*,MarvelCookedGuid);
 /* Actual logical cache invalidation global static flag source, R74. */
 bool(*read_disable_invalidate)(void*,bool*);
 bool(*read_can_be_treated)(void*,const MarvelPrologueSceneObjectRef*,bool*);
 /* Actual same original static HeightmapInfo.Invalid object, constructor
    #13485 independently retained by root and reached #16554 null branch. */
 bool(*read_invalid_height)(void*,const void**,MarvelCookedHeight*);
 bool(*owns_invalid_height)(void*,const void*);
 /* Actual original #13574 body and LinkedChildren ctor allocation,
    distinct actual source incarnation, same physical Actor2d body. */
 bool(*retain_body_allocation)(void*,MarvelPrologueSceneOwner*,const MarvelProloguePhysicalCharacter*,const MarvelStage01NativeCommonActor*,MarvelPrologueSceneBodyEntry*,uint64_t*,uint64_t*);
 bool(*owns_body_allocation)(void*,const MarvelPrologueSceneOwner*,const MarvelPrologueSceneBodyEntry*);
 /* Actual CLR Type source identity and isinst, independently qualified
    at original generic #13226. Cache object retains exact native list. */
 bool(*owns_query_type)(void*,const MarvelPrologueSceneOwner*,const void*);
 bool(*source_is_instance)(void*,const MarvelPrologueSceneObjectRef*,const void*,bool*);
 bool(*retain_type_cache)(void*,const MarvelPrologueSceneOwner*,MarvelPrologueSceneTypeCache*,uint64_t*);
 bool(*owns_type_cache)(void*,const MarvelPrologueSceneOwner*,const MarvelPrologueSceneTypeCache*);

} MarvelPrologueSceneOwnerOps;
struct MarvelPrologueSceneOwner {
 const MarvelPrologueSceneOwnerOps*ops;
 const void*stage_owner;
 const MarvelPrologueSceneContentLoad*diagnostic_content;
 uint64_t diagnostic_visit,diagnostic_cache_item;
 uint64_t context,ticket,scene_id,generation,source_lifetime,native_lifetime,base_context_identity;
 Scene*scene;
 MarvelProductSceneOpenOwner*open;
 MarvelProductSceneOpenRef open_ref;
 SDL_mutex*go_mutex,*registry_mutex,*collision_mutex;
 MarvelPrologueSceneList collections[MPS_COLLISION_TYPES+1];
 const void*go_folder,*hud,*empty_pixel;
 uint64_t hud_identity,empty_pixel_identity;
 MarvelCookedBytes source_key,hud_type,playfield_path,base_name,name;
 float offset_x,offset_y,speed_ratio;
 uint8_t background_color[4],camera_type;
 bool editor_lock_base,editor_fake_perspective,editor_lock_camera,can_cleanup_removed_players,ready,forced_tint_present;
 MarvelProductPrologueLayer*layer;
 MarvelSourceCollisionCache body_cache;
 MarvelPrologueSceneBodyEntry *bodies;size_t body_count,body_capacity;
 MarvelPrologueCollisionManager collision;
 uint16_t type_keys[13];MarvelSourceCollisionList*type_lists[13];size_t type_count;
 MarvelProloguePlayfieldRuntime*playfield;MarvelPrologueNativeMapOwner*map_owner;
 unsigned ctor_step,registry_clear_visits,hud_init_visits,constructor_active_writes;
 bool prepared,constructing,constructed,failed,diagnostic,diagnostic_prefix_read;
};
bool marvel_prologue_scene_construct(MarvelPrologueSceneOwner*,const MarvelPrologueSceneOwnerOps*,const void*,uint64_t,uint64_t,uint64_t,uint64_t,MarvelCookedBytes,MarvelProductSceneOpenOwner*,const MarvelSourceCollisionCacheOps*,size_t);
/* Explicit distinct real ContentManager #2307 constructor only. No
   Stage owner/ticket/SceneId, no R79 Init/Reset/reader promotion. */
bool marvel_prologue_scene_construct_diagnostic(MarvelPrologueSceneOwner*,const MarvelPrologueSceneOwnerOps*,const MarvelPrologueSceneContentLoad*,MarvelProductSceneOpenOwner*,const MarvelSourceCollisionCacheOps*,size_t,const void**);
bool marvel_prologue_scene_owns_diagnostic_lifetime(const MarvelPrologueSceneOwner*,const MarvelPrologueSceneContentLoad*,const void*);
bool marvel_prologue_scene_owns_diagnostic_constructor(const MarvelPrologueSceneOwner*,const MarvelPrologueSceneContentLoad*,const void*);
/* Exact scalar prefix #2307 only, inside genuine R57 scope3. A success
   is NOT complete source Read; physical row0 onward still required. */
bool marvel_prologue_scene_diagnostic_read_prefix(MarvelPrologueSceneOwner*,const MarvelPrologueSceneContentLoad*,const MarvelStage01TypedCatalog*,const MarvelCookedSceneData*,void*,bool(*read_actual_raw_data_mode)(void*,bool*));
bool marvel_prologue_scene_store_constructor_active(MarvelPrologueSceneOwner*,MarvelProductSceneOpenOwner*,const MarvelProductSceneOpenRef*);
bool marvel_prologue_scene_bind_layer(MarvelPrologueSceneOwner*,MarvelProductPrologueLayer*);
const void*marvel_prologue_scene_actual_go_list(const MarvelPrologueSceneOwner*);
bool marvel_prologue_scene_append_data(MarvelPrologueSceneOwner*,MarvelProductPrologueLayer*,const MarvelPrologueLayerItem*);
bool marvel_prologue_scene_read_count(const MarvelPrologueSceneOwner*,const MarvelProductPrologueLayer*,size_t*);
bool marvel_prologue_scene_read_item(const MarvelPrologueSceneOwner*,const MarvelProductPrologueLayer*,size_t,MarvelPrologueLayerItem*);
bool marvel_prologue_scene_find_data_by_id(MarvelPrologueSceneOwner*,MarvelCookedGuid,MarvelPrologueLayerItem*,bool*);
bool marvel_prologue_scene_query_type(MarvelPrologueSceneOwner*,const void*,const MarvelPrologueSceneTypeCache**);
bool marvel_prologue_scene_reset_type_cache(MarvelPrologueSceneOwner*);
bool marvel_prologue_scene_clear_registry(MarvelPrologueSceneOwner*);
bool marvel_prologue_scene_set_scene_item(MarvelPrologueSceneOwner*,const MarvelPrologueLayerItem*);
bool marvel_prologue_scene_owns_registered_item(MarvelPrologueSceneOwner*,const MarvelPrologueLayerItem*);
bool marvel_prologue_scene_resolve(MarvelPrologueSceneOwner*,MarvelCookedGuid,MarvelPrologueSceneRegistryEntry*,bool*);
bool marvel_prologue_scene_set_hud_type(MarvelPrologueSceneOwner*,MarvelCookedBytes);
bool marvel_prologue_scene_init_hud(MarvelPrologueSceneOwner*);
bool marvel_prologue_scene_register_character_body(MarvelPrologueSceneOwner*,const MarvelProloguePhysicalCharacter*,MarvelStage01NativeCommonActor*);
bool marvel_prologue_scene_read_character_body(MarvelPrologueSceneOwner*,const MarvelPrologueCharacterBodyDomain*,const MarvelProloguePhysicalCharacter*,const MarvelStage01NativeCommonActor**,uint64_t*,const Scene**);
bool marvel_prologue_scene_body_contains_link(MarvelPrologueSceneOwner*,const MarvelProloguePhysicalCharacter*,const MarvelProloguePhysicalCharacter*,bool*);
bool marvel_prologue_scene_body_attach_link(MarvelPrologueSceneOwner*,const MarvelProloguePhysicalCharacter*,MarvelProloguePhysicalCharacter*);
bool marvel_prologue_scene_body_cleanup_links(MarvelPrologueSceneOwner*,const MarvelProloguePhysicalCharacter*);
bool marvel_prologue_scene_bind_collision(MarvelPrologueSceneOwner*,const MarvelPrologueCollisionManagerOps*);
bool marvel_prologue_scene_clear_type_dictionary(MarvelPrologueSceneOwner*,const MarvelPrologueCollisionManager*);
bool marvel_prologue_scene_add_type_list(MarvelPrologueSceneOwner*,const MarvelPrologueCollisionManager*,uint16_t,MarvelSourceCollisionList*);
bool marvel_prologue_scene_owns_type_dictionary(MarvelPrologueSceneOwner*,const MarvelPrologueCollisionManager*,const uint16_t*,MarvelSourceCollisionList*const*,size_t);
bool marvel_prologue_scene_invalidate_object(MarvelPrologueSceneOwner*,const MarvelPrologueSceneObjectRef*);
bool marvel_prologue_scene_read_logical_pending(MarvelPrologueSceneOwner*,const MarvelPrologueCollisionManager*,size_t*);
bool marvel_prologue_scene_clear_logical_list(MarvelPrologueSceneOwner*,const MarvelPrologueCollisionManager*,MarvelPrologueLogicalList);
bool marvel_prologue_scene_owns_cleared_logical_list(MarvelPrologueSceneOwner*,const MarvelPrologueCollisionManager*,MarvelPrologueLogicalList);
bool marvel_prologue_scene_bind_map(MarvelPrologueSceneOwner*,MarvelProloguePlayfieldRuntime*,MarvelPrologueNativeMapOwner*);
bool marvel_prologue_scene_read_invalid_height(MarvelPrologueSceneOwner*,MarvelCookedHeight*);
#endif
#endif
