#ifndef MARVEL_TITLE_STORY_MENU_ENTER_H
#define MARVEL_TITLE_STORY_MENU_ENTER_H

#include "marvel_story_continue.h"

typedef enum {
    MARVEL_TITLE_STORY_MENU_ENTER_UNAVAILABLE,
    MARVEL_TITLE_STORY_MENU_ENTER_INCOMPLETE,
    MARVEL_TITLE_STORY_MENU_ENTER_COMPLETE
} MarvelTitleStoryMenuEnterResult;

typedef struct {
    void *ctx;
    /* Actual HasStoryProgression result at this visit. Its owner uses
     * the real first local participant and its LastStoryStagePlayed,
     * not a completion count or a selected mission. */
    MarvelStoryContinueGate (*observe_original_continue_gate)(void *, void *main_menu);
    bool (*write_original_item0_disabled)(void *, void *main_menu, bool disabled);
    /* Supply the source's actual returning-from-popup-state-8 decision.
     * No guessed getter, new state read, or native state-number mapping.
     * A successful observation fills the out value. */
    bool (*observe_original_from_popup)(void *, void *main_menu, bool *);
    bool (*reset_original_story_menu_selection)(void *, void *main_menu);
    bool (*focus_original_story_menu)(void *, void *main_menu);
} MarvelTitleStoryMenuEnterOps;

/* Already-reached ordinary MainMenu.StateStorySelect Enter only.
 * The original provider retains the same main menu and its real Story
 * control, including original receiver/operand observations. Genuine
 * no progress disables item 0; unknown progress is not no progress.
 * An actual return from popup 8 skips the visual reset but still
 * focuses. Made or attempted changes are not replayable after an
 * incomplete result. No acceptance, stage selection, or save writes. */
static inline MarvelTitleStoryMenuEnterResult marvel_title_story_menu_enter(
    const MarvelTitleStoryMenuEnterOps *ops, void *main_menu)
{
    if (!ops || !main_menu || !ops->observe_original_continue_gate)
        return MARVEL_TITLE_STORY_MENU_ENTER_UNAVAILABLE;

    const MarvelStoryContinueGate gate =
        ops->observe_original_continue_gate(ops->ctx, main_menu);
    if (gate != MARVEL_STORY_CONTINUE_DISABLED &&
        gate != MARVEL_STORY_CONTINUE_ENABLED)
        return MARVEL_TITLE_STORY_MENU_ENTER_INCOMPLETE;
    if (!ops->write_original_item0_disabled ||
        !ops->write_original_item0_disabled(ops->ctx, main_menu,
                                             gate == MARVEL_STORY_CONTINUE_DISABLED))
        return MARVEL_TITLE_STORY_MENU_ENTER_INCOMPLETE;

    bool from_popup;
    if (!ops->observe_original_from_popup ||
        !ops->observe_original_from_popup(ops->ctx, main_menu, &from_popup))
        return MARVEL_TITLE_STORY_MENU_ENTER_INCOMPLETE;
    if (!from_popup &&
        (!ops->reset_original_story_menu_selection ||
         !ops->reset_original_story_menu_selection(ops->ctx, main_menu)))
        return MARVEL_TITLE_STORY_MENU_ENTER_INCOMPLETE;
    if (!ops->focus_original_story_menu ||
        !ops->focus_original_story_menu(ops->ctx, main_menu))
        return MARVEL_TITLE_STORY_MENU_ENTER_INCOMPLETE;
    return MARVEL_TITLE_STORY_MENU_ENTER_COMPLETE;
}

#endif
