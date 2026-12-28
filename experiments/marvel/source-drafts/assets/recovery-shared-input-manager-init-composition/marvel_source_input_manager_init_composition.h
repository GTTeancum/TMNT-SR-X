#ifndef MARVEL_SOURCE_INPUT_MANAGER_INIT_COMPOSITION_H
#define MARVEL_SOURCE_INPUT_MANAGER_INIT_COMPOSITION_H
#include "marvel_source_direction_action_id_composition.h"
typedef struct MarvelSourceInputManagerInitCompositionOps {
    const MarvelSourceInputActionInitOps *init;
    const MarvelSourceDirectionActionIdCompositionOps *direction;
} MarvelSourceInputManagerInitCompositionOps;
/* Direct genuine retained #11862 / #11894 source traversal to actual
 * qualified direction virtual Init #11818 or #11708. No root activation. */
bool marvel_source_input_action_set_init_composed(const MarvelSourceInputManagerInitCompositionOps *,const MarvelSourceInputActionSet *);
bool marvel_source_input_action_manager_init_composed(const MarvelSourceInputManagerInitCompositionOps *,const MarvelSourceInputActionManager *);
#endif
