#ifndef MARVEL_TITLE_SECOND_CONFIRM_READY_H
#define MARVEL_TITLE_SECOND_CONFIRM_READY_H

#include <stdbool.h>

typedef enum {
    MARVEL_TITLE_SECOND_CONFIRM_UNAVAILABLE,
    MARVEL_TITLE_SECOND_CONFIRM_INCOMPLETE,
    MARVEL_TITLE_SECOND_CONFIRM_READY_VISIT_COMPLETE
} MarvelTitleSecondConfirmResult;

typedef struct {
    void *ctx;
    /* True fills the actual participant StartedGame at this source site.
     * The original providers retain actual participant resolution and
     * its lifetime, not a substitute current actor or new roster read. */
    bool (*observe_original_participant_started_game)(void *, void *panel, bool *);
    bool (*visit_original_virtual_start_game)(void *, void *panel);
    bool (*visit_original_virtual_start_level)(void *, void *panel);
    /* The actual original panel Ready state visit, not a launch request
     * or a raw write of the managed state number into the native FSM. */
    bool (*visit_original_panel_ready)(void *, void *panel);
} MarvelTitleSecondConfirmOps;

/* Only the true ordinary mode-0 second-slot confirmation tail after
 * the original selection write, art, and hero sound. Use the same
 * retained panel through each synchronous call. Select exactly the
 * actual virtual StartGame or StartLevel visit, then the original
 * Ready transition. No first-slot direction, container notification,
 * outer host launch, roster changes, or participant lifecycle internals.
 * Incomplete may follow original work: do not replay, roll back or
 * pretend Ready was observed. */
static inline MarvelTitleSecondConfirmResult marvel_title_second_confirm_ready(
    const MarvelTitleSecondConfirmOps *ops, void *panel)
{
    if (!ops || !panel || !ops->observe_original_participant_started_game)
        return MARVEL_TITLE_SECOND_CONFIRM_UNAVAILABLE;

    bool started;
    if (!ops->observe_original_participant_started_game(ops->ctx, panel, &started))
        return MARVEL_TITLE_SECOND_CONFIRM_INCOMPLETE;

    const bool ran = started
        ? (ops->visit_original_virtual_start_level &&
           ops->visit_original_virtual_start_level(ops->ctx, panel))
        : (ops->visit_original_virtual_start_game &&
           ops->visit_original_virtual_start_game(ops->ctx, panel));
    if (!ran || !ops->visit_original_panel_ready ||
        !ops->visit_original_panel_ready(ops->ctx, panel))
        return MARVEL_TITLE_SECOND_CONFIRM_INCOMPLETE;
    return MARVEL_TITLE_SECOND_CONFIRM_READY_VISIT_COMPLETE;
}

#endif
