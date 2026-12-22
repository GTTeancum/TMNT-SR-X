#ifndef MARVEL_STORY_SET_LAST_PLAYED_H
#define MARVEL_STORY_SET_LAST_PLAYED_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_LAST_PLAYED_UNAVAILABLE,
    MARVEL_LAST_PLAYED_INCOMPLETE,
    MARVEL_LAST_PLAYED_COMPLETE
} MarvelLastPlayedResult;

typedef struct {
    void *ctx;
    /* The actual PlayerSave base marker effect using the genuine
     * StageData.Name from the retained typed stage. */
    bool (*set_base_marker)(void *,uint64_t save,uint64_t stage);
    /* Actual authored Story marker on that same SaveGame. Use the
     * original stage-name access, not a guessed key or numeric ID. */
    bool (*set_story_marker)(void *,uint64_t save,uint64_t stage);
} MarvelLastPlayedOps;

/* Known two-store Story path of SaveGame.SetLastStagePlayed, on the
 * same retained SaveGame and typed StageData. Caller proves both stores
 * belong to the original visit, including the real Story decision.
 * This does not replace or move that decision, handle non-Story mode,
 * enqueue saving, load, or do IO. Partial effects are not replayable. */
static inline MarvelLastPlayedResult marvel_story_set_last_played(
    const MarvelLastPlayedOps *ops,uint64_t save,uint64_t stage)
{
    if (!ops || !save || !stage || !ops->set_base_marker || !ops->set_story_marker)
        return MARVEL_LAST_PLAYED_UNAVAILABLE;
    if (!ops->set_base_marker(ops->ctx,save,stage) ||
        !ops->set_story_marker(ops->ctx,save,stage))
        return MARVEL_LAST_PLAYED_INCOMPLETE;
    return MARVEL_LAST_PLAYED_COMPLETE;
}
#endif
