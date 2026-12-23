#ifndef MARVEL_STAGE01_NATIVE_PLAYER_MOVE_CONTROLLER_H
#define MARVEL_STAGE01_NATIVE_PLAYER_MOVE_CONTROLLER_H

#include "cooked_player_input_catalog.h"
#include "marvel_xbox_live_raw_input_history.h"
#include "marvel_local_player_ground_move_plan.h"
#include "player_stock_pad.h"

typedef struct MarvelStage01DpadBits {
    uint32_t up,down,left,right; /* current native platform's actual physical KEY_D* bits */
} MarvelStage01DpadBits;
#if defined(TMNX_XBOX) && defined(TMNX_LOCAL_COOP) && defined(TMNX_MARVEL_RAW_PAD)
static inline MarvelStage01DpadBits marvel_stage01_xbox_native_dpad_bits(void)
{
    return (MarvelStage01DpadBits){KEY_DUP,KEY_DDOWN,KEY_DLEFT,KEY_DRIGHT};
}
#endif


typedef struct MarvelStage01EffectiveDirectionRef {
    MarvelGameplayActionRef ref;
    const MarvelCookedPlayerInputDirection *direction;
} MarvelStage01EffectiveDirectionRef;

typedef struct MarvelStage01EffectiveMoveComponent {
    const MarvelCookedPlayerInputAction *action;
    MarvelInputBindingSelection winner; /* actual reached GetInputs result */
    bool was_just_reset; /* GetValue early zero; no binding-list read occurred */
    bool suppressed; /* reached post-list original action admission/gate */
} MarvelStage01EffectiveMoveComponent;

typedef struct MarvelStage01MoveControllerOps {
    void *ctx;
    /* Actual selected global action-set owner for this exact controller;
     * proves this catalog is the retained original effective Player set. */
    bool (*owns_catalog)(void *,MarvelGameplayController,const MarvelCookedPlayerInputCatalog *);
    /* Actual current input kind/device and family for this controller's
     * accepted gameplay sample. A native port or raw device label alone
     * is not proof of the original controller family. */
    bool (*gamepad_family)(void *,MarvelGameplayController,MarvelLocalPadFamily *);
    /* Actual reached GamePlayerController.GetDirection property branch
     * (source guard read; on nonnull, the second property read is its call
     * operand). Genuine guarded null may return both fields zero; a
     * disappeared second operand is unavailable, not an invented null
     * branch. Do not reconstruct from Reset or Tick. */
    bool (*read_direction_ref)(void *,MarvelGameplayController,MarvelGameplayMoveVisit,
        MarvelGameplayRefSlot,MarvelStage01EffectiveDirectionRef *);
    /* Actual original direction component read / effective list
     * selection. The C input owner uses the accepted catalog's retained
     * InputData rows as its real authored list backing. A list copied by
     * numeric equality or another reference is not the same winner.
     * Source calls these in actual Right, Left, Up, Down order. If the
     * real GetValue WasJustReset branch returned early, affirm that fact
     * and do not perform a binding-list read. Preserve the remaining
     * reachable suppression/configured action gates. */
    bool (*read_component)(void *,MarvelGameplayActionRef,unsigned,
        MarvelStage01EffectiveMoveComponent *);
} MarvelStage01MoveControllerOps;

/* Structural proof only. Match the exact original authored movement
 * direction references, list lengths and known default Xbox row bodies.
 * Does not read current controller/seat or accept a saved remap. */
bool marvel_stage01_verify_default_move_catalog(const MarvelCookedPlayerInputCatalog *);

/* Only at the actually reached ordinary local-human Player.GetDirection
 * read, with actual current actor/controller lifetime and native room
 * ownership already admitted. The physical sample is the retained
 * original InputManager current store operand, not a new HID scan.
 * This evaluates only the fully proven original default Xbox authored
 * movement route; custom, alternate, unsupported or unavailable owners
 * fail rather than silently fall back. On success produce the same two
 * source operands for the existing canonical movement consumer. */
bool marvel_stage01_native_move_operands(
    const MarvelCookedPlayerInputCatalog *,const MarvelStage01MoveControllerOps *,
    MarvelGameplayController,MarvelGameplayMoveVisit,
    const MarvelPadHistoryActivePair *,const MarvelXboxRawHistoryOrigin *,
    MarvelStage01DpadBits,MarvelGameplayMoveOperand out[2]);

/* Complete native-body identity join + authentic effective movement
 * evaluation + existing source-derived grounded move planner. Use only
 * at the reached control-allowed grounded nonflying native Player branch.
 * Neither computes the selected hero nor advances a second Player tick.
 * Publication/application of the returned real planner result is owned
 * by the original movement visit; false is unavailable, never neutral. */
bool marvel_stage01_native_local_ground_move(
    const Scene *,const MarvelSceneParticipants *,const MarvelSceneIdentityOwner *,
    const MarvelFixedHeroBinding *,MarvelLocalPlayerInputWitness,
    const MarvelLivePlayerGroundMoveVisit *,const MarvelCookedPlayerInputCatalog *,
    const MarvelStage01MoveControllerOps *,const MarvelPadHistoryActivePair *,
    const MarvelXboxRawHistoryOrigin *,MarvelStage01DpadBits,MarvelLivePlayerGroundMovePlan *);

#endif
