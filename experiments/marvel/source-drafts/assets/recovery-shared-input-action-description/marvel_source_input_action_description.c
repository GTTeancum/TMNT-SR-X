#include "marvel_source_input_action_description.h"
static const MarvelSourceInputScalarOps *scalar(const MarvelSourceInputActionDescriptionOps *o)
{
    const MarvelSourceControllerActionSetOps *owner=o&&o->retained&&o->retained->ctor&&o->retained->ctor->base?o->retained->ctor->base->owner:0;
    return owner&&owner->lifecycle&&o->base&&o->base->base==o->retained->ctor->base&&
        o->row&&o->row->metadata&&o->row->metadata->mapping&&o->row->metadata->mapping->bindings&&
        o->row->metadata->mapping->bindings->owner==owner?owner->lifecycle->scalar:0;
}
static bool literal(const MarvelSourceInputActionDescriptionOps *o,MarvelSourceActionDescriptionLiteral l,const MarvelSourceInputSetName **v)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    return s&&o->get_literal&&o->get_literal(s->ctx,l,v)&&*v;
}
/* Exact String.Concat(previous, row.Description, " ") for every actual
 * row, using original InputData #11954 source, trailing space preserved. */
static bool append(const MarvelSourceInputActionDescriptionOps *o,const MarvelSourceDirectionInputData *row,const MarvelSourceInputSetName **text)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceInputSetName *part=0,*space=0,*result=0;
    if(!s||!marvel_source_input_data_description(o->row,row,&part)||
       !literal(o,MARVEL_SOURCE_ACTION_DESC_SPACE,&space)||!o->concat_three||
       !o->concat_three(s->ctx,*text,part,space,&result)||!result)return false;
    *text=result;return true;
}
static bool get_name(const MarvelSourceInputActionDescriptionOps *o,const MarvelSourceBaseInputAction *base,const MarvelSourceInputSetName **out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceInputSetName *v=0;
    bool empty;
    if(!s||!marvel_source_base_input_action_get_name(o->base,base,&v)||
       !o->string_is_null_or_empty||!o->string_is_null_or_empty(s->ctx,v,&empty))return false;
    if(empty)return literal(o,MARVEL_SOURCE_ACTION_DESC_NO_NAME,out);
    return marvel_source_base_input_action_get_name(o->base,base,out);
}
static bool base_ref(const MarvelSourceInputActionDescriptionOps *o,const MarvelSourceScalarAction *a,const MarvelSourceBaseInputAction **base)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    return s&&o->retained->ctor->qualify_scalar_base&&o->retained->ctor->qualify_scalar_base(s->ctx,a,base)&&*base;
}
/* #11762 actual GetInputs() through prior default-controller source owner,
 * actual List<T>.Enumerator disposed, then original name/type and format. */
bool marvel_source_input_action_description(const MarvelSourceInputActionDescriptionOps *o,const MarvelSourceScalarAction *a,const MarvelSourceInputSetName **out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceInputSetName *text=0,*format=0,*name=0,*result=0;
    const MarvelSourceDirectionInputs *list=0;
    const MarvelSourceBaseInputAction *base=0;
    MarvelSourceDirectionEnumerator *en=0;
    int32_t type;
    bool ok=false,more;
    if(!s||!a||!out||!o->defaults||o->defaults->bindings!=o->retained->ctor->bindings||
       !literal(o,MARVEL_SOURCE_ACTION_DESC_EMPTY,&text)||
       !marvel_source_action_get_inputs_default(o->defaults,a,&list)||!list||
       !o->scalar_list||!o->scalar_list->begin_inputs||
       !o->scalar_list->begin_inputs(o->scalar_list->ctx,list,&en)||!en)return false;
    for(;;){
        const MarvelSourceDirectionInputData *row=0;
        if(!o->scalar_list->move_next_input||!o->scalar_list->move_next_input(o->scalar_list->ctx,en,&more))break;
        if(!more){ok=true;break;}
        if(!o->scalar_list->get_current_input||!o->scalar_list->get_current_input(o->scalar_list->ctx,en,&row)||
           !append(o,row,&text))break;
    }
    if(!o->scalar_list->dispose_inputs||!o->scalar_list->dispose_inputs(o->scalar_list->ctx,en)||!ok)return false;
    if(!literal(o,MARVEL_SOURCE_ACTION_DESC_FORMAT,&format)||!base_ref(o,a,&base)||
       !get_name(o,base,&name)||!marvel_source_base_input_action_get_type(o->base,base,&type)||
       !o->format_scalar||!o->format_scalar(s->ctx,format,name,type,text,&result)||!result)return false;
    *out=result;return true;
}
/* #11802 specific HeldInputAction metadata description: original wrapper
 * enumeration, not default controller. Distinct typed Object[5] and N2
 * culture formatting from actual retained delay fields. */
bool marvel_source_held_action_description(const MarvelSourceInputActionDescriptionOps *o,const MarvelSourceScalarAction *a,const MarvelSourceInputSetName **out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceInputSetName *text=0,*format=0,*name=0,*n2=0,*value=0,*result=0;
    const MarvelSourceActionDefaultInputCollection *wrapper=0;
    const MarvelSourceBaseInputAction *base=0;
    MarvelSourceHeldDescriptionEnumerator *en=0;
    MarvelSourceHeldDescriptionArgs *args=0;
    int32_t type;float delay;
    bool ok=false,more;
    if(!s||!a||!out||!o->held||o->held->base!=o->retained->ctor||
       !literal(o,MARVEL_SOURCE_ACTION_DESC_EMPTY,&text)||
       !marvel_source_input_action_get_default_inputs(o->retained,a,&wrapper)||!wrapper||
       !o->begin_held||!o->begin_held(s->ctx,wrapper,&en)||!en)return false;
    for(;;){
        const MarvelSourceDirectionInputData *row=0;
        if(!o->move_held||!o->move_held(s->ctx,en,&more))break;
        if(!more){ok=true;break;}
        if(!o->current_held||!o->current_held(s->ctx,en,&row)||!append(o,row,&text))break;
    }
    if(!o->dispose_held||!o->dispose_held(s->ctx,en)||!ok)return false;
    if(!literal(o,MARVEL_SOURCE_HELD_DESC_FORMAT,&format)||!o->construct_args||
       !o->construct_args(s->ctx,5,&args)||!args||!base_ref(o,a,&base)||
       !get_name(o,base,&name)||!o->store_string_arg||!o->store_string_arg(s->ctx,args,0,name)||
       !marvel_source_base_input_action_get_type(o->base,base,&type)||!o->store_boxed_type_arg||
       !o->store_boxed_type_arg(s->ctx,args,1,type)||
       !marvel_source_held_get_initial_delay(o->held,a,&delay)||!literal(o,MARVEL_SOURCE_HELD_DESC_N2,&n2)||
       !o->single_to_string||!o->single_to_string(s->ctx,delay,n2,&value)||!value||
       !o->store_string_arg(s->ctx,args,2,value)||
       !marvel_source_held_get_repeat_delay(o->held,a,&delay)||!literal(o,MARVEL_SOURCE_HELD_DESC_N2,&n2)||
       !o->single_to_string(s->ctx,delay,n2,&value)||!value||
       !o->store_string_arg(s->ctx,args,3,value)||!o->store_string_arg(s->ctx,args,4,text)||
       !o->format_held||!o->format_held(s->ctx,format,args,&result)||!result)return false;
    *out=result;return true;
}
