#ifndef MARVEL_ROOM_EXIT_TRIGGER_RESET_H
#define MARVEL_ROOM_EXIT_TRIGGER_RESET_H
#include <stddef.h>
#include "stock_body_pairs.h"

typedef enum {
    MARVEL_ROOM_EXIT_RESET_UNAVAILABLE,
    MARVEL_ROOM_EXIT_RESET_INCOMPLETE,
    MARVEL_ROOM_EXIT_RESET_COMPLETE
} MarvelRoomExitResetResult;

typedef bool (*MarvelRoomExitReadBody)(void *, MarvelSoloBody **);
typedef bool (*MarvelRoomExitSetBodyEnabled)(void *, MarvelSoloBody *, bool);

typedef struct {
    void *ctx;
    /* Read the actual door's BodyComponent. true with NULL is known absent.
     * Return a live existing body, not a cast from the native SceneObject. */
    MarvelRoomExitReadBody read_body;
    /* The actual enabled setter, including invalidations and
     * synchronous effects. Do not reduce to an Enabled bit assignment. */
    MarvelRoomExitSetBodyEnabled set_body_enabled;
    /* The same owning door's real GameObject2d.Reset. This includes its
     * virtual Active/Position work and separate owner invalidation. */
    bool (*reset_game_object)(void *);
} MarvelRoomExitResetOps;

/* Trigger.Reset head, not a constructor or replacement scheduler. Context
 * and callback-owned body storage must survive each synchronous operation.
 * UNAVAILABLE is a missing entry capability before attempting any read.
 * An incomplete visit may follow an observation or effects: do not retry
 * or use stock reset. A known absent body still reaches the base reset,
 * without requiring the setter used only by the present-body branch. */
static inline MarvelRoomExitResetResult marvel_room_exit_trigger_reset(
    const MarvelRoomExitResetOps *ops)
{
    if (!ops || !ops->read_body || !ops->reset_game_object)
        return MARVEL_ROOM_EXIT_RESET_UNAVAILABLE;
    MarvelSoloBody *body = NULL;
    if (!ops->read_body(ops->ctx,&body))
        return MARVEL_ROOM_EXIT_RESET_INCOMPLETE;
    if (body) {
        body = NULL;
        if (!ops->read_body(ops->ctx,&body) || !body || !ops->set_body_enabled)
            return MARVEL_ROOM_EXIT_RESET_INCOMPLETE;
        if (!ops->set_body_enabled(ops->ctx,body,true))
            return MARVEL_ROOM_EXIT_RESET_INCOMPLETE;

        /* The retail getter is a plain load; still re-read the current
         * attachment, particularly after the effectful enabled setter. */
        body = NULL;
        if (!ops->read_body(ops->ctx,&body) || !body)
            return MARVEL_ROOM_EXIT_RESET_INCOMPLETE;
        body->type = 16u;
        body = NULL;
        if (!ops->read_body(ops->ctx,&body) || !body)
            return MARVEL_ROOM_EXIT_RESET_INCOMPLETE;
        body->mask = MARVEL_BODY_PLAYER;
        body = NULL;
        if (!ops->read_body(ops->ctx,&body) || !body)
            return MARVEL_ROOM_EXIT_RESET_INCOMPLETE;
        body->collide_with_tiles = 0u;
    }
    return ops->reset_game_object(ops->ctx) ? MARVEL_ROOM_EXIT_RESET_COMPLETE :
                                             MARVEL_ROOM_EXIT_RESET_INCOMPLETE;
}

typedef enum {
    MARVEL_ROOM_EXIT_ACTIVE_UNAVAILABLE,
    MARVEL_ROOM_EXIT_ACTIVE_INCOMPLETE,
    MARVEL_ROOM_EXIT_ACTIVE_COMPLETE
} MarvelRoomExitActiveResult;

typedef struct {
    void *ctx;
    /* Same owner, nonvirtual GameObject2d.Active: invalidate before the
     * unconditional store. Never redispatch Trigger.Active here. */
    bool (*set_base_active)(void *, bool);
    MarvelRoomExitReadBody read_body;
    MarvelRoomExitSetBodyEnabled set_body_enabled;
} MarvelRoomExitActiveOps;

