#include "marvel_stage01_xbox_menu_input.h"
#include <string.h>
#include <math.h>
static bool same_visit(const MarvelXboxMenuVisit *a,const MarvelXboxMenuVisit *b)
{
    return a->visit==b->visit&&a->controller==b->controller&&a->source_context==b->source_context&&
        a->attachment_generation==b->attachment_generation&&a->native_seat==b->native_seat&&
        a->swap_accept_cancel==b->swap_accept_cancel&&a->source_player_manager==b->source_player_manager;
}
static bool visit_scope(const MarvelXboxMenuSourceOps*s,const MarvelXboxMenuVisit*v)
{return v->source_player_manager ? (!v->source_context&&s->owns_player_tick_visit&&s->owns_player_tick_visit(s->ctx,v)) : v->source_context!=0;}
static bool live(MarvelXboxMenuInputOwner *o,uint64_t controller)
{
    MarvelXboxMenuVisit current={0};TmnxOriginalPadSample raw={0};
    return o&&o->live&&!o->failed&&controller==o->active.controller&&
        o->source->read_live_visit(o->source->ctx,controller,&current)&&same_visit(&current,&o->active)&&visit_scope(o->source,&current)&&
        tmnxOriginalPadRead(current.native_seat,&raw)&&raw.scan_epoch==o->raw.scan_epoch&&
        raw.attachment_generation==o->raw.attachment_generation;
}
static bool owns_action(void *ctx,uint64_t c,const MarvelSourceMenuCatalog *catalog,const MarvelSourceMenuAction *a)
{
    MarvelXboxMenuInputOwner *o=ctx;return live(o,c)&&catalog==o->catalog&&
        o->source->owns_action(o->source->ctx,&o->active,catalog,a);
}
static bool read_gate(void *ctx,uint64_t c,const MarvelSourceMenuAction *a,bool *reset,bool *priority,
    const MarvelCookedPlayerInputData **rows,size_t *n)
{
    MarvelXboxMenuInputOwner *o=ctx;return live(o,c)&&o->source->read_gate(o->source->ctx,&o->active,a,reset,priority,rows,n);
}
static bool read_sample(void *ctx,uint64_t c,MarvelSourceMenuButtonSample *sample)
{
    MarvelXboxMenuInputOwner *o=ctx;if(!sample||!live(o,c)||o->active.source_player_manager)return false;*sample=o->sample;return true;
}
/* Exact original ParisButtonToFNAButton families 0..24 mapped explicitly
 * to raw platform bits or original FNA digitization owner bits. */
