#include "marvel_native_participant_start_level_tail.h"

MarvelNativeLevelStartTailResult marvel_native_participant_start_level_tail(
    const MarvelNativeLevelStartTailOps *ops, MarvelHeroIdentity participant)
{
    if (!ops || !participant || !ops->read_game_mode || !ops->set_counter ||
        !ops->set_time_sprinting || !ops->is_local_player)
        return MARVEL_LEVEL_START_TAIL_UNAVAILABLE;

    int32_t mode = 0;
    if (!ops->read_game_mode(ops->ctx, &mode))
        return MARVEL_LEVEL_START_TAIL_UNAVAILABLE;
    if (mode == 0 &&
        !ops->set_counter(ops->ctx, participant, MARVEL_LEVEL_START_SCORE, 0))
        return MARVEL_LEVEL_START_TAIL_INCOMPLETE;

    if (!ops->set_counter(ops->ctx, participant, MARVEL_LEVEL_START_COMBO_POINTS, 0) ||
        !ops->set_counter(ops->ctx, participant, MARVEL_LEVEL_START_LONGEST_STREAK, 0) ||
        !ops->set_counter(ops->ctx, participant, MARVEL_LEVEL_START_ENEMIES_DEFEATED, 0) ||
        !ops->set_counter(ops->ctx, participant, MARVEL_LEVEL_START_JUMPS, 0) ||
        !ops->set_counter(ops->ctx, participant, MARVEL_LEVEL_START_DODGES, 0) ||
        !ops->set_counter(ops->ctx, participant, MARVEL_LEVEL_START_BLOCKS, 0) ||
        !ops->set_counter(ops->ctx, participant, MARVEL_LEVEL_START_PARRIES, 0) ||
        !ops->set_time_sprinting(ops->ctx, participant, 0.0f) ||
        !ops->set_counter(ops->ctx, participant, MARVEL_LEVEL_START_DAMAGE_TAKEN, 0) ||
        !ops->set_counter(ops->ctx, participant, MARVEL_LEVEL_START_PICKUPS, 0) ||
        !ops->set_counter(ops->ctx, participant, MARVEL_LEVEL_START_SWAPS, 0) ||
        !ops->set_counter(ops->ctx, participant, MARVEL_LEVEL_START_POWER_ATTACKS, 0))
        return MARVEL_LEVEL_START_TAIL_INCOMPLETE;

    bool local = false;
    if (!ops->is_local_player(ops->ctx, participant, &local))
        return MARVEL_LEVEL_START_TAIL_INCOMPLETE;
    if (!local)
        return MARVEL_LEVEL_START_TAIL_COMPLETE;

    MarvelHeroIdentity owner = 0;
    if (!ops->resolve_notification_owner || !ops->visit_local_notification ||
        !ops->resolve_notification_owner(ops->ctx, &owner) || !owner ||
        !ops->visit_local_notification(ops->ctx, owner, participant))
        return MARVEL_LEVEL_START_TAIL_INCOMPLETE;
    return MARVEL_LEVEL_START_TAIL_COMPLETE;
}
