#include "marvel_player_action_policy.h"

bool marvel_player_query_action(const MarvelPlayerActionOps *ops, MarvelPlayerActionActor actor,
    MarvelGameplayActionRef action, MarvelPlayerActionQuery query, bool *out)
{
    if (!ops || !actor.value || !ops->read_controller || !out ||
        (query!=MARVEL_PLAYER_ACTION_HELD && query!=MARVEL_PLAYER_ACTION_JUST_PRESSED &&
         query!=MARVEL_PLAYER_ACTION_JUST_RELEASED && query!=MARVEL_PLAYER_ACTION_RELEASED))
        return false;

    MarvelGameplayController controller;
    if (!ops->read_controller(ops->ctx, actor, &controller))
        return false;
    if (!controller.value) {
        *out=false;
        return true;
    }

    if (query==MARVEL_PLAYER_ACTION_HELD) {
        bool active;
        if (!ops->read_active_player_object ||
            !ops->read_active_player_object(ops->ctx, actor, &active))
            return false;
        if (!active) {
            *out=false;
            return true;
        }
    }

    bool paused;
    if (!ops->read_main_hud_paused || !ops->read_main_hud_paused(ops->ctx, actor, &paused))
        return false;
    if (paused) {
        *out=false;
        return true;
    }

    /* Player reads its controller afresh for the actual call. A null at
       this point is not the earlier known-no-controller admission path. */
    bool result;
    if (!ops->read_controller(ops->ctx, actor, &controller) || !controller.value ||
        !action.value || !ops->query_controller ||
        !ops->query_controller(ops->ctx, controller, action, query, &result))
        return false;
    *out=result;
    return true;
}