/* Trigger.Active follows the base publication even if the value is equal.
 * NULL in the first successful read is normal and needs no Enabled setter.
 * If present, the second read must supply the live attachment to the real
 * Enabled setter, which is required on that branch only.
 * Incomplete can follow native effects; neither retry nor fall back. */
static inline MarvelRoomExitActiveResult marvel_room_exit_trigger_set_active(
    const MarvelRoomExitActiveOps *ops, bool value)
{
    if (!ops || !ops->set_base_active || !ops->read_body)
        return MARVEL_ROOM_EXIT_ACTIVE_UNAVAILABLE;
    if (!ops->set_base_active(ops->ctx,value))
        return MARVEL_ROOM_EXIT_ACTIVE_INCOMPLETE;

    MarvelSoloBody *body = NULL;
    if (!ops->read_body(ops->ctx,&body))
        return MARVEL_ROOM_EXIT_ACTIVE_INCOMPLETE;
    if (!body)
        return MARVEL_ROOM_EXIT_ACTIVE_COMPLETE;

    body = NULL;
    if (!ops->read_body(ops->ctx,&body) || !body || !ops->set_body_enabled ||
        !ops->set_body_enabled(ops->ctx,body,value))
        return MARVEL_ROOM_EXIT_ACTIVE_INCOMPLETE;
    return MARVEL_ROOM_EXIT_ACTIVE_COMPLETE;
}

typedef enum {
    MARVEL_ROOM_EXIT_POSITION_UNAVAILABLE,
    MARVEL_ROOM_EXIT_POSITION_INCOMPLETE,
    MARVEL_ROOM_EXIT_POSITION_COMPLETE
} MarvelRoomExitPositionResult;

typedef struct {
    void *ctx;
    /* The real nonvirtual GameObject2d.Position setter: update Dirty
     * on change; until initialized call virtual InitialPosition even on
     * equality. Do not redispatch Trigger.Position. */
    bool (*set_base_position)(void *, MarvelRingPoint);
    MarvelRoomExitReadBody read_body;
    bool (*read_owner_position)(void *, MarvelRingPoint *);
    /* Resolve current shared motion for the captured body, never by
     * rereading the owner's attachment. Keep that body alive through
     * read_owner_position and both records alive through the write. */
    bool (*read_body_motion)(void *, MarvelSoloBody *, MarvelStockDisplacement **);
} MarvelRoomExitPositionOps;

/* Trigger.Position adapts only the actual attached body. A genuine
 * absent body completes after base publication without requiring the
 * position or motion providers used only by the present-body branch.
 * Finite body XYZ is the shared RigidBody adapter's supported domain.
 * No Enabled gate or direct queue work. Do not retry an incomplete
 * operation after base effects. */
static inline MarvelRoomExitPositionResult marvel_room_exit_trigger_set_position(
    const MarvelRoomExitPositionOps *ops, MarvelRingPoint requested)
{
    if (!ops || !ops->set_base_position || !ops->read_body)
        return MARVEL_ROOM_EXIT_POSITION_UNAVAILABLE;
    if (!ops->set_base_position(ops->ctx,requested))
        return MARVEL_ROOM_EXIT_POSITION_INCOMPLETE;

    MarvelSoloBody *body = NULL;
    if (!ops->read_body(ops->ctx,&body))
        return MARVEL_ROOM_EXIT_POSITION_INCOMPLETE;
    if (!body)
        return MARVEL_ROOM_EXIT_POSITION_COMPLETE;

    body = NULL;
    MarvelRingPoint effective;
    MarvelStockDisplacement *motion = NULL;
    if (!ops->read_body(ops->ctx,&body) || !body ||
        !ops->read_owner_position || !ops->read_owner_position(ops->ctx,&effective) ||
        !ops->read_body_motion || !ops->read_body_motion(ops->ctx,body,&motion) ||
        !marvel_stock_rigid_body_set_position(body,motion,effective))
        return MARVEL_ROOM_EXIT_POSITION_INCOMPLETE;
    return MARVEL_ROOM_EXIT_POSITION_COMPLETE;
}

