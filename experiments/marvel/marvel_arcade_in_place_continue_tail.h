#ifndef MARVEL_ARCADE_IN_PLACE_CONTINUE_TAIL_H
#define MARVEL_ARCADE_IN_PLACE_CONTINUE_TAIL_H

#include <stdbool.h>

typedef enum {
    MARVEL_ARCADE_CONTINUE_TAIL_UNAVAILABLE,
    MARVEL_ARCADE_CONTINUE_TAIL_INCOMPLETE,
    MARVEL_ARCADE_CONTINUE_TAIL_COMPLETE
} MarvelArcadeContinueTailResult;

typedef struct {
    void *ctx;
    /* Original actual panel selection-dirty operation. */
    bool (*mark_selection_dirty)(void *);
    /* Actual SelectCharacter transition on this same panel. */
    bool (*enter_select_character)(void *);
} MarvelArcadeContinueTailOps;

/* Only the proven CharacterSelectionPanel.UseContinue tail, after its
 * actual debit/score work, selected-character clears and Scene pair
 * removal have all run. No opinion about their ordering, no global
 * unregister, spawn, refill, or new-stage restart. Retain this same
 * panel and its real usedContinue cell across the synchronous effects. */
static inline MarvelArcadeContinueTailResult
marvel_arcade_finish_in_place_continue(const MarvelArcadeContinueTailOps *ops,
    bool *used_continue)
{
    if (!ops || !used_continue || !ops->mark_selection_dirty ||
        !ops->enter_select_character)
        return MARVEL_ARCADE_CONTINUE_TAIL_UNAVAILABLE;
    if (!ops->mark_selection_dirty(ops->ctx))
        return MARVEL_ARCADE_CONTINUE_TAIL_INCOMPLETE;
    *used_continue=true;
    return ops->enter_select_character(ops->ctx) ? MARVEL_ARCADE_CONTINUE_TAIL_COMPLETE :
                                                  MARVEL_ARCADE_CONTINUE_TAIL_INCOMPLETE;
}
#endif
