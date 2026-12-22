#ifndef MARVEL_STATUS_CLEAR_DEATH_POLICY_H
#define MARVEL_STATUS_CLEAR_DEATH_POLICY_H

#include "marvel_status_remove_policy.h"

typedef enum {
    MARVEL_STATUS_DEATH_CLEAR_UNAVAILABLE,
    MARVEL_STATUS_DEATH_CLEAR_INCOMPLETE,
    MARVEL_STATUS_DEATH_CLEAR_UNVERIFIED_REMOVE_FALSE,
    MARVEL_STATUS_DEATH_CLEAR_COMPLETE
} MarvelStatusDeathClearResult;

typedef struct {
    void *ctx;
    bool (*read_count)(void *, uint64_t list, int32_t *);
    /* Actual live list Item[index], then that row's Type. A failed GetItem
     * is not an empty slot. Do not omit the getter based on a fresh Count. */
    bool (*read_live_type_at)(void *, uint64_t list, int32_t index, int32_t *);
    const MarvelStatusRemoveOps *remove;
} MarvelStatusDeathClearOps;

/* ClearStatusEffects(null), the no-exclusion death path only. The caller
 * retains the same actual list and owner during synchronous callbacks;
 * per-remove providers retain the chosen original row. No cold Reset,
 * Tick-style bounds skip, copied roster, duplicate clock, or retry. An
 * real NOT_REMOVED (no match or Remove(false)) is an unresolved
 * continuation. Do not visit the next lower index or replay. COMPLETE
 * means the supported initial-count traversal completed, not that
 * callbacks left the live membership empty. */
static inline MarvelStatusDeathClearResult marvel_status_clear_for_death(
    const MarvelStatusDeathClearOps *ops, uint64_t list)
{
    int32_t cursor;
    if (!ops || !list || !ops->read_count ||
        !ops->read_count(ops->ctx, list, &cursor) || cursor < 0)
        return MARVEL_STATUS_DEATH_CLEAR_UNAVAILABLE;
    while (cursor > 0) {
        int32_t type;
        --cursor;
        if (!ops->read_live_type_at ||
            !ops->read_live_type_at(ops->ctx, list, cursor, &type))
            return MARVEL_STATUS_DEATH_CLEAR_INCOMPLETE;
        const MarvelStatusRemoveResult step = marvel_status_remove(ops->remove, list, type);
        if (step == MARVEL_STATUS_REMOVE_NOT_REMOVED)
            return MARVEL_STATUS_DEATH_CLEAR_UNVERIFIED_REMOVE_FALSE;
        if (step != MARVEL_STATUS_REMOVE_REMOVED)
            return MARVEL_STATUS_DEATH_CLEAR_INCOMPLETE;
    }
    return MARVEL_STATUS_DEATH_CLEAR_COMPLETE;
}

#endif
