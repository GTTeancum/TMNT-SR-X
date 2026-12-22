#include "marvel_native_player_ammo_regen.h"

MarvelNativePlayerAmmoRegenResult marvel_native_player_regen_ammo(
    const MarvelNativePlayerAmmoRegenOps *ops, MarvelHeroIdentity actor,
    MarvelHeroIdentity captured_hero, float dt)
{
    bool allowed = false;
    if (!ops || !actor || !ops->can_regen || !ops->can_regen(ops->ctx, actor, &allowed))
        return MARVEL_PLAYER_AMMO_UNAVAILABLE;
    if (!allowed)
        return MARVEL_PLAYER_AMMO_NO_REFILL;

    float *cooldown = 0;
    if (!captured_hero || !ops->borrow_cooldown ||
        !ops->borrow_cooldown(ops->ctx, captured_hero, &cooldown) || !cooldown)
        return MARVEL_PLAYER_AMMO_UNAVAILABLE;
    *cooldown -= dt;
    if (!(*cooldown <= 0.0f))
        return MARVEL_PLAYER_AMMO_NO_REFILL;

    int32_t maximum = 0;
    if (!ops->read_max_ammo || !ops->set_raw_ammo || !ops->notify_ammo_refilled ||
        !ops->read_max_ammo(ops->ctx, captured_hero, &maximum) ||
        !ops->set_raw_ammo(ops->ctx, captured_hero, maximum) ||
        !ops->notify_ammo_refilled(ops->ctx, actor))
        return MARVEL_PLAYER_AMMO_INCOMPLETE;
    return MARVEL_PLAYER_AMMO_REFILLED;
}
