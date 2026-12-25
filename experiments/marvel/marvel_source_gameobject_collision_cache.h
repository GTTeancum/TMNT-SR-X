#ifndef MARVEL_SOURCE_GAMEOBJECT_COLLISION_CACHE_H
#define MARVEL_SOURCE_GAMEOBJECT_COLLISION_CACHE_H
#include "marvel_source_collision_cache.h"
#include "marvel_stage01_source_registry.h"
/* Original _invalidatedObjects HashSet of source GameObject2d references,
 * distinct from _invalidatedRigidBodies. Actual static Texture logical
 * source carrier has no native SceneObject; native physical references
 * retain their source allocation/incarnation independently of GUID rebind. */
typedef struct MarvelSourceGameObjectRef {
 SceneObject *physical;
 const MarvelStage01TypedActor *texture;
 size_t texture_ordinal;
 uint64_t lifetime,room_generation;
 const ColorOverlay *overlay; /* exact native logical carrier, not SceneObject */
} MarvelSourceGameObjectRef;
typedef struct MarvelSourceGameObjectState {
 bool active,authority,is_player,local_players_authoritative,has_dynamic_boxes,has_body;
 MarvelSourceCollisionBodyRef body;
} MarvelSourceGameObjectState;
typedef struct MarvelSourceGameObjectCacheOps {
 void *ctx;
 /* Actual stable source allocation lifetime for a pooled/external
  * (admitted OR withdrawn) physical source object. Authored nonpool
  * objects use original retained native membership incarnation.
  * Keep native source allocation alive until original cache removal. */
 bool (*read_actual_allocation_lifetime)(void*,const SceneObject*,uint64_t*);
 /* Exact actual source virtual role/body/authority/Active/box state. */
 bool (*read_physical)(void*,const MarvelSourceGameObjectRef*,MarvelSourceGameObjectState*);
 bool (*read_texture_active_authority)(void*,const MarvelSourceGameObjectRef*,bool*,bool*);
 bool (*default_type)(void*,const MarvelSourceGameObjectRef*,bool attack,uint32_t*);
 bool (*box_count)(void*,const MarvelSourceGameObjectRef*,bool attack,size_t*);
 bool (*box_type)(void*,const MarvelSourceGameObjectRef*,bool attack,size_t,uint32_t*);
 bool (*box_empty)(void*,const MarvelSourceGameObjectRef*,bool attack,size_t,bool original_true,bool*);
} MarvelSourceGameObjectCacheOps;
typedef struct MarvelSourceOverlayCollisionOps {
 void *ctx;
 bool (*owns_actual_overlay)(void*,const MarvelStage01SourceRegistry*,const ColorOverlay*,uint64_t);
 bool (*read_active_authority)(void*,const MarvelStage01SourceRegistry*,const ColorOverlay*,uint64_t,bool*,bool*);
} MarvelSourceOverlayCollisionOps;
typedef struct MarvelSourceGameObjectList {
 MarvelSourceGameObjectRef *rows;
 size_t count,capacity;
} MarvelSourceGameObjectList;
typedef struct MarvelSourceGameObjectCollisionCache {
 const MarvelStage01SourceRegistry *registry;
 const Scene *scene;
 uint64_t room_generation,update_visits,reset_visits;
 const MarvelSourceGameObjectCacheOps *ops;
 const MarvelSourceOverlayCollisionOps *overlay_ops;
 MarvelSourceCollisionCache *bodies;
 MarvelSourceGameObjectRef *storage;
 MarvelSourceGameObjectList invalidated,defender,enemy,friendly,attacker;
 bool prepared,failed,updating,reset_only;
} MarvelSourceGameObjectCollisionCache;
bool marvel_source_gameobject_collision_prepare(MarvelSourceGameObjectCollisionCache*,const MarvelStage01SourceRegistry*,
 const MarvelSourceGameObjectCacheOps*,size_t capacity);
/* Explicit isolated class diagnostic only: real pending source logical
 * invalidation and Reset lists. Attack query remains unavailable, NOT
 * a fake empty source geometry result. */
bool marvel_source_gameobject_collision_prepare_reset_only(MarvelSourceGameObjectCollisionCache*,const MarvelStage01SourceRegistry*,
 const MarvelSourceGameObjectCacheOps*,size_t capacity);
bool marvel_source_gameobject_collision_bind_bodies(MarvelSourceGameObjectCollisionCache*,MarvelSourceCollisionCache*);
bool marvel_source_gameobject_collision_bind_overlays(MarvelSourceGameObjectCollisionCache*,const MarvelSourceOverlayCollisionOps*);
bool marvel_source_gameobject_invalidate_overlay(MarvelSourceGameObjectCollisionCache*,const ColorOverlay*,uint64_t actual_allocation,bool disable);
/* Original InvalidateGameObject early DisableInvalidate exit. All actual
 * Stage01 scene classes inherit source CanBeTreatedByCollisionManager=true
 * (MenuObject override is not a room class). */
bool marvel_source_gameobject_invalidate_physical(MarvelSourceGameObjectCollisionCache*,SceneObject*,bool disable);
bool marvel_source_gameobject_invalidate_texture(MarvelSourceGameObjectCollisionCache*,size_t actual_source_ordinal,bool disable);
/* Original CollisionManager.Reset clears attack/defender lists, NOT the
 * pending GameObject invalidations. UpdateAttackCache is a distinct
 * reached attack/query boundary, never called just because body Tick. */
bool marvel_source_gameobject_collision_reset_lists(MarvelSourceGameObjectCollisionCache*);
bool marvel_source_gameobject_update_attack_cache(MarvelSourceGameObjectCollisionCache*);
void marvel_source_gameobject_collision_release(MarvelSourceGameObjectCollisionCache*);
#endif

