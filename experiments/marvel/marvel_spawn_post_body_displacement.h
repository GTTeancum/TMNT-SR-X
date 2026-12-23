#ifndef MARVEL_SPAWN_POST_BODY_DISPLACEMENT_H
#define MARVEL_SPAWN_POST_BODY_DISPLACEMENT_H

#include "marvel_scene_participants.h"

typedef enum {
    MARVEL_SPAWN_POST_BODY_UNAVAILABLE,
    MARVEL_SPAWN_POST_BODY_INCOMPLETE,
    MARVEL_SPAWN_POST_BODY_ABSENT,
    MARVEL_SPAWN_POST_BODY_RESET_RETURNED
} MarvelSpawnPostBodyResult;

typedef struct {
    void *ctx;
    /* Actual original BodyComponent existence result at this point on
       the same actor. True supplies the observed presence, not a guess. */
    bool (*observe_original_body_component)(void *, MarvelSceneIdentity actor, bool *present);
    /* Original RigidBody.ResetNetworkPredictAndBlendDisplacement call
       for that same Player. Provider retains actual receiver and
       original operand evaluation; never substitute a new body. */
    bool (*reset_original_displacement)(void *, MarvelSceneIdentity actor);
} MarvelSpawnPostBodyOps;

/* Exact ordinary AddPlayer continuation after the real virtual SpawnIn
   returned on this actually published actor. Confirmed absence skips
   only this displacement reset. An unavailable observation or failed
   reached reset is not successful adoption or a reason to replay.
   Retain the actual actor throughout. No body reset algorithm, packet,
   spawn loop, activation, or runtime integration here. */
static inline MarvelSpawnPostBodyResult marvel_spawn_post_body_displacement(
    const MarvelSpawnPostBodyOps *ops, MarvelSceneIdentity actor)
{
    if (!ops || !actor || !ops->observe_original_body_component)
        return MARVEL_SPAWN_POST_BODY_UNAVAILABLE;

    bool present = false;
    if (!ops->observe_original_body_component(ops->ctx, actor, &present))
        return MARVEL_SPAWN_POST_BODY_INCOMPLETE;
    if (!present)
        return MARVEL_SPAWN_POST_BODY_ABSENT;

    if (!ops->reset_original_displacement ||
        !ops->reset_original_displacement(ops->ctx, actor))
        return MARVEL_SPAWN_POST_BODY_INCOMPLETE;
    return MARVEL_SPAWN_POST_BODY_RESET_RETURNED;
}

#endif
