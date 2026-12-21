#include "marvel_native_hero_start_game.h"

static int32_t add_i4(int32_t left, int32_t right)
{
    const uint32_t bits = (uint32_t)left + (uint32_t)right;
    if (bits <= INT32_MAX)
        return (int32_t)bits;
    return INT32_MIN + (int32_t)(bits - UINT32_C(0x80000000));
}

static bool read_reward(const MarvelNativeHeroStartGameOps *ops,
                        MarvelHeroIdentity save, MarvelHeroIdentity runtime_hero,
                        int32_t reward, int32_t *count)
{
    MarvelHeroIdentity list = 0, saved_hero = 0;
    int32_t index = 0;
    /* Source gets the actual list field before each real index argument. */
    return ops->read_saved_hero && ops->read_rank_reward_count &&
           ops->read_saved_heroes(ops->ctx, save, &list) &&
           ops->read_character_index(ops->ctx, runtime_hero, &index) && list &&
           ops->read_saved_hero(ops->ctx, list, index, &saved_hero) && saved_hero &&
           ops->read_rank_reward_count(ops->ctx, saved_hero, reward, count);
}

MarvelNativeHeroStartGameResult marvel_native_hero_start_game(
    const MarvelNativeHeroStartGameOps *ops, MarvelHeroIdentity runtime_hero,
    MarvelHeroIdentity typed_save)
{
    if (!ops || !runtime_hero || !ops->read_starting_max_hp || !ops->set_raw_max_hp ||
        !ops->set_energy_cost_scale || !ops->read_energy_per_bar || !ops->set_max_energy)
        return MARVEL_HERO_START_GAME_UNAVAILABLE;

    int32_t extra_hp = 0, focus = 0;
    if (typed_save) {
        int32_t index = 0;
        if (!ops->read_character_index ||
            !ops->read_character_index(ops->ctx, runtime_hero, &index))
            return MARVEL_HERO_START_GAME_UNAVAILABLE;
        if (index >= 0) {
            MarvelHeroIdentity list = 0;
            int32_t count = 0;
            if (!ops->read_saved_heroes || !ops->read_saved_count ||
                !ops->read_character_index(ops->ctx, runtime_hero, &index) ||
                !ops->read_saved_heroes(ops->ctx, typed_save, &list) || !list ||
                !ops->read_saved_count(ops->ctx, list, &count) || count < 0)
                return MARVEL_HERO_START_GAME_UNAVAILABLE;
            if (index < count &&
                (!read_reward(ops, typed_save, runtime_hero, 1, &extra_hp) ||
                 !read_reward(ops, typed_save, runtime_hero, 2, &focus)))
                return MARVEL_HERO_START_GAME_UNAVAILABLE;
        }
    }

    int32_t start_hp = 0, energy_bar = 0;
    if (!ops->read_starting_max_hp(ops->ctx, &start_hp))
        return MARVEL_HERO_START_GAME_UNAVAILABLE;
    if (!ops->set_raw_max_hp(ops->ctx, runtime_hero, add_i4(start_hp, extra_hp)) ||
        !ops->set_energy_cost_scale(ops->ctx, runtime_hero, 1.0f - (float)focus * 0.25f) ||
        !ops->read_energy_per_bar(ops->ctx, &energy_bar) ||
        !ops->set_max_energy(ops->ctx, runtime_hero, energy_bar))
        return MARVEL_HERO_START_GAME_INCOMPLETE;
    return MARVEL_HERO_START_GAME_COMPLETE;
}
