#include "marvel_arcade_freeplay_continues.h"

static bool freeplay(MarvelArcadeFreeplayMode mode)
{
    return mode.arcade_mode && mode.active_freeplay > 0;
}

int32_t marvel_arcade_effective_continues(MarvelArcadeFreeplayMode mode, int32_t raw)
{
    return freeplay(mode) ? 99 : raw;
}

int32_t marvel_arcade_retained_continues_after_write(
    MarvelArcadeFreeplayMode mode, int32_t raw, int32_t requested)
{
    return freeplay(mode) ? raw : requested;
}

MarvelArcadeContinuesReceiveResult marvel_arcade_receive_absolute_continues(
    const MarvelArcadeContinuesReceiveOps *ops, int32_t incoming)
{
    int32_t visible;
    if (!ops || !ops->read_effective || !ops->read_effective(ops->game_info, &visible))
        return MARVEL_ARCADE_CONTINUES_RECEIVE_UNAVAILABLE;
    if (incoming == visible)
        return MARVEL_ARCADE_CONTINUES_RECEIVE_UNCHANGED;
    if (!ops->write_requested)
        return MARVEL_ARCADE_CONTINUES_RECEIVE_UNAVAILABLE;
    return ops->write_requested(ops->game_info, incoming)
        ? MARVEL_ARCADE_CONTINUES_RECEIVE_ASSIGNMENT_RETURNED
        : MARVEL_ARCADE_CONTINUES_RECEIVE_INCOMPLETE;
}
