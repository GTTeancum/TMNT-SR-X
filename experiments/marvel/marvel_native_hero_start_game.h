#ifndef MARVEL_NATIVE_HERO_START_GAME_H
#define MARVEL_NATIVE_HERO_START_GAME_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_HERO_START_GAME_UNAVAILABLE,
    MARVEL_HERO_START_GAME_INCOMPLETE,
    MARVEL_HERO_START_GAME_COMPLETE
} MarvelNativeHeroStartGameResult;

typedef struct {
    void *ctx;
    /* Actual live signed CharacterIndex on the supplied runtime HeroInfo. */
    bool (*read_character_index)(void *, MarvelHeroIdentity hero, int32_t *);
    /* Actual typed SaveGame.Heroes field; this is the historical saved
       rank list, not the participant's runtime two-hero roster. */
    bool (*read_saved_heroes)(void *, MarvelHeroIdentity save, MarvelHeroIdentity *list);
    bool (*read_saved_count)(void *, MarvelHeroIdentity list, int32_t *);
    bool (*read_saved_hero)(void *, MarvelHeroIdentity list, int32_t index, MarvelHeroIdentity *);
    bool (*read_rank_reward_count)(void *, MarvelHeroIdentity hero, int32_t reward, int32_t *);
    /* Each GameSettings getter obtains the live singleton independently. */
    bool (*read_starting_max_hp)(void *, int32_t *);
    bool (*read_energy_per_bar)(void *, int32_t *);
    bool (*set_raw_max_hp)(void *, MarvelHeroIdentity hero, int32_t);
    bool (*set_energy_cost_scale)(void *, MarvelHeroIdentity hero, float);
    bool (*set_max_energy)(void *, MarvelHeroIdentity hero, int32_t);
} MarvelNativeHeroStartGameOps;

/* Exact one-hero StartGame visit. typed_save==0 means the real cast returned
   null/nonmatching, not an unproved provider or guessed default profile.
   Retain borrowed list/row identity through its actual property call.
   Call order does not heal HP or run StartLevel. INCOMPLETE can follow
   actual property writes; no replay, fallback or rollback. */
MarvelNativeHeroStartGameResult marvel_native_hero_start_game(
    const MarvelNativeHeroStartGameOps *, MarvelHeroIdentity runtime_hero,
    MarvelHeroIdentity typed_save);

#endif
