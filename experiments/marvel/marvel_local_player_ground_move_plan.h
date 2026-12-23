#ifndef MARVEL_LOCAL_PLAYER_GROUND_MOVE_PLAN_H
#define MARVEL_LOCAL_PLAYER_GROUND_MOVE_PLAN_H

#include "marvel_local_player_input_identity.h"
#include "player_direction.h"
#include "player_ground_move.h"

typedef struct MarvelLivePlayerGroundMoveVisit {
    const SceneObject *receiver; /* actual retained Player of this move visit */
    MarvelGameplayMoveVisit direction_read; /* original reached GetDirection here */
    MarvelPlayerMoveObservation observed; /* actual ground/pose/settings; input fields are unused */
} MarvelLivePlayerGroundMoveVisit;

typedef struct MarvelLivePlayerGroundMovePlan {
    SceneObject *receiver;
    MarvelPlayerGroundMoveCmd command;
} MarvelLivePlayerGroundMovePlan;

/* Only the already reached normal grounded non-flying branch with real
 * input permitted. The root actor/participant and controller evidence,
 * world observations and actual direction read are for this same native
 * Player visit. The owner retains them and the active Scene through the
 * lifetime check and use of the plan; equal tokens cannot prove liveness
 * or that earlier observations belong to this visit.
 *
 * Success yields a plan for the same live receiver. It neither updates
 * pose or caps nor replaces state selection, turn order, the live later
 * Z cap or reversal. Unknown inputs, unsupported gates, and actor changes
 * do not synthesize a zero direction. A genuine qualified zero direction
 * goes through the same original planner as any other qualified result.
 * Use separate output storage. No query of controls, motion application,
 * second actor update or new work on a failed lifetime visit. */
static inline bool marvel_local_player_ground_move_plan(
    const Scene *active,const MarvelSceneParticipants *participants,
    const MarvelSceneIdentityOwner *identity_owner,const MarvelFixedHeroBinding *fixed,
    MarvelLocalPlayerInputWitness input,const MarvelLivePlayerGroundMoveVisit *actual,
    const MarvelGameplayMoveOperand *analog,const MarvelGameplayMoveOperand *digital,
    MarvelLivePlayerGroundMovePlan *out)
{
    if (!out || !actual || !actual->receiver ||
        !actual->observed.grounded || actual->observed.flying ||
        !actual->observed.has_control || !actual->observed.allow_input)
        return false;

    SceneObject *receiver;
    if (!marvel_local_player_input_identity(active,participants,identity_owner,fixed,input,&receiver) ||
        receiver!=actual->receiver)
        return false;

    MarvelPlayerMoveObservation observed=actual->observed;
    if (!marvel_player_direction_from_live_move(
            input.sampled_controller,actual->direction_read,analog,digital,
            &observed.input_x,&observed.input_y))
        return false;

    MarvelPlayerGroundMoveCmd command;
    if (!marvel_player_ground_move(observed,&command))
        return false;
    *out=(MarvelLivePlayerGroundMovePlan){receiver,command};
    return true;
}

#endif
