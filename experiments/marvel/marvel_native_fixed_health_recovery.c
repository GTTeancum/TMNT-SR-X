#include "marvel_native_fixed_health_recovery.h"

static const MarvelNativeHealthProvider *resolve_fixed_receiver(
    const MarvelNativeFixedHealthRecovery *ops, MarvelHealthStatIdentity receiver,
    MarvelHeroSlotRef *slot)
{
    if (!ops || !ops->health || !receiver || !ops->health->resolve_stat ||
        !ops->health->resolve_fixed_hero_record || !ops->health->read_raw_hero_hp)
        return NULL;
    const MarvelNativeHealthProvider *health = ops->health;
    MarvelNativeHealthView stat;
    if (!health->resolve_stat(health->ctx, receiver, &stat) ||
        stat.kind != MARVEL_HEALTH_FIXED_HERO || !stat.owner.fixed_slot.seat)
        return NULL;
    *slot = stat.owner.fixed_slot;
    return health;
}

static bool fixed_record(const MarvelNativeHealthProvider *health, MarvelHeroSlotRef slot,
                         MarvelHeroIdentity *out)
{
    *out = 0;
    return health->resolve_fixed_hero_record(health->ctx, slot, out) && *out;
}

static bool record_recover(const MarvelNativeFixedHealthRecovery *ops,
                           MarvelHeroIdentity record, int32_t *out)
{
    int32_t hp;
    if (!ops->health->read_raw_hero_hp(ops->health->ctx, record, &hp))
        return false;
    if (hp != 0)
        return ops->read_raw_recover(ops->ctx, record, out);
    *out = 0;
    return true;
}

bool marvel_native_fixed_health_get_recover(const MarvelNativeFixedHealthRecovery *ops,
                                            MarvelHealthStatIdentity receiver, int32_t *out)
{
    MarvelHeroSlotRef slot;
    if (!out || !ops || !ops->read_raw_recover)
        return false;
    const MarvelNativeHealthProvider *health = resolve_fixed_receiver(ops, receiver, &slot);
    MarvelHeroIdentity record;
    int32_t hp;
    if (!health || !fixed_record(health, slot, &record) ||
        !health->read_raw_hero_hp(health->ctx, record, &hp))
        return false;
    if (hp <= 0) {
        *out = 0;
        return true;
    }
    /* PlayerHealthStat.get_HPToRecover first uses its HP getter. On the
       positive branch it resolves its retained fixed HeroInfo again and
       invokes that record's separately masked recover getter. */
    int32_t value;
    if (!fixed_record(health, slot, &record) || !record_recover(ops, record, &value))
        return false;
    *out = value;
    return true;
}

bool marvel_native_fixed_health_set_recover(const MarvelNativeFixedHealthRecovery *ops,
                                            MarvelHealthStatIdentity receiver, int32_t requested)
{
    MarvelHeroSlotRef slot;
    if (!ops || !ops->read_raw_recover || !ops->set_record_recover || !ops->write_receiver_delay)
        return false;
    const MarvelNativeHealthProvider *health = resolve_fixed_receiver(ops, receiver, &slot);
    MarvelHeroIdentity record;
    int32_t current;
    if (!health || !fixed_record(health, slot, &record) || !record_recover(ops, record, &current))
        return false;

    /* Compare the record getter with the original requested value, before
       clamping. A zero-HP record hides its raw recover cell. On difference
       invoke that same retained record, then reset this receiver's delay. */
    if (current == requested)
        return true;
    return ops->set_record_recover(ops->ctx, record, requested) &&
           ops->write_receiver_delay(ops->ctx, receiver, 0.f);
}
