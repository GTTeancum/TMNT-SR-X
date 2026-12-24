#ifndef MARVEL_STAGE01_COLLISION_DOMAIN_H
#define MARVEL_STAGE01_COLLISION_DOMAIN_H
#include "marvel_source_collision_frame.h"
#include "marvel_source_body_contact_solver.h"
#include "marvel_stage01_pickup_eager_runtime.h"
/* One actual source CollisionManager ordered cache for real Character
 * bodies AND actual non-Character Pickup rigid bodies. A Pickup ref is
 * its actual source RigidBody owner entry, not a cast to Character. */
typedef struct MarvelStage01PickupCollisionEntry {
    MarvelStage01PickupEagerEntry *body;
    MarvelStage01LivePickup *pickup;
    uint64_t allocation,room_generation;
    int32_t quadrant_x,quadrant_y;
    float floor_ignoring_pits;
    size_t linked_children_count;
    MarvelSourceCollisionBodyRef linked_parent;
    MarvelSourceCollisionBodyRef pushed_against;
    Vec3 link_displacement;
    uint16_t playfield_type;
    bool link_ignore,fallthrough_link,can_go_up;
    bool prepared,displacement_enabled,link_with_collided_objects,was_inside_pit,gravity_modified,ignore_walls,can_treat_pit_like_floor;
} MarvelStage01PickupCollisionEntry;
typedef struct MarvelStage01CollisionDomainHooks {
    void *ctx;
    /* Source actual owner callbacks for any reached nonempty link list,
     * nonflat terrain solver or later nonlocal displacement behavior.
     * Initial offline source scope has no links; never fake contact. */
    bool (*pickup_cleanup_links)(void*,MarvelStage01PickupCollisionEntry*);
    bool (*pickup_link_phase)(void*,MarvelStage01PickupCollisionEntry*,float);
    bool (*pickup_full_playfield)(void*,const Scene*,MarvelStage01PickupCollisionEntry*,float);
    /* Exact source body link list when a real nonempty list or source
     * link attachment is reached. Empty actual ctor/Reset state direct. */
    bool (*body_contains_link)(void*,const MarvelSourceCollisionBodyRef*,const MarvelSourceCollisionBodyRef*,bool*);
    bool (*body_attach_link)(void*,const MarvelSourceCollisionBodyRef*,const MarvelSourceCollisionBodyRef*);
} MarvelStage01CollisionDomainHooks;
/* Actual source non-Actor2d Trigger RigidBody domain. In Stage01
 * precisely three original SoundTrigger bodies; no RoomExit authored.
 * Carrier/identity/virtual DoTrigger remain independently source-owned. */
typedef struct MarvelStage01TriggerBodyOps {
    void *ctx;
    bool (*current_scene)(void*,const Scene*,uint64_t);
    bool (*owns_ref)(void*,const MarvelSourceCollisionBodyRef*);
    bool (*read_state)(void*,const MarvelSourceCollisionBodyRef*,MarvelSourceCollisionBodyState*);
    bool (*read_contact)(void*,const MarvelSourceCollisionBodyRef*,MarvelSourceBodyContactState*);
    bool (*cleanup_links)(void*,const MarvelSourceCollisionBodyRef*);
    bool (*commit_position)(void*,const MarvelSourceCollisionBodyRef*,Vec3);
    bool (*phase)(void*,const MarvelSourceCollisionBodyRef*,MarvelSourceBodyFramePhase,float,const Rect*);
    /* Original Trigger.OnCollision invokes virtual DoTrigger(other.Owner)
     * then returns false, which the common domain supplies only after
     * this exact source visit returns successfully. */
    bool (*on_collision)(void*,const MarvelSourceCollisionBodyRef*,const MarvelSourceCollisionBodyRef*);
} MarvelStage01TriggerBodyOps;
typedef struct MarvelStage01CollisionDomain {
    MarvelStage01CommonRuntime *common;
    MarvelStage01PickupEagerRuntime *pickups;
    const MarvelStage01CollisionDomainHooks *hooks;
    const MarvelStage01TriggerBodyOps *triggers;
    MarvelSourceCollisionCache cache;
    MarvelSourceCollisionCacheOps cache_ops;
    MarvelStage01PickupCollisionEntry pickup[9];
    size_t pickup_count;
    bool prepared,failed;
} MarvelStage01CollisionDomain;
/* Bind BEFORE actual source Init/Reset so original invalidation order is
 * captured; never reconstruct cache order from an already reset scene. */
bool marvel_stage01_collision_domain_prepare(MarvelStage01CollisionDomain*,MarvelStage01CommonRuntime*,
    MarvelStage01PickupEagerRuntime*,size_t,const MarvelStage01CollisionDomainHooks*);
/* Called at reached actual RigidBody.Reset after physical Pickup fields
 * were reset by its real source class owner. Does not invalidate. */
bool marvel_stage01_collision_domain_attach_triggers(MarvelStage01CollisionDomain*,const MarvelStage01TriggerBodyOps*);
bool marvel_stage01_collision_domain_invalidate_trigger(MarvelStage01CollisionDomain*,MarvelSourceCollisionBodyRef);
bool marvel_stage01_collision_domain_pickup_reset(MarvelStage01CollisionDomain*,MarvelStage01LivePickup*);
/* Actual RigidBody.set_Enabled original queue+GameObject invalidation
 * before changing native Enabled, honoring source DisableInvalidate. */
bool marvel_stage01_collision_domain_pickup_invalidate(MarvelStage01CollisionDomain*,MarvelStage01LivePickup*);
/* Source set_Enabled(false) calls CleanupLinkedChildren before storing
 * Enabled; invoke after original queue/PlayfieldCollision clear. */
bool marvel_stage01_collision_domain_pickup_cleanup(MarvelStage01CollisionDomain*,MarvelStage01LivePickup*);
/* Direct adapters for actual source CollisionFrameOps external nonchar
 * body phases. Exact supported authored Level01 axis/terrain branch; false
 * means missing original behavior, never fall back to stock pickupMove. */
/* Direct genuine Character/Pickup source OnCollision and SolveCollision
 * adapters for original CollisionFrameOps, including Reset only. */
bool marvel_stage01_collision_domain_on_collision(void*,const Scene*,const MarvelSourceCollisionBodyRef*,const MarvelSourceCollisionBodyRef*,bool*);
bool marvel_stage01_collision_domain_solve_collision(void*,const Scene*,const MarvelSourceCollisionBodyRef*,const MarvelSourceCollisionBodyRef*,
    Vec3*,Vec3,bool,bool*,Vec3*,uint32_t*);
bool marvel_stage01_collision_domain_pickup_pose(void*,const Scene*,const MarvelSourceCollisionBodyRef*,MarvelSourceBodyCollisionPose*);
bool marvel_stage01_collision_domain_pickup_commit(void*,const Scene*,const MarvelSourceCollisionBodyRef*,Vec3);
bool marvel_stage01_collision_domain_pickup_phase(void*,const Scene*,const MarvelSourceCollisionBodyRef*,MarvelSourceBodyFramePhase,float,const Rect*);
/* Source cache lifetime release after actual native room retirement and
 * before real body backing is freed. Diagnostic only; no original Uninit
 * assertion. */
bool marvel_stage01_collision_domain_release_retired(MarvelStage01CollisionDomain*);
#endif
