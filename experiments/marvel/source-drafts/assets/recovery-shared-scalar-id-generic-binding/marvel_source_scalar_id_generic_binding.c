#include "marvel_source_scalar_id_generic_binding.h"
static bool valid(const MarvelSourceScalarIdGenericBindingOps *o)
{return o&&o->binding&&o->binding->lookup&&o->enumerator&&o->enumerator->lookup==o->binding->lookup;}
static bool action(const void *ctx,const MarvelSourceInputActionManager *m,const MarvelSourceScalarId *id,const MarvelSourceScalarAction **out)
{
    const MarvelSourceScalarIdGenericBindingOps *o=ctx;
    return valid(o)&&marvel_source_input_manager_get_action_id_generic(o->enumerator,m,id,out);
}
static bool set(const void *ctx,const MarvelSourceInputActionManager *m,const MarvelSourceScalarAction *a,const MarvelSourceInputActionSet **out)
{
    const MarvelSourceScalarIdGenericBindingOps *o=ctx;
    return valid(o)&&marvel_source_input_manager_get_set_action_generic(o->enumerator,m,a,out);
}
bool marvel_source_scalar_id_base_set_id_generic(const MarvelSourceScalarIdGenericBindingOps *o,const MarvelSourceScalarId *id,const MarvelSourceInputSetName *name)
{
    const MarvelSourceScalarIdManagerQueries q={o,action,set};
    return valid(o)&&marvel_source_scalar_id_base_set_id_with_queries(o->binding,id,name,&q);
}
bool marvel_source_scalar_id_virtual_set_id_generic(const MarvelSourceScalarIdGenericBindingOps *o,const MarvelSourceScalarId *id,const MarvelSourceInputSetName *name)
{
    const MarvelSourceScalarIdManagerQueries q={o,action,set};
    return valid(o)&&marvel_source_scalar_id_virtual_set_id_with_queries(o->binding,id,name,&q);
}
