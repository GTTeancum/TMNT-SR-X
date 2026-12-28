#include "marvel_source_actionset_combo_lookup.h"
static const MarvelSourceInputScalarOps *scalar(const MarvelSourceActionSetComboLookupOps *o)
{
    if(!o||!o->lookup||!o->mapping||!o->source||!o->mapping->bindings||
       o->source->bindings!=o->mapping->bindings||!o->mapping->edges||
       o->mapping->bindings->owner!=o->lookup->actionset||
       o->mapping->edges->owner!=o->lookup->actionset||!o->lookup->actionset||
       !o->lookup->actionset->lifecycle)return 0;
    return o->lookup->actionset->lifecycle->scalar;
}
/* Actual group check precedes Source getter and original type support. */
static bool eligible(const MarvelSourceActionSetComboLookupOps *o,const MarvelSourceDirectionInputData *p,int32_t group,int32_t type,bool *out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceInputActionEdgeOps *e=o->mapping->edges;
    int32_t g,src;
    if(!s||!p||!e->get_combo_group||!e->get_combo_group(s->ctx,p,&g))return false;
    if(g!=group){*out=false;return true;}
    return e->get_input_source&&e->get_input_source(s->ctx,p,&src)&&
        marvel_source_input_source_supported(o->source,src,type,out);
}
static bool begin(const MarvelSourceActionSetComboLookupOps *o,const MarvelSourceDirectionInputs *list,MarvelSourceDirectionEnumerator **en)
{
    const MarvelSourceInputDirectionOps *l=o->mapping->edges->input_collections;
    return l&&list&&l->begin_inputs&&l->begin_inputs(l->ctx,list,en)&&*en;
}
static bool next(const MarvelSourceActionSetComboLookupOps *o,MarvelSourceDirectionEnumerator *en,bool *more,const MarvelSourceDirectionInputData **p)
{
    const MarvelSourceInputDirectionOps *l=o->mapping->edges->input_collections;
    return l->move_next_input&&l->move_next_input(l->ctx,en,more)&&
        (!*more||(l->get_current_input&&l->get_current_input(l->ctx,en,p)));
}
static bool end(const MarvelSourceActionSetComboLookupOps *o,MarvelSourceDirectionEnumerator *en)
{
    const MarvelSourceInputDirectionOps *l=o->mapping->edges->input_collections;
    return l->dispose_inputs&&l->dispose_inputs(l->ctx,en);
}
/* #11898 group -1 path: first caller combo item, only after eligible row,
 * exact Matches receiver order caller row -> bound row. */
static bool ungrouped(const MarvelSourceActionSetComboLookupOps *o,const MarvelSourceDirectionInputs *inputs,const MarvelSourceDirectionInputs *combo,int32_t type,bool *out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    MarvelSourceDirectionEnumerator *en=0;
    bool ok=false,found=false,more;
    if(!begin(o,inputs,&en))return false;
    for(;;){
        const MarvelSourceDirectionInputData *p=0,*q=0;bool good;
        if(!next(o,en,&more,&p))break;
        if(!more){ok=true;break;}
        if(!eligible(o,p,-1,type,&good))break;
        if(!good)continue;
        if(!o->get_item||!o->get_item(s->ctx,combo,0,&q)||!q||
           !marvel_source_input_data_matches(o->mapping,q,p,&found))break;
        if(found){ok=true;break;}
    }
    if(!end(o,en)||!ok)return false;
    *out=found;return true;
}
/* One original nested containment scan. A forward query scans eligible
 * bound rows with bound.Matches(caller). Reverse scans caller rows with
 * caller.Matches(bound), with eligibility tested by outer iteration only. */
static bool contains(const MarvelSourceActionSetComboLookupOps *o,const MarvelSourceDirectionInputs *list,const MarvelSourceDirectionInputData *wanted,int32_t group,int32_t type,bool forward,bool *out)
{
    MarvelSourceDirectionEnumerator *en=0;
    bool ok=false,found=false,more;
    if(!begin(o,list,&en))return false;
    for(;;){
        const MarvelSourceDirectionInputData *p=0;bool good;
        if(!next(o,en,&more,&p))break;
        if(!more){ok=true;break;}
        if(forward){
            if(!eligible(o,p,group,type,&good))break;
            if(!good)continue;
        }
        if(!p||!marvel_source_input_data_matches(o->mapping,p,wanted,&found))break;
        if(found){ok=true;break;}
    }
    if(!end(o,en)||!ok)return false;
    *out=found;return true;
}
static bool coverage(const MarvelSourceActionSetComboLookupOps *o,const MarvelSourceDirectionInputs *outer,const MarvelSourceDirectionInputs *inner,int32_t group,int32_t type,bool forward,bool *out)
{
    MarvelSourceDirectionEnumerator *en=0;
    bool ok=false,all=true,more;
    if(!begin(o,outer,&en))return false;
    for(;;){
        const MarvelSourceDirectionInputData *p=0;bool good;
        if(!next(o,en,&more,&p))break;
        if(!more){ok=true;break;}
        if(!forward){
            if(!eligible(o,p,group,type,&good))break;
            if(!good)continue;
        }
        if(!contains(o,inner,p,group,type,forward,&good))break;
        if(!good){all=false;ok=true;break;}
    }
    if(!end(o,en)||!ok)return false;
    *out=all;return true;
}
/* #11898 outer actual scalar actions, discard Name getter result, capture
 * GetInputs(type). Try -1 first, then group 0..3 in original order. Grouped
 * match is two directional coverage passes, not count or multiset equality. */
bool marvel_source_input_set_find_action_by_combo(const MarvelSourceActionSetComboLookupOps *o,const MarvelSourceInputActionSet *set,int32_t type,const MarvelSourceDirectionInputs *combo,const MarvelSourceScalarAction **out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceInputActionCollection *actions=0;
    MarvelSourceInputActionEnumerator *en=0;
    const MarvelSourceScalarAction *result=0;
    int32_t n;
    bool ok=false,more;
    if(!s||!set||!combo||!out||!o->mapping->bindings->list_count||
       !o->mapping->bindings->list_count(s->ctx,combo,&n))return false;
    if(!n){*out=0;return true;}
    const MarvelSourceControllerActionSetOps *l=o->lookup->actionset;
    if(!l->get_actions||!l->get_actions(s->ctx,set,&actions)||!actions||
       !l->begin_actions||!l->begin_actions(s->ctx,actions,&en)||!en)return false;
    for(;;){
        const MarvelSourceScalarAction *a=0;
        const MarvelSourceDirectionInputs *inputs=0;
        const MarvelSourceInputSetName *unused=0;
        bool found;
        if(!l->move_next_action||!l->move_next_action(s->ctx,en,&more))break;
        if(!more){ok=true;break;}
        if(!l->current_action||!l->current_action(s->ctx,en,&a)||!a||
           !o->lookup->get_scalar_name||!o->lookup->get_scalar_name(s->ctx,a,&unused)||
           !o->mapping->edges->get_inputs||!o->mapping->edges->get_inputs(s->ctx,a,type,&inputs))break;
        if(!inputs)continue;
        if(!ungrouped(o,inputs,combo,type,&found))break;
        if(found){result=a;ok=true;break;}
        for(int32_t group=0;group<4;++group){
            if(!coverage(o,combo,inputs,group,type,true,&found))goto done;
            if(!found)continue;
            if(!coverage(o,inputs,combo,group,type,false,&found))goto done;
            if(found){result=a;ok=true;goto done;}
        }
    }
done:
    if(!l->dispose_actions||!l->dispose_actions(s->ctx,en)||!ok)return false;
    *out=result;return true;
}
