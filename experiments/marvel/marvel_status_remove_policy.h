#ifndef MARVEL_STATUS_REMOVE_POLICY_H
#define MARVEL_STATUS_REMOVE_POLICY_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_STATUS_REMOVE_UNAVAILABLE,
    MARVEL_STATUS_REMOVE_INCOMPLETE,
    MARVEL_STATUS_REMOVE_NOT_REMOVED,
    MARVEL_STATUS_REMOVE_REMOVED
} MarvelStatusRemoveResult;

typedef struct {
    void *ctx;
    /* Actual forward first matching Type lookup. Success with zero means
     * genuinely absent. Provider retains any returned original row through
     * this entire invocation, independently of its membership reference. */
    bool (*find_first)(void *, uint64_t list, int32_t type, uint64_t *row);
    /* Genuine owner virtual OnEnded, before this invocation removes the row. */
    bool (*on_ended)(void *, uint64_t list, uint64_t row);
    /* Actual same-list Remove of the original retained row. Report false
     * removed when already unlinked; never locate a replacement by Type. */
    bool (*remove_original)(void *, uint64_t list, uint64_t row, bool *removed);
} MarvelStatusRemoveOps;

/* Ordinary Remove of the proven plain StatusEffect members only. Caller
 * retains the real list and owner across reentry, with no reused row
 * identity, allocator or equality override. INCOMPLETE can follow OnEnded
 * and is never replayable. No snapshot, mass-clear, or actor lifecycle. */
static inline MarvelStatusRemoveResult marvel_status_remove(
    const MarvelStatusRemoveOps *ops, uint64_t list, int32_t type)
{
    if (!ops || !list || !ops->find_first)
        return MARVEL_STATUS_REMOVE_UNAVAILABLE;
    uint64_t row = 0;
    if (!ops->find_first(ops->ctx, list, type, &row))
        return MARVEL_STATUS_REMOVE_UNAVAILABLE;
    if (!row)
        return MARVEL_STATUS_REMOVE_NOT_REMOVED;
    if (!ops->on_ended || !ops->remove_original)
        return MARVEL_STATUS_REMOVE_UNAVAILABLE;
    bool removed;
    if (!ops->on_ended(ops->ctx, list, row) ||
        !ops->remove_original(ops->ctx, list, row, &removed))
        return MARVEL_STATUS_REMOVE_INCOMPLETE;
    return removed ? MARVEL_STATUS_REMOVE_REMOVED : MARVEL_STATUS_REMOVE_NOT_REMOVED;
}

#endif
