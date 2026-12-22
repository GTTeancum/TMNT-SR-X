#ifndef MARVEL_CHARACTER_STATUS_FX_RESET_H
#define MARVEL_CHARACTER_STATUS_FX_RESET_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint64_t *slowed_fx;
    uint64_t *cosmic_hold_fx;
    uint64_t *burning_fx;
} MarvelCharacterStatusFxResetCells;

/* Initialized Character.Reset, only the three contiguous authored null
 * stores. Each pointer is a distinct owner cell from the same retained
 * Character incarnation, using zero for actual null. No FX stop, unlink,
 * virtual Ended, or list resets; the earlier cold list clear and later
 * burn instigator/residual writes remain separate source operations. */
static inline bool marvel_character_reset_status_fx_refs(
    const MarvelCharacterStatusFxResetCells *cells)
{
    if (!cells || !cells->slowed_fx || !cells->cosmic_hold_fx ||
        !cells->burning_fx)
        return false;
    *cells->slowed_fx = 0;
    *cells->cosmic_hold_fx = 0;
    *cells->burning_fx = 0;
    return true;
}

#endif
