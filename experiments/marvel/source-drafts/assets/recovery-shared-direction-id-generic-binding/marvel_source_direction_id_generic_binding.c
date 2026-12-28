#include "marvel_source_direction_id_generic_binding.h"
static bool valid(const MarvelSourceDirectionIdGenericBindingOps *o)
{
    return o&&o->ctor&&o->ctor->base&&o->ctor->base->lookup&&o->enumerator&&
        o->enumerator->lookup==o->ctor->base->lookup;
}
static bool lookup(const void *ctx,const MarvelSourceInputActionManager *m,const MarvelSourceInputSetName *name,const MarvelSourceDirectionAction **out)
{
    const MarvelSourceDirectionIdGenericBindingOps *o=ctx;
    return valid(o)&&marvel_source_input_manager_get_direction_name_generic(o->enumerator,m,name,out);
}
bool marvel_source_direction_id_base_ctor_string_generic(const MarvelSourceDirectionIdGenericBindingOps *o,const MarvelSourceDirectionId *id,const MarvelSourceInputSetName *name)
{return valid(o)&&marvel_source_direction_id_base_ctor_string_with_lookup(o->ctor->base,id,name,o,lookup);}
bool marvel_source_direction_id_ctor_string_generic(const MarvelSourceDirectionIdGenericBindingOps *o,const MarvelSourceDirectionId *id,const MarvelSourceInputSetName *name)
{return valid(o)&&marvel_source_direction_id_ctor_string_with_lookup(o->ctor,id,name,o,lookup);}
