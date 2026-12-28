#include "marvel_source_input_action_id_constructors.h"

static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceInputActionIdCtorOps *ops)
{
    const MarvelSourceInputIdBindingOps *b=ops&&ops->base?ops->base->binding:0;
    return b&&b->lookup&&b->lookup->actionset&&b->lookup->actionset->lifecycle?
        b->lookup->actionset->lifecycle->scalar:0;
}

/* Original shared prefix: actual op_Explicit(Conv.I8 literal 0), then
 * value-type field _steamActionSetHandle store BEFORE base constructor.
 * Exact source conversion owner required; no numeric representation guess. */
static bool handle_prefix(const MarvelSourceInputActionIdCtorOps *ops,const MarvelSourceInputScalarOps *s,
                          const MarvelSourceScalarId *id)
{
    const MarvelSourceInputActionSetHandleValue *handle=0;
    return s&&id&&ops->convert_action_set_handle&&ops->convert_action_set_handle(s->ctx,UINT64_C(0),&handle)&&handle&&
        ops->write_action_set_handle&&ops->write_action_set_handle(s->ctx,id,handle);
}

/* #11585 noarg original only prefix then #11827, no UpdateSteamInputHandle
 * call. Actual shared scalar base initializes retained repeat map and ID. */
bool marvel_source_input_action_id_ctor(const MarvelSourceInputActionIdCtorOps *ops,const MarvelSourceScalarId *id)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    return handle_prefix(ops,s,id)&&marvel_source_scalar_id_base_ctor(ops->base,id);
}

/* #11586 named original prefix then exact #11828 on supplied String,
 * then actual #11587 tail, qualified external provider mandatory. No
 * skipped tail or fake handle if unavailable; prior source writes retained. */
bool marvel_source_input_action_id_ctor_string(const MarvelSourceInputActionIdCtorOps *ops,
                                                const MarvelSourceScalarId *id,const MarvelSourceInputSetName *name)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    return handle_prefix(ops,s,id)&&marvel_source_scalar_id_base_ctor_string(ops->base,id,name)&&
        ops->update_steam_input_handle&&ops->update_steam_input_handle(s->ctx,id);
}
