#ifndef MARVEL_LOCAL_CONTROLLER_PREPARE_H
#define MARVEL_LOCAL_CONTROLLER_PREPARE_H

#include "marvel_gameplay_controller_refs.h"

typedef enum {
    MARVEL_LOCAL_CONTROLLER_PREPARE_UNAVAILABLE,
    MARVEL_LOCAL_CONTROLLER_PREPARE_INCOMPLETE,
    MARVEL_LOCAL_CONTROLLER_PREPARE_COMPLETE
} MarvelLocalControllerPrepareResult;

/* Source ordering inside an admitted local AddPlayer, before creation of
 * its PlayerInfo. The registered factory is the actual resolved native
 * equivalent of the product configuration; not an existing menu/body
 * controller or a factory selected by seat, index, or missing data.
 * A successful construct yields a new typed controller whose owner
 * retains it through Reset, both input assignments, and the caller's
 * following participant construction. Callbacks perform the genuine
 * virtual Reset or actual input setters on that same receiver.
 * The original physical values come from the real AddPlayer call
 * arguments; zero input handle is legitimate and is passed through. */
typedef struct {
    void *ctx;
    bool (*construct_registered_controller)(void *, MarvelGameplayController *);
    bool (*virtual_reset)(void *, MarvelGameplayController);
    bool (*assign_input_kind)(void *, MarvelGameplayController, int32_t);
    bool (*assign_input_handle)(void *, MarvelGameplayController, uint64_t);
} MarvelLocalControllerPrepareOps;

/* COMPLETE publishes only the resulting controller to the local caller,
 * not to the participant list or an actor. UNAVAILABLE means no operation
 * was attempted. INCOMPLETE can follow construction, Reset or either
 * input assignment; no implicit release, replay, or fallback. In both
 * non-COMPLETE cases out is untouched. No platform poll, saves, join,
 * registration, or scene work occurs in this leaf. */
MarvelLocalControllerPrepareResult marvel_local_controller_prepare(
    const MarvelLocalControllerPrepareOps *, int32_t original_kind,
    uint64_t original_handle, MarvelGameplayController *out);

#endif
