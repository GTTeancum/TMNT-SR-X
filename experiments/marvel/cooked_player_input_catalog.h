#ifndef MARVEL_COOKED_PLAYER_INPUT_CATALOG_H
#define MARVEL_COOKED_PLAYER_INPUT_CATALOG_H

#include "cooked_scene_read.h"

typedef struct MarvelCookedPlayerInputData {
    /* Exact InputDataReadWriter body. This narrow reader accepts the
     * observed 34-byte body layout and retains uninterpreted fields;
     * field names/types beyond these observations require source proof. */
    MarvelCookedBytes body;
    float deadzone; /* observed f32 at byte 4 in each authored record */
} MarvelCookedPlayerInputData;

typedef struct MarvelCookedPlayerInputAction {
    MarvelCookedBytes name;
    int32_t type_value; /* authored type, not stock native enums */
    bool flag_value; /* retained header flag; semantics not assumed */
    size_t first_input,input_count;
} MarvelCookedPlayerInputAction;

typedef struct MarvelCookedPlayerInputDirection {
    MarvelCookedBytes name;
    int32_t type_value;
    bool flag_value;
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
