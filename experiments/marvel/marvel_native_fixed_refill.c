#include "marvel_native_fixed_refill.h"

static int32_t managed_i32_add(int32_t a, int32_t b)
{
    /* Ordinary managed add is unchecked and wraps; no signed overflow in C. */
    const uint32_t bits = (uint32_t)a + (uint32_t)b;
    return bits <= INT32_MAX ? (int32_t)bits :
           INT32_MIN + (int32_t)(bits - (uint32_t)INT32_MAX - 1u);
}

bool marvel_native_fixed_refill(const MarvelNativeFixedRefill *ops, MarvelArcadeHealthAction action,
                                MarvelHealthStatIdentity receiver, float dt,
                                float refill_delay, int32_t refill_amount, bool *gained_hp)
{
    if (!ops || action != MARVEL_HEALTH_DELEGATE_RECOVERY || !receiver || !gained_hp ||
        !ops->recovery || !ops->recovery->health || !ops->recovery->health->resolve_stat ||
        !ops->recovery->write_receiver_delay || !ops->read_receiver_delay)
        return false;
    const MarvelNativeFixedHealthRecovery *recovery = ops->recovery;
    const MarvelNativeHealthProvider *health = recovery->health;
    MarvelNativeHealthView view;
    if (!health->resolve_stat(health->ctx, receiver, &view) ||
        view.kind != MARVEL_HEALTH_FIXED_HERO || !view.owner.fixed_slot.seat)
        return false;

    int32_t hp;
    if (!marvel_native_health_read_hp((void *)health, receiver, &hp))
        return false;
    if (hp <= 0) {
        *gained_hp = false;
        return true;
    }

    int32_t target;
    if (!marvel_native_fixed_health_get_recover(recovery, receiver, &target) ||
        !marvel_native_health_read_hp((void *)health, receiver, &hp))
        return false;
    if (target <= hp) {
        *gained_hp = false;
        return true;
    }

    float elapsed;
    if (!ops->read_receiver_delay(ops->ctx, receiver, &elapsed) ||
        !recovery->write_receiver_delay(recovery->ctx, receiver, elapsed + dt) ||
        !ops->read_receiver_delay(ops->ctx, receiver, &elapsed))
        return false;
    /* Original unordered-less-than branch skips both too early and NaN. */
    if (!(elapsed >= refill_delay)) {
        *gained_hp = false;
        return true;
    }

    int32_t before;
    if (!marvel_native_health_read_hp((void *)health, receiver, &before) ||
        !recovery->write_receiver_delay(recovery->ctx, receiver, 0.f) ||
        !marvel_native_health_read_hp((void *)health, receiver, &hp) ||
        !marvel_native_health_set_fixed_hp((void *)health, receiver, managed_i32_add(hp, refill_amount)) ||
        !marvel_native_health_read_hp((void *)health, receiver, &hp))
        return false;
    /* Report genuine increase, not the requested amount or guessed clamp. */
    const bool increased = hp > before;
    if (increased && ops->notify_hp_recovered && !ops->notify_hp_recovered(ops->ctx, receiver))
        return false;
    *gained_hp = increased;
    return true;
}
