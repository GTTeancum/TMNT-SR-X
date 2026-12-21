#ifndef MARVEL_NATIVE_PLAYER_SIMPLE_HURT_H
#define MARVEL_NATIVE_PLAYER_SIMPLE_HURT_H

#include "marvel_native_fixed_health_recovery.h"

typedef enum {
    MARVEL_SIMPLE_HURT_POST_UNAVAILABLE,
    MARVEL_SIMPLE_HURT_POST_NOT_FIXED,
    MARVEL_SIMPLE_HURT_POST_FIXED
} MarvelSimpleHurtPostStat;

typedef enum {
    MARVEL_SIMPLE_HURT_UNAVAILABLE,
    MARVEL_SIMPLE_HURT_REJECTED,
    MARVEL_SIMPLE_HURT_ACCEPTED,
    MARVEL_SIMPLE_HURT_INCOMPLETE
} MarvelSimpleHurtResult;

typedef struct {
    void *ctx;
    const MarvelNativeFixedHealthRecovery *recovery;
    /* Same actual Player and its live virtual CanBeHurt property. */
    bool (*can_be_hurt)(void *, MarvelHeroIdentity actor, bool *);
    /* Base Character.HP property, not a selected HeroInfo or cached HP. */
    bool (*read_character_hp)(void *, MarvelHeroIdentity actor, int32_t *);
    /* Call inherited Character.Hurt(int), not this override or the damage-info
       overload. True reports an actual accepted/rejected bool. A false may
       be returned after inherited effects and is never safe to retry. */
    bool (*hurt_inherited_int)(void *, MarvelHeroIdentity actor, int32_t damage, bool *accepted);
    /* Reacquire the same actor's actual DamageTaker.HealthStat after an accepted
       inherited call. NOT_FIXED includes genuine null or an actual nonmatching
       type; only FIXED yields a live retained receiver throughout the setter. */
    MarvelSimpleHurtPostStat (*observe_installed_stat)(void *, MarvelHeroIdentity actor,
                                                      MarvelHealthStatIdentity *);
} MarvelSimpleHurtOps;

/* Only Player.Hurt(int). Keep the same true Player incarnation live through
   all callbacks; do not preselect a hero or add this to generic HP changes.
   INCOMPLETE may follow inherited and/or fixed setter effects; no fallback,
   rollback, or retry. No assumptions about recovery based on actual HP loss. */
MarvelSimpleHurtResult marvel_native_player_hurt_int(
    const MarvelSimpleHurtOps *, MarvelHeroIdentity actor, int32_t damage);

#endif