static const unsigned source_to_sample[25]={
    0,1,2,3,4,5,6,7,15,16,8,9,10,17,18,19,20,21,22,23,24,11,12,13,14
};
static bool button_mask(void *ctx,uint64_t c,int32_t source,uint32_t *mask)
{
    MarvelXboxMenuInputOwner *o=ctx;if(!mask||!live(o,c)||source<0||source>=25)return false;
    *mask=1u<<source_to_sample[source];return true;
}
static bool axis_just(void *ctx,uint64_t c,const MarvelSourceMenuButtonSample *s,int32_t axis,float deadzone,bool *out)
{
    MarvelXboxMenuInputOwner *o=ctx;
    if(!out||!s||!live(o,c)||o->active.source_player_manager||s->visit!=o->sample.visit||s->controller!=c||
        s->attachment_generation!=o->sample.attachment_generation||s->scan_epoch!=o->sample.scan_epoch)return false;
    return o->source->axis_just(o->source->ctx,&o->active,&o->raw,axis,deadzone,out);
}
bool marvel_stage01_xbox_menu_input_begin(MarvelXboxMenuInputOwner *o,const MarvelXboxMenuSourceOps *source,
    const MarvelSourceMenuCatalog *catalog,uint64_t c)
{
    if(!o||o->failed||!source||!source->read_live_visit||!source->owns_action||!source->read_gate||
        !source->virtual_buttons||!source->axis_just||!catalog||!catalog->source.data||!c)return false;
    MarvelXboxMenuVisit v={0};TmnxOriginalPadSample r={0};uint32_t prior=0,now=0;
    if(!source->read_live_visit(source->ctx,c,&v)||v.controller!=c||!v.visit||!visit_scope(source,&v)||
        !v.attachment_generation||v.swap_accept_cancel||!tmnxOriginalPadRead(v.native_seat,&r)||!r.scan_epoch||
        v.attachment_generation!=r.attachment_generation||
        (o->live&&(o->source!=source||o->catalog!=catalog||v.visit<=o->active.visit||r.scan_epoch<=o->raw.scan_epoch))||
        !source->virtual_buttons(source->ctx,&v,&r.previous,r.previous_attached,&prior)||
        !source->virtual_buttons(source->ctx,&v,&r.current,r.attached,&now)||
        ((prior|now)&~0x01ff8000u)||((r.previous.buttons|r.current.buttons)&~0x7fffu)){
        o->failed=true;return false;
    }
    o->source=source;o->catalog=catalog;o->active=v;o->raw=r;
    o->sample=(MarvelSourceMenuButtonSample){.visit=v.visit,.controller=c,.attachment_generation=r.attachment_generation,
        .scan_epoch=r.scan_epoch,.previous=r.previous_attached?(r.previous.buttons|prior):0,
        .current=r.attached?(r.current.buttons|now):0,.connected=r.attached,.previous_connected=r.previous_attached,
        .swap_accept_cancel=v.swap_accept_cancel};
    o->menu=(MarvelSourceMenuInputOps){.ctx=o,.owns_actual_action=owns_action,.read_action_gate=read_gate,
        .read_actual_xbox_sample=read_sample,.xbox_button_mask=button_mask,.axis_just_triggered=axis_just};
    o->live=true;return true;
}
void marvel_stage01_xbox_menu_input_retire(MarvelXboxMenuInputOwner *o){if(o)memset(o,0,sizeof *o);}

// Sources: original InputManagerBase GetState overload mode2 and Paris
// #12052/54/55; FNA public SDL2_FNAPlatform.GetGamePadState,
// GamePadThumbSticks, GamePadTriggers and GamePadState public contracts.
typedef struct {float x[2],y[2],trigger[2];} FnaPad;
static float clamp(float x,float lo,float hi){return x<lo?lo:(x>hi?hi:x);}
static const float stick_deadzone[2]={7849.f/32768.f,8689.f/32768.f};
static const float trigger_deadzone=30.f/255.f;
static FnaPad fna_state(const TmnxOriginalPadRaw *raw,bool connected)
{
    FnaPad s={0};if(!raw||!connected)return s;
    for(unsigned i=0;i<2;++i){
        float x=(float)raw->axis[2*i]/32767.f,y=(float)raw->axis[2*i+1]/-32767.f;
        float length=sqrtf(x*x+y*y),dz=stick_deadzone[i];
        if(length>dz){float scaled=clamp((length-dz)/(1.f-dz),0.f,1.f)/length;s.x[i]=x*scaled;s.y[i]=y*scaled;}
        float t=(float)raw->axis[4+i]/32767.f;
        if(t>trigger_deadzone)s.trigger[i]=clamp((t-trigger_deadzone)/(1.f-trigger_deadzone),0.f,1.f);
    }
    return s;
}
bool marvel_stage01_xbox_fna_virtual_buttons(void *ctx,const MarvelXboxMenuVisit *v,
    const TmnxOriginalPadRaw *raw,bool connected,uint32_t *out)
{
    (void)ctx;if(!v||v->swap_accept_cancel||!raw||!out)return false;
    const FnaPad s=fna_state(raw,connected);uint32_t mask=0;
    for(unsigned i=0;i<2;++i){
        if(s.trigger[i]>trigger_deadzone)mask|=1u<<(15u+i);
        const unsigned base=17u+4u*i;float dz=stick_deadzone[i];
        if(s.y[i]>dz)mask|=1u<<base;
        if(s.y[i]<-dz)mask|=1u<<(base+1u);
        if(s.x[i]<-dz)mask|=1u<<(base+2u);
        if(s.x[i]>dz)mask|=1u<<(base+3u);
    }
    *out=mask;return true;
}
bool marvel_stage01_xbox_fna_axis_just(void *ctx,const MarvelXboxMenuVisit *v,
    const TmnxOriginalPadSample *raw,int32_t axis,float dz,bool *out)
{
    (void)ctx;if(!v||v->swap_accept_cancel||!raw||!out||!isfinite(dz)||dz<0||dz>1)return false;
    *out=false;
    const FnaPad now=fna_state(&raw->current,raw->attached),prior=fna_state(&raw->previous,raw->previous_attached);
    if(axis==8||axis==9){unsigned i=(unsigned)(axis-8);*out=now.trigger[i]>dz&&prior.trigger[i]<dz;return true;}
    if(axis<13||axis>20)return false;
    unsigned group=(unsigned)(axis-13)/4,dir=(unsigned)(axis-13)%4;
    float a=dir<2?now.y[group]:now.x[group],b=dir<2?prior.y[group]:prior.x[group];
    if(dir==1||dir==2){a=-a;b=-b;}
    *out=raw->attached&&a>dz&&(b<dz||b==0.f);
    return true;
}

