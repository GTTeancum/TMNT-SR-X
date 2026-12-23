#ifndef MARVEL_KO_PROJECTILE_OWNER_OPERAND_H
#define MARVEL_KO_PROJECTILE_OWNER_OPERAND_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_KO_PROJECTILE_OWNER_UNAVAILABLE,
    MARVEL_KO_PROJECTILE_OWNER_INCOMPLETE,
    MARVEL_KO_PROJECTILE_OWNER_PLAYER_DEFLECTOR,
    MARVEL_KO_PROJECTILE_OWNER_ORIGINAL_OWNER,
    MARVEL_KO_PROJECTILE_OWNER_KNOWN_ABSENT
} MarvelKoProjectileOwnerResult;

typedef struct {
    void *ctx;
    /* Actual Projectile.Deflector Player test in GetDamageOwner. On
       success, zero means known no Player deflector, not unknown type. */
    bool (*read_original_player_deflector)(void *, MarvelHeroIdentity projectile,
                                            MarvelHeroIdentity *);
    /* Actual Projectile.Owner operand on this fallback. Success may
       return genuine zero. No type coercion or player credit here. */
    bool (*read_original_projectile_owner)(void *, MarvelHeroIdentity projectile,
                                            MarvelHeroIdentity *);
} MarvelKoProjectileOwnerOps;

/* Only the already-reached NonPlayerCharacter.GetDamageOwner projectile
   branch. The actual Player deflector wins; only a confirmed non-Player
   or absent deflector reads the original Owner. This produces the next
   genuine owner operand, not a final credited Player. Do not reuse for
   Boss hit Vampire routing, which uses Owner rather than this choice.
   Keep the projectile and returned candidate retained through their
   respective uses. Output is separate and unchanged on failure.
   No actor re-resolution, messages, reward, or replay after an attempt. */
static inline MarvelKoProjectileOwnerResult marvel_ko_projectile_owner_operand(
    const MarvelKoProjectileOwnerOps *ops, MarvelHeroIdentity projectile,
    MarvelHeroIdentity *out)
{
    if (!ops || !projectile || !out || !ops->read_original_player_deflector)
        return MARVEL_KO_PROJECTILE_OWNER_UNAVAILABLE;

    MarvelHeroIdentity candidate = 0;
    if (!ops->read_original_player_deflector(ops->ctx, projectile, &candidate))
        return MARVEL_KO_PROJECTILE_OWNER_INCOMPLETE;
    if (candidate) {
        *out = candidate;
        return MARVEL_KO_PROJECTILE_OWNER_PLAYER_DEFLECTOR;
    }

    if (!ops->read_original_projectile_owner ||
        !ops->read_original_projectile_owner(ops->ctx, projectile, &candidate))
        return MARVEL_KO_PROJECTILE_OWNER_INCOMPLETE;
    *out = candidate;
    return candidate ? MARVEL_KO_PROJECTILE_OWNER_ORIGINAL_OWNER
                     : MARVEL_KO_PROJECTILE_OWNER_KNOWN_ABSENT;
}

#endif
