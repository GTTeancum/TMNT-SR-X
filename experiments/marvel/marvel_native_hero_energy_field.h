#ifndef MARVEL_NATIVE_HERO_ENERGY_FIELD_H
#define MARVEL_NATIVE_HERO_ENERGY_FIELD_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_HERO_ENERGY_FIELD_UNAVAILABLE,
    MARVEL_HERO_ENERGY_FIELD_INCOMPLETE,
    MARVEL_HERO_ENERGY_FIELD_STORED,
    MARVEL_HERO_ENERGY_FIELD_BAR_NOTIFIED
} MarvelNativeHeroEnergyFieldResult;

typedef struct {
    void *ctx;
    /* The actual live authored GameSettings property; no fallback divisor. */
    bool (*read_energy_per_bar)(void *, int32_t *);
    /* Borrow the real fixed GamePlayerHeroInfo.Energy storage through the
       synchronous operation, without a virtual actor getter or cached copy. */
    bool (*borrow_raw_energy)(void *, MarvelHeroIdentity hero, int32_t **);
    /* The retained ordinary [0, MaxEnergy] range must be valid. */
    bool (*read_max_energy)(void *, MarvelHeroIdentity hero, int32_t *);
    bool (*read_owner)(void *, MarvelHeroIdentity hero, MarvelHeroIdentity *participant);
    /* The only notification, witnessed on real quotient increase. It is
       EnergyBarFilled with null sender and this actual owner payload,
       local/nonreliable; provider handles genuine typed synchronous dispatch. */
    bool (*notify_energy_bar_filled)(void *, MarvelHeroIdentity participant);
} MarvelNativeHeroEnergyFieldOps;

/* Actual raw runtime HeroInfo.Energy setter, not actor-visible clamp/cheat,
   attack cost/regen, HUD observation, or transport. Keep the original row,
   energy cell and actual owner alive through their affected operations.
   INCOMPLETE may follow an applied raw value; no retry or rollback. */
MarvelNativeHeroEnergyFieldResult marvel_native_hero_write_energy_field(
    const MarvelNativeHeroEnergyFieldOps *, MarvelHeroIdentity hero, int32_t requested);

#endif
