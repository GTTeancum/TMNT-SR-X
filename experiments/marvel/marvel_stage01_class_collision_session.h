#ifndef MARVEL_STAGE01_CLASS_COLLISION_SESSION_H
#define MARVEL_STAGE01_CLASS_COLLISION_SESSION_H
#include "marvel_stage01_joint_room_scope.h"
#include "marvel_stage01_logical_invalidation_owner.h"
#include "marvel_stage01_sound_trigger_body_owner.h"
#include "marvel_stage01_newspaper_product_owner.h"
#include "marvel_level01_full_visibility.h"
#include "marvel_stage01_class_hero_session.h"
/* Actual complete local source Scene layer diagnostic, NOT production
 * selected Story/Scene publication or physics Tick. */
typedef struct MarvelStage01ClassCollisionSession {
    MarvelStage01JointRoomScope *joint;
    MarvelStage01ClassLocalScope *scope;
    MarvelStage01NewspaperProductOwner *newspaper;
    MarvelStage01SoundOps *sound;
    uint64_t *serial;
    MarvelStage01LogicalInvalidationOwner logical;
    MarvelSourceGameObjectCacheOps logical_ops;
    MarvelStage01CollisionDomain bodies;
    MarvelStage01SoundTriggerBodyOwner triggers;
    MarvelSourceCollisionFrameOps frame;
    MarvelSourceBodyCollisionStats stats,reset_stats,repeat_stats;
    size_t source_bodies,source_active,source_need_test,logical_pending,physical_pending,
        source_type[MARVEL_SOURCE_COLLISION_TYPE_BITS],source_direct11_visits;
    /* Readback only, never used for source admission. Optional progress
     * words [stage,source ordinal+1 or UINT32_MAX,native kind,logical
     * pending,body refs,enabled,tests,contacts]. */
    volatile uint32_t *progress;
    uint32_t diagnostic_stage,diagnostic_source_ordinal,diagnostic_kind;
    MarvelStage01ClassHeroSession *attached_hero;
    MarvelSourceCollisionBodyRef attached_ref;
    size_t tick_active,tick_need_test,tick_body_pending,tick_logical_pending;
    float scoped_tick_dt;
    uint64_t tick_visits,repeat_reset_visits;
    size_t repeat_pending_before,repeat_pending_after,repeat_body_pending_before,repeat_body_pending_after,repeat_active,repeat_need_test;
    size_t repeat_current_physical,repeat_withdrawn_logical,repeat_sources,repeat_expected_active,repeat_expected_need_test,
        repeat_expected_type[MARVEL_SOURCE_COLLISION_TYPE_BITS];
    bool configured,prepared,completed,failed,hero_bound,hero_tick_complete,repeat_reset_complete;
} MarvelStage01ClassCollisionSession;
/* Configure before real joint preparation; Wave invokes prepare callback
 * after same source Eager/loose/Newspaper setup before all Construct. */
bool marvel_stage01_class_collision_configure(MarvelStage01ClassCollisionSession*,MarvelStage01JointRoomScope*,uint64_t*);
bool marvel_stage01_class_collision_prepare(void*,MarvelStage01ClassLocalScope*,MarvelStage01SoundOps*,MarvelStage01NewspaperProductOwner*);
bool marvel_stage01_class_collision_texture(void*,const MarvelStage01ClassLocalScope*,size_t);
bool marvel_stage01_class_collision_finish(void*,MarvelStage01ClassLocalScope*,const MarvelLevel01FullVisibilityRecord*);
/* Actual second source Scene.Reset after real registry rebind, dynamic
 * Unspawn, reverse Reset/PostReset, forward visibility and source collision
 * phase. Same real caches/lifetimes; no pending list synthesis. */
bool marvel_stage01_class_collision_repeat_reset(MarvelStage01ClassCollisionSession*,MarvelStage01ClassLocalScope*,uint64_t,
 void*,bool(*owns_actual_collision_phase)(void*,const MarvelStage01ClassLocalScope*,uint64_t),uint64_t*out_visits);
/* Separate original CollisionManager.Tick diagnostic, after actual class
 * SpawnObject and before isolated Player.PostTick. No selected player or
 * entire GameObjectLayer.Tick/attack-cache test claim. */
bool marvel_stage01_class_collision_bind_attached_hero(void*,MarvelStage01ClassLocalScope*,MarvelStage01ClassHeroSession*);
bool marvel_stage01_class_collision_tick_with_hero(void*,MarvelStage01ClassLocalScope*,MarvelStage01ClassHeroSession*);
#endif

