#ifndef MARVEL_TITLE_PANEL_PALETTE_INPUT_VISIT_H
#define MARVEL_TITLE_PANEL_PALETTE_INPUT_VISIT_H

#include <stdbool.h>

typedef enum {
    MARVEL_TITLE_PANEL_INPUT_UNAVAILABLE,
    MARVEL_TITLE_PANEL_INPUT_INCOMPLETE,
    MARVEL_TITLE_PANEL_INPUT_NOT_ADMITTED,
    MARVEL_TITLE_PANEL_INPUT_GRID_VISITED
} MarvelTitlePanelPaletteInputResult;

typedef struct {
    void *ctx;
    /* Actual original mode-0 StateSelectCharacter caller admission.
     * True fills the genuine source predicate, including false. */
    bool (*observe_original_panel_input_admission)(void *, void *panel, bool *admitted);
    /* Original palette visits in the qualified span that proceeds into
     * grid input, with true source arguments and any genuine no-op.
     * Not raw shoulder masks, names, a new palette state or remap. */
    bool (*visit_original_palette_input)(void *, void *panel);
    /* Original admitted grid input pass on the same live panel. */
    bool (*visit_original_grid_input)(void *, void *panel);
} MarvelTitlePanelPaletteInputOps;

/* Actual ordinary admitted mode-0 palette-before-grid span only. The
 * original owner establishes the correct visit, resolves all caller
 * conditions and keeps the panel retained through effects. This leaf
 * does not implement those conditions or claim other source behavior.
 * False genuine admission skips only this span. An attempted incomplete
 * effect can leave prior writes and must not be replayed or replaced. */
static inline MarvelTitlePanelPaletteInputResult marvel_title_panel_palette_input_visit(
    const MarvelTitlePanelPaletteInputOps *ops, void *panel)
{
    bool admitted;
    if (!ops || !panel || !ops->observe_original_panel_input_admission)
        return MARVEL_TITLE_PANEL_INPUT_UNAVAILABLE;
    if (!ops->observe_original_panel_input_admission(ops->ctx, panel, &admitted))
        return MARVEL_TITLE_PANEL_INPUT_INCOMPLETE;
    if (!admitted)
        return MARVEL_TITLE_PANEL_INPUT_NOT_ADMITTED;

    if (!ops->visit_original_palette_input || !ops->visit_original_grid_input ||
        !ops->visit_original_palette_input(ops->ctx, panel) ||
        !ops->visit_original_grid_input(ops->ctx, panel))
        return MARVEL_TITLE_PANEL_INPUT_INCOMPLETE;
    return MARVEL_TITLE_PANEL_INPUT_GRID_VISITED;
}

#endif