static bool axis_value(const MarvelXboxMenuInputOwner *o,int32_t id,float dz,bool just,float *out)
{
    if(!out||!isfinite(dz)||dz<0||dz>1)return false;*out=0;
    const FnaPad now=fna_state(&o->raw.current,o->raw.attached);
    if(!o->raw.attached)return true;
    float value=0;
    if(id==8||id==9)value=now.trigger[id-8];
    else if(id>=13&&id<=20){
        unsigned group=(unsigned)(id-13)/4,dir=(unsigned)(id-13)%4;
        value=dir<2?now.y[group]:now.x[group];if(dir==1||dir==2)value=-value;
    }else return false;
    if(value<=dz)return true;
    bool edge=true;
    if(just&&!marvel_stage01_xbox_fna_axis_just(NULL,&o->active,&o->raw,id,dz,&edge))return false;
    if(edge)*out=value;
    return true;
}
bool marvel_stage01_xbox_menu_held_value(void *ctx,const MarvelXboxMenuInputOwner *owner,
    const MarvelSourceMenuAction *a,bool just,float *out)
{
    (void)ctx;MarvelXboxMenuInputOwner *o=(MarvelXboxMenuInputOwner*)owner;
    if(!o||!a||!out||(just&&o->active.source_player_manager)||!live(o,o->active.controller)||
        !owns_action(o,o->active.controller,o->catalog,a))return false;
    bool reset=false,priority=false;const MarvelCookedPlayerInputData *inputs=NULL;size_t n=0;
    if(!read_gate(o,o->active.controller,a,&reset,&priority,&inputs,&n))return false;
    *out=0;
    if(reset||priority)return !inputs&&!n;
    if(inputs!=o->catalog->inputs+a->base.first_input||n!=a->base.input_count)return false;
    if(!o->sample.connected)return true;
    bool action_active=false;size_t buttons=0;float axis_sum=0;
    for(size_t i=0;i<n;++i){
        const MarvelCookedPlayerInputData *row=inputs+i;
        if(row->combo_group_index!=-1)return false;
        if(row->input_source==0){
            uint32_t mask;if(!button_mask(o,o->active.controller,row->input_id,&mask))return false;
            ++buttons;
            bool active=(o->sample.current&mask)!=0&&(!just||!(o->sample.previous&mask));
            action_active|=active;
        }else if(row->input_source==1){
            float value=0;
            if(!axis_value(o,row->input_id,row->deadzone,just,&value))return false;
            if(value!=0.f)action_active=true;
            axis_sum+=fabsf(value);
        }else if(row->input_source!=2&&row->input_source!=3)return false;
    }
    *out=clamp(fabsf(axis_sum+(action_active?(float)buttons:0.f)),0.f,1.f);
    return true;
}
