#ifndef MARVEL_STAGE01_FIRST_LIVE_SETTINGS_H
#define MARVEL_STAGE01_FIRST_LIVE_SETTINGS_H
#include "cooked_game_settings.h"

/* Full original GameSettings root exact EOF with focused first-live
 * scalars, independently retained source owner. Read only through actual
 * original singleton/lifetime proof; not a copied native settings fallback. */
enum { MARVEL_STAGE01_FIRST_LIVE_SETTINGS=14 };
typedef struct MarvelStage01FirstLiveSettings {
    MarvelCookedBytes source;
    uint64_t owner;
    float values[MARVEL_STAGE01_FIRST_LIVE_SETTINGS];
} MarvelStage01FirstLiveSettings;
bool marvel_stage01_first_live_settings_decode(MarvelCookedBytes,uint64_t owner,
    MarvelStage01FirstLiveSettings *);
bool marvel_stage01_first_live_settings_read(const MarvelStage01FirstLiveSettings *,
    const char *exact_field,float *);
#endif
