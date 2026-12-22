#ifndef MARVEL_TITLE_CHANGED_PANEL_QUEUE_DRAIN_H
#define MARVEL_TITLE_CHANGED_PANEL_QUEUE_DRAIN_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_CHANGED_PANEL_QUEUE_UNAVAILABLE,
    MARVEL_CHANGED_PANEL_QUEUE_INCOMPLETE,
    MARVEL_CHANGED_PANEL_QUEUE_DRAINED
} MarvelChangedPanelQueueDrainResult;

typedef enum {
    MARVEL_CHANGED_PANEL_NEXT_UNAVAILABLE,
    MARVEL_CHANGED_PANEL_NEXT_EMPTY,
    MARVEL_CHANGED_PANEL_NEXT_ENTRY
} MarvelChangedPanelNext;

typedef struct {
    void *ctx;
    /* Actual original continuation check and next dequeue on this
       container's queue. EMPTY is the genuine termination observation;
       ENTRY supplies a real already-popped panel retained for its visit. */
    MarvelChangedPanelNext (*dequeue_original_next)(void *, MarvelHeroIdentity container,
                                                     MarvelHeroIdentity *changed_panel);
    /* Original whole visit for this one dequeued panel, including its
       own permission read. True includes a genuine allowed skip. */
    bool (*handle_original_dequeued_entry)(void *, MarvelHeroIdentity container,
                                            MarvelHeroIdentity changed_panel);
} MarvelChangedPanelQueueDrainOps;

/* Actual already-admitted ValidateCharacterChanges drain. The original
   provider owns queue order, continuation and actual removals. Do not
   pre-snapshot/deduplicate entries or stop for a genuine allowed skip.
   Nothing here defines behavior for unavailable/null entries, queue
   scheduling, later repairs, or other container tasks. Once a queue
   provider was invoked, failure isn't rollback or permission to repop. */
static inline MarvelChangedPanelQueueDrainResult marvel_title_drain_original_changed_panels(
    const MarvelChangedPanelQueueDrainOps *ops, MarvelHeroIdentity container)
{
    if (!ops || !container || !ops->dequeue_original_next)
        return MARVEL_CHANGED_PANEL_QUEUE_UNAVAILABLE;

    for (;;) {
        MarvelHeroIdentity panel = 0;
        const MarvelChangedPanelNext next =
            ops->dequeue_original_next(ops->ctx, container, &panel);
        if (next == MARVEL_CHANGED_PANEL_NEXT_EMPTY)
            return MARVEL_CHANGED_PANEL_QUEUE_DRAINED;
        if (next != MARVEL_CHANGED_PANEL_NEXT_ENTRY || !panel ||
            !ops->handle_original_dequeued_entry ||
            !ops->handle_original_dequeued_entry(ops->ctx, container, panel))
            return MARVEL_CHANGED_PANEL_QUEUE_INCOMPLETE;
    }
}

#endif
