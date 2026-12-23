#ifndef MARVEL_GAMEPLAY_CONTROLLER_REFS_H
#define MARVEL_GAMEPLAY_CONTROLLER_REFS_H

#include <stdbool.h>
#include <stdint.h>

typedef struct { uint64_t value; } MarvelGameplayController;
typedef struct { uint64_t value; } MarvelGameplayActionRef;

typedef enum {
    MARVEL_GAMEPLAY_MOVE_ANALOG,
    MARVEL_GAMEPLAY_MOVE_DIGITAL,
    MARVEL_GAMEPLAY_JUMP,
    MARVEL_GAMEPLAY_ATTACK,
    MARVEL_GAMEPLAY_POWER,
    MARVEL_GAMEPLAY_SPECIAL,
    MARVEL_GAMEPLAY_DEFENSE,
    MARVEL_GAMEPLAY_TEAM_SWAP,
    MARVEL_GAMEPLAY_SHOW_PLAYER_ID,
    MARVEL_GAMEPLAY_PAUSE,
    MARVEL_GAMEPLAY_REF_COUNT
} MarvelGameplayRefSlot;

typedef enum {
    MARVEL_GAMEPLAY_REFS_UNAVAILABLE,
    MARVEL_GAMEPLAY_REFS_INCOMPLETE,
    MARVEL_GAMEPLAY_REFS_COMPLETE
} MarvelGameplayRefsResult;

/* Construct a fresh reference of the exact direction or ordinary-action
 * type for this slot's authored ID. On successful construction, the real
 * reference owner retains it through the following property assignment.
 * Replacing a property is not an instruction to dispose its prior ref. */
typedef struct {
    void *ctx;
    bool (*inherited_reset)(void *, MarvelGameplayController);
    bool (*construct_ref)(void *, MarvelGameplayController, MarvelGameplayRefSlot,
                          bool direction, MarvelGameplayActionRef *);
    bool (*assign_ref)(void *, MarvelGameplayController, MarvelGameplayRefSlot,
                       MarvelGameplayActionRef);
} MarvelGameplayRefResetOps;

/* Both tick callbacks borrow this original visit's exact unchanged time
 * argument in ctx. A successful read of ref zero is genuine null. Keep a
 * nonnull captured reference live through both argument reads and its call,
 * even if a callback replaces the property. The physical input kind comes
 * from the actual field, not a virtual query
 * for UI type; a zero input handle can be a legitimate value. */
typedef struct {
    void *ctx;
    bool (*inherited_tick)(void *, MarvelGameplayController);
    bool (*read_ref)(void *, MarvelGameplayController, MarvelGameplayRefSlot,
                     MarvelGameplayActionRef *);
    bool (*read_input_kind)(void *, MarvelGameplayController, int32_t *);
    bool (*read_input_handle)(void *, MarvelGameplayController, uint64_t *);
    bool (*tick_ref)(void *, MarvelGameplayActionRef, int32_t, uint64_t);
} MarvelGameplayRefTickOps;

/* Exactly the arguments already used by a completed original per-ref
 * Tick. These are historical identity/input operands, not live references
 * to dereference later or proof of effective physical bindings. */
typedef struct {
    MarvelGameplayActionRef ref;
    int32_t input_kind;
    uint64_t input_handle; /* genuine zero is valid */
} MarvelGameplayRefTickVisit;

typedef struct {
    MarvelGameplayController controller;
    MarvelGameplayRefTickVisit move_analog, move_digital, jump, attack;
} MarvelGameplayBasicTickReceipt;

/* Ordinary typed Marvel gameplay controller only, retained through each
 * visit; this is not physical input, participant creation, or actor
 * activation. A successful callback fills each supplied out parameter.
 * Incomplete may follow inherited or per-ref effects, so no retry,
 * rollback, or stock fallback. */
MarvelGameplayRefsResult marvel_gameplay_refs_reset(MarvelGameplayController,
                                                    const MarvelGameplayRefResetOps *);
MarvelGameplayRefsResult marvel_gameplay_refs_tick(MarvelGameplayController,
                                                   const MarvelGameplayRefTickOps *);

/* Same original Tick, not a second pass, and publishes only after the
 * full genuine visit completes. Failure leaves separate caller-owned
 * output unchanged; incomplete visits may have effects and cannot replay.
 * Output must be disjoint from the controller/ref/ops/provider storage.
 * Historical tokens do not extend lifetime or establish the future route,
 * actual action-set winner, authored physical binding or input values.
 * No requirement for booting or loading a level. */
MarvelGameplayRefsResult marvel_gameplay_refs_tick_observe_basic(
    MarvelGameplayController, const MarvelGameplayRefTickOps *,
    MarvelGameplayBasicTickReceipt *out);

#endif
