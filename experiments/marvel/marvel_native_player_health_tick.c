#include "marvel_native_player_health_tick.h"

static MarvelPlayerHealthVisitResult unavailable_after(bool attempted)
{
    return attempted ? MARVEL_PLAYER_HEALTH_VISIT_INCOMPLETE
                     : MARVEL_PLAYER_HEALTH_VISIT_UNAVAILABLE;
}

MarvelPlayerHealthVisitResult marvel_native_player_health_visit(
    const MarvelPlayerHealthVisitOps *ops, MarvelHeroIdentity primary,
    MarvelHeroIdentity hero, float dt)
{
    int32_t hp = 0;
    if (!ops || !primary || !hero || !ops->read_hero_hp ||
        !ops->read_hero_hp(ops->ctx, hero, &hp))
        return MARVEL_PLAYER_HEALTH_VISIT_UNAVAILABLE;
    if (hp <= 0)
        return MARVEL_PLAYER_HEALTH_VISIT_COMPLETE;

    bool vampire = false, in_combat = false;
    if (!ops->read_vampire_active || !ops->read_in_combat ||
        !ops->read_vampire_active(ops->ctx, &vampire) ||
        !ops->read_in_combat(ops->ctx, primary, &in_combat))
        return MARVEL_PLAYER_HEALTH_VISIT_UNAVAILABLE;

    bool tick_primary = in_combat;
    if (!in_combat && vampire) {
        bool cutscene = false;
        if (!ops->read_current_cutscene_present ||
            !ops->read_current_cutscene_present(ops->ctx, primary, &cutscene))
            return MARVEL_PLAYER_HEALTH_VISIT_UNAVAILABLE;
        if (!cutscene) {
            bool exiting = false;
            if (!ops->read_doing_room_exit ||
                !ops->read_doing_room_exit(ops->ctx, primary, &exiting))
                return MARVEL_PLAYER_HEALTH_VISIT_UNAVAILABLE;
            tick_primary = !exiting;
        }
    }

    bool primary_tick_attempted = false;
    if (tick_primary) {
        MarvelHealthStatIdentity stat = 0;
        if (!ops->observe_player_stat || !ops->observe_player_stat(ops->ctx, primary, &stat))
            return MARVEL_PLAYER_HEALTH_VISIT_UNAVAILABLE;
        if (stat) {
            float delay = 0.0f;
            int32_t amount = 0;
            if (!ops->read_refill_delay || !ops->read_refill_amount || !ops->tick_player_stat ||
                !ops->read_refill_delay(ops->ctx, primary, &delay) ||
                !ops->read_refill_amount(ops->ctx, primary, &amount))
                return MARVEL_PLAYER_HEALTH_VISIT_UNAVAILABLE;
            primary_tick_attempted = true;
            if (!ops->tick_player_stat(ops->ctx, stat, dt, delay, amount, primary))
                return MARVEL_PLAYER_HEALTH_VISIT_INCOMPLETE;
        }
    }

    MarvelHeroIdentity secondary = 0;
    if (!ops->read_secondary_player ||
        !ops->read_secondary_player(ops->ctx, primary, &secondary))
        return unavailable_after(primary_tick_attempted);
    if (!secondary)
        return MARVEL_PLAYER_HEALTH_VISIT_COMPLETE;

    bool active = false;
    if (!ops->read_active || !ops->read_secondary_player(ops->ctx, primary, &secondary) ||
        !secondary || !ops->read_active(ops->ctx, secondary, &active))
        return unavailable_after(primary_tick_attempted);
    if (active || vampire)
        return MARVEL_PLAYER_HEALTH_VISIT_COMPLETE;

    MarvelHealthStatIdentity stat = 0;
    if (!ops->observe_player_stat || !ops->read_secondary_player(ops->ctx, primary, &secondary) ||
        !secondary || !ops->observe_player_stat(ops->ctx, secondary, &stat))
        return unavailable_after(primary_tick_attempted);
    if (!stat)
        return MARVEL_PLAYER_HEALTH_VISIT_COMPLETE;

    float delay = 0.0f;
    int32_t amount = 0;
    if (!ops->read_refill_delay || !ops->read_refill_amount || !ops->tick_player_stat ||
        !ops->read_secondary_player(ops->ctx, primary, &secondary) || !secondary ||
        !ops->read_refill_delay(ops->ctx, secondary, &delay) ||
        !ops->read_secondary_player(ops->ctx, primary, &secondary) || !secondary ||
        !ops->read_refill_amount(ops->ctx, secondary, &amount))
        return unavailable_after(primary_tick_attempted);
    return ops->tick_player_stat(ops->ctx, stat, dt, delay, amount, primary)
        ? MARVEL_PLAYER_HEALTH_VISIT_COMPLETE : MARVEL_PLAYER_HEALTH_VISIT_INCOMPLETE;
}
