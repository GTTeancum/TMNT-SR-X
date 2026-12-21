#include "marvel_native_player_heal.h"

static int32_t signed_from_i4_bits(uint32_t bits)
{
    if (bits <= INT32_MAX)
        return (int32_t)bits;
    return INT32_MIN + (int32_t)(bits - UINT32_C(0x80000000));
}

MarvelPlayerHealResult marvel_native_player_heal_request(
    const MarvelPlayerHealOps *ops, MarvelHeroIdentity actor, int32_t amount,
    bool full_if_nonpositive, bool secondary)
{
    MarvelHeroIdentity record = 0;
    int32_t max_hp, hp;
    bool dead;
    if (!ops || !actor || !ops->capture_hero_info || !ops->read_max_hp ||
        !ops->read_hp || !ops->set_hp || !ops->is_dead ||
        !ops->capture_hero_info(ops->ctx, actor, secondary, &record) || !record ||
        !ops->read_max_hp(ops->ctx, record, &max_hp) ||
        !ops->read_hp(ops->ctx, record, &hp))
        return MARVEL_PLAYER_HEAL_UNAVAILABLE;

    const int32_t missing = signed_from_i4_bits((uint32_t)max_hp - (uint32_t)hp);
    const int32_t increment = full_if_nonpositive && amount <= 0
        ? missing : (missing < amount ? missing : amount);
    if (!ops->is_dead(ops->ctx, actor, &dead))
        return MARVEL_PLAYER_HEAL_UNAVAILABLE;
    if (increment > 0 && (!ops->read_has_authority || !ops->set_force_network_sync))
        return MARVEL_PLAYER_HEAL_UNAVAILABLE;

    bool attempted_revive_effects = false;
    if (dead && increment > 0) {
        bool active_hero;
        if (!ops->is_active_hero || !ops->is_active_hero(ops->ctx, actor, &active_hero))
            return MARVEL_PLAYER_HEAL_UNAVAILABLE;
        if (active_hero) {
            if (!ops->teleport_climb_out || !ops->reposition_outside_walls ||
                !ops->start_invulnerability)
                return MARVEL_PLAYER_HEAL_UNAVAILABLE;
            attempted_revive_effects = true;
            if (!ops->teleport_climb_out(ops->ctx, actor) ||
                !ops->reposition_outside_walls(ops->ctx, actor) ||
                !ops->start_invulnerability(ops->ctx, actor, 1.0f))
                return MARVEL_PLAYER_HEAL_INCOMPLETE;
        } else {
            if (!ops->deactivate)
                return MARVEL_PLAYER_HEAL_UNAVAILABLE;
            attempted_revive_effects = true;
            if (!ops->deactivate(ops->ctx, actor))
                return MARVEL_PLAYER_HEAL_INCOMPLETE;
        }
    }

    /* Movement/Active may change live state. Read the same captured record
       again before the unchecked sum; no second hero selection. */
    if (!ops->read_hp(ops->ctx, record, &hp))
        return attempted_revive_effects ? MARVEL_PLAYER_HEAL_INCOMPLETE
                                        : MARVEL_PLAYER_HEAL_UNAVAILABLE;
    const int32_t updated = signed_from_i4_bits((uint32_t)hp + (uint32_t)increment);
    if (!ops->set_hp(ops->ctx, record, updated))
        return MARVEL_PLAYER_HEAL_INCOMPLETE;
    if (increment <= 0)
        return MARVEL_PLAYER_HEAL_NONPOSITIVE;

    bool authority;
    if (!ops->read_has_authority(ops->ctx, actor, &authority) ||
        !ops->set_force_network_sync(ops->ctx, actor, authority))
        return MARVEL_PLAYER_HEAL_INCOMPLETE;
    return MARVEL_PLAYER_HEAL_POSITIVE;
}

MarvelPlayerHealResult marvel_native_player_heal_int(
    const MarvelPlayerHealOps *ops, MarvelHeroIdentity actor, int32_t amount)
{
    return marvel_native_player_heal_request(ops, actor, amount, false, false);
}
