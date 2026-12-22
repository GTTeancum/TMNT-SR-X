#ifndef MARVEL_TITLE_MISSION_SELECT_BY_STAGE_ID_H
#define MARVEL_TITLE_MISSION_SELECT_BY_STAGE_ID_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_TITLE_MISSION_STAGE_KEY_UNOBSERVED,
    MARVEL_TITLE_MISSION_STAGE_KEY_ACTUAL_EMPTY,
    MARVEL_TITLE_MISSION_STAGE_KEY_ACTUAL_NONEMPTY
} MarvelTitleMissionStageKeyFact;

typedef enum {
    MARVEL_TITLE_MISSION_SELECT_BY_ID_UNAVAILABLE,
    MARVEL_TITLE_MISSION_SELECT_BY_ID_INCOMPLETE,
    MARVEL_TITLE_MISSION_SELECT_BY_ID_RETURNED
} MarvelTitleMissionSelectByIdResult;

typedef struct {
    void *ctx;
    /* Real original exact-key TryGetValue into this owner's actual
     * current field. True is a completed observation/write, including
     * a genuine miss and its original current-field update; it is not
     * the dictionary's found flag. No fabricated key or fallback. */
    bool (*visit_original_try_get_current)(void *, void *mission_select, uint64_t actual_key);
    /* Original presentation refresh on the same retained owner. */
    bool (*refresh_original_presentation)(void *, void *mission_select);
} MarvelTitleMissionSelectByIdOps;

/* Already-reached original SetSelectionByStageID only. The actual key
 * classification belongs to the original owner; no null/empty policy
 * or normalization inferred here. Genuine empty skips the current
 * write, not the presentation refresh. The actual nonempty key stays
 * borrowed through its use; its opaque token may be zero and its number
 * does not classify content. Not the Continue marker lookup, a repair
 * for a stale key, transport, stage choice or active runtime. Incomplete
 * may follow an actual current write and does not authorize replay. */
static inline MarvelTitleMissionSelectByIdResult marvel_title_mission_select_by_stage_id(
    const MarvelTitleMissionSelectByIdOps *ops, void *mission_select,
    MarvelTitleMissionStageKeyFact source_key_fact, uint64_t actual_key)
{
    if (!ops || !mission_select ||
        (source_key_fact != MARVEL_TITLE_MISSION_STAGE_KEY_ACTUAL_EMPTY &&
         source_key_fact != MARVEL_TITLE_MISSION_STAGE_KEY_ACTUAL_NONEMPTY))
        return MARVEL_TITLE_MISSION_SELECT_BY_ID_UNAVAILABLE;

    if (source_key_fact == MARVEL_TITLE_MISSION_STAGE_KEY_ACTUAL_NONEMPTY) {
        if (!ops->visit_original_try_get_current)
            return MARVEL_TITLE_MISSION_SELECT_BY_ID_UNAVAILABLE;
        if (!ops->visit_original_try_get_current(ops->ctx, mission_select, actual_key))
            return MARVEL_TITLE_MISSION_SELECT_BY_ID_INCOMPLETE;
    }

    if (!ops->refresh_original_presentation ||
        !ops->refresh_original_presentation(ops->ctx, mission_select))
        return MARVEL_TITLE_MISSION_SELECT_BY_ID_INCOMPLETE;
    return MARVEL_TITLE_MISSION_SELECT_BY_ID_RETURNED;
}

#endif
