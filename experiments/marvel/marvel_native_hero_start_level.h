#ifndef MARVEL_NATIVE_HERO_START_LEVEL_H
#define MARVEL_NATIVE_HERO_START_LEVEL_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_HERO_START_LEVEL_UNAVAILABLE,
    MARVEL_HERO_START_LEVEL_INCOMPLETE,
    MARVEL_HERO_START_LEVEL_REMOTE,
    MARVEL_HERO_START_LEVEL_COMPLETE
} MarvelNativeHeroStartLevelResult;

typedef struct {
    void *ctx;
    bool (*read_owner)(void *, MarvelHeroIdentity hero, MarvelHeroIdentity *participant);
    bool (*is_local_player)(void *, MarvelHeroIdentity participant, bool *);
    bool (*read_is_arcade)(void *, bool *); /* actual GameInfo.GameMode */
    bool (*read_hp)(void *, MarvelHeroIdentity hero, int32_t *);
    bool (*read_max_hp)(void *, MarvelHeroIdentity hero, int32_t *);
    bool (*set_hp)(void *, MarvelHeroIdentity hero, int32_t);
    bool (*set_recover)(void *, MarvelHeroIdentity hero, int32_t);
    bool (*read_max_energy)(void *, MarvelHeroIdentity hero, int32_t *);
    /* Actual raw GamePlayerHeroInfo resource property, with its proper
       normal side effects; do not additionally send a resource event here. */
    bool (*set_energy)(void *, MarvelHeroIdentity hero, int32_t);
    bool (*set_energy_regen_timer)(void *, MarvelHeroIdentity hero, float);
    bool (*read_max_ammo)(void *, MarvelHeroIdentity hero, int32_t *);
    bool (*set_ammo)(void *, MarvelHeroIdentity hero, int32_t);
} MarvelNativeHeroStartLevelOps;

/* Only one real GamePlayerHeroInfo.StartLevel visit, not a scene or actor
   reset/activation. Retain this exact hero and its actual owner; use raw
   HeroInfo HP/recover setters (not PlayerHealthStat adapter setters).
   INCOMPLETE can include native property side effects: never replay or
   fall back, and do not roll back. No inherited/default stage change. */
MarvelNativeHeroStartLevelResult marvel_native_hero_start_level(
    const MarvelNativeHeroStartLevelOps *, MarvelHeroIdentity hero);

#endif
