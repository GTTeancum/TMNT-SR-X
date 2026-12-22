#ifndef MARVEL_NATIVE_PLAYER_AMMO_REGEN_H
#define MARVEL_NATIVE_PLAYER_AMMO_REGEN_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_PLAYER_AMMO_UNAVAILABLE,
    MARVEL_PLAYER_AMMO_INCOMPLETE,
    MARVEL_PLAYER_AMMO_NO_REFILL,
    MARVEL_PLAYER_AMMO_REFILLED
} MarvelNativePlayerAmmoRegenResult;

typedef struct {
    void *ctx;
    /* Actual virtual Player.CanRegenAmmo on this concrete Player. Do not
       substitute base authority or omit a real subtype's condition. */
    bool (*can_regen)(void *, MarvelHeroIdentity actor, bool *);
    /* Actual captured HeroInfo's existing stable AmmoRefillCooldown cell. */
    bool (*borrow_cooldown)(void *, MarvelHeroIdentity hero, float **);
    bool (*read_max_ammo)(void *, MarvelHeroIdentity hero, int32_t *);
    bool (*set_raw_ammo)(void *, MarvelHeroIdentity hero, int32_t);
    /* After the raw setter, invoke the actual local AmmoRefilled path
       using this actor's actual PlayerInfo payload. No fabricated packet,
       UI effects, extra actor gates, or current selected-seat lookup. */
    bool (*notify_ammo_refilled)(void *, MarvelHeroIdentity actor);
} MarvelNativePlayerAmmoRegenOps;

/* Original Player.RegenAmmo only. The caller supplies actual HeroInfo
   argument captured for this invocation, not a prior energy-timer slot.
   Keep actor/row and the owned borrowed cell live. NO_REFILL may follow
   cooldown advancement; INCOMPLETE is not retryable or rollback-safe. */
MarvelNativePlayerAmmoRegenResult marvel_native_player_regen_ammo(
    const MarvelNativePlayerAmmoRegenOps *, MarvelHeroIdentity actor,
    MarvelHeroIdentity captured_hero, float dt);

#endif
