#include "marvel_source_controller_prompt_buttons.h"

static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceControllerPromptButtonsOps *ops)
{
    const MarvelSourceActionInputBindingsOps *b;
    if(!ops||!ops->inputs||!(b=ops->inputs->bindings)||!b->owner||!b->owner->lifecycle||
        !ops->mapping||ops->mapping->bindings!=b||!ops->mapping->edges||
        ops->mapping->edges->owner!=b->owner)return 0;
    return b->owner->lifecycle->scalar;
}

/* Original output order: write ButtonType0 before List.Clear. */
static bool reset_output(const MarvelSourceControllerPromptButtonsOps *ops,
                         const MarvelSourceInputScalarOps *s,int32_t *style,MarvelSourcePromptButtonList *buttons)
{
    *style=0;
    return buttons&&ops->clear_buttons&&ops->clear_buttons(s->ctx,buttons);
}
static bool eligible(const MarvelSourceControllerPromptButtonsOps *ops,const MarvelSourceInputScalarOps *s,
                     const MarvelSourceDirectionInputData *row,int32_t type,bool *out)
{
    const MarvelSourceInputActionEdgeOps *e=ops->mapping->edges;
    int32_t first,second,source;
    if(marvel_source_input_type_is_controller(type)){first=1;second=0;}
    else if(type==6){first=2;second=3;}
    else {*out=false;return true;}
    /* Exact source repeated getter only when first comparison fails. */
    if(!row||!e->get_input_source||!e->get_input_source(s->ctx,row,&source))return false;
    if(source==first){*out=true;return true;}
    if(!e->get_input_source(s->ctx,row,&source))return false;
    *out=source==second;return true;
}
static bool get_style(const MarvelSourceControllerPromptButtonsOps *ops,const MarvelSourceInputScalarOps *s,
                      int32_t type,int32_t *style)
{
    const MarvelSourceActionInputBindingsOps *b=ops->inputs->bindings;
    const MarvelSourceInputManager *manager=0;
    int32_t value;
    if(!b->owner->get_manager_singleton||!b->owner->get_manager_singleton(s->ctx,&manager)||!manager||
        !b->get_button_type||!b->get_button_type(s->ctx,manager,type,&value))return false;
    *style=value;return true;
}
static bool add_original(const MarvelSourceControllerPromptButtonsOps *ops,const MarvelSourceInputScalarOps *s,
                         const MarvelSourceDirectionInputData *row,int32_t type,MarvelSourcePromptButtonList *buttons)
{
    int32_t id;
    return marvel_source_input_data_get_preswapped_id(ops->mapping,row,type,&id)&&
        ops->add_button&&ops->add_button(s->ctx,buttons,id);
}

/* #19884 first source-eligible current row then actual type assignment;
 * standalone adds source preswapped ID, grouped starts DISTINCT enumeration
 * of same actual iterable and compares each current group to fresh selected
 * group getter, preserving every matching row/order without refiltering. */
bool marvel_source_controller_default_buttons_for_inputs(const MarvelSourceControllerPromptButtonsOps *ops,
                                                         int32_t type,const MarvelSourceInputEnumerable *inputs,
                                                         int32_t *style,MarvelSourcePromptButtonList *buttons,bool *result)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputActionEdgeOps *edge;
    const MarvelSourceDirectionInputData *selected=0;
    MarvelSourceInputEnumerableEnumerator *en=0;
    bool completed=false;
    int32_t group;
    if(!s||!style||!result||!reset_output(ops,s,style,buttons)||!inputs||
        !ops->begin||!ops->dispose||!ops->begin(s->ctx,inputs,&en)||!en)return false;
    edge=ops->mapping->edges;
    for(;;){
        bool next,accept;
        const MarvelSourceDirectionInputData *row=0;
        if(!ops->move_next||!ops->move_next(s->ctx,en,&next))break;
        if(!next){completed=true;break;}
        if(!ops->get_current||!ops->get_current(s->ctx,en,&row)||!eligible(ops,s,row,type,&accept))break;
        if(!accept)continue;
        if(!get_style(ops,s,type,style))break;
        selected=row;completed=true;break;
    }
    if(!ops->dispose(s->ctx,en)||!completed)return false;
    if(!selected){*result=false;return true;}
    if(!edge->get_combo_group||!edge->get_combo_group(s->ctx,selected,&group))return false;
    if(group==-1) {
        if(!add_original(ops,s,selected,type,buttons))return false;
        *result=true;return true;
    }
    en=0;completed=false;
    if(!ops->begin(s->ctx,inputs,&en)||!en)return false;
    for(;;){
        bool next;
        int32_t row_group,selected_group;
        const MarvelSourceDirectionInputData *row=0;
        if(!ops->move_next||!ops->move_next(s->ctx,en,&next))break;
        if(!next){completed=true;break;}
        if(!ops->get_current||!ops->get_current(s->ctx,en,&row)||!row||
            !edge->get_combo_group(s->ctx,row,&row_group)||
            !edge->get_combo_group(s->ctx,selected,&selected_group))break;
        if(row_group==selected_group&&!add_original(ops,s,row,type,buttons))break;
    }
    if(!ops->dispose(s->ctx,en)||!completed)return false;
    *result=true;return true;
}

/* #19885 both branches clear output first; non13 uses actual action-manager
 * singleton and #11868, then second controller type getter and #19884
 * (including its own second reset). Type13 delegates distinct #11588,
 * never invents a non-platform fallback or performs a device query here. */
bool marvel_source_controller_default_buttons_for_action(const MarvelSourceControllerPromptButtonsOps *ops,
                                                         const MarvelSourceScalarController *controller,const MarvelSourceScalarId *id,
                                                         int32_t *style,MarvelSourcePromptButtonList *buttons,bool *result)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceControllerActionSetOps *owner;
    const MarvelSourceInputActionManager *manager=0;
    const MarvelSourceInputEnumerable *inputs=0;
    int32_t type;
    bool found;
    if(!s||!style||!result||!reset_output(ops,s,style,buttons))return false;
    if(!controller||!id){*result=false;return true;}
    owner=ops->inputs->bindings->owner;
    if(!s->get_controller_type||!s->get_controller_type(s->ctx,controller,&type))return false;
    if(type==13){
        uint64_t handle;
        if(!s->get_controller_type(s->ctx,controller,&type)||
            !owner->get_input_handle||!owner->get_input_handle(s->ctx,controller,&handle)||
            !ops->get_platform_binding_buttons||
            !ops->get_platform_binding_buttons(s->ctx,id,type,handle,style,buttons,&found))return false;
        *result=found;return true;
    }
    if(!ops->id_binding||!ops->id_binding->lookup||ops->id_binding->lookup->actionset!=owner||
        !ops->id_binding->get_action_manager_singleton||
        !ops->id_binding->get_action_manager_singleton(s->ctx,&manager)||!manager||
        !marvel_source_input_manager_get_inputs_for_id(ops->inputs,manager,controller,id,&inputs,&found))return false;
    if(!found){*result=false;return true;}
    if(!s->get_controller_type(s->ctx,controller,&type))return false;
    return marvel_source_controller_default_buttons_for_inputs(ops,type,inputs,style,buttons,result);
}
