#ifndef MARVEL_STAGE01_COMMON_RUNTIME_SETTINGS_H
#define MARVEL_STAGE01_COMMON_RUNTIME_SETTINGS_H
#include "cooked_boot_settings.h"
#include "cooked_game_settings.h"
#include "tintedflash.h"
typedef struct MarvelCommonPulseSpec {
    uint8_t rgba[4];
    float fade_in,fade_out;
    int32_t steps;
} MarvelCommonPulseSpec;
typedef struct MarvelCommonRuntimeSettings {
    MarvelCookedBytes engine,game;
    uint64_t source_generation;
    MarvelCookedStage01Globals common;
    MarvelCookedBootEngineSettings engine_typed;
    MarvelCommonPulseSpec pulse[4]; /* slow, regen, stagger, Player passive */
    float swap_link_window;
    int32_t shadow_type;
    float hop_max,blink_frequency,sector[2];
} MarvelCommonRuntimeSettings;
bool marvel_common_runtime_settings_read(MarvelCookedBytes engine,MarvelCookedBytes game,
    uint64_t actual_generation,MarvelCommonRuntimeSettings *);
/* Original TintedFlashAnimation.CreatePulse (zero hold durations from
 * Character.Init). Owned native frame colors; no stock gSettings defaults. */
bool marvel_common_runtime_pulse_native(const MarvelCommonPulseSpec *,const uint8_t actual_custom_rgba[4],FlashAnim *);
#endif
