#include "marvel_native_hero_energy_field.h"
#include "marvel_player_health_reset.h"

MarvelNativeHeroEnergyFieldResult marvel_native_hero_write_energy_field(
    const MarvelNativeHeroEnergyFieldOps *ops, MarvelHeroIdentity hero, int32_t requested)
{
    int32_t period = 0;
    if (!ops || !hero || !ops->read_energy_per_bar ||
        !ops->read_energy_per_bar(ops->ctx, &period))
        return MARVEL_HERO_ENERGY_FIELD_UNAVAILABLE;

    int32_t *raw_energy = 0;
    if (!ops->borrow_raw_energy ||
        !ops->borrow_raw_energy(ops->ctx, hero, &raw_energy) || !raw_energy)
        return MARVEL_HERO_ENERGY_FIELD_UNAVAILABLE;
    const int32_t before = *raw_energy;
    /* Original signed division cannot proceed on these invalid inputs.
       Do not substitute 1 (the distinct presentation observer does that). */
    if (!period || (before == INT32_MIN && period == -1))
        return MARVEL_HERO_ENERGY_FIELD_UNAVAILABLE;
    const int32_t old_bar = before / period;

    int32_t maximum = 0;
    if (!ops->read_max_energy || !ops->read_max_energy(ops->ctx, hero, &maximum) || maximum < 0)
        return MARVEL_HERO_ENERGY_FIELD_UNAVAILABLE;
    *raw_energy = marvel_health_slot_clamp(requested, 0, maximum);
    const int32_t new_bar = *raw_energy / period; /* Stored value is nonnegative. */
    if (new_bar <= old_bar)
        return MARVEL_HERO_ENERGY_FIELD_STORED;

    MarvelHeroIdentity participant = 0;
    if (!ops->read_owner || !ops->notify_energy_bar_filled ||
        !ops->read_owner(ops->ctx, hero, &participant) || !participant ||
        !ops->notify_energy_bar_filled(ops->ctx, participant))
        return MARVEL_HERO_ENERGY_FIELD_INCOMPLETE;
    return MARVEL_HERO_ENERGY_FIELD_BAR_NOTIFIED;
}
