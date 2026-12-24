#ifndef MARVEL_STAGE01_CLASS_COLLISION_SESSION_H
#define MARVEL_STAGE01_CLASS_COLLISION_SESSION_H
#include "marvel_stage01_joint_room_scope.h"
#include "marvel_stage01_logical_invalidation_owner.h"
#include "marvel_stage01_sound_trigger_body_owner.h"
#include "marvel_stage01_newspaper_product_owner.h"
#include "marvel_level01_full_visibility.h"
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
    MarvelSourceBodyCollisionStats stats;
    size_t source_bodies,source_active,source_need_test,logical_pending,physical_pending,
        source_type[MARVEL_SOURCE_COLLISION_TYPE_BITS],source_direct11_visits;
    /* Readback only, never used for source admission. Optional progress
     * words [stage,source ordinal+1 or UINT32_MAX,native kind,logical
     * pending,body refs,enabled,tests,contacts]. */
    volatile uint32_t *progress;
    uint32_t diagnostic_stage,diagnostic_source_ordinal,diagnostic_kind;
    bool configured,prepared,completed,failed;
} MarvelStage01ClassCollisionSession;
/* Configure before real joint preparation; Wave invokes prepare callback
 * after same source Eager/loose/Newspaper setup before all Construct. */
bool marvel_stage01_class_collision_configure(MarvelStage01ClassCollisionSession*,MarvelStage01JointRoomScope*,uint64_t*);
bool marvel_stage01_class_collision_prepare(void*,MarvelStage01ClassLocalScope*,MarvelStage01SoundOps*,MarvelStage01NewspaperProductOwner*);
bool marvel_stage01_class_collision_texture(void*,const MarvelStage01ClassLocalScope*,size_t);
bool marvel_stage01_class_collision_finish(void*,MarvelStage01ClassLocalScope*,const MarvelLevel01FullVisibilityRecord*);
#endif
