#include "marvel_stage01_xbox_menu_input.h"
#include <string.h>
static bool same_visit(const MarvelXboxMenuVisit *a,const MarvelXboxMenuVisit *b)
{
    return a->visit==b->visit&&a->controller==b->controller&&a->source_context==b->source_context&&
        a->attachment_generation==b->attachment_generation&&a->native_seat==b->native_seat&&
        a->swap_accept_cancel==b->swap_accept_cancel;
}
static bool live(MarvelXboxMenuInputOwner *o,uint64_t controller)
{
    MarvelXboxMenuVisit current={0};TmnxOriginalPadSample raw={0};
    return o&&o->live&&!o->failed&&controller==o->active.controller&&
        o->source->read_live_visit(o->source->ctx,controller,&current)&&same_visit(&current,&o->active)&&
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
    MarvelXboxMenuInputOwner *o=ctx;if(!sample||!live(o,c))return false;*sample=o->sample;return true;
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
    if(!out||!s||!live(o,c)||s->visit!=o->sample.visit||s->controller!=c||
        s->attachment_generation!=o->sample.attachment_generation||s->scan_epoch!=o->sample.scan_epoch)return false;
    return o->source->axis_just(o->source->ctx,&o->active,&o->raw,axis,deadzone,out);
}
bool marvel_stage01_xbox_menu_input_begin(MarvelXboxMenuInputOwner *o,const MarvelXboxMenuSourceOps *source,
    const MarvelSourceMenuCatalog *catalog,uint64_t c)
{
    if(!o||o->failed||!source||!source->read_live_visit||!source->owns_action||!source->read_gate||
        !source->virtual_buttons||!source->axis_just||!catalog||!catalog->source.data||!c)return false;
    MarvelXboxMenuVisit v={0};TmnxOriginalPadSample r={0};uint32_t prior=0,now=0;
    if(!source->read_live_visit(source->ctx,c,&v)||v.controller!=c||!v.visit||!v.source_context||
        !v.attachment_generation||!tmnxOriginalPadRead(v.native_seat,&r)||!r.scan_epoch||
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
