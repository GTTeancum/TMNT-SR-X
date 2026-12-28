#ifndef MARVEL_SOURCE_ACTIONSET_LOGICAL_NOTIFICATIONS_H
#define MARVEL_SOURCE_ACTIONSET_LOGICAL_NOTIFICATIONS_H
#include "marvel_source_action_input_bindings.h"
#include "marvel_source_direction_actionset_binding.h"

typedef enum MarvelSourceScalarButtonTypeChangedBody {
    MARVEL_SOURCE_SCALAR_BUTTON_TYPE_CHANGED_INPUT_ACTION=1 /* #11785 literal ret */
} MarvelSourceScalarButtonTypeChangedBody;
typedef struct MarvelSourceActionSetLogicalOps {
    const MarvelSourceControllerActionSetOps *owner;
    const MarvelSourceActionDefaultControllerOps *defaults;
    const MarvelSourceDirectionActionSetBindingOps *direction;
    bool (*resolve_scalar_button_type_changed_body)(void *,const MarvelSourceScalarAction *,MarvelSourceScalarButtonTypeChangedBody *);
} MarvelSourceActionSetLogicalOps;

/* #11896/#11897 exact logical source walks, #11785 known scalar no-op and
 * #11824 direction axis forwarding. No actual device/settings/input. */
bool marvel_source_input_action_set_clear_all_customizations(const MarvelSourceActionSetLogicalOps *,const MarvelSourceInputActionSet *);
bool marvel_source_input_action_set_on_button_type_changed(const MarvelSourceActionSetLogicalOps *,const MarvelSourceInputActionSet *);
bool marvel_source_scalar_action_on_button_type_changed(const MarvelSourceActionSetLogicalOps *,const MarvelSourceScalarAction *);
bool marvel_source_direction_action_on_button_type_changed(const MarvelSourceActionSetLogicalOps *,const MarvelSourceDirectionAction *);
#endif
