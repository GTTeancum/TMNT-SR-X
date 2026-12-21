#ifndef MARVEL_INPUT_ACTION_RELEASE_H
#define MARVEL_INPUT_ACTION_RELEASE_H

#include "marvel_input_action_catalog.h"

typedef struct {
    void *ctx;
    bool (*read_just_reset)(void *, MarvelInputActionObject, bool *);
    /* Original current held query on exactly this action/actual controller
     * kind, including its priority and binding behavior. Not the outer
     * Player held/active gate, a physical pad bit, or an inferred edge. */
    bool (*read_triggered)(void *, MarvelInputActionObject, int32_t input_kind, bool *);
} MarvelInputReleaseOps;

/* The actual InputActionID's known bound object (zero for genuine no
 * binding) and controller query kind are already resolved. Call only on
 * the admitted base InputAction release method, not virtual overrides.
 * Success false is genuine nonrelease; unavailable leaves out unchanged.
 * Keep the selected action alive and do not relink it during this visit. */
bool marvel_input_action_released(const MarvelInputReleaseOps *, MarvelInputActionObject,
                                  int32_t input_kind, bool *);

#endif
