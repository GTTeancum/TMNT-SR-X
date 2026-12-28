#include "marvel_source_direction_action_description.h"

static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceDirectionDescriptionOps *ops)
{
    const MarvelSourceDirectionInitOps *init=ops?ops->direction:0;
    const MarvelSourceDirectionActionSetBindingOps *b=init?init->binding:0;
    const MarvelSourceInputIdBindingOps *id=b?b->scalar_binding:0;
    const MarvelSourceControllerActionSetOps *owner=id&&id->lookup?id->lookup->actionset:0;
    const MarvelSourceInputScalarOps *s=owner&&owner->lifecycle?owner->lifecycle->scalar:0;
    return s&&b->direction&&b->direction->ctx==s->ctx?s:0;
}

/* Actual #11805 Actions field getter followed by original array item.
 * Source null element is a successful source read, null array fails. */
static bool read_axis_name(const MarvelSourceDirectionDescriptionOps *ops,const MarvelSourceInputScalarOps *s,
                           const MarvelSourceDirectionAction *action,int32_t index,const MarvelSourceInputSetName **out)
{
    const MarvelSourceDirectionInitOps *init=ops->direction;
    const MarvelSourceDirectionActionNameArray *array=0;
    return init->read_action_names&&init->read_action_names(s->ctx,action,&array)&&array&&
        init->get_action_name_at&&init->get_action_name_at(s->ctx,array,index,out);
}

/* #11815 actual format literal and Object[6], Name -> IsNullOrEmpty ->
 * actual second Name or NO_NAME, boxed actual ActionType; then source
 * indices Up0 Down1 Left2 Right3 each test current String, reread actual
 * Actions/item on nonempty branch or NOT_SET. Source second getter may
 * return genuine null; preserve original object argument. */
bool marvel_source_direction_action_description(const MarvelSourceDirectionDescriptionOps *ops,
                                                 const MarvelSourceDirectionAction *action,const MarvelSourceInputSetName **out)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputActionLookupOps *lookup;
    const MarvelSourceInputSetName *format=0,*name=0,*text=0;
    MarvelSourceDirectionDescriptionArgs *args=0;
    bool empty;
    int32_t type;
    if(!s||!action||!out||!ops->get_literal||
        !ops->get_literal(s->ctx,MARVEL_SOURCE_DIRECTION_DESCRIPTION_FORMAT,&format)||!format||
        !ops->construct_args||!ops->construct_args(s->ctx,6,&args)||!args)
        return false;
    lookup=ops->direction->binding->scalar_binding->lookup;
    if(!lookup->get_direction_name||!lookup->get_direction_name(s->ctx,action,&name)||
        !ops->string_is_null_or_empty||!ops->string_is_null_or_empty(s->ctx,name,&empty))return false;
    if(empty){
        if(!ops->get_literal(s->ctx,MARVEL_SOURCE_DIRECTION_DESCRIPTION_NO_NAME,&name)||!name)return false;
    }else if(!lookup->get_direction_name(s->ctx,action,&name))return false;
    if(!ops->store_string_arg||!ops->store_string_arg(s->ctx,args,0,name)||
        !ops->direction->binding->direction->get_action_type||
        !ops->direction->binding->direction->get_action_type(s->ctx,action,&type)||
        !ops->store_boxed_action_type_arg||!ops->store_boxed_action_type_arg(s->ctx,args,1,type))
        return false;
    for(int32_t i=0;i<4;++i){
        name=0;
        if(!read_axis_name(ops,s,action,i,&name)||
            !ops->string_is_null_or_empty(s->ctx,name,&empty))return false;
        if(empty){
            if(!ops->get_literal(s->ctx,MARVEL_SOURCE_DIRECTION_DESCRIPTION_NOT_SET,&name)||!name)return false;
        }else if(!read_axis_name(ops,s,action,i,&name))return false;
        if(!ops->store_string_arg(s->ctx,args,i+2,name))return false;
    }
    if(!ops->format||!ops->format(s->ctx,format,args,&text)||!text)return false;
    *out=text;return true;
}
