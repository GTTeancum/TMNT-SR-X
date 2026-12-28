#include "marvel_source_scalar_id_constructors.h"

static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceScalarIdCtorOps *ops)
{
    const MarvelSourceInputIdBindingOps *b=ops?ops->binding:0;
    return b&&b->lookup&&b->lookup->actionset&&b->lookup->actionset->lifecycle?
        b->lookup->actionset->lifecycle->scalar:0;
}

/* Both #11827 and #11828 execute the actual new Dictionary and field store
 * before CollectionIDString -> CollectionID<String> -> Object .ctor.
 * Keep the exact repeat map for later #11833/#11834/#11837 owners. */
static bool constructor_prefix(const MarvelSourceScalarIdCtorOps *ops,const MarvelSourceInputScalarOps *s,
                               const MarvelSourceScalarId *id)
{
    MarvelSourceScalarRepeatMap *map=0;
    return s&&id&&ops->construct_repeat_map&&ops->construct_repeat_map(s->ctx,&map)&&map&&
        ops->write_repeat_map&&ops->write_repeat_map(s->ctx,id,map)&&
        ops->object_ctor&&ops->object_ctor(s->ctx,id);
}

/* #11827 -> #9156 -> #9677 -> #9679 Clear: actual virtual DefaultValue
 * (#9153 empty String literal), then actual virtual scalar set_ID. Unlike
 * direction ID ctor, scalar actual #11836 may bind Action and Set even
 * for the empty string; do not invent an unbound shortcut. */
bool marvel_source_scalar_id_base_ctor(const MarvelSourceScalarIdCtorOps *ops,const MarvelSourceScalarId *id)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    MarvelSourceInputDefaultStringBody body;
    const MarvelSourceInputSetName *empty=0;
    return constructor_prefix(ops,s,id)&&
        ops->resolve_default_body&&ops->resolve_default_body(s->ctx,id,&body)&&
        body==MARVEL_SOURCE_INPUT_DEFAULT_COLLECTION_STRING&&
        ops->binding->get_empty_id_string&&ops->binding->get_empty_id_string(s->ctx,&empty)&&empty&&
        marvel_source_scalar_id_virtual_set_id(ops->binding,id,empty);
}

/* #11828 -> #9157 -> #9678 actual incoming String passed unchanged to
 * exact inherited virtual setter owner, including genuine null repair. */
bool marvel_source_scalar_id_base_ctor_string(const MarvelSourceScalarIdCtorOps *ops,
                                              const MarvelSourceScalarId *id,const MarvelSourceInputSetName *name)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    return constructor_prefix(ops,s,id)&&marvel_source_scalar_id_virtual_set_id(ops->binding,id,name);
}
