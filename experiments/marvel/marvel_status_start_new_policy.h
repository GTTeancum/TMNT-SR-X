#ifndef MARVEL_STATUS_START_NEW_POLICY_H
#define MARVEL_STATUS_START_NEW_POLICY_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    bool present;
    float seconds; /* ignored when absent */
} MarvelStatusInitialDuration;

typedef enum {
    MARVEL_STATUS_START_NEW_UNAVAILABLE,
    MARVEL_STATUS_START_NEW_INCOMPLETE,
    MARVEL_STATUS_START_NEW_COMPLETE
} MarvelStatusStartNewResult;

typedef struct {
    void *ctx;
    bool (*new_plain_status)(void *, uint64_t *row);
    bool (*set_parent)(void *, uint64_t row, uint64_t list);
    bool (*set_type)(void *, uint64_t row, int32_t type);
    bool (*set_duration)(void *, uint64_t row, MarvelStatusInitialDuration);
    /* Original List.Add. On success the membership owns a retained row
     * reference separately from this invocation's pin. */
    bool (*append)(void *, uint64_t list, uint64_t row);
    /* Actual virtual OnStarted through this list's owner. Never substitute
     * a status tick, synthetic FX, or a type lookup for the retained row. */
    bool (*on_started)(void *, uint64_t list, uint64_t row);
} MarvelStatusStartNewOps;

/* New-row branch inside actual StatusEffectList.Add only after original
 * gates and a genuine no-find, not the existing-row merge. Keep list,
 * original owner's incarnation, and new plain row retained until return.
 * The source has no reentrant effect before append in the proven scope:
 * providers cannot admit a concurrent duplicate in that interval. The
 * owner handles lexical retention/release even after failure. Incomplete
 * may follow append/inline OnStarted; no replay, rollback or second Add.
 * COMPLETE does not assert the row remains attached after OnStarted. */
static inline MarvelStatusStartNewResult marvel_status_start_new(
    const MarvelStatusStartNewOps *ops, uint64_t list, int32_t type,
    MarvelStatusInitialDuration duration)
{
    if (!ops || !list || !ops->new_plain_status || !ops->set_parent ||
        !ops->set_type || !ops->set_duration || !ops->append || !ops->on_started)
        return MARVEL_STATUS_START_NEW_UNAVAILABLE;
    uint64_t row = 0;
    if (!ops->new_plain_status(ops->ctx, &row) || !row ||
        !ops->set_parent(ops->ctx, row, list) ||
        !ops->set_type(ops->ctx, row, type) ||
        !ops->set_duration(ops->ctx, row, duration) ||
        !ops->append(ops->ctx, list, row) ||
        !ops->on_started(ops->ctx, list, row))
        return MARVEL_STATUS_START_NEW_INCOMPLETE;
    return MARVEL_STATUS_START_NEW_COMPLETE;
}

#endif
