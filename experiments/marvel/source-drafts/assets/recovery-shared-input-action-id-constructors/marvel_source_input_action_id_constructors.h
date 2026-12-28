#ifndef MARVEL_SOURCE_INPUT_ACTION_ID_CONSTRUCTORS_H
#define MARVEL_SOURCE_INPUT_ACTION_ID_CONSTRUCTORS_H
#include "marvel_source_scalar_id_constructors.h"

/* Actual Steamworks.InputActionSetHandle_t is a source value type, not
 * a physical device or a raw guessed handle. Captured opaque value token
 * must be copied to exact field, never stored as pointer/synthetic handle. */
typedef struct MarvelSourceInputActionSetHandleValue MarvelSourceInputActionSetHandleValue;
typedef struct MarvelSourceInputActionIdCtorOps {
    const MarvelSourceScalarIdCtorOps *base;
    bool (*convert_action_set_handle)(void *,uint64_t,const MarvelSourceInputActionSetHandleValue **);
    bool (*write_action_set_handle)(void *,const MarvelSourceScalarId *,const MarvelSourceInputActionSetHandleValue *);
    /* Exact original #11587 qualified external source tail; NOT a device
     * query or invented no-op supplied by this module. */
    bool (*update_steam_input_handle)(void *,const MarvelSourceScalarId *);
} MarvelSourceInputActionIdCtorOps;

/* Actual original derived #11585/#11586 outer logical constructor bodies
 * on genuine reserved InputActionID, sharing exact preceding #11827/28.
 * Named tail remains external; no physical input/device access. */
bool marvel_source_input_action_id_ctor(const MarvelSourceInputActionIdCtorOps *,const MarvelSourceScalarId *);
bool marvel_source_input_action_id_ctor_string(const MarvelSourceInputActionIdCtorOps *,const MarvelSourceScalarId *,const MarvelSourceInputSetName *);
#endif
