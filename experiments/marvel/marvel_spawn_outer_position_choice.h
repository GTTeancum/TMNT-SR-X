#ifndef MARVEL_SPAWN_OUTER_POSITION_CHOICE_H
#define MARVEL_SPAWN_OUTER_POSITION_CHOICE_H

#include "marvel_spawn_owner.h"

typedef enum {
    MARVEL_SPAWN_VECTOR_UNOBSERVED,
    MARVEL_SPAWN_VECTOR_ACTUAL_ZERO,
    MARVEL_SPAWN_VECTOR_ACTUAL_NONZERO
} MarvelSpawnVectorObservation;

typedef enum {
    MARVEL_SPAWN_POSITION_UNAVAILABLE,
    MARVEL_SPAWN_POSITION_INCOMPLETE,
    MARVEL_SPAWN_POSITION_EXPLICIT,
    MARVEL_SPAWN_POSITION_RESOLVED
} MarvelSpawnOuterPositionResult;

typedef struct {
    void *ctx;
    /* Actual PlayerInfo.PlayerID of this retained participant. True
       supplies its original signed operand, not a controller port. */
    bool (*read_original_player_id)(void *, MarvelSceneIdentity participant, int32_t *);
    /* Real GetSpawnPosition here, on the original receiving Scene.
       True supplies the actual resolved vector, even if that is Zero. */
    bool (*get_original_spawn_position)(void *, MarvelSceneIdentity scene,
                                         int32_t player_id, bool at_spawn_point,
                                         MarvelSpawnPoint *);
} MarvelSpawnOuterPositionOps;

/* Already-admitted outer Scene2d.SpawnPlayer position choice only.
   Consume the actual source Vector3-vs-Zero decision on the supplied
   original vector; no invented epsilon or floating-point policy.
   The explicit branch reads no participant ID or position service.
   Only actual Zero invokes the real resolver with the original
   atSpawnPoint flag, independent of force. Do not reacquire the Scene
   or reposition either body here. Retain the scene and participant
   through actual operations. Out is separate caller storage and
   unchanged on failure. No result authorizes replay of SpawnPlayer. */
static inline MarvelSpawnOuterPositionResult marvel_spawn_outer_position_choice(
    const MarvelSpawnOuterPositionOps *ops, MarvelSceneIdentity original_scene,
    MarvelSceneIdentity participant, MarvelSpawnPoint original_vector,
    MarvelSpawnVectorObservation observed, bool original_at_spawn_point,
    MarvelSpawnPoint *out)
{
    if (!original_scene || !participant || !out)
        return MARVEL_SPAWN_POSITION_UNAVAILABLE;
    if (observed == MARVEL_SPAWN_VECTOR_ACTUAL_NONZERO) {
        *out = original_vector;
        return MARVEL_SPAWN_POSITION_EXPLICIT;
    }
    if (observed != MARVEL_SPAWN_VECTOR_ACTUAL_ZERO || !ops || !ops->read_original_player_id)
        return MARVEL_SPAWN_POSITION_UNAVAILABLE;

    int32_t player_id = 0;
    MarvelSpawnPoint selected = {0};
    if (!ops->read_original_player_id(ops->ctx, participant, &player_id) ||
        !ops->get_original_spawn_position ||
        !ops->get_original_spawn_position(ops->ctx, original_scene, player_id,
                                           original_at_spawn_point, &selected))
        return MARVEL_SPAWN_POSITION_INCOMPLETE;
    *out = selected;
    return MARVEL_SPAWN_POSITION_RESOLVED;
}

#endif
