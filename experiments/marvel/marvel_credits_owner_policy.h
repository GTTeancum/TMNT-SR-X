#ifndef MARVEL_CREDITS_OWNER_POLICY_H
#define MARVEL_CREDITS_OWNER_POLICY_H

#include <stdbool.h>

typedef enum {
    MARVEL_CREDITS_OWNER_UNAVAILABLE,
    MARVEL_CREDITS_OWNER_INCOMPLETE,
    MARVEL_CREDITS_OWNER_COMPLETE
} MarvelCreditsOwnerResult;

typedef struct {
    void *credits;
    /* The actual CreditsMenu's original authored display initialization;
     * no TMNT title-credit fallback. Keep component order in the provider. */
    bool (*reset_original_display)(void *);
    /* Set the genuine MultiDash visibility from this original visit's
     * actual InGame observation. Getter/receiver details stay with owner. */
    bool (*set_multidash_from_actual_ingame)(void *);
    bool (*write_terminal_timer)(void *, float);
    bool (*play_authored_credits_music)(void *);
} MarvelCreditsResetOps;

/* Actual CreditsMenu.Reset only, with the true context retained. No
 * other title state, second clock, timer aging, input or playback proof.
 * INCOMPLETE can follow actual writes and must not replay this visit. */
static inline MarvelCreditsOwnerResult marvel_credits_reset(const MarvelCreditsResetOps *ops)
{
    if (!ops || !ops->credits || !ops->reset_original_display ||
        !ops->set_multidash_from_actual_ingame || !ops->write_terminal_timer ||
        !ops->play_authored_credits_music)
        return MARVEL_CREDITS_OWNER_UNAVAILABLE;
    if (!ops->reset_original_display(ops->credits) ||
        !ops->set_multidash_from_actual_ingame(ops->credits) ||
        !ops->write_terminal_timer(ops->credits, 1.0f) ||
        !ops->play_authored_credits_music(ops->credits))
        return MARVEL_CREDITS_OWNER_INCOMPLETE;
    return MARVEL_CREDITS_OWNER_COMPLETE;
}

/* Positive actual host GoNext in in-game Arcade only, after the genuine
 * existing credits finish/skip admission. Request the real authored
 * CharacterSelect context, black, one second, add=false, fadeOutMusic=true.
 * No title/mission/stage fallback, early Arcade reset, or loaded proof. */
static inline MarvelCreditsOwnerResult marvel_credits_request_arcade_return(
    void *actual_credits, bool (*switch_character_select_black)(void *, float, bool, bool))
{
    if (!actual_credits || !switch_character_select_black)
        return MARVEL_CREDITS_OWNER_UNAVAILABLE;
    return switch_character_select_black(actual_credits, 1.0f, false, true)
        ? MARVEL_CREDITS_OWNER_COMPLETE
        : MARVEL_CREDITS_OWNER_INCOMPLETE;
}

#endif
