#ifndef MARVEL_SOURCE_MENU_CONTROLLER_NAMED_ID_COMPOSITION_H
#define MARVEL_SOURCE_MENU_CONTROLLER_NAMED_ID_COMPOSITION_H
#include "marvel_source_menu_controller_id_reset.h"
#include "marvel_source_scalar_logical_handle_update.h"
typedef struct MarvelSourceMenuNamedIdCompositionOps {
    const MarvelSourceMenuControllerIdResetOps *reset;
    const MarvelSourceDirectionIdCtorOps *direction;
    const MarvelSourceInputActionIdCtorOps *scalar;
    const MarvelSourceScalarLogicalHandleUpdateOps *logical_update;
    /* Reserve the actual correct typed original newobj storage. The
     * canonical original constructor bodies are directly called here. */
    bool (*reserve_direction_id)(void *,const MarvelSourceDirectionId **);
    bool (*reserve_scalar_id)(void *,const MarvelSourceScalarId **);
} MarvelSourceMenuNamedIdCompositionOps;
/* Exact named #11586 direct source composition, no external tail bypass. */
bool marvel_source_input_action_id_ctor_string_logical(const MarvelSourceInputActionIdCtorOps *,const MarvelSourceScalarLogicalHandleUpdateOps *,const MarvelSourceScalarId *,const MarvelSourceInputSetName *);
/* Exact #19937 traversal using direct canonical named constructor bodies
 * and same retained owner. No actual menu/controller invocation here. */
bool marvel_source_menu_controller_reset_ids_composed(const MarvelSourceMenuNamedIdCompositionOps *,const MarvelSourceScalarController *);
#endif
