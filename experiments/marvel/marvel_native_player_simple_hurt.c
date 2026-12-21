#include "marvel_native_player_simple_hurt.h"

MarvelSimpleHurtResult marvel_native_player_hurt_int(
    const MarvelSimpleHurtOps *ops, MarvelHeroIdentity actor, int32_t damage)
{
    bool can_hurt = false;
    if (!ops || !actor || !ops->can_be_hurt ||
        !ops->can_be_hurt(ops->ctx, actor, &can_hurt))
        return MARVEL_SIMPLE_HURT_UNAVAILABLE;
    if (!can_hurt)
        return MARVEL_SIMPLE_HURT_REJECTED;

    int32_t old_hp = 0;
    if (!ops->read_character_hp || !ops->hurt_inherited_int ||
        !ops->read_character_hp(ops->ctx, actor, &old_hp))
        return MARVEL_SIMPLE_HURT_UNAVAILABLE;

    bool accepted = false;
    if (!ops->hurt_inherited_int(ops->ctx, actor, damage, &accepted))
        return MARVEL_SIMPLE_HURT_INCOMPLETE;
    if (!accepted)
        return MARVEL_SIMPLE_HURT_REJECTED;

    MarvelHealthStatIdentity stat = 0;
    if (!ops->observe_installed_stat)
        return MARVEL_SIMPLE_HURT_INCOMPLETE;
    const MarvelSimpleHurtPostStat kind = ops->observe_installed_stat(ops->ctx, actor, &stat);
    if (kind == MARVEL_SIMPLE_HURT_POST_NOT_FIXED)
        return MARVEL_SIMPLE_HURT_ACCEPTED;
    if (kind != MARVEL_SIMPLE_HURT_POST_FIXED || !stat ||
        !marvel_native_fixed_health_set_recover(ops->recovery, stat, old_hp))
        return MARVEL_SIMPLE_HURT_INCOMPLETE;
    return MARVEL_SIMPLE_HURT_ACCEPTED;
}
