#include "marvel_product_mission_float_owner.h"
#include <limits.h>
#include <math.h>
#include <string.h>
#define T(s) "ParisSerializer." s "ReadWriter"
static bool fail(MarvelProductMissionFloatOwner*r){if(r)r->failed=true;return false;}
static bool live(const MarvelProductMissionFloatOwner*r)
{
 const MarvelNativeMenuControl*n=r?r->control:NULL;
 return r&&r->prepared&&!r->failed&&r->constructed&&r->float_string&&r->init&&r->init->frontend&&
    n&&n->id&&n->live&&n->ordinal==91&&n->source&&n->typed&&
    n->typed==r->init->frontend->tree.typed&&n==r->init->frontend->tree.node+91&&
    marvel_cooked_string_equals(n->source->base.reader_name,T("FloatTextControl"))&&
    marvel_cooked_string_equals(n->source->base.name,"TimeLeft");
}
static bool owns(const MarvelProductMissionFloatOwner*r,MarvelMissionFloatVisit v)
{return live(r)&&r->ops->owns_actual_visit(r->ops->ctx,r,v);}
static const MarvelFrontendField*field(const MarvelProductMissionFloatOwner*r,const char*k)
{return marvel_cooked_frontend_field(r->control->typed,91,k);}
static bool empty(const MarvelProductMissionFloatOwner*r,const char*k)
{const MarvelFrontendField*f=field(r,k);return f&&f->kind==MARVEL_FRONTEND_STRING&&!f->value.text.size;}
/* Source #17382 Format setter recomputes string even if unchanged,
   #14766 empty source format loc/string yields "{0}". Exact scoped
   values 0 and 15 are independent original culture-invariant digits. */
