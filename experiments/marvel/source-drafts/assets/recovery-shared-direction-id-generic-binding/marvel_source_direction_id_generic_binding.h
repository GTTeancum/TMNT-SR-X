#ifndef MARVEL_SOURCE_DIRECTION_ID_GENERIC_BINDING_H
#define MARVEL_SOURCE_DIRECTION_ID_GENERIC_BINDING_H
#include "marvel_source_direction_id_constructors.h"
#include "marvel_source_actionset_generic_enumerator.h"
typedef struct MarvelSourceDirectionIdGenericBindingOps {
    const MarvelSourceDirectionIdCtorOps *ctor;
    const MarvelSourceActionSetGenericEnumeratorOps *enumerator;
} MarvelSourceDirectionIdGenericBindingOps;
bool marvel_source_direction_id_base_ctor_string_generic(const MarvelSourceDirectionIdGenericBindingOps *,const MarvelSourceDirectionId *,const MarvelSourceInputSetName *);
bool marvel_source_direction_id_ctor_string_generic(const MarvelSourceDirectionIdGenericBindingOps *,const MarvelSourceDirectionId *,const MarvelSourceInputSetName *);
#endif