typedef enum {
    MARVEL_ROOM_EXIT_ENABLED_UNAVAILABLE,
    MARVEL_ROOM_EXIT_ENABLED_INCOMPLETE,
    MARVEL_ROOM_EXIT_ENABLED_COMPLETE
} MarvelRoomExitEnabledResult;

typedef bool (*MarvelRoomExitReadActiveScene)(void *,bool *);
typedef bool (*MarvelRoomExitInvalidateBody)(void *,MarvelBodyPairItem *);

typedef struct {
    void *ctx;
    /* Success with false proves that there is no active Scene. Failure
     * cannot be treated as that case. */
    MarvelRoomExitReadActiveScene read_active_scene;
    /* Observe the live manager and gate for each actual call separately.
     * First use its existing body invalidator and real typed membership.
     * Then reread the manager and this captured body's current owner for
     * the existing attack invalidator. Never re-resolve door attachment. */
    MarvelRoomExitInvalidateBody invalidate_body;
    bool (*invalidate_current_body_owner)(void *,MarvelBodyPairItem *);
    bool (*cleanup_children)(void *,MarvelBodyPairItem *);
} MarvelRoomExitEnabledOps;

/* RigidBody.Enabled for the door's captured physical pair, which the
 * caller must retain, with the same pair-to-body binding, through every
 * effect, even if no longer attached.
 * Same value is still a write. UNAVAILABLE is entry preflight only;
 * once the actual Scene observation is attempted, failure is INCOMPLETE.
 * A genuine absent Scene skips invalidation; an unavailable observation
 * is not absence. Do not drain caches, retry, or route to stock storage. */
static inline MarvelRoomExitEnabledResult marvel_room_exit_body_set_enabled(
    const MarvelRoomExitEnabledOps *ops, MarvelBodyPairItem *pair, bool value)
{
    if (!ops || !pair || !pair->body || !ops->read_active_scene ||
        (!value && !ops->cleanup_children))
        return MARVEL_ROOM_EXIT_ENABLED_UNAVAILABLE;
    MarvelSoloBody *const body = pair->body;
    bool has_scene = false;
    if (!ops->read_active_scene(ops->ctx,&has_scene))
        return MARVEL_ROOM_EXIT_ENABLED_INCOMPLETE;
    if (has_scene) {
        if (!ops->invalidate_body || !ops->invalidate_current_body_owner)
            return MARVEL_ROOM_EXIT_ENABLED_INCOMPLETE;
        if (!ops->invalidate_body(ops->ctx,pair) ||
            !ops->invalidate_current_body_owner(ops->ctx,pair))
            return MARVEL_ROOM_EXIT_ENABLED_INCOMPLETE;
    }
    if (!value) {
        body->terrain_collision = (MarvelRingPoint){0};
        if (!ops->cleanup_children(ops->ctx,pair))
            return MARVEL_ROOM_EXIT_ENABLED_INCOMPLETE;
    }
    body->enabled = value;
    return MARVEL_ROOM_EXIT_ENABLED_COMPLETE;
}

typedef enum {
    MARVEL_ROOM_EXIT_DESTROY_UNAVAILABLE,
    MARVEL_ROOM_EXIT_DESTROY_INCOMPLETE,
    MARVEL_ROOM_EXIT_DESTROY_COMPLETE
} MarvelRoomExitDestroyResult;

typedef struct {
    void *ctx;
    MarvelRoomExitReadActiveScene read_active_scene;
    MarvelRoomExitInvalidateBody invalidate_body;
    /* Plain Owner=null on this exact captured body. Not door attachment
     * clearing, actor invalidation, disabling, link cleanup or free. */
    bool (*clear_captured_owner)(void *,MarvelBodyPairItem *);
} MarvelRoomExitBodyDestroyOps;

/* Keep the same body/owner storage through Destroy and until real queue
 * and pair-cache retirement; this operation does not reclaim storage.
 * Once the original active Scene read is attempted, failure or a reached
 * missing invalidator is incomplete. Genuine absence skips invalidation;
 * do not replay or fall back after an incomplete visit. */
