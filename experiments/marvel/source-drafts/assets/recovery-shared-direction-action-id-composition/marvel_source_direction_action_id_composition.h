#ifndef MARVEL_SOURCE_DIRECTION_ACTION_ID_COMPOSITION_H
#define MARVEL_SOURCE_DIRECTION_ACTION_ID_COMPOSITION_H
#include "marvel_source_direction_action_ctor.h"
#include "marvel_source_menu_controller_named_id_composition.h"
typedef struct MarvelSourceDirectionActionIdCompositionOps {
    const MarvelSourceDirectionActionCtorOps *action;
    const MarvelSourceInputActionIdCtorOps *id;
    const MarvelSourceScalarLogicalHandleUpdateOps *logical_update;
    /* Actual reserved InputActionID reference in the retained axis view.
     * Existing qualify_axis_id exposes same actual scalar base receiver. */
    bool (*reserve_axis_id)(void *,const MarvelSourceDirectionScalarId **);
} MarvelSourceDirectionActionIdCompositionOps;
bool marvel_source_direction_action_ctor_composed(const MarvelSourceDirectionActionIdCompositionOps *,const MarvelSourceDirectionAction *);
bool marvel_source_recordable_direction_action_ctor_composed(const MarvelSourceDirectionActionIdCompositionOps *,const MarvelSourceDirectionAction *);
bool marvel_source_direction_action_init_actions_composed(const MarvelSourceDirectionActionIdCompositionOps *,const MarvelSourceDirectionAction *);
bool marvel_source_direction_action_virtual_init_composed(const MarvelSourceDirectionActionIdCompositionOps *,const MarvelSourceDirectionAction *);
bool marvel_source_direction_action_set_actions_composed(const MarvelSourceDirectionActionIdCompositionOps *,const MarvelSourceDirectionAction *,const MarvelSourceDirectionActionNameArray *);
#endif
