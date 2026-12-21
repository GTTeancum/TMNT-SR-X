#ifndef MARVEL_PLAYER_STOCK_PAD_H
#define MARVEL_PLAYER_STOCK_PAD_H
#include <stddef.h>
#include <stdint.h>
#include "player_direction.h"

typedef struct MarvelStockPad {
    int16_t sdl_left_x,sdl_left_y;
    bool dpad_up,dpad_down,dpad_left,dpad_right;
    /* Actual caller action gating (reset or higher-priority action).
     * Direction order is up/down/left/right. */
    unsigned suppressed_analog,suppressed_digital;
    bool original_local_mapping;
} MarvelStockPad;

typedef struct MarvelStockPadActions {
    MarvelMovementBinding analog,digital;
} MarvelStockPadActions;

/* Owned default local Player InputActions and the SDL2 path of FNA. This
 * takes actual signed SDL axis samples and real D-pad state, not a screen
 * direction guessed from last input. The normal player owns final gates,
 * sum, Y interpretation and normalization, via player_direction. */
bool marvel_player_stock_pad_actions(MarvelStockPad a,MarvelStockPadActions *out);
typedef enum MarvelLocalPadFamily {
    MARVEL_PAD_FAMILY_XBOX = 0,
    MARVEL_PAD_FAMILY_PS4 = 2,
    MARVEL_PAD_FAMILY_PS5 = 3,
    MARVEL_PAD_FAMILY_SWITCH_PRO = 8
} MarvelLocalPadFamily;

typedef enum MarvelPadGuidObservation {
    MARVEL_PAD_GUID_UNAVAILABLE = 0,
    MARVEL_PAD_GUID_OBSERVED_NULL,
    MARVEL_PAD_GUID_OBSERVED_STRING
} MarvelPadGuidObservation;

/* Reproduce only the original controller-family comparison. Observation
 * must be from the actual FNA GUID equivalent for this logical controller
 * slot and current attachment, not a native port, device ID, or raw SDL
 * GUID. Pass the exact UTF-8 string as a span without a NUL terminator.
 * Retail fails on observed null; neither null nor unavailable yields a
 * family. On failure leave out alone. Non-controller slots are out of scope.
 * This does not resolve the chosen controller action or saved remap. */
bool marvel_local_pad_family_from_observed_guid(int32_t logical_slot,
    MarvelPadGuidObservation observation, const char *guid, size_t len,
    MarvelLocalPadFamily *out);
#endif
