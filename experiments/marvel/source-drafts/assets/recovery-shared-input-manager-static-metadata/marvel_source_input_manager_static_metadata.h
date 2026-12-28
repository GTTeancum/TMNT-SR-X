#ifndef MARVEL_SOURCE_INPUT_MANAGER_STATIC_METADATA_H
#define MARVEL_SOURCE_INPUT_MANAGER_STATIC_METADATA_H
#include "marvel_source_scalar_logical_handle_update.h"
typedef struct MarvelSourceInputManagerStaticMetadataOps {
    const MarvelSourceControllerActionSetOps *owner;
    const MarvelSourceScalarLogicalHandleUpdateOps *modifier_update;
    /* Original retained static ControllerTakenOver enum field, not
     * a physical controller state/activation operation. */
    bool (*write_controller_taken_over_field)(void *,int32_t);
    bool (*construct_modifier_dictionary)(void *,const MarvelSourceInputActionNameModifierMap **);
    bool (*write_modifier_dictionary)(void *,const MarvelSourceInputActionNameModifierMap *);
} MarvelSourceInputManagerStaticMetadataOps;
bool marvel_source_input_manager_get_action_name_modifiers(const MarvelSourceInputManagerStaticMetadataOps *,const MarvelSourceInputActionNameModifierMap **);
bool marvel_source_input_manager_set_action_name_modifiers(const MarvelSourceInputManagerStaticMetadataOps *,const MarvelSourceInputActionNameModifierMap *);
bool marvel_source_input_manager_static_ctor(const MarvelSourceInputManagerStaticMetadataOps *);
bool marvel_source_input_manager_base_get_singleton(const MarvelSourceInputManagerStaticMetadataOps *,const MarvelSourceInputManager **);
#endif