static inline MarvelRoomExitDestroyResult marvel_room_exit_body_destroy(
    const MarvelRoomExitBodyDestroyOps *ops, MarvelBodyPairItem *captured)
{
    if (!ops || !captured || !captured->body || !ops->read_active_scene ||
        !ops->clear_captured_owner)
        return MARVEL_ROOM_EXIT_DESTROY_UNAVAILABLE;
    bool has_scene = false;
    if (!ops->read_active_scene(ops->ctx,&has_scene))
        return MARVEL_ROOM_EXIT_DESTROY_INCOMPLETE;
    if (has_scene && (!ops->invalidate_body || !ops->invalidate_body(ops->ctx,captured)))
        return MARVEL_ROOM_EXIT_DESTROY_INCOMPLETE;
    return ops->clear_captured_owner(ops->ctx,captured) ? MARVEL_ROOM_EXIT_DESTROY_COMPLETE :
                                                        MARVEL_ROOM_EXIT_DESTROY_INCOMPLETE;
}

typedef struct {
    void *ctx;
    /* The real nonvirtual GameObject2d.Uninit for the same door. */
    bool (*uninit_game_object)(void *);
    MarvelRoomExitReadBody read_body;
    bool (*destroy_captured_body)(void *,MarvelSoloBody *);
    /* Plain BodyComponent=null on the door after Destroy succeeds. Never
     * use an equality check against the previously captured body. */
    bool (*clear_attachment)(void *);
} MarvelRoomExitUninitOps;

/* Original Trigger.Uninit: base cleanup then actual body observation.
 * Known absence needs no body teardown capabilities. If present, reread
 * the actual body, attempt its destruction, then clear the attachment on
 * the same door. A missing reached operation after base is incomplete;
 * do not replay or fall back after any attempted effect. */
static inline MarvelRoomExitDestroyResult marvel_room_exit_trigger_uninit(
    const MarvelRoomExitUninitOps *ops)
{
    if (!ops || !ops->uninit_game_object || !ops->read_body)
        return MARVEL_ROOM_EXIT_DESTROY_UNAVAILABLE;
    if (!ops->uninit_game_object(ops->ctx))
        return MARVEL_ROOM_EXIT_DESTROY_INCOMPLETE;
    MarvelSoloBody *body = NULL;
    if (!ops->read_body(ops->ctx,&body))
        return MARVEL_ROOM_EXIT_DESTROY_INCOMPLETE;
    if (!body)
        return MARVEL_ROOM_EXIT_DESTROY_COMPLETE;
    body = NULL;
    if (!ops->read_body(ops->ctx,&body) || !body ||
        !ops->destroy_captured_body || !ops->destroy_captured_body(ops->ctx,body) ||
        !ops->clear_attachment || !ops->clear_attachment(ops->ctx))
        return MARVEL_ROOM_EXIT_DESTROY_INCOMPLETE;
    return MARVEL_ROOM_EXIT_DESTROY_COMPLETE;
}

typedef enum {
    MARVEL_ROOM_EXIT_INIT_UNAVAILABLE,
    MARVEL_ROOM_EXIT_INIT_INCOMPLETE,
    MARVEL_ROOM_EXIT_INIT_COMPLETE
} MarvelRoomExitInitResult;

typedef struct {
    void *ctx;
    bool (*read_local_zone)(void *,MarvelRingRect *);
    /* Genuine typed owner's fresh allocation/constructor with local Zone.
     * The existing fresh pair seed can initialize the represented fields
     * only after that owner supplies canonical detached storage. */
    bool (*new_captured_body)(void *,MarvelRingRect,MarvelSoloBody **);
    bool (*attach_body)(void *,MarvelSoloBody *); /* plain BodyComponent store */
    MarvelRoomExitReadBody read_body;
    bool (*read_owner_position)(void *,MarvelRingPoint *);
    bool (*read_body_motion)(void *,MarvelSoloBody *,MarvelStockDisplacement **);
    /* Actual target list: reverse order, resolve in the real active Scene
     * registry, remove only known null. Unavailable is not an empty list. */
    bool (*cleanup_targets)(void *);
    bool (*init_game_object)(void *); /* actual nonvirtual GameObject2d.Init */
} MarvelRoomExitInitOps;

