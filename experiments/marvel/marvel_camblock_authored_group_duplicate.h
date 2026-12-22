#ifndef MARVEL_CAMBLOCK_AUTHORED_GROUP_DUPLICATE_H
#define MARVEL_CAMBLOCK_AUTHORED_GROUP_DUPLICATE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum {
    MARVEL_RESET_GROUP_DUPLICATE_UNAVAILABLE,
    MARVEL_RESET_GROUP_DUPLICATE_NO,
    MARVEL_RESET_GROUP_DUPLICATE_YES
} MarvelResetGroupDuplicate;

/* Exact authored GroupID comparison for these original row visits; true
 * means a completed equality result over qualified row observations,
 * including known false. Compare must not introduce live source getter
 * effects or assume this scan is the source's getter order.
 * No compressed group ordinal, tier, disabled flag or transport here. */
typedef bool (*MarvelCompareOriginalResetGroup)(
    void *, uint64_t current_row, uint64_t candidate_row, bool *equal);

/* Value resolution for ResetWave's HasDuplicate(i,false) at an actual
 * known nonempty current GroupID. Supply the genuine same ordered wave
 * list with its full retained extent; the comparer handles real other
 * row GroupID values and exact source equality, not assumed string
 * normalization. Excludes only the current ordinal, not identical row
 * identities at other ordinals. No instanced/tier-overlap policy, live
 * enumeration or schedule. Missing rows/comparisons are not a duplicate
 * or absent result. */
static inline MarvelResetGroupDuplicate marvel_camblock_authored_group_duplicate(
    const uint64_t *rows, size_t count, size_t current,
    bool actual_current_group_known_nonempty,
    MarvelCompareOriginalResetGroup compare, void *ctx)
{
    if (!rows || !actual_current_group_known_nonempty ||
        count > SIZE_MAX / sizeof(*rows) || current >= count || !rows[current])
        return MARVEL_RESET_GROUP_DUPLICATE_UNAVAILABLE;

    for (size_t i = 0; i < count; ++i) {
        bool equal;
        if (i == current)
            continue;
        if (!rows[i] || !compare || !compare(ctx, rows[current], rows[i], &equal))
            return MARVEL_RESET_GROUP_DUPLICATE_UNAVAILABLE;
        if (equal)
            return MARVEL_RESET_GROUP_DUPLICATE_YES;
    }
    return MARVEL_RESET_GROUP_DUPLICATE_NO;
}

#endif
