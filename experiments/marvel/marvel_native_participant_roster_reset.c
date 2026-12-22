#include "marvel_native_participant_roster_reset.h"

MarvelNativeRosterResetResult marvel_native_participant_roster_reset(
    const MarvelNativeRosterResetOps *ops, MarvelHeroIdentity participant)
{
    if (!ops || !participant || !ops->inherited_reset || !ops->read_heroes ||
        !ops->read_count || !ops->read_hero_limit || !ops->set_hero_limit ||
        !ops->set_current_hero_index || !ops->set_combo_points || !ops->begin ||
        !ops->move_next || !ops->read_current || !ops->dispose || !ops->reset_hero)
        return MARVEL_ROSTER_RESET_UNAVAILABLE;
    if (!ops->inherited_reset(ops->ctx, participant))
        return MARVEL_ROSTER_RESET_INCOMPLETE;

    MarvelHeroIdentity held_list = 0, count_list = 0;
    int32_t count = 0;
    if (!ops->read_heroes(ops->ctx, participant, &held_list) ||
        !ops->read_heroes(ops->ctx, participant, &count_list) || !count_list ||
        !ops->read_count(ops->ctx, count_list, &count) || count < 0)
        return MARVEL_ROSTER_RESET_INCOMPLETE;

    int32_t limit = 0;
    if (count == 0) {
        for (int32_t i = 0;; ++i) {
            if (!ops->read_hero_limit(ops->ctx, &limit))
                return MARVEL_ROSTER_RESET_INCOMPLETE;
            if (i >= limit)
                break;
            MarvelHeroIdentity hero = 0;
            if (!ops->construct_hero || !ops->append_hero ||
                !ops->construct_hero(ops->ctx, participant, &hero) || !hero ||
                !held_list || !ops->append_hero(ops->ctx, held_list, hero))
                return MARVEL_ROSTER_RESET_INCOMPLETE;
            /* i < a signed i32 limit, so this increment cannot overflow. */
        }
    }

    if (!ops->read_hero_limit(ops->ctx, &limit) ||
        !ops->set_hero_limit(ops->ctx, participant, limit) ||
        !ops->set_current_hero_index(ops->ctx, participant, 0) ||
        !ops->set_combo_points(ops->ctx, participant, 0))
        return MARVEL_ROSTER_RESET_INCOMPLETE;

    MarvelHeroIdentity cursor = 0;
    if (!held_list || !ops->begin(ops->ctx, held_list, &cursor) || !cursor)
        return MARVEL_ROSTER_RESET_INCOMPLETE;
    bool completed = false;
    for (;;) {
        bool have = false;
        if (!ops->move_next(ops->ctx, cursor, &have))
            break;
        if (!have) {
            completed = true;
            break;
        }
        MarvelHeroIdentity hero = 0;
        if (!ops->read_current(ops->ctx, cursor, &hero) || !hero ||
            !ops->reset_hero(ops->ctx, hero))
            break;
    }
    const bool disposed = ops->dispose(ops->ctx, cursor);
    return completed && disposed ? MARVEL_ROSTER_RESET_COMPLETE
                                 : MARVEL_ROSTER_RESET_INCOMPLETE;
}

MarvelNativeRosterResetResult marvel_native_participant_reset_between_levels(
    const MarvelNativeRosterBetweenLevelsOps *ops, MarvelHeroIdentity participant)
{
    if (!ops || !participant || !ops->inherited_reset || !ops->read_is_arcade)
        return MARVEL_ROSTER_RESET_UNAVAILABLE;
    if (!ops->inherited_reset(ops->ctx, participant))
        return MARVEL_ROSTER_RESET_INCOMPLETE;

    bool arcade = false;
    if (!ops->read_is_arcade(ops->ctx, &arcade))
        return MARVEL_ROSTER_RESET_INCOMPLETE;
    if (arcade) {
        MarvelHeroIdentity list = 0, primary = 0;
        int32_t hp = 0;
        if (!ops->read_heroes || !ops->read_primary || !ops->read_hero_hp ||
            !ops->read_heroes(ops->ctx, participant, &list) || !list ||
            !ops->read_primary(ops->ctx, list, &primary) || !primary ||
            !ops->read_hero_hp(ops->ctx, primary, &hp))
            return MARVEL_ROSTER_RESET_INCOMPLETE;
        if (hp <= 0)
            return MARVEL_ROSTER_RESET_COMPLETE;
    }
    return ops->set_current_hero_index && ops->set_current_hero_index(ops->ctx, participant, 0)
        ? MARVEL_ROSTER_RESET_COMPLETE : MARVEL_ROSTER_RESET_INCOMPLETE;
}
