#ifndef MARVEL_SOURCE_SCALAR_ID_CONSTRUCTORS_H
#define MARVEL_SOURCE_SCALAR_ID_CONSTRUCTORS_H
#include "marvel_source_input_id_binding.h"

/* Actual reserved scalar ID and new genuine source repeat-map identity.
 * No synthetic map, timer values, platform handle, or actual input. */
typedef struct MarvelSourceScalarIdCtorOps {
    const MarvelSourceInputIdBindingOps *binding;
    bool (*construct_repeat_map)(void *,MarvelSourceScalarRepeatMap **);
    bool (*write_repeat_map)(void *,const MarvelSourceScalarId *,MarvelSourceScalarRepeatMap *);
    bool (*object_ctor)(void *,const MarvelSourceScalarId *);
    bool (*resolve_default_body)(void *,const MarvelSourceScalarId *,MarvelSourceInputDefaultStringBody *);
} MarvelSourceScalarIdCtorOps;

/* #11827/#11828 direct actual base bodies, not #11585/#11586 platform
 * derived constructors. Previous source writes retained on failure. */
bool marvel_source_scalar_id_base_ctor(const MarvelSourceScalarIdCtorOps *,const MarvelSourceScalarId *);
bool marvel_source_scalar_id_base_ctor_string(const MarvelSourceScalarIdCtorOps *,const MarvelSourceScalarId *,const MarvelSourceInputSetName *);
#endif
