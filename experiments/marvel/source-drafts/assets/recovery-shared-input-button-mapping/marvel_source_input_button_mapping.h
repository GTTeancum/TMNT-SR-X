#ifndef MARVEL_SOURCE_INPUT_BUTTON_MAPPING_H
#define MARVEL_SOURCE_INPUT_BUTTON_MAPPING_H
#include "marvel_source_action_input_bindings.h"
#include "marvel_source_input_action_edges.h"

/* Actual source enum mapping only, no platform device or raw button scan.
 * Flags outside the enumerated individual source values keep original
 * unmapped defaults, including combined bit values. */
int32_t marvel_source_fna_button_to_paris(int32_t);
int32_t marvel_source_paris_button_to_fna(int32_t);
bool marvel_source_paris_is_directional_button(int32_t);
bool marvel_source_paris_is_axis(int32_t);
bool marvel_source_input_type_is_controller(int32_t);

/* Actual source InputData and manager callbacks. Same existing source
 * singleton and GetButtonType owner as shared input list selection, same
 * InputData identity/ID getter as shared action edges. */
typedef struct MarvelSourceInputButtonMappingOps {
    const MarvelSourceActionInputBindingsOps *bindings;
    const MarvelSourceInputActionEdgeOps *edges;
    bool (*get_is_japanese)(void *,const MarvelSourceInputManager *,bool *);
    bool (*get_swap_a_and_b)(void *,const MarvelSourceDirectionInputData *,bool *);
} MarvelSourceInputButtonMappingOps;

bool marvel_source_input_manager_should_swap(const MarvelSourceInputButtonMappingOps *,const MarvelSourceInputManager *,int32_t,bool *);
bool marvel_source_input_manager_apply_swap(const MarvelSourceInputButtonMappingOps *,const MarvelSourceInputManager *,int32_t,int32_t,int32_t *);
bool marvel_source_input_data_get_preswapped_id(const MarvelSourceInputButtonMappingOps *,const MarvelSourceDirectionInputData *,int32_t,int32_t *);
#endif
