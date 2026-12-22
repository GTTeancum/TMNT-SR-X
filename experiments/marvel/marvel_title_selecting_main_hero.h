#ifndef MARVEL_TITLE_SELECTING_MAIN_HERO_H
#define MARVEL_TITLE_SELECTING_MAIN_HERO_H

#include <stdbool.h>

typedef struct {
    void *ctx;
    /* Actual first participant-presence observation for this panel.
     * Success with present=false is a real observed null. */
    bool (*read_original_participant_presence)(void *, void *panel, bool *present);
    /* Actual Heroes[0].SlotUsed read at its reached original visit.
     * Keep the original participant/row acquisition and lifetime here;
     * do not substitute this panel's selected actor, cached index, art,
     * body presence, or a flag from the native title. */
    bool (*read_original_primary_slot_used)(void *, void *panel, bool *used);
} MarvelTitleSelectingMainHeroOps;

/* Actual CharacterSelectionPanel.SelectingMainHero getter only. No
 * participant selects main without visiting the roster. With a real
 * participant, negating its original primary SlotUsed selects the mode.
 * Successful callbacks fill their result. Missing/unqualified data is
 * not a null participant or unused slot; failure leaves out unchanged.
 * No source argument reread/capture claim, writes, or phase logic. */
static inline bool marvel_title_read_selecting_main_hero(
    const MarvelTitleSelectingMainHeroOps *ops, void *panel, bool *out)
{
    bool present;
    if (!ops || !panel || !out || !ops->read_original_participant_presence ||
        !ops->read_original_participant_presence(ops->ctx, panel, &present))
        return false;
    if (!present) {
        *out = true;
        return true;
    }

    bool used;
    if (!ops->read_original_primary_slot_used ||
        !ops->read_original_primary_slot_used(ops->ctx, panel, &used))
        return false;
    *out = !used;
    return true;
}

#endif
