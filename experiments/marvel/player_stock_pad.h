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
/* Normalize one exact SDL trigger sample through the original FNA
 * Circular GamePad path at accepted-state publication, not while querying
 * each action. This applies only the FNA deadzone, not the action's own
 * deadzone and not the stock TMNT digital threshold. */
float marvel_player_fna_sdl_trigger(int16_t sample);

typedef struct MarvelFnaCircularLeftSample {
    float stick_x, stick_y;
    float trigger;
} MarvelFnaCircularLeftSample;

/* Physical FNA Circular left-side subset at the original sample boundary.
 * Supply this sample's real signed SDL axes, not Xbox's quantized dx/dy,
 * a digital trigger or already normalized stick values. This shares the
 * existing left-stick and trigger arithmetic without default movement
 * bindings, per-action thresholds, presses, a full GamePadState or any
 * previous/current publication. Missing input is not a zero sample. */
MarvelFnaCircularLeftSample marvel_player_fna_sdl_circular_left_sample(
    int16_t left_x,int16_t left_y,int16_t left_trigger);

/* One already-selected trigger binding of the original InputManager.
 * Supply the current normalized accepted sample and the selected binding's
 * deadzone. A press-edge query also needs this controller's prior accepted
 * normalized sample; a held query does not use it.
 * This cannot admit missing history, choose a binding, or establish the
 * effective Released action. Zero is an observed result, not unavailable. */
float marvel_player_trigger_value(float current,float previous,float deadzone,
                                  bool just_pressed,bool use_magnitude);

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
typedef enum MarvelSpecialBindingSource {
    MARVEL_SPECIAL_BINDING_CUSTOM,
    MARVEL_SPECIAL_BINDING_ALTERNATE,
    MARVEL_SPECIAL_BINDING_AUTHORED
} MarvelSpecialBindingSource;

typedef enum MarvelSpecialBindingObservation {
    MARVEL_SPECIAL_BINDING_UNAVAILABLE = 0,
    MARVEL_SPECIAL_BINDING_KNOWN_NULL,
    MARVEL_SPECIAL_BINDING_LIST
} MarvelSpecialBindingObservation;

typedef struct MarvelSpecialBindingList {
    const void *ordered_list; /* exact borrowed live list object, never flattened */
    size_t count;
} MarvelSpecialBindingList;

typedef struct MarvelSpecialBindingOps {
    MarvelSpecialBindingObservation (*read)(void *,const void *action,
        MarvelLocalPadFamily,MarvelSpecialBindingSource,MarvelSpecialBindingList *);
    /* True writes the actual observed result; missing evaluation is false. */
    bool (*evaluate)(void *,const void *action,MarvelSpecialBindingSource,
        const void *ordered_list,bool *active);
} MarvelSpecialBindingOps;

typedef struct MarvelInputBindingSelection {
    MarvelSpecialBindingSource source;
    MarvelSpecialBindingList list;
} MarvelInputBindingSelection;

/* Original ordinary InputAction.GetInputs selection, not evaluation.
 * The current family and exact action must already be admitted. Only the
 * custom route queries Count; a nonnull alternate wins even when empty.
 * Read the actual alternate field again on its present branch. Known null
 * from that second field read (or the real authored List property) is a
 * final result, not a reason to fall back. If the owning property itself
 * could not be read, return UNAVAILABLE. Only unavailable leaves out
 * unchanged. Retain the actual action and returned list through their use. */
MarvelSpecialBindingObservation marvel_player_select_bindings(const MarvelSpecialBindingOps *,
    void *,const void *resolved_action,MarvelLocalPadFamily,MarvelInputBindingSelection *);

/* Existing Special typed consumer. Use only at its actual admitted query.
 * False is unsupported, not a valid inactive observation. Null/missing
 * binding lists are never passed to its evaluator. No per-frame cache. */
bool marvel_player_special_observe_binding(const MarvelSpecialBindingOps *,
    void *,const void *resolved_action,MarvelLocalPadFamily,bool *active);
#endif
