#ifndef MARVEL_COOKED_PLAYER_INPUT_CATALOG_H
#define MARVEL_COOKED_PLAYER_INPUT_CATALOG_H

#include "cooked_scene_read.h"

typedef struct MarvelCookedPlayerInputData {
    /* Exact original ParisSerializers.InputDataReadWriter.Read (MethodDef
     * #2383) operands in source order. Retain raw enum values: do not
     * pass these directly to native SDL/Xbox enums. */
    MarvelCookedBytes body;
    int32_t combo_group_index;
    float deadzone;
    int32_t default_axis_left_joycon,default_axis_right_joycon;
    int32_t default_button_left_joycon,default_button_right_joycon;
    int32_t input_id,input_source;
    bool smooth,swap_a_and_b;
} MarvelCookedPlayerInputData;

typedef struct MarvelCookedPlayerInputAction {
    MarvelCookedBytes name;
    int32_t type_value; /* authored type, not stock native enums */
    MarvelCookedBytes alternate_action_name; /* original BaseInputAction property */
    size_t first_input,input_count;
} MarvelCookedPlayerInputAction;

typedef struct MarvelCookedPlayerInputDirection {
    MarvelCookedBytes name;
    int32_t type_value;
    MarvelCookedBytes alternate_action_name;
    size_t action[4]; /* actual serialized references, in authored order */
} MarvelCookedPlayerInputDirection;

typedef struct MarvelCookedPlayerInputCatalog {
    MarvelCookedBytes accepted_payload;
    MarvelCookedPlayerInputAction *actions;
    MarvelCookedPlayerInputData *inputs;
    MarvelCookedPlayerInputDirection *directions;
    size_t action_capacity,input_capacity,direction_capacity;
    size_t action_count,input_count,direction_count;
} MarvelCookedPlayerInputCatalog;

/* Complete ordinary original InputActions/Player typed asset reader.
 * Output storage and input are disjoint. Own/retain decoded input and
 * arrays; never publish partial data; no effective family/remap/action
 * admission or physical binding is inferred by this catalog.
 * This is not a generic InputData reader for unknown authored variants. */
bool marvel_cooked_player_input_catalog_read(MarvelCookedBytes,
    MarvelCookedPlayerInputCatalog *,size_t *failed_offset);

#endif
