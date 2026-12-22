#include "marvel_native_health_bounds.h"
#include "marvel_player_health_reset.h"

bool marvel_native_health_seed_fresh_default(Character *actor)
{
    if (!actor || actor->obj.kind != OBJ_PLAYER)
        return false;

    /* Constructor-complete values of the real default HealthStat.
       No virtual setters, health-change effects, or fixed HeroInfo. */
    actor->hp = 1;
    actor->maxHP = 1;
    actor->minHP = 0;
    return true;
}

bool marvel_native_health_read_raw_minimum(
    const MarvelNativeHealthProvider *ops, MarvelHealthStatIdentity receiver, int32_t *out)
{
    MarvelNativeHealthView view;
    if (!ops || !receiver || !out || !ops->resolve_stat ||
        !ops->resolve_stat(ops->ctx, receiver, &view))
        return false;
    if (view.kind == MARVEL_HEALTH_REAL_DEFAULT) {
        const Character *actor = view.owner.default_actor_cells;
        if (!actor || actor->obj.kind != OBJ_PLAYER)
            return false;
        *out = actor->minHP;
        return true;
    }

    int32_t minimum = 0;
    if (view.kind != MARVEL_HEALTH_FIXED_HERO || !view.owner.fixed_slot.seat ||
        !ops->read_fixed_minimum || !ops->read_fixed_minimum(ops->ctx, receiver, &minimum))
        return false;
    *out = minimum;
    return true;
}

bool marvel_native_health_set_default_maximum(
    const MarvelNativeHealthProvider *ops, MarvelHealthStatIdentity receiver, int32_t requested)
{
    MarvelNativeHealthView view;
    if (!ops || !receiver || !ops->resolve_stat ||
        !ops->resolve_stat(ops->ctx, receiver, &view) || view.kind != MARVEL_HEALTH_REAL_DEFAULT)
        return false;
    Character *actor = view.owner.default_actor_cells;
    if (!actor || actor->obj.kind != OBJ_PLAYER)
        return false;
    actor->maxHP = requested < 0 ? 0 : requested;
    actor->hp = marvel_health_slot_clamp(actor->hp, actor->minHP, actor->maxHP);
    return true;
}
