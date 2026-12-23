#ifndef MARVEL_NATIVE_PLAYER_INTRO_UNLOCK_H
#define MARVEL_NATIVE_PLAYER_INTRO_UNLOCK_H

#include "marvel_scene_identity.h"
#include "player.h"

typedef enum MarvelNativePlayerIntroUnlockResult {
    MARVEL_NATIVE_PLAYER_INTRO_UNLOCK_UNAVAILABLE,
    MARVEL_NATIVE_PLAYER_INTRO_UNLOCK_INCOMPLETE,
    MARVEL_NATIVE_PLAYER_INTRO_LOCK_RECEIVER_RETURNED
} MarvelNativePlayerIntroUnlockResult;

/* Only the already-reached ordinary Stage01 Intro unlock receiver branch,
 * on the actual addressed native Player. Passing an integer message ID
 * is deliberately impossible: the caller positively knows it reached
 * the Marvel unlock meaning, not a native PlayerSpawned event.
 *
 * Invoke instead of the one native lock-receiver visit for this recipient,
 * never in addition to another delivery or by rebroadcasting to the Scene.
 * The caller supplies the exact recipient identity from that real delivery,
 * the retained current Scene and actual sender/payload operands. Its joined
 * lifetime scope keeps Scene, identity table, addressed actor and operands
 * authentic through the dispatch and immediate receipt. The source bind
 * must positively know this is the existing native Player receiver that
 * implements MSG_CUTSCENE_UNLOCK. Kind or an arbitrary vtable isn't proof.
 * This does not prove the separate original Marvel visibility restore,
 * run the per-actor cutscene-state timer, or certify control or motion. */
static inline MarvelNativePlayerIntroUnlockResult
marvel_native_player_intro_unlock_reached(
    Scene *actual_scene, const MarvelSceneIdentityOwner *owner,
    MarvelSceneIdentity actual_recipient, SceneObject *actual_sender,
    const void *actual_payload)
{
    SceneObject *actor = NULL;
    if (!actual_scene || !owner || owner->scene != actual_scene ||
        !actual_recipient ||
        !marvel_scene_identity_resolve(owner, actual_recipient, &actor) ||
        !actor || actor->kind != OBJ_PLAYER || !actor->initialized ||
        actor->disposed || !actor->vt || !actor->vt->message)
        return MARVEL_NATIVE_PLAYER_INTRO_UNLOCK_UNAVAILABLE;

    Player *player = (Player *)actor;
    if (player->c.scene != actual_scene)
        return MARVEL_NATIVE_PLAYER_INTRO_UNLOCK_UNAVAILABLE;

    /* The symbolic native slot, not Marvel's #16 (native PlayerSpawned). */
    sceneSendTo(actual_scene, actual_sender, actor, MSG_CUTSCENE_UNLOCK,
                actual_payload);
    /* Null is checked only after the one genuine visit. A mismatch is
     * incomplete, not a fallback, synthetic clear, or replay request. */
    return player->currentCutscene
        ? MARVEL_NATIVE_PLAYER_INTRO_UNLOCK_INCOMPLETE
        : MARVEL_NATIVE_PLAYER_INTRO_LOCK_RECEIVER_RETURNED;
}

#endif
