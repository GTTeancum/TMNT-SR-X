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
/* Original BaseInputActionReadWriter.Read (MethodDef #2317):
 * ActionType i32, AlternateActionName string, Name string. The empty
 * alternate name happens to be a zero byte in the retail Player set, but
 * it is NOT a Boolean and valid nonempty names must be retained. */
static bool header(MarvelCookedReader *r,int32_t *type,MarvelCookedBytes *alternate,MarvelCookedBytes *name)
{
    return marvel_cooked_i32(r,type)&&
        marvel_cooked_string(r,alternate)&&marvel_cooked_string(r,name)&&name->size;
}
static bool data(MarvelCookedReader *r,MarvelCookedPlayerInputData *out)
{
    if (!tag(r,TAG("InputData"))) return false;
    MarvelCookedReader body={0};
    if (!marvel_cooked_read_bytes(r,34,&body.bytes)) return false;
    MarvelCookedPlayerInputData d={.body=body.bytes};
    if (!marvel_cooked_i32(&body,&d.combo_group_index)||
        !marvel_cooked_f32(&body,&d.deadzone)||!isfinite(d.deadzone)||
        !marvel_cooked_i32(&body,&d.default_axis_left_joycon)||
        !marvel_cooked_i32(&body,&d.default_axis_right_joycon)||
        !marvel_cooked_i32(&body,&d.default_button_left_joycon)||
        !marvel_cooked_i32(&body,&d.default_button_right_joycon)||
        !marvel_cooked_i32(&body,&d.input_id)||
        !marvel_cooked_flag(&body,&d.smooth)||
        !marvel_cooked_i32(&body,&d.input_source)||
        !marvel_cooked_flag(&body,&d.swap_a_and_b)||body.at!=body.bytes.size)
        return false;
    *out=d;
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
        if (!tag(r,TAG("InputAction"))||!header(r,&a.type_value,&a.alternate_action_name,&a.name)||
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
            !header(r,&d.type_value,&d.alternate_action_name,&d.name)||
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
