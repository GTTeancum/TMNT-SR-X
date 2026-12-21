#ifndef MARVEL_CHARACTER_OVERLAY_PAUSE_H
#define MARVEL_CHARACTER_OVERLAY_PAUSE_H

#include <stdbool.h>
#include <stdint.h>

/* Exact tail of Character.set_Paused for the real ordered typed component
 * collection, after the existing body and two ordinary overlay setters.
 * Tokens are retained existing identities, not native pointer casts.
 * The begin owner must apply the actual OfType<OverlayComponent> selection;
 * this helper must not enumerate a render list or an actor snapshot. */
typedef struct {
    void *ctx;
    /* False publishes no owned enumerator; provider cleans a failed begin. */
    bool (*begin)(void *, uint64_t *enumerator);
    bool (*move_next)(void *, uint64_t enumerator, bool *has_current);
    bool (*read_current)(void *, uint64_t enumerator, uint64_t *overlay);
    bool (*set_overlay_paused)(void *, uint64_t overlay, bool paused);
    bool (*dispose)(void *, uint64_t enumerator);
} MarvelCharacterOverlayPauseOps;

/* False may follow earlier overlay writes. Never retry or clear them. The
 * provider retains the same enumerator and observed overlay across its
 * synchronous setter. Pause does not hide or stop the overlay. */
static inline bool marvel_character_pause_overlay_components(
    const MarvelCharacterOverlayPauseOps *o, bool paused)
{
    if (!o || !o->begin || !o->move_next || !o->read_current ||
        !o->set_overlay_paused || !o->dispose)
        return false;

    uint64_t enumerator = 0;
    if (!o->begin(o->ctx, &enumerator) || !enumerator)
        return false;

    bool complete = false;
    for (;;) {
        bool has_current;
        if (!o->move_next(o->ctx, enumerator, &has_current))
            break;
        if (!has_current) {
            complete = true;
            break;
        }
        uint64_t overlay = 0;
        if (!o->read_current(o->ctx, enumerator, &overlay) || !overlay ||
            !o->set_overlay_paused(o->ctx, overlay, paused))
            break;
    }
    const bool disposed = o->dispose(o->ctx, enumerator);
    return complete && disposed;
}

#endif
