#ifndef MARVEL_ROOM_EXIT_TRIGGER_RESET_H
#define MARVEL_ROOM_EXIT_TRIGGER_RESET_H
#include <stddef.h>
#include "solo_body_contact.h"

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
 * An incomplete result may follow effects: do not retry or use stock reset.
 * An unavailable result is not permission for stock reset on a product door. */
static inline MarvelRoomExitResetResult marvel_room_exit_trigger_reset(
    const MarvelRoomExitResetOps *ops)
{
    if (!ops || !ops->read_body || !ops->set_body_enabled || !ops->reset_game_object)
        return MARVEL_ROOM_EXIT_RESET_UNAVAILABLE;
    MarvelSoloBody *body = NULL;
    if (!ops->read_body(ops->ctx,&body))
        return MARVEL_ROOM_EXIT_RESET_UNAVAILABLE;
    if (body) {
        body = NULL;
        if (!ops->read_body(ops->ctx,&body) || !body)
            return MARVEL_ROOM_EXIT_RESET_UNAVAILABLE;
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
 * NULL in the first successful read is normal. If present, the second
 * read must supply the live attachment to the real Enabled setter.
 * Incomplete can follow native effects; neither retry nor fall back. */
static inline MarvelRoomExitActiveResult marvel_room_exit_trigger_set_active(
    const MarvelRoomExitActiveOps *ops, bool value)
{
    if (!ops || !ops->set_base_active || !ops->read_body || !ops->set_body_enabled)
        return MARVEL_ROOM_EXIT_ACTIVE_UNAVAILABLE;
    if (!ops->set_base_active(ops->ctx,value))
        return MARVEL_ROOM_EXIT_ACTIVE_INCOMPLETE;

    MarvelSoloBody *body = NULL;
    if (!ops->read_body(ops->ctx,&body))
        return MARVEL_ROOM_EXIT_ACTIVE_INCOMPLETE;
    if (!body)
        return MARVEL_ROOM_EXIT_ACTIVE_COMPLETE;

    body = NULL;
    if (!ops->read_body(ops->ctx,&body) || !body ||
        !ops->set_body_enabled(ops->ctx,body,value))
        return MARVEL_ROOM_EXIT_ACTIVE_INCOMPLETE;
    return MARVEL_ROOM_EXIT_ACTIVE_COMPLETE;
}
#endif
