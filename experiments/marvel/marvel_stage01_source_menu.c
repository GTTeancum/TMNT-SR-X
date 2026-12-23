#include "marvel_stage01_source_menu.h"
#include <math.h>
#include <string.h>
#define TAG(x) "ParisSerializer." x "ReadWriter"
static bool same(MarvelCookedBytes a,MarvelCookedBytes b)
{return a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static bool tag(MarvelCookedReader *r,const char *s)
{MarvelCookedBytes x;return marvel_cooked_string(r,&x)&&marvel_cooked_string_equals(x,s);}
static bool count(MarvelCookedReader *r,size_t cap,size_t *n)
{int32_t x;if(!marvel_cooked_i32(r,&x)||x<0||(size_t)x>cap)return false;*n=(size_t)x;return true;}
static bool header(MarvelCookedReader *r,int32_t *t,MarvelCookedBytes *a,MarvelCookedBytes *n)
{return marvel_cooked_i32(r,t)&&marvel_cooked_string(r,a)&&marvel_cooked_string(r,n)&&n->size;}
static bool data(MarvelCookedReader *r,MarvelCookedPlayerInputData *out)
{
    MarvelCookedReader b={0};
    if(!tag(r,TAG("InputData"))||!marvel_cooked_read_bytes(r,34,&b.bytes))return false;
    MarvelCookedPlayerInputData x={.body=b.bytes};
    if(!marvel_cooked_i32(&b,&x.combo_group_index)||!marvel_cooked_f32(&b,&x.deadzone)||!isfinite(x.deadzone)||
        !marvel_cooked_i32(&b,&x.default_axis_left_joycon)||!marvel_cooked_i32(&b,&x.default_axis_right_joycon)||
        !marvel_cooked_i32(&b,&x.default_button_left_joycon)||!marvel_cooked_i32(&b,&x.default_button_right_joycon)||
        !marvel_cooked_i32(&b,&x.input_id)||!marvel_cooked_flag(&b,&x.smooth)||!marvel_cooked_i32(&b,&x.input_source)||
        !marvel_cooked_flag(&b,&x.swap_a_and_b)||b.at!=b.bytes.size)return false;
    *out=x;return true;
}
static bool index_of(const MarvelSourceMenuCatalog *c,MarvelCookedBytes s,size_t *idx)
{
    for(size_t i=0;i<c->action_count;++i)if(same(c->actions[i].base.name,s)){*idx=i;return true;}
    return false;
}
static bool parse(MarvelCookedReader *r,MarvelSourceMenuCatalog *c)
{
    size_t n,nd;
    if(!tag(r,TAG("InputActionSet"))||!count(r,MARVEL_SOURCE_MENU_ACTIONS,&n))return false;
    for(size_t i=0;i<n;++i){
        MarvelSourceMenuAction a={0};MarvelCookedBytes t;size_t other;
        if(!marvel_cooked_string(r,&t))return false;
        if(marvel_cooked_string_equals(t,TAG("HeldInputAction")))a.held=true;
        else if(!marvel_cooked_string_equals(t,TAG("InputAction")))return false;
        if(!header(r,&a.base.type_value,&a.base.alternate_action_name,&a.base.name)||index_of(c,a.base.name,&other)||
            !count(r,MARVEL_SOURCE_MENU_INPUTS-c->input_count,&a.base.input_count))return false;
        a.base.first_input=c->input_count;
        for(size_t k=0;k<a.base.input_count;++k)if(!data(r,c->inputs+c->input_count++))return false;
        if(a.held&&(!marvel_cooked_f32(r,&a.initial_delay)||!marvel_cooked_f32(r,&a.repeat_delay)||
            !isfinite(a.initial_delay)||!isfinite(a.repeat_delay)))return false;
        c->actions[c->action_count++]=a;
    }
    if(!count(r,MARVEL_SOURCE_MENU_DIRECTIONS,&nd))return false;
    for(size_t i=0;i<nd;++i){
        MarvelCookedPlayerInputDirection d={0};size_t nn,other;
        if(!tag(r,TAG("InputDirectionAction"))||!header(r,&d.type_value,&d.alternate_action_name,&d.name)||
            index_of(c,d.name,&other)||!count(r,4,&nn)||nn!=4)return false;
        for(size_t j=0;j<c->direction_count;++j)if(same(c->directions[j].name,d.name))return false;
        for(size_t k=0;k<4;++k){MarvelCookedBytes name;if(!marvel_cooked_string(r,&name)||!index_of(c,name,d.action+k))return false;}
        c->directions[c->direction_count++]=d;
    }
    return tag(r,"Menu")&&r->at==r->bytes.size;
}
bool marvel_source_menu_catalog_read(MarvelCookedBytes b,MarvelSourceMenuCatalog *c,size_t *failed)
{
    if(!c||!b.data||!b.size)return false;
    memset(c,0,sizeof *c);MarvelCookedReader r={.bytes=b};
    if(!parse(&r,c)){if(failed)*failed=r.at;c->action_count=c->input_count=c->direction_count=0;return false;}
    c->source=b;return true;
}
const MarvelSourceMenuAction *marvel_source_menu_action(const MarvelSourceMenuCatalog *c,const char *name)
{
    if(!c||!c->source.data||!name)return NULL;
    for(size_t i=0;i<c->action_count;++i)if(marvel_cooked_string_equals(c->actions[i].base.name,name))return c->actions+i;
    return NULL;
}
bool marvel_source_menu_just_triggered(const MarvelSourceMenuCatalog *c,const MarvelSourceMenuInputOps *o,uint64_t controller,
    const char *name,MarvelSourceMenuButtonSample *sample,bool *out)
{
    const MarvelSourceMenuAction *a=marvel_source_menu_action(c,name);
    if(!a||!controller||!o||!o->owns_actual_action||!o->read_action_gate||!o->read_actual_xbox_sample||
        !o->xbox_button_mask||!sample||!out||!o->owns_actual_action(o->ctx,controller,c,a))return false;
    bool reset,priority;const MarvelCookedPlayerInputData *inputs=NULL;size_t n=0;
    if(!o->read_action_gate(o->ctx,controller,a,&reset,&priority,&inputs,&n)||
        !o->read_actual_xbox_sample(o->ctx,controller,sample)||sample->controller!=controller||
        !sample->visit||!sample->attachment_generation||!sample->scan_epoch)return false;
    *out=false;
    if(reset||priority)return !inputs&&!n;
    if(n!=a->base.input_count||inputs!=c->inputs+a->base.first_input)return false;
    if(!sample->connected)return true; /* original IsButtonJustPressed */
    for(size_t i=0;i<n;++i){
        const MarvelCookedPlayerInputData *r=inputs+i;
        if(r->combo_group_index!=-1)return false; /* actual Menu default rows only */
        if(r->input_source==2||r->input_source==3)continue; /* original nonkeyboard branch */
        bool hit=false;
        if(r->input_source==0){
            int32_t code=r->input_id;
            if(r->swap_a_and_b&&sample->swap_accept_cancel){if(code==0)code=1;else if(code==1)code=0;}
            uint32_t mask;
            if(!o->xbox_button_mask(o->ctx,controller,code,&mask)||!mask||(mask&(mask-1)))return false;
            hit=(sample->current&mask)!=0&&(sample->previous&mask)==0;
        }else if(r->input_source==1){
            if(!o->axis_just_triggered||!o->axis_just_triggered(o->ctx,controller,sample,r->input_id,r->deadzone,&hit))return false;
        }else return false;
        if(hit){*out=true;return true;}
    }
    return true;
}
bool marvel_source_menu_repeat_trigger(const MarvelSourceMenuAction *a,MarvelSourceMenuRepeat *r,bool just,bool *out)
{
    if(!a||!r||!out)return false;
    *out=just;
    if(!a->held)return true;
    if(just){r->timer=a->initial_delay;r->active=true;}
    else if(r->active&&r->timer<=0){r->timer+=a->repeat_delay;*out=true;}
    return true;
}
