#ifndef MARVEL_ROOM_EXIT_ISSUER_H
#define MARVEL_ROOM_EXIT_ISSUER_H

#include "marvel_scene_identity.h"

typedef struct {
    MarvelSceneIdentity door;
    uint64_t room_generation;
} MarvelRoomExitIssuer;

/* Stage supplies the actual current room and its real committed generation.
 * The caller must keep that room admission current across the synchronous
 * identity/lifetime visit and subsequent use; a once-current numeric
 * generation or pinned native object alone does not keep active-room access
 * valid. A callback capable of a focus commit needs an external owner check
 * or exclusion, not a second lookup by this helper. The identity owner
 * must use native enrollment and storage lifetime. No packed room match
 * or typed binding is created; deactivation/reset do not disqualify a door.
 * Output must be disjoint from retained owner, Scene and door state. */
static inline bool marvel_room_exit_resolve_issuer(const MarvelSceneIdentityOwner *owner,
    const Scene *active_scene, uint64_t active_room_generation, MarvelRoomExitIssuer issuer,
    SceneObject **out)
{
    if (!owner || !out || !active_scene || owner->scene!=active_scene ||
        !active_room_generation || issuer.room_generation!=active_room_generation)
        return false;
    SceneObject *door;
    if (!marvel_scene_identity_resolve(owner,issuer.door,&door) || door->kind!=OBJ_ROOM_EXIT)
        return false;
    *out=door;
    return true;
}

/* Use the identity assigned to this exact typed door during admission,
 * before this native sender callback. Never register a new door here. */
static inline bool marvel_room_exit_capture_issuer(const MarvelSceneIdentityOwner *owner,
    const Scene *active_scene, uint64_t active_room_generation, const SceneObject *sender,
    MarvelSceneIdentity admitted_door, MarvelRoomExitIssuer *out)
{
    if (!sender || !out) return false;
    const MarvelRoomExitIssuer issuer={.door=admitted_door,.room_generation=active_room_generation};
    SceneObject *door;
    if (!marvel_room_exit_resolve_issuer(owner,active_scene,active_room_generation,issuer,&door) ||
        door!=sender)
        return false;
    *out=issuer;
    return true;
}
#endif
