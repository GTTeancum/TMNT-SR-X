#ifndef MARVEL_PLAYER_ENERGY_FEEDBACK_H
#define MARVEL_PLAYER_ENERGY_FEEDBACK_H

#include <stdbool.h>
#include <stdint.h>

/* Presentation GetEnergyBarCount value in the observed nonnegative
   actor-visible Energy domain. Use the actual supplied EnergyPerBar
   observation for this source call. This is not the fixed HeroInfo
   storage setter's raw divisor or EnergyBarFilled notification. */
static inline bool marvel_player_energy_bar_count_value(
    int32_t visible_energy, int32_t observed_energy_per_bar, int32_t *out)
{
    if (!out || visible_energy < 0)
        return false;
    const int32_t divisor = observed_energy_per_bar < 1 ? 1 : observed_energy_per_bar;
    *out = visible_energy / divisor;
    return true;
}

typedef enum {
    MARVEL_PLAYER_ENERGY_CUE_UNAVAILABLE,
    MARVEL_PLAYER_ENERGY_CUE_NONE,
    MARVEL_PLAYER_ENERGY_CUE_BAR_ONE,
    MARVEL_PLAYER_ENERGY_CUE_BAR_TWO,
    MARVEL_PLAYER_ENERGY_CUE_BAR_OTHER
} MarvelPlayerEnergyCue;

/* Only after the original initialized-old presentation gate and both
   actual bar observations for this same Player. Choose by the newly
   reached count, not the delta. This neither obtains those observations
   nor requests rumble, sound, or a presentation-cache write. */
static inline MarvelPlayerEnergyCue marvel_player_energy_cue_from_observations(
    int32_t prior_bars, int32_t current_bars)
{
    if (prior_bars < 0 || current_bars < 0)
        return MARVEL_PLAYER_ENERGY_CUE_UNAVAILABLE;
    if (current_bars <= prior_bars)
        return MARVEL_PLAYER_ENERGY_CUE_NONE;
    if (current_bars == 1)
        return MARVEL_PLAYER_ENERGY_CUE_BAR_ONE;
    if (current_bars == 2)
        return MARVEL_PLAYER_ENERGY_CUE_BAR_TWO;
    return MARVEL_PLAYER_ENERGY_CUE_BAR_OTHER;
}

#endif
