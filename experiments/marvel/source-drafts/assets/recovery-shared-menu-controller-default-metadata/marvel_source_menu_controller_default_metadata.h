#ifndef MARVEL_SOURCE_MENU_CONTROLLER_DEFAULT_METADATA_H
#define MARVEL_SOURCE_MENU_CONTROLLER_DEFAULT_METADATA_H
#include "marvel_source_controller_derived_constructors.h"
#include "marvel_source_menu_controller_named_id_composition.h"
typedef struct MarvelSourceMenuControllerDefaultMetadataOps {
    const MarvelSourceControllerDerivedCtorOps *ctor;
    const MarvelSourceMenuNamedIdCompositionOps *reset;
    /* Actual static _defaultControllerInstance, not synthetic singleton
     * cache or actual allocation supplied by this module. */
    bool (*read_default_field)(void *,const MarvelSourceScalarController **);
    bool (*reserve_menu_controller)(void *,const MarvelSourceScalarController **);
    bool (*write_default_field)(void *,const MarvelSourceScalarController *);
    /* Qualification only of actual virtual Reset body #19937; no invoking
     * unknown override, fake success or physical/controller query. */
    bool (*qualify_menu_reset_body)(void *,const MarvelSourceScalarController *);
} MarvelSourceMenuControllerDefaultMetadataOps;
/* #19906 original source metadata lazy getter. No actual root invocation. */
bool marvel_source_menu_controller_get_default(const MarvelSourceMenuControllerDefaultMetadataOps *,const MarvelSourceScalarController **);
#endif
