#include "marvel_native_fixed_health_tick.h"

static MarvelNativeFixedTickResult tick_vampire(
    const MarvelNativeFixedTickOps *ops, const MarvelNativeHealthProvider *health,
    MarvelHealthStatIdentity receiver, float dt)
{
    int32_t hp;
    if (!marvel_native_health_read_hp((void *)health, receiver, &hp))
        return MARVEL_FIXED_TICK_UNAVAILABLE;
    if (hp <= 1)
        return MARVEL_FIXED_TICK_QUIET;

    float elapsed, period;
    if (!ops->read_vampire_elapsed || !ops->write_vampire_elapsed || !ops->read_vampire_period ||
        !ops->read_vampire_elapsed(ops->ctx, receiver, &elapsed))
        return MARVEL_FIXED_TICK_UNAVAILABLE;
    if (!ops->write_vampire_elapsed(ops->ctx, receiver, elapsed + dt) ||
        !ops->read_vampire_elapsed(ops->ctx, receiver, &elapsed) ||
        !ops->read_vampire_period(ops->ctx, &period))
        return MARVEL_FIXED_TICK_INCOMPLETE;
    if (!(elapsed >= period))
        return MARVEL_FIXED_TICK_QUIET;

    int32_t loss;
    if (!ops->write_vampire_elapsed(ops->ctx, receiver, 0.0f) ||
        !marvel_native_health_read_hp((void *)health, receiver, &hp) ||
        !ops->read_vampire_loss || !ops->read_vampire_loss(ops->ctx, &loss))
        return MARVEL_FIXED_TICK_INCOMPLETE;

    /* Managed unchecked subtraction followed by signed max(1, result). */
    const uint32_t bits = (uint32_t)hp - (uint32_t)loss;
    const int32_t requested = bits == 0 || bits > INT32_MAX ? 1 : (int32_t)bits;
    return marvel_native_health_set_fixed_hp((void *)health, receiver, requested)
        ? MARVEL_FIXED_TICK_VAMPIRE_PULSE : MARVEL_FIXED_TICK_INCOMPLETE;
}

MarvelNativeFixedTickResult marvel_native_fixed_health_tick(
    const MarvelNativeFixedTickOps *ops, MarvelHealthStatIdentity receiver,
    float dt, float refill_delay, int32_t refill_amount)
{
    if (!ops || !receiver || !ops->health || !ops->read_active_vampire)
        return MARVEL_FIXED_TICK_UNAVAILABLE;
    const MarvelNativeHealthProvider *health = ops->health;

    /* Admit the already invoked fixed stat type without consulting actor or
       selection state. The validation must be effect-free and stable here. */
    MarvelNativeHealthView view;
    if (!health->resolve_stat || !health->resolve_stat(health->ctx, receiver, &view) ||
        view.kind != MARVEL_HEALTH_FIXED_HERO || !view.owner.fixed_slot.seat)
        return MARVEL_FIXED_TICK_UNAVAILABLE;

    bool vampire = false;
    if (!ops->read_active_vampire(ops->ctx, &vampire))
        return MARVEL_FIXED_TICK_UNAVAILABLE;
    if (vampire)
        return tick_vampire(ops, health, receiver, dt);

    bool no_refill = false;
    if (!ops->read_active_no_refill || !ops->read_active_no_refill(ops->ctx, &no_refill))
        return MARVEL_FIXED_TICK_UNAVAILABLE;
    if (no_refill)
        return MARVEL_FIXED_TICK_QUIET;

    if (!ops->refill || !ops->refill->recovery || ops->refill->recovery->health != health)
        return MARVEL_FIXED_TICK_UNAVAILABLE;
    bool increased = false;
    if (!marvel_native_fixed_refill(ops->refill, MARVEL_HEALTH_DELEGATE_RECOVERY,
                                    receiver, dt, refill_delay, refill_amount, &increased))
        return MARVEL_FIXED_TICK_INCOMPLETE;
    return increased ? MARVEL_FIXED_TICK_RECOVERED : MARVEL_FIXED_TICK_QUIET;
}
