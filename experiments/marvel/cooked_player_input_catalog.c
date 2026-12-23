#include "cooked_player_input_catalog.h"
#include <math.h>
#include <string.h>

#define TAG(s) "ParisSerializer." s "ReadWriter"

static bool same(MarvelCookedBytes a,MarvelCookedBytes b)
{
    return a.size==b.size && !memcmp(a.data,b.data,a.size);
}
static bool tag(MarvelCookedReader *r,const char *expected)
{
    MarvelCookedBytes name;
    return marvel_cooked_string(r,&name)&&marvel_cooked_string_equals(name,expected);
}
static bool count(MarvelCookedReader *r,size_t max,size_t *n)
{
    int32_t value;
    if (!marvel_cooked_i32(r,&value)||value<0||(size_t)value>max) return false;
    *n=(size_t)value;
    return true;
}
static bool header(MarvelCookedReader *r,int32_t *type,bool *flag,MarvelCookedBytes *name)
{
    return marvel_cooked_i32(r,type)&&(*type==0||*type==1)&&
        marvel_cooked_flag(r,flag)&&marvel_cooked_string(r,name)&&name->size;
}
static bool data(MarvelCookedReader *r,MarvelCookedPlayerInputData *out)
{
    if (!tag(r,TAG("InputData"))) return false;
    MarvelCookedReader body={0};
    if (!marvel_cooked_read_bytes(r,34,&body.bytes)) return false;
    body.at=4;
    float threshold;
    if (!marvel_cooked_f32(&body,&threshold)||!isfinite(threshold)||
        threshold<0.f||threshold>1.f) return false;
    *out=(MarvelCookedPlayerInputData){.body=body.bytes,.deadzone=threshold};
    return true;
}
static bool action_index(const MarvelCookedPlayerInputCatalog *c,MarvelCookedBytes name,size_t *out)
{
    for (size_t i=0;i<c->action_count;++i) {
        if (!same(c->actions[i].name,name)) continue;
        *out=i;
        return true;
    }
    return false;
}
static bool parse(MarvelCookedReader *r,MarvelCookedPlayerInputCatalog *c)
{
    size_t actions,directions;
    if (!tag(r,TAG("InputActionSet"))||!count(r,c->action_capacity,&actions)) return false;
    for (size_t i=0;i<actions;++i) {
        MarvelCookedPlayerInputAction a={0};
        size_t duplicate;
        if (!tag(r,TAG("InputAction"))||!header(r,&a.type_value,&a.flag_value,&a.name)||
            action_index(c,a.name,&duplicate)||
            !count(r,c->input_capacity-c->input_count,&a.input_count)) return false;
        a.first_input=c->input_count;
        for (size_t k=0;k<a.input_count;++k)
            if (!data(r,c->inputs+c->input_count++)) return false;
        c->actions[c->action_count++]=a;
    }
    if (!count(r,c->direction_capacity,&directions)) return false;
    for (size_t i=0;i<directions;++i) {
        MarvelCookedPlayerInputDirection d={0};
        size_t n,unused;
        if (!tag(r,TAG("InputDirectionAction"))||
            !header(r,&d.type_value,&d.flag_value,&d.name)||
            action_index(c,d.name,&unused)||!count(r,4,&n)||n!=4) return false;
        for (size_t j=0;j<c->direction_count;++j)
            if (same(c->directions[j].name,d.name)) return false;
        for (size_t k=0;k<n;++k) {
            MarvelCookedBytes name;
            if (!marvel_cooked_string(r,&name)||!action_index(c,name,&d.action[k])) return false;
        }
        c->directions[c->direction_count++]=d;
    }
    MarvelCookedBytes set_name;
    return marvel_cooked_string(r,&set_name)&&marvel_cooked_string_equals(set_name,"Player")&&
        r->at==r->bytes.size;
}

bool marvel_cooked_player_input_catalog_read(MarvelCookedBytes payload,
    MarvelCookedPlayerInputCatalog *c,size_t *failed_offset)
{
    if (!c) return false;
    c->accepted_payload=(MarvelCookedBytes){0};
    c->action_count=c->input_count=c->direction_count=0;
    if (!payload.data||!payload.size||!c->actions||!c->inputs||!c->directions) return false;
    MarvelCookedReader r={.bytes=payload};
    if (!parse(&r,c)) {
        if (failed_offset) *failed_offset=r.at;
        c->action_count=c->input_count=c->direction_count=0;
        return false;
    }
    c->accepted_payload=payload;
    return true;
}
