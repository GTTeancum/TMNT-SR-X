#include "marvel_original_list_pop.h"
static bool own(const MOOriginalListPopOps*o,const MOOriginalListPopCall*c,unsigned m)
{return o&&c&&c->source_visit&&c->method_spec&&c->element_type&&o->owns_closed_body&&o->owns_closed_body(o->ctx,c,m);}
static bool typed(MOOriginalGenericValue v,uint64_t t)
{return v.type_identity==t&&(v.null_reference?!v.carrier:v.carrier!=0);}
bool mo_original_helpers_pop_at(const MOOriginalListPopOps*o,const MOOriginalListPopCall*c,int32_t index,MOOriginalGenericValue*out)
{
 if(!out||!own(o,c,12250)||!c->list)return false;
 MOOriginalGenericValue item={0};
 if(!o->get_item||!o->get_item(o->ctx,c,0x0a00075fu,index,&item)||!typed(item,c->element_type))return false;
 if(!o->remove_at||!o->remove_at(o->ctx,c,0x0a000761u,index))return false;
 *out=item;return true;
}
static bool pop_child(const MOOriginalListPopOps*o,const MOOriginalListPopCall*c,unsigned il,int32_t index,MOOriginalGenericValue*out)
{
 MOOriginalListPopCall child={0};
 if(!o->claim_pop_at||!o->claim_pop_at(o->ctx,c,il,0x2b0003afu,index,&child)||child.list!=c->list||
  !child.source_visit||child.method_spec!=0x2b0003afu||child.element_type!=c->element_type)return false;
 return mo_original_helpers_pop_at(o,&child,index,out);
}
bool mo_original_helpers_pop_front(const MOOriginalListPopOps*o,const MOOriginalListPopCall*c,MOOriginalGenericValue*out)
{return out&&own(o,c,12251)&&pop_child(o,c,0x0002,0,out);}
bool mo_original_helpers_pop_back(const MOOriginalListPopOps*o,const MOOriginalListPopCall*c,MOOriginalGenericValue*out)
{
 if(!out||!own(o,c,12252)||!c->list)return false;
 int32_t n;if(!o->get_count||!o->get_count(o->ctx,c,0x0a00075eu,&n)||n<0)return false;
 return pop_child(o,c,0x0009,n-1,out);
}
