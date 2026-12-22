#include "marvel_title_grid_phase.h"

static bool view(const MarvelTitleGridOps *ops, void *panel,
                 MarvelTitleGridView *v)
{
    return ops && ops->grid_view && ops->grid_view(panel, v) &&
           v->items && v->current < v->count;
}

MarvelCharacterGridResult marvel_title_grid_repair(
    const MarvelTitleGridOps *ops, void *panel)
{
    MarvelTitleGridView v;
    if (!view(ops, panel, &v))
        return MARVEL_GRID_INVALID;

    size_t next;
    MarvelCharacterGridResult result = marvel_character_grid_validate(
        v.items, v.count, v.current, &next);
    if (result == MARVEL_GRID_MOVED &&
        (!ops->set_selection || !ops->set_selection(panel, next) ||
         !ops->update_character_selection || !ops->update_character_selection(panel)))
        return MARVEL_GRID_INVALID;
    return result;
}

bool marvel_title_grid_admitted_input(const MarvelTitleGridOps *ops, void *panel)
{
    if (!ops || !ops->selection_changed || !ops->menu_move || !ops->menu_accept)
        return false;

    float x, y;
    if (!ops->menu_move(panel, &x, &y))
        return false;
    MarvelTitleGridView v;
    if (!view(ops, panel, &v))
        return false;
    size_t next;
    MarvelCharacterGridResult moved = marvel_character_grid_move(
        v.items, v.count, v.current, x, y,
        v.max_move_distance, v.dot_restriction, &next);
    if (moved == MARVEL_GRID_INVALID)
        return false;
    if (moved == MARVEL_GRID_MOVED &&
        (!ops->set_selection || !ops->set_selection(panel, next)))
        return false;

    /* Stock reads actual HasChanged even when this directional call didn't
     * write. A preceding validation may have set it on the real control. */
    bool changed;
    if (!ops->selection_changed(panel, &changed))
        return false;
    if (changed) {
        if (!ops->clear_selection_animation || !ops->clear_selection_animation(panel) ||
            !ops->update_character_selection || !ops->update_character_selection(panel))
            return false;
        MarvelTitlePanelStatus status;
        if (!ops->panel_status ||
            !ops->panel_status(panel, MARVEL_TITLE_STATUS_SELECTION_NOTICE, &status))
            return false;
        if (status.present && status.local && status.has_selection_callback) {
            if (!ops->emit_selection_change || !ops->emit_selection_change(panel) ||
                !ops->play_move_cursor_sound || !ops->play_move_cursor_sound(panel))
                return false;
        }
    }
    bool accepted;
    if (!ops->menu_accept(panel, &accepted))
        return false;
    if (!accepted) {
        int kind;
        if (!ops->controller_kind || !ops->controller_kind(panel, &kind))
            return false;
        accepted = kind == 9;
    }
    if (accepted) {
        MarvelTitlePanelStatus status;
        if (!ops->panel_status || !ops->panel_status(panel, MARVEL_TITLE_STATUS_ACCEPT, &status))
            return false;
        if (status.present && status.local && status.has_confirm_callback &&
            !status.current_lock_latch) {
            if (!ops->confirm_character ||
                !ops->confirm_character(panel, status.selecting_main ? 0u : 1u) ||
                !ops->update_enabled_characters || !ops->update_enabled_characters(panel))
                return false;
        }
        return true;
    }
    bool canceled;
    if (!ops->menu_cancel || !ops->menu_cancel(panel, &canceled))
        return false;
    if (canceled) {
        if (!ops->clear_selection_animation || !ops->clear_selection_animation(panel))
            return false;
        MarvelTitlePanelStatus status;
        if (!ops->panel_status || !ops->panel_status(panel, MARVEL_TITLE_STATUS_CANCEL, &status))
            return false;
        if (status.selecting_main) {
            if (status.present && !status.local_host &&
                (!ops->remove_nonhost_participant || !ops->remove_nonhost_participant(panel)))
                return false;
        } else if (status.present && status.local && status.has_cancel_callback) {
            if (!ops->cancel_character || !ops->cancel_character(panel, status.secondary_used) ||
                !ops->update_enabled_characters || !ops->update_enabled_characters(panel))
                return false;
        }
    }
    return true;
}
