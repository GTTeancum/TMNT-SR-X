#ifndef MARVEL_SCENE_REMOVE_PLAYER_MEMBER_H
#define MARVEL_SCENE_REMOVE_PLAYER_MEMBER_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_SCENE_REMOVE_MEMBER_UNAVAILABLE,
    MARVEL_SCENE_REMOVE_MEMBER_INCOMPLETE,
    MARVEL_SCENE_REMOVE_MEMBER_COMPLETE
} MarvelSceneRemoveMemberResult;

typedef struct {
    void *ctx;
    /* Actual Scene2d.RemovePlayer camera-target removal for this member.
     * Resolving the real camera/target and legitimate no-op belongs here. */
    bool (*remove_original_camera_target)(void *, uint64_t scene, uint64_t member);
    /* Invoke the real Active(false) operation and its original effects.
     * Do not store a projection bit or skip an already-inactive actor. */
    bool (*set_original_member_active)(void *, uint64_t member, bool active);
    /* Invoke the actual IPlayer.Removed for this same body, even if the
     * particular concrete override is empty. */
    bool (*call_original_member_removed)(void *, uint64_t member);
} MarvelSceneRemoveMemberOps;

/* One already-reached real member visit inside Scene2d.RemovePlayer.
 * Scene and member handles identify the actual retained objects through
 * every synchronous call. This does not decide which member is next,
 * retire the allocation or remove the seat. The enclosing original
 * operation still owns enumeration, then clearing/removing the seat.
 * An attempted effect may have occurred on INCOMPLETE; never replay. */
static inline MarvelSceneRemoveMemberResult marvel_scene_remove_player_member(
    const MarvelSceneRemoveMemberOps *ops, uint64_t scene, uint64_t member)
{
    if (!ops || !scene || !member || !ops->remove_original_camera_target ||
        !ops->set_original_member_active || !ops->call_original_member_removed)
        return MARVEL_SCENE_REMOVE_MEMBER_UNAVAILABLE;
    if (!ops->remove_original_camera_target(ops->ctx,scene,member) ||
        !ops->set_original_member_active(ops->ctx,member,false) ||
        !ops->call_original_member_removed(ops->ctx,member))
        return MARVEL_SCENE_REMOVE_MEMBER_INCOMPLETE;
    return MARVEL_SCENE_REMOVE_MEMBER_COMPLETE;
}

#endif
