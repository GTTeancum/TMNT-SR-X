#include "marvel_original_list_resize.h"
static bool count(const MOOriginalListResizeOps*o,const MOOriginalListResizeCall*c,int32_t*out)
{return o->get_count&&o->get_count(o->ctx,c,0x0a00075eu,out)&&*out>=0;}
bool mo_original_helpers_resize(const MOOriginalListResizeOps*o,const MOOriginalListResizeCall*c)
{
 if(!o||!c||!c->source_visit||!c->method_spec||!c->element_type||c->fill.type_identity!=c->element_type||
  (c->fill.null_reference?c->fill.carrier!=0:c->fill.carrier==0)||!o->owns_closed_body||!o->owns_closed_body(o->ctx,c,12248))return false;
 int32_t target=c->requested_count<0?0:c->requested_count,n;
 if(!c->list)return false;
 for(;;){
  if(!count(o,c,&n))return false;
  if(n<=target)break;
  if(!count(o,c,&n)||!o->remove_at||!o->remove_at(o->ctx,c,0x0a000761u,n-1))return false;
 }
 for(;;){
  if(!count(o,c,&n))return false;
  if(n>=target)break;
  if(!o->add||!o->add(o->ctx,c,0x0a000762u,c->fill))return false;
 }
 return true;
}
