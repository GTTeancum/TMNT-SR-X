#ifndef MARVEL_TITLE_CHARACTER_SELECT_BASE_VISIT_H
#define MARVEL_TITLE_CHARACTER_SELECT_BASE_VISIT_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_TITLE_CHARACTER_SELECT_UNAVAILABLE,
    MARVEL_TITLE_CHARACTER_SELECT_INCOMPLETE,
    MARVEL_TITLE_CHARACTER_SELECT_OTHER_STATE,
    MARVEL_TITLE_CHARACTER_SELECT_CONTAINER_VISITED
} MarvelTitleCharacterSelectBaseResult;

typedef struct {
    void *ctx;
    /* Actual inherited MultiplayerMenuContext.Tick of this same
       retained CharacterSelect with the original call operands. */
    bool (*visit_original_inherited_menu_tick)(void *, void *context);
    /* The genuinely reached original post-base context state. True
       supplies its lossless original ID, not a TMNT/panel state. */
    bool (*observe_original_context_state)(void *, void *context, int32_t *state);
    /* Actual selected source container at this original visit. */
    bool (*visit_original_selection_container)(void *, void *context);
} MarvelTitleCharacterSelectBaseOps;

/* Only the original CharacterSelect.Tick base/state/container span.
 * Preserve the actual inherited work before observing state; don't
 * reuse a prior state or a direction sampled in an earlier call.
 * OTHER_STATE only describes this span, not the rest of the method.
 * Keep the same real context retained; attempted incomplete may
 * leave original effects and cannot be replayed. No outer scheduler. */
static inline MarvelTitleCharacterSelectBaseResult marvel_title_character_select_base_visit(
    const MarvelTitleCharacterSelectBaseOps *ops, void *context)
{
    if (!ops || !context || !ops->visit_original_inherited_menu_tick ||
        !ops->observe_original_context_state)
        return MARVEL_TITLE_CHARACTER_SELECT_UNAVAILABLE;

    int32_t state;
    if (!ops->visit_original_inherited_menu_tick(ops->ctx, context) ||
        !ops->observe_original_context_state(ops->ctx, context, &state))
        return MARVEL_TITLE_CHARACTER_SELECT_INCOMPLETE;
    if (state != 5)
        return MARVEL_TITLE_CHARACTER_SELECT_OTHER_STATE;
    if (!ops->visit_original_selection_container ||
        !ops->visit_original_selection_container(ops->ctx, context))
        return MARVEL_TITLE_CHARACTER_SELECT_INCOMPLETE;
    return MARVEL_TITLE_CHARACTER_SELECT_CONTAINER_VISITED;
}

#endif
