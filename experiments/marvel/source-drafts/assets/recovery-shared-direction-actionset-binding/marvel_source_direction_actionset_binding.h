#ifndef MARVEL_SOURCE_DIRECTION_ACTIONSET_BINDING_H
#define MARVEL_SOURCE_DIRECTION_ACTIONSET_BINDING_H
#include "marvel_source_input_id_binding.h"

/* Exact retained source direction action and scalar IDs/Set identities.
 * Axis ref qualification exposes the same backing source InputActionIDBase
 * already owned by scalar binding, not an unchecked type cast or new ID. */
typedef struct MarvelSourceDirectionActionSetBindingOps {
    const MarvelSourceInputDirectionOps *direction;
    const MarvelSourceInputIdBindingOps *scalar_binding;
    bool (*write_direction_set)(void *,const MarvelSourceDirectionAction *,const MarvelSourceInputActionSet *);
    bool (*read_direction_set)(void *,const MarvelSourceDirectionAction *,const MarvelSourceInputActionSet **);
    bool (*qualify_axis_id)(void *,const MarvelSourceDirectionScalarId *,const MarvelSourceScalarId **);
} MarvelSourceDirectionActionSetBindingOps;

/* Direct actual #11817 on qualified source direction action, including
 * genuine null Set. Store first, then each actual retained scalar owner;
 * earlier source writes remain if a later callback fails. */
bool marvel_source_direction_action_set_set(const MarvelSourceDirectionActionSetBindingOps *,const MarvelSourceDirectionAction *,const MarvelSourceInputActionSet *);
#endif
