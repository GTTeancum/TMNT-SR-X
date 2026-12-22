#ifndef MARVEL_TITLE_GRID_PHASE_H
#define MARVEL_TITLE_GRID_PHASE_H

#include "marvel_character_grid_nav.h"

/* Borrowed, actual shared Items. The owner keeps the list live for this
 * synchronous call and supplies the actual control's per-panel fields. */
typedef struct {
    const MarvelCharacterGridItem *items;
    size_t count, current;
    float max_move_distance, dot_restriction;
} MarvelTitleGridView;

typedef enum {
    MARVEL_TITLE_STATUS_SELECTION_NOTICE,
    MARVEL_TITLE_STATUS_ACCEPT,
    MARVEL_TITLE_STATUS_CANCEL
} MarvelTitlePanelStatusSite;

/* Actual current participant/panel values for one reached source site.
 * A genuine absent participant/delegate is distinct from an unavailable
 * read. Do not prefetch fields used only by another branch. */
typedef struct {
    bool present, local, local_host;
    bool selecting_main, secondary_used;
    bool current_lock_latch;
    bool has_selection_callback, has_confirm_callback, has_cancel_callback;
} MarvelTitlePanelStatus;

typedef struct {
    /* Obtain current values through real panel/menu input/controller owners. */
    bool (*grid_view)(void *, MarvelTitleGridView *);
    /* True fills both genuine x/y values, including an observed zero.
     * False can follow repeat effects; don't invent idle or replay. */
    bool (*menu_move)(void *, float *x, float *y);
    /* A successful observation fills the actual result, including false.
     * Unavailable input must not advance to another input branch. */
    bool (*menu_accept)(void *, bool *just_triggered);
    bool (*menu_cancel)(void *, bool *just_triggered);
    bool (*controller_kind)(void *, int *kind);
    /* True supplies all fields actually inspected on this source branch.
     * Keep the original provider's conditional reads; don't cache across
     * selection, accept and cancel. False ends the visit without fallback. */
    bool (*panel_status)(void *, MarvelTitlePanelStatusSite, MarvelTitlePanelStatus *);

    /* Effect callbacks report completed original synchronous visits,
     * even a genuine guarded no-op or decline inside the real operation.
     * False may follow an effect: stop without rollback or replay. */
    /* Real control set_Selection writes index, HasChanged and cursor together. */
    bool (*set_selection)(void *, size_t);
    /* True fills the actual HasChanged value, including genuine false. */
    bool (*selection_changed)(void *, bool *has_changed);
    bool (*clear_selection_animation)(void *);
    bool (*update_character_selection)(void *);
    bool (*emit_selection_change)(void *);
    bool (*play_move_cursor_sound)(void *);

    /* Real synchronous owner callbacks; do not replace by stage actor writes. */
    bool (*confirm_character)(void *, unsigned slot);
    bool (*cancel_character)(void *, bool secondary_used);
    bool (*remove_nonhost_participant)(void *);
    bool (*update_enabled_characters)(void *);
} MarvelTitleGridOps;

/* After actual per-panel flag rebuild, before FSM input. This does not send
 * SelectionChange or play sound. No assumptions about a missing participant.
 * Write/update callbacks are needed only for an actual moved repair.
 * INVALID also includes a missing or incomplete reached write or update;
 * an attempted repair is not safe to retry or use as an input fallback. */
MarvelCharacterGridResult marvel_title_grid_repair(
    const MarvelTitleGridOps *, void *panel);

/* Mode 0 only, AFTER existing StateSelectCharacter input admission and LB/RB
 * palette handling. Conditional callbacks are required only if their real
 * branch is reached; no unavailable callback is treated as false or a no-op.
 * Returns false for an unsupported/incomplete host contract, possibly
 * after real input or other effects: do not replay. Accept, even if
 * refused, consumes this phase before cancel. */
bool marvel_title_grid_admitted_input(const MarvelTitleGridOps *, void *panel);

#endif