/* Only at the initial layer Init of a genuine uninitialized product
 * Trigger. It is not a placement receipt, Reset, or stock late-init hook.
 * The owner retains constructed storage across every step and all queues;
 * an incomplete result can follow allocation or publication. */
static inline MarvelRoomExitInitResult marvel_room_exit_trigger_init(
    const MarvelRoomExitInitOps *ops)
{
    if (!ops || !ops->read_local_zone || !ops->new_captured_body ||
        !ops->attach_body || !ops->read_body || !ops->read_owner_position ||
        !ops->read_body_motion || !ops->cleanup_targets || !ops->init_game_object)
        return MARVEL_ROOM_EXIT_INIT_UNAVAILABLE;
    MarvelRingRect zone;
    if (!ops->read_local_zone(ops->ctx,&zone))
        return MARVEL_ROOM_EXIT_INIT_UNAVAILABLE;

    MarvelSoloBody *body = NULL;
    if (!ops->new_captured_body(ops->ctx,zone,&body) || !body ||
        !ops->attach_body(ops->ctx,body))
        return MARVEL_ROOM_EXIT_INIT_INCOMPLETE;

    body = NULL;
    MarvelRingPoint effective;
    MarvelStockDisplacement *motion = NULL;
    if (!ops->read_body(ops->ctx,&body) || !body ||
        !ops->read_owner_position(ops->ctx,&effective) ||
        !ops->read_body_motion(ops->ctx,body,&motion) ||
        !marvel_stock_rigid_body_set_position(body,motion,effective) ||
        !ops->cleanup_targets(ops->ctx) ||
        !ops->init_game_object(ops->ctx))
        return MARVEL_ROOM_EXIT_INIT_INCOMPLETE;
    return MARVEL_ROOM_EXIT_INIT_COMPLETE;
}

typedef enum {
    MARVEL_ROOM_EXIT_TARGETS_UNAVAILABLE,
    MARVEL_ROOM_EXIT_TARGETS_INCOMPLETE,
    MARVEL_ROOM_EXIT_TARGETS_COMPLETE
} MarvelRoomExitTargetCleanupResult;

typedef struct {
    void *ctx;
    bool (*read_count)(void *,size_t *);
    /* Fetch current actual Targets[index], then resolve its live handle in
     * the real Active registry. Success with found=false is a genuine
     * null resolution; invalid/null handle or unavailable registry fails. */
    bool (*resolve_live_target)(void *,size_t,bool *found);
    /* Reread the door's actual list for this RemoveAt. */
    bool (*remove_live_target)(void *,size_t);
} MarvelRoomExitTargetCleanupOps;

/* CleanupTargets snapshots count once, but both positional operations
 * act on the owner's current list. An actual zero needs no positional
 * capability, and a present target needs no removal. Once Count is
 * attempted, failed or missing reached operations are INCOMPLETE.
 * Keep the door alive; prior removals survive failure and must not be
 * replayed. No stock Scene lookup or cooked array can replace the live
 * handle and registry. */
static inline MarvelRoomExitTargetCleanupResult marvel_room_exit_cleanup_targets(
    const MarvelRoomExitTargetCleanupOps *ops)
{
    if (!ops || !ops->read_count)
        return MARVEL_ROOM_EXIT_TARGETS_UNAVAILABLE;
    size_t count = 0;
    if (!ops->read_count(ops->ctx,&count) || count > (size_t)INT32_MAX)
        return MARVEL_ROOM_EXIT_TARGETS_INCOMPLETE;
    while (count) {
        const size_t index = --count;
        bool present = false;
        if (!ops->resolve_live_target || !ops->resolve_live_target(ops->ctx,index,&present) ||
            (!present && (!ops->remove_live_target ||
                          !ops->remove_live_target(ops->ctx,index))))
            return MARVEL_ROOM_EXIT_TARGETS_INCOMPLETE;
    }
    return MARVEL_ROOM_EXIT_TARGETS_COMPLETE;
}
#endif
