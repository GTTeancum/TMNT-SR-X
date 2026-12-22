#ifndef MARVEL_TITLE_OCCUPIED_PANEL_READY_H
#define MARVEL_TITLE_OCCUPIED_PANEL_READY_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum {
    MARVEL_TITLE_PANEL_UNQUALIFIED,
    MARVEL_TITLE_PANEL_ACTUAL_VACANT,
    MARVEL_TITLE_PANEL_ACTUAL_OCCUPIED_WITH_STATE
} MarvelTitlePanelReadyObservationKind;

typedef struct {
    MarvelTitlePanelReadyObservationKind kind;
    int32_t original_fsm_state;
} MarvelTitlePanelReadyObservation;

/* Original CharacterSelectionContainer.IsEveryoneReady value, only for
 * a complete genuine view with at least one truly occupied panel. The
 * owner pins the actual panels and supplies their authentic occupancy
 * and original state at the admitted source observation, not a native
 * cursor/FSM alias, cached Ready icon or empty record sentinel. Actual
 * vacant slots do not contribute. Unknown rows or unsupported all-vacant
 * shapes leave the output unchanged. No live reads, original getter or
 * visit schedule, roster or host predicate, input or launch permission. */
static inline bool marvel_title_occupied_panels_ready_from_observations(
    const MarvelTitlePanelReadyObservation *panels, size_t count, bool *out_ready)
{
    if (!panels || !count || !out_ready || count > SIZE_MAX/sizeof(*panels))
        return false;

    enum { SOURCE_PANEL_READY_STATE = 3 };
    bool have_occupied = false;
    bool ready = true;
    for (size_t i=0; i<count; ++i) {
        const MarvelTitlePanelReadyObservation *const panel = &panels[i];
        if (panel->kind == MARVEL_TITLE_PANEL_ACTUAL_VACANT)
            continue;
        if (panel->kind != MARVEL_TITLE_PANEL_ACTUAL_OCCUPIED_WITH_STATE)
            return false;
        have_occupied = true;
        if (panel->original_fsm_state != SOURCE_PANEL_READY_STATE)
            ready = false;
    }
    if (!have_occupied)
        return false;

    *out_ready = ready;
    return true;
}

#endif
