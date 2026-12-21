#include "marvel_native_hero_start_level.h"

MarvelNativeHeroStartLevelResult marvel_native_hero_start_level(
    const MarvelNativeHeroStartLevelOps *ops, MarvelHeroIdentity hero)
{
    MarvelHeroIdentity participant = 0;
    bool local = false;
    if (!ops || !hero || !ops->read_owner || !ops->is_local_player ||
        !ops->read_owner(ops->ctx, hero, &participant) || !participant ||
        !ops->is_local_player(ops->ctx, participant, &local))
        return MARVEL_HERO_START_LEVEL_UNAVAILABLE;
    if (!local)
        return MARVEL_HERO_START_LEVEL_REMOTE;

    bool arcade = false;
    if (!ops->read_is_arcade || !ops->read_is_arcade(ops->ctx, &arcade))
        return MARVEL_HERO_START_LEVEL_UNAVAILABLE;
    bool reset_hp = !arcade;
    if (arcade) {
        int32_t hp = 0, maximum = 0;
        if (!ops->read_hp || !ops->read_max_hp ||
            !ops->read_hp(ops->ctx, hero, &hp) ||
            !ops->read_max_hp(ops->ctx, hero, &maximum))
            return MARVEL_HERO_START_LEVEL_UNAVAILABLE;
        reset_hp = hp > maximum;
    }

    if (!ops->set_recover || !ops->read_max_energy || !ops->set_energy ||
        !ops->set_energy_regen_timer || !ops->read_max_ammo || !ops->set_ammo)
        return MARVEL_HERO_START_LEVEL_UNAVAILABLE;
    if (reset_hp) {
        int32_t maximum = 0;
        /* Arcade's comparison is a separate MaxHP read, not a store
           value. Get the actual same record's current maximum again. */
        if (!ops->read_max_hp || !ops->set_hp ||
            !ops->read_max_hp(ops->ctx, hero, &maximum))
            return MARVEL_HERO_START_LEVEL_UNAVAILABLE;
        if (!ops->set_hp(ops->ctx, hero, maximum))
            return MARVEL_HERO_START_LEVEL_INCOMPLETE;
    }

    int32_t maximum_energy = 0, maximum_ammo = 0;
    if (!ops->set_recover(ops->ctx, hero, 0) ||
        !ops->read_max_energy(ops->ctx, hero, &maximum_energy) ||
        !ops->set_energy(ops->ctx, hero, maximum_energy) ||
        !ops->set_energy_regen_timer(ops->ctx, hero, 0.0f) ||
        !ops->read_max_ammo(ops->ctx, hero, &maximum_ammo) ||
        !ops->set_ammo(ops->ctx, hero, maximum_ammo))
        return MARVEL_HERO_START_LEVEL_INCOMPLETE;

    return MARVEL_HERO_START_LEVEL_COMPLETE;
}
