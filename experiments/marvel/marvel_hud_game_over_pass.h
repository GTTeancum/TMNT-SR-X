#ifndef MARVEL_HUD_GAME_OVER_PASS_H
#define MARVEL_HUD_GAME_OVER_PASS_H

#include <stdbool.h>
#include <stddef.h>

typedef enum {
    MARVEL_HUD_GAME_OVER_UNAVAILABLE,
    MARVEL_HUD_GAME_OVER_INCOMPLETE,
    MARVEL_HUD_GAME_OVER_COMPLETE
} MarvelHudGameOverResult;

typedef struct {
    void *ctx;
    bool (*is_host)(void *,bool *);
    bool (*registered_player_count)(void *,size_t *);
    /* The actual ordered panel visit with DoPanelGameOverCheck, including
     * its genuine early exit. Not IsGameOverOrInContinue, seat count,
     * active actor/lives, or a new inferred panel list. */
    bool (*all_panels_pass)(void *,bool *);
    bool (*dismiss_remaining_continue_huds)(void *);
    /* Original virtual OnGameOver; the real GameInfo supplies the typed
     * failed result. Do not request a native GameOver-menu fade here. */
    bool (*on_game_over)(void *);
} MarvelHudGameOverOps;

/* The existing MainHUD owns both actual plain cells, disjoint and retained
 * over the synchronous callbacks. Call only at the real mid-HUD phase and
 * with that same tick's dt. No clock, panel FSM, new latch, or second loop.
 * INCOMPLETE may follow a write or callback: never fall back or replay. */
static inline MarvelHudGameOverResult marvel_hud_game_over_pass(
    bool *called_game_over,float *remaining,float dt,
    const MarvelHudGameOverOps *ops)
{
    if (!ops || !called_game_over || !remaining)
        return MARVEL_HUD_GAME_OVER_UNAVAILABLE;
    if (!*called_game_over) {
        bool is_host;
        if (!ops->is_host || !ops->is_host(ops->ctx,&is_host))
            return MARVEL_HUD_GAME_OVER_UNAVAILABLE;
        if (is_host) {
            size_t count;
            if (!ops->registered_player_count ||
                !ops->registered_player_count(ops->ctx,&count))
                return MARVEL_HUD_GAME_OVER_UNAVAILABLE;
            if (count) {
                bool admitted;
                if (!ops->all_panels_pass || !ops->all_panels_pass(ops->ctx,&admitted))
                    return MARVEL_HUD_GAME_OVER_UNAVAILABLE;
                if (admitted) {
                    if (!ops->dismiss_remaining_continue_huds)
                        return MARVEL_HUD_GAME_OVER_UNAVAILABLE;
                    *remaining=2.f;
                    *called_game_over=true;
                    if (!ops->dismiss_remaining_continue_huds(ops->ctx))
                        return MARVEL_HUD_GAME_OVER_INCOMPLETE;
                }
            }
        }
    }
    if (*remaining>0.f) {
        *remaining-=dt;
        if (*remaining<=0.f &&
            (!ops->on_game_over || !ops->on_game_over(ops->ctx)))
            return MARVEL_HUD_GAME_OVER_INCOMPLETE;
    }
    return MARVEL_HUD_GAME_OVER_COMPLETE;
}
#endif
