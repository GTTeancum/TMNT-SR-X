#ifndef MARVEL_STAGE01_PRODUCT_COLLISION_SESSION_H
#define MARVEL_STAGE01_PRODUCT_COLLISION_SESSION_H
#include "marvel_stage01_product_room_session.h"
#include "marvel_stage01_sound_trigger_body_owner.h"
#include "marvel_stage01_collision_domain.h"
#include "marvel_stage01_collision_reset_owner.h"
#include "marvel_stage01_logical_overlay_registry.h"
/* True original selected Room collision source owner, never isolated
 * class-only reset-only cache. Attack/defender virtual geometry and
 * source links are independently genuine providers. */
typedef struct MarvelStage01ProductCollisionSourceOps {
    void*ctx;
    bool(*read_dynamic_allocation)(void*,const SceneObject*,uint64_t*);
    bool(*read_original_object_flags)(void*,const MarvelSourceGameObjectRef*,bool*authority,bool*local_authority,bool*dynamic_boxes);
    bool(*owns_inserted_overlay)(void*,const MarvelSourceGameObjectRef*);
    bool(*read_texture_active)(void*,const MarvelSourceGameObjectRef*,bool*);
    bool(*default_type)(void*,const MarvelSourceGameObjectRef*,bool,uint32_t*);
    bool(*box_count)(void*,const MarvelSourceGameObjectRef*,bool,size_t*);
    bool(*box_type)(void*,const MarvelSourceGameObjectRef*,bool,size_t,uint32_t*);
    bool(*box_empty)(void*,const MarvelSourceGameObjectRef*,bool,size_t,bool,bool*);
    bool(*send_original_to)(void*,Scene*,SceneObject*,SceneObject*,int32_t);
    bool(*full_playfield)(void*,const Scene*,MarvelStage01CommonRuntimeActor*,float);
    bool(*linked_children)(void*,MarvelStage01CommonRuntimeActor*,float);
    bool(*test_original_attack_contacts)(void*,Scene*,MarvelSourceGameObjectCollisionCache*,float);
} MarvelStage01ProductCollisionSourceOps;
typedef struct MarvelStage01ProductCollisionSession {
    MarvelStage01RoomOwner *room;
    MarvelStage01SourceRegistry *registry;
    MarvelStage01ProductCommonOwner *common;
    MarvelStage01PickupEagerRuntime *pickup;
    MarvelStage01ProductCameraRuntime *camera;
    MarvelStage01SoundOps *sound;
    const MarvelStage01ProductCollisionSourceOps *source;
    MarvelStage01LogicalInvalidationOwner logical;
    MarvelSourceGameObjectCacheOps logical_ops;
    MarvelStage01CollisionDomain bodies;
    MarvelStage01SoundTriggerBodyOwner triggers;
    MarvelSourceCollisionFrameOps frame;
    MarvelSourceBodyCollisionStats stats;
    MarvelStage01LogicalOverlayRegistry*overlay_registry;
    MarvelSourceOverlayCollisionOps overlay_ops;
    MarvelStage01CollisionResetOwner original_reset;
    MarvelStage01CollisionResetReceipt reset_receipt;
    uint64_t *serial,reset_generation;
    size_t body_count,active_count,need_test_count,logical_pending,reset_visits,tick_visits,attack_visits;
    bool prepared,reset_done,failed;
} MarvelStage01ProductCollisionSession;
/* stable SoundOps.body_lifecycle=&session.triggers.lifecycle is supplied
 * before configuring actual RoomOwner storage; prepare at STAGED before shells. */
bool marvel_stage01_product_collision_prepare(MarvelStage01ProductCollisionSession*,MarvelStage01RoomOwner*,MarvelStage01SourceRegistry*,
    MarvelStage01ProductCommonOwner*,MarvelStage01PickupEagerRuntime*,MarvelStage01ProductCameraRuntime*,MarvelStage01SoundOps*,
    const MarvelStage01ProductCollisionSourceOps*,const MarvelStage01CollisionDomainHooks*,uint64_t*);
bool marvel_stage01_product_collision_bind_overlays(MarvelStage01ProductCollisionSession*,MarvelStage01LogicalOverlayRegistry*);
bool marvel_stage01_product_collision_overlay(void*,const MarvelStage01RoomOwner*,uint64_t,const ColorOverlay*);
bool marvel_stage01_product_collision_texture(void*,const MarvelStage01RoomOwner*,size_t);
bool marvel_stage01_product_collision_reset_visit(MarvelStage01ProductCollisionSession*,void*,bool(*)(void*,const Scene*,uint64_t,uint64_t));
bool marvel_stage01_product_collision_body_tick(MarvelStage01ProductCollisionSession*,float);
bool marvel_stage01_product_collision_attack_tick(MarvelStage01ProductCollisionSession*,float);
#endif
