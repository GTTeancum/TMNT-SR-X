#include "marvel_jump_held_latch.h"

static bool observe_jump_held(const MarvelPlayerActionOps *ops,
    MarvelPlayerActionActor actor, MarvelGameplayActionRef jump_action,
    bool *retained_latch, bool constructor)
{
    bool held;
    if (!retained_latch ||
        !marvel_player_query_action(ops, actor, jump_action,
                                   MARVEL_PLAYER_ACTION_HELD, &held))
        return false;

    if (constructor)
        *retained_latch=held;
    else if (!held)
        *retained_latch=false;
    return true;
}

bool marvel_jump_held_construct(const MarvelPlayerActionOps *ops,
    MarvelPlayerActionActor actor, MarvelGameplayActionRef jump_action,
    bool *retained_latch)
{
    return observe_jump_held(ops, actor, jump_action, retained_latch, true);
}

bool marvel_jump_held_tick(const MarvelPlayerActionOps *ops,
    MarvelPlayerActionActor actor, MarvelGameplayActionRef jump_action,
    bool *retained_latch)
{
    return observe_jump_held(ops, actor, jump_action, retained_latch, false);
}
