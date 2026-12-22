#ifndef MARVEL_BASIC_CUTSCENE_CAST_RESET_H
#define MARVEL_BASIC_CUTSCENE_CAST_RESET_H

#include <stdbool.h>

typedef enum {
    MARVEL_CAST_RESET_UNAVAILABLE,
    MARVEL_CAST_RESET_INCOMPLETE,
    MARVEL_CAST_RESET_COMPLETE
} MarvelBasicCastResetResult;

typedef struct {
    void *ctx;
    /* Genuine SetGameObject for this exact retained cast. A null input
     * performs the actual initial clear, including original side effects. */
    bool (*set_original_game_object)(void *, void *cast, void *actor);
    /* The actual eligible virtual FindGameObject at this visit. Success
     * with NULL is a genuine resolved miss; otherwise retain the actual
     * result through the following synchronous SetGameObject call. */
    bool (*find_original_game_object)(void *, void *cast, void **actor);
} MarvelBasicCastResetOps;

/* Original BasicGameObjectCutsceneCast.Reset phase on a genuine cast:
 * clear the old ref, then invoke the actual virtual finder; only a true
 * nonnull result is set. Do not clear again on a known miss. Original
 * provider owns all name/preview/scene policy and result lifetimes.
 * COMPLETE means those operations completed, not that an attachment
 * survives reentrancy or that a native actor was bound. No retry or
 * substitute lookup after an attempted original operation. */
static inline MarvelBasicCastResetResult marvel_basic_cutscene_cast_reset(
    const MarvelBasicCastResetOps *ops, void *cast)
{
    if (!ops || !cast || !ops->set_original_game_object ||
        !ops->find_original_game_object)
        return MARVEL_CAST_RESET_UNAVAILABLE;
    if (!ops->set_original_game_object(ops->ctx, cast, 0))
        return MARVEL_CAST_RESET_INCOMPLETE;

    void *actor = 0;
    if (!ops->find_original_game_object(ops->ctx, cast, &actor))
        return MARVEL_CAST_RESET_INCOMPLETE;
    if (actor && !ops->set_original_game_object(ops->ctx, cast, actor))
        return MARVEL_CAST_RESET_INCOMPLETE;
    return MARVEL_CAST_RESET_COMPLETE;
}

#endif
