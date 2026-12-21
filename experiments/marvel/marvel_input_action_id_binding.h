#ifndef MARVEL_INPUT_ACTION_ID_BINDING_H
#define MARVEL_INPUT_ACTION_ID_BINDING_H

#include "marvel_gameplay_controller_refs.h"
#include "marvel_input_action_catalog.h"

typedef enum {
    MARVEL_INPUT_ID_CHANGED_SET,
    MARVEL_INPUT_ID_CHANGED_ID
} MarvelInputIDChangedProperty;

typedef enum {
    MARVEL_INPUT_ID_BIND_UNAVAILABLE,
    MARVEL_INPUT_ID_BIND_INCOMPLETE,
    MARVEL_INPUT_ID_BIND_COMPLETE
} MarvelInputIDBindResult;

typedef struct {
    void *ctx;
    /* Invoke the actual inherited ID setter, not a raw field assignment.
     * Its existing side effects and property notifications remain intact. */
    bool (*set_inherited_id)(void *, MarvelGameplayActionRef, MarvelInputNameObject);
    /* Use the actual ordinary registry lookup as invoked on this ref
     * after the base write, not the proposed name or active platform set. */
    bool (*resolve_ordinary_action_for_id)(void *, MarvelGameplayActionRef, MarvelInputActionObject *);
    /* Raw field store, without sending a notification. */
    bool (*store_bound_action)(void *, MarvelGameplayActionRef, MarvelInputActionObject);
    /* Resolve the fresh actual registry first, then this ref's current
     * bound-action field at the original owner-lookup visit. Do not
     * reuse the preceding registry, selected set, or name hit. */
    bool (*resolve_set_for_bound_action)(void *, MarvelGameplayActionRef, MarvelInputSetObject *);
    /* Raw Set backing-field store. Do not call a setter which would
     * already emit Set; the explicit notifications below own emission. */
    bool (*store_bound_set)(void *, MarvelGameplayActionRef, MarvelInputSetObject);
    bool (*notify_changed)(void *, MarvelGameplayActionRef, MarvelInputIDChangedProperty);
} MarvelInputIDBindOps;

/* Original ordinary InputActionIDBase assignment order only. Successful
 * resolution can supply a known null action or no set; do not substitute.
 * Retain ref/temporaries through synchronous calls. Written fields and
 * notifications are not rolled back when an incomplete visit stops. */
MarvelInputIDBindResult marvel_input_bind_action_id(const MarvelInputIDBindOps *,
                                                    MarvelGameplayActionRef,
                                                    MarvelInputNameObject id);

#endif
