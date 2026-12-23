#ifndef MARVEL_STAGE01_NATIVE_MEMBERSHIP_H
#define MARVEL_STAGE01_NATIVE_MEMBERSHIP_H

/* Requires scene-native-membership.opt-in.patch on the actual copied
 * engine. No substitute registration when the native list is absent. */
#include "marvel_scene_identity.h"

static inline bool marvel_stage01_retire_native_member(
    void *ctx, SceneObject *body, uint64_t incarnation)
{
    return marvel_scene_identity_retire(ctx, body, incarnation);
}

/* Retained caller-owned objects: the real unpopulated adopted Scene,
 * zeroed sidecar and identity slots, plus two distinct serial counters
 * from the product owner that survive room recreation. The identity
 * owner is installed before any source actors are admitted and remains
 * retained through native sceneFree. Do not reattach on a populated room.
 * The product revokes its live publications before destroying the Scene.
 * An absent/nonmatching native incarnation is a blocker, never a proxy.
 *
 * This installs membership authentication only. It neither constructs
 * Player/CharacterInfo/ActorTemplate, assigns the original GUID registry,
 * changes the participant table, nor dispatches original virtual SpawnIn.
 * The actual AddPlayer sequence must call marvel_scene_identity_bind
 * after physical admission and marvel_stage01_publish_placed_player
 * after the real PlayerIndex and placement writes, before virtual SpawnIn. */
static inline bool marvel_stage01_install_native_membership(
    Scene *scene, SceneNativeMembership *membership,
    MarvelSceneIdentityOwner *ids, MarvelSceneIdentitySlot *slots,
    size_t capacity, uint64_t *native_serial, uint64_t *id_serial)
{
    if (!scene || !membership || !ids || !slots || !capacity ||
        capacity > UINT32_MAX || capacity > SIZE_MAX / sizeof *slots ||
        !native_serial || !id_serial || native_serial == id_serial ||
        ids->scene || ids->ctx || ids->slots || ids->read_lifetime)
        return false;
    for (size_t i = 0; i < capacity; ++i)
        if (slots[i].id || slots[i].body || slots[i].owner_lifetime)
            return false;
    *ids = (MarvelSceneIdentityOwner){
        .ctx = membership, .scene = scene, .slots = slots,
        .capacity = capacity, .serial = id_serial,
        .read_lifetime = sceneNativeMembershipRead
    };
    if (!sceneNativeMembershipAttach(scene, membership, native_serial,
            marvel_stage01_retire_native_member, ids)) {
        *ids = (MarvelSceneIdentityOwner){0};
        return false;
    }
    return true;
}

/* The owner first withdraws published room identities/participants and
 * serializes against callbacks. Native sceneFree already detaches.
 * A fault or any surviving bound slot signals an incomplete retirement;
 * clear the retired owner to prevent old IDs resolving, but never reset
 * the product's external persistent serial counters. */
static inline bool marvel_stage01_revoke_native_membership(
    Scene *scene, SceneNativeMembership *membership,
    MarvelSceneIdentityOwner *ids)
{
    if (!scene || !membership || !ids || ids->scene != scene ||
        ids->ctx != membership || !ids->slots ||
        ids->capacity > SIZE_MAX / sizeof *ids->slots ||
        (scene->nativeMembership && scene->nativeMembership != membership))
        return false;
    if (scene->nativeMembership == membership)
        sceneNativeMembershipDetach(scene);
    bool retired = !membership->scene && !membership->count && !membership->fault;
    for (size_t i = 0; i < ids->capacity; ++i)
        if (ids->slots[i].id || ids->slots[i].body || ids->slots[i].owner_lifetime) {
            retired = false;
            ids->slots[i] = (MarvelSceneIdentitySlot){0};
        }
    *ids = (MarvelSceneIdentityOwner){0};
    return retired;
}
#endif
