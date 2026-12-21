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

/* Shared exact OfType enumeration tail for Character.Paused and the
 * Player special-freeze component Tick. The caller supplies a genuine
 * visit from that source phase, not a snapshot or renderer enumeration. */
typedef struct {
    void *ctx;
    bool (*begin)(void *, uint64_t *);
    bool (*move_next)(void *, uint64_t, bool *);
    bool (*read_current)(void *, uint64_t, uint64_t *);
    bool (*dispose)(void *, uint64_t);
} MarvelCharacterOverlayEnumeration;

typedef bool (*MarvelCharacterOverlayVisit)(void *, uint64_t);

static inline bool marvel_character_visit_overlay_components(
    const MarvelCharacterOverlayEnumeration *e, MarvelCharacterOverlayVisit visit, void *ctx)
{
    if (!e || !e->begin || !e->move_next || !e->read_current || !e->dispose || !visit)
        return false;
    uint64_t enumerator = 0;
    if (!e->begin(e->ctx, &enumerator) || !enumerator)
        return false;

    bool complete = false;
    for (;;) {
        bool has_current;
        if (!e->move_next(e->ctx, enumerator, &has_current))
            break;
        if (!has_current) {
            complete = true;
            break;
        }
        uint64_t overlay = 0;
        if (!e->read_current(e->ctx, enumerator, &overlay) || !overlay ||
            !visit(ctx, overlay))
            break;
    }
    const bool disposed = e->dispose(e->ctx, enumerator);
    return complete && disposed;
}

typedef struct {
    const MarvelCharacterOverlayPauseOps *ops;
    bool paused;
} MarvelCharacterOverlayPauseVisit;

static inline bool marvel_character_pause_overlay_visit(void *ctx, uint64_t overlay)
{
    const MarvelCharacterOverlayPauseVisit *v = ctx;
    return v->ops->set_overlay_paused(v->ops->ctx, overlay, v->paused);
}

/* False may follow earlier writes. Never retry or clear those writes.
 * Retain each true observed overlay through its synchronous setter. */
static inline bool marvel_character_pause_overlay_components(
    const MarvelCharacterOverlayPauseOps *o, bool paused)
{
    if (!o || !o->set_overlay_paused)
        return false;
    const MarvelCharacterOverlayEnumeration e = {
        .ctx=o->ctx, .begin=o->begin, .move_next=o->move_next,
        .read_current=o->read_current, .dispose=o->dispose
    };
    MarvelCharacterOverlayPauseVisit v = {o, paused};
    return marvel_character_visit_overlay_components(&e, marvel_character_pause_overlay_visit, &v);
}

typedef bool (*MarvelCharacterOverlayTick)(void *, uint64_t, float);
typedef struct {
    void *ctx;
    MarvelCharacterOverlayTick tick;
    float dt;
} MarvelCharacterOverlayTickVisit;

static inline bool marvel_character_tick_overlay_visit(void *ctx, uint64_t overlay)
{
    const MarvelCharacterOverlayTickVisit *v = ctx;
    return v->tick(v->ctx, overlay, v->dt);
}

/* #9624 additional typed overlays only, after the two ordinary overlays
 * and before the main Animator. Tick every real selected list item without
 * visibility filtering/deduplication. No actor timer, pause or hidden phase.
 * False may follow an actual component Tick and must not trigger replay. */
static inline bool marvel_character_tick_overlay_components(
    const MarvelCharacterOverlayEnumeration *e, MarvelCharacterOverlayTick tick, void *ctx, float dt)
{
    if (!tick)
        return false;
    MarvelCharacterOverlayTickVisit v = {ctx, tick, dt};
    return marvel_character_visit_overlay_components(e, marvel_character_tick_overlay_visit, &v);
}

#endif
