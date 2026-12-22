#ifndef MARVEL_TITLE_GRID_FOREIGN_CLAIM_GATE_H
#define MARVEL_TITLE_GRID_FOREIGN_CLAIM_GATE_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    bool actual_flag_three_observed, custom_flag_three;
    bool actual_counts_observed;
    int32_t live_character_catalog_count, actual_max_players;
} MarvelTitleForeignClaimFacts;

typedef enum {
    MARVEL_TITLE_FOREIGN_CLAIMS_UNAVAILABLE,
    MARVEL_TITLE_FOREIGN_CLAIMS_SKIP,
    MARVEL_TITLE_FOREIGN_CLAIMS_KEEP_VISIT
} MarvelTitleForeignClaimGate;

/* Only the original mode-0 Disabled rebuild's foreign-claim restriction
 * on already qualified source observations. Does not apply to the local
 * panel's own claims or authorize any particular seat or occupied slot.
 * A true actual flag alone determines this value; this leaf does not
 * specify retail getter reads, omission/order, or how facts are kept
 * live. Count means the real CharacterManager catalog, not the grid,
 * heroes, players or cached save. No participant iteration or flags. */
static inline MarvelTitleForeignClaimGate marvel_title_grid_foreign_claim_gate(
    const MarvelTitleForeignClaimFacts *facts)
{
    if (!facts || !facts->actual_flag_three_observed)
        return MARVEL_TITLE_FOREIGN_CLAIMS_UNAVAILABLE;
    if (facts->custom_flag_three)
        return MARVEL_TITLE_FOREIGN_CLAIMS_SKIP;
    if (!facts->actual_counts_observed || facts->live_character_catalog_count < 0 ||
        facts->actual_max_players < 0 || facts->actual_max_players > INT32_MAX / 2)
        return MARVEL_TITLE_FOREIGN_CLAIMS_UNAVAILABLE;

    const int32_t minimum_catalog_size = 2 * facts->actual_max_players;
    return facts->live_character_catalog_count < minimum_catalog_size ?
           MARVEL_TITLE_FOREIGN_CLAIMS_SKIP : MARVEL_TITLE_FOREIGN_CLAIMS_KEEP_VISIT;
}

#endif
