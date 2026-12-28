#ifndef MARVEL_SOURCE_SCALAR_ID_GENERIC_BINDING_H
#define MARVEL_SOURCE_SCALAR_ID_GENERIC_BINDING_H
#include "marvel_source_input_id_binding.h"
#include "marvel_source_actionset_scalar_enumerator.h"
typedef struct MarvelSourceScalarIdGenericBindingOps {
    const MarvelSourceInputIdBindingOps *binding;
    const MarvelSourceActionSetScalarEnumeratorOps *enumerator;
} MarvelSourceScalarIdGenericBindingOps;
bool marvel_source_scalar_id_base_set_id_generic(const MarvelSourceScalarIdGenericBindingOps *,const MarvelSourceScalarId *,const MarvelSourceInputSetName *);
bool marvel_source_scalar_id_virtual_set_id_generic(const MarvelSourceScalarIdGenericBindingOps *,const MarvelSourceScalarId *,const MarvelSourceInputSetName *);
#endif
