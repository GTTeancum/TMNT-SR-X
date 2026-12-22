#ifndef MARVEL_INPUT_MENU_DIRECTION_TICK_H
#define MARVEL_INPUT_MENU_DIRECTION_TICK_H

#include "marvel_input_action_catalog.h"

typedef enum {
    MARVEL_MENU_TICK_UP,
    MARVEL_MENU_TICK_DOWN,
    MARVEL_MENU_TICK_LEFT,
    MARVEL_MENU_TICK_RIGHT
} MarvelMenuTickSide; /* Semantic slots; not raw button or catalog indices. */

typedef bool (*MarvelMenuVisitActualSideTick)(void *, MarvelInputDirectionObject,
                                              MarvelMenuTickSide);

/* Only the original admitted stock MenuMove four-direction Tick span,
 * after context input, over the actual retained direction owner. For
 * each side perform that side's original child Tick visit, preserving
 * actual ref reads, lifetime and argument evaluation in the real visit.
 * The same object reached via two sides is two visits.
 * Never move this before context or use the different GetDirection
 * value-query order. This is not MenuController.Tick in full, a timer
 * writer, a new clock or a provider. False may follow child effects:
 * do not replay the prefix, retry, or invent a fallback. */
static inline bool marvel_input_menu_direction_tick(
    void *ctx, MarvelMenuVisitActualSideTick visit, MarvelInputDirectionObject direction)
{
    if (!visit || !direction.value)
        return false;
    return visit(ctx, direction, MARVEL_MENU_TICK_UP) &&
           visit(ctx, direction, MARVEL_MENU_TICK_DOWN) &&
           visit(ctx, direction, MARVEL_MENU_TICK_LEFT) &&
           visit(ctx, direction, MARVEL_MENU_TICK_RIGHT);
}

#endif