static bool format(MarvelProductMissionFloatOwner*r)
{
 if(r->value==0){memcpy(r->raw,"0",2);return true;}
 if(r->value==15){memcpy(r->raw,"15",3);return true;}
 return false;
}
bool marvel_product_mission_float_prepare(MarvelProductMissionFloatOwner*r,MarvelProductMissionInitOwner*i,const MarvelProductMissionFloatOps*h)
{
 if(!r||r->prepared||!i||!h||!h->ctx||!h->owns_actual_visit||!h->measure_actual_display||!h->read_actual_font_info||!h->read_actual_position)return false;
 *r=(MarvelProductMissionFloatOwner){.ops=h,.init=i,.prepared=true};return true;
}
bool marvel_product_mission_float_construct(MarvelProductMissionFloatOwner*r,const MarvelNativeMenuControl*n)
{
 if(!r||!r->prepared||r->constructed||r->failed||!n||!r->init||!r->init->frontend||!r->init->frontend->binding||
    !r->init->frontend->binding->app||n->ordinal!=91||!n->id||!n->source||!n->typed||
    !marvel_cooked_string_equals(n->source->base.reader_name,T("FloatTextControl"))||
    !marvel_cooked_string_equals(n->source->base.name,"TimeLeft"))return fail(r);
 r->control=n;
 if(!r->ops->owns_actual_visit(r->ops->ctx,r,MARVEL_MISSION_FLOAT_CTOR))return fail(r);
 MarvelProductGlobalServices*g=r->init->frontend->binding->app->globals;
 if(!g||!marvel_product_global_services_identity_begin(g))return fail(r);
 bool ok=*g->serial<UINT64_MAX;if(ok)r->float_string=++*g->serial;
 if(!marvel_product_global_services_identity_end(g)||!ok)return fail(r);
 /* #17372 actual FloatString ctor stringValue="0", format="{0}",
    CLR floatValue=0; #14734 displayTextCached empty. */
 memcpy(r->raw,"0",2);r->constructed=true;return true;
}
bool marvel_product_mission_float_format_loc(MarvelProductMissionFloatOwner*r)
{
 if(!owns(r,MARVEL_MISSION_FLOAT_FORMAT_LOC)||r->format_loc_assigned||!empty(r,"FormatLocID")||!format(r))return fail(r);
 r->format_loc_assigned=true;return true;
}
bool marvel_product_mission_float_format_string(MarvelProductMissionFloatOwner*r)
{
 if(!owns(r,MARVEL_MISSION_FLOAT_FORMAT_STRING)||r->format_assigned||!r->format_loc_assigned||!empty(r,"FormatString")||!format(r))return fail(r);
 r->format_assigned=true;return true;
}
static bool set(MarvelProductMissionFloatOwner*r,float v)
{
 if(v!=15)return false;
 /* Original FloatString.set_Value #17378 only formats on changed or
    forcedStringValue; no reached StringValue setter in this scope. */
 if(r->value!=v){r->value=v;return format(r);}
 return true;
}
bool marvel_product_mission_float_read_value(MarvelProductMissionFloatOwner*r)
{
 if(!owns(r,MARVEL_MISSION_FLOAT_READ_VALUE)||r->read_value||!r->format_loc_assigned||!r->format_assigned)return fail(r);
 const MarvelFrontendField*f=field(r,"Value");
 if(!f||f->kind!=MARVEL_FRONTEND_F32||f->count!=1||!set(r,f->value.f[0]))return fail(r);
 r->read_value=true;return true;
}
bool marvel_product_mission_float_reset(MarvelProductMissionFloatOwner*r)
{
 if(!owns(r,MARVEL_MISSION_FLOAT_RESET)||r->reset||!r->format_loc_assigned||!r->format_assigned||!r->read_value||
    !empty(r,"FormatLocID")||!empty(r,"FormatString")||!format(r))return fail(r);
 r->reset=true;return true;
}
bool marvel_product_mission_float_write_reset_value(void*u,const MarvelNativeMenuControl*n,float v)
{
 MarvelProductMissionFloatOwner*r=u;
 return (owns(r,MARVEL_MISSION_FLOAT_RESET_VALUE)&&r->reset&&n==r->control&&n==r->init->time_left&&set(r,v))||fail(r);
}
static bool display(MarvelProductMissionFloatOwner*r,MarvelCookedBytes*out)
{
 if(!out||!r->reset||r->value!=15||strcmp(r->raw,"15"))return false;
 const MarvelFrontendField*f=field(r,"Case");
 if(!f||f->kind!=MARVEL_FRONTEND_I32||f->count!=1||f->value.i[0]<0||f->value.i[0]>2)return false;
 /* Digits unchanged under all three source Case modes. Actual cache
    first compares the raw string then stores and applies Case. */
 if(strcmp(r->display_cache,r->raw))memcpy(r->display_cache,r->raw,3);
 *out=(MarvelCookedBytes){(const uint8_t*)r->display_cache,2};return true;
}
bool marvel_product_mission_float_read_state(void*u,const MarvelNativeMenuControl*n,MarvelNativeFrontendTextState*out)
{
 MarvelProductMissionFloatOwner*r=u;MarvelCookedBytes text={0};
 if(!out||out->has_text||out->has_loc||!owns(r,MARVEL_MISSION_FLOAT_RENDER)||n!=r->control||!display(r,&text))return false;
 /* Existing native frontend text renderer accepts actual has_text
    before its FloatText no-owner guard; no mutation to other states. */
 out->has_text=true;out->raw_text=text;return true;
}
static bool int32float(float v){return isfinite(v)&&v>=-2147483648.0f&&v<2147483648.0f;}
bool marvel_product_mission_float_selection_zone(MarvelProductMissionFloatOwner*r,int32_t out[4])
{
 if(!out||!owns(r,MARVEL_MISSION_FLOAT_SELECTION_ZONE))return false;
 const MarvelNativeMenuControl*n=r->control;MarvelCookedBytes text={0};float size[2],p[3],q[3];
 if(!display(r,&text)||!r->ops->measure_actual_display(r->ops->ctx,n,text,size)||!r->ops->read_actual_font_info(r->ops->ctx,n)||
    !r->ops->read_actual_position(r->ops->ctx,n,p)||!r->ops->read_actual_position(r->ops->ctx,n,q)||
    !int32float(p[0])||!int32float(q[1]-size[1])||!int32float(size[0])||!int32float(size[1])||size[0]<0||size[1]<0)return false;
 const MarvelFrontendField*f=field(r,"TextAlignement");
 if(!f||f->kind!=MARVEL_FRONTEND_I32||f->count!=1||f->value.i[0]<0||f->value.i[0]>2)return false;
 int64_t x=(int32_t)p[0];
 if(f->value.i[0]==2)x-=(int32_t)(size[0]/2.f);else if(f->value.i[0]==1)x-=(int32_t)size[0];
 if(x<INT32_MIN||x>INT32_MAX)return false;
 out[0]=(int32_t)x;out[1]=(int32_t)(q[1]-size[1]);out[2]=(int32_t)size[0];out[3]=(int32_t)size[1];return true;
}
