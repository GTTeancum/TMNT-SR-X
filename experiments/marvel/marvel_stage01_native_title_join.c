#include "marvel_stage01_native_title_join.h"
#include <string.h>
static bool fail(MarvelNativeTitleJoin *o){if(o)o->failed=true;return false;}
static bool live(const MarvelNativeTitleJoin*o){return o&&o->ready&&!o->failed&&o->ops&&o->context;}
bool marvel_source_title_press_from_scan(const TmnxOriginalPadSample pads[4],uint64_t visit,MarvelFrontendTitlePress*out)
{
    if(!pads||!visit||!out||!pads[0].scan_epoch)return false;
    const uint64_t epoch=pads[0].scan_epoch;
    *out=(MarvelFrontendTitlePress){.visit=visit,.input_type=11};
    /* #12031 previous connected state not independently required: FNA
     * disconnected previous state has no down buttons. Runtime native
     * previous raw physical samples already retain real attachments. */
    for(unsigned i=0;i<4;++i){
        if(pads[i].scan_epoch!=epoch||(pads[i].attached&&!pads[i].attachment_generation))return false;
    }
    for(unsigned i=0;i<4;++i){
        if(!pads[i].attached)continue;
        uint32_t previous=pads[i].previous_attached?pads[i].previous.buttons:0;
        if((pads[i].current.buttons&~previous)&0x3fu){
            *out=(MarvelFrontendTitlePress){.visit=visit,.attachment_generation=pads[i].attachment_generation,
                .native_seat=i,.input_type=(int32_t)i,.pressed=true};return true;
        }
    }
    return true;
}
bool marvel_native_title_join_init(MarvelNativeTitleJoin*o,const MarvelNativeTitleJoinOps*p,uint64_t*serial,
    uint64_t context,MarvelSourcePlayerManager*players,MarvelSourceSaveOwner*save,const MarvelSourceMenuCatalog*menu,
    const MarvelCookedBootEngineSettings*engine,MarvelSourceFrontendTitle*title)
{
    if(!o||o->ready||o->failed||!p||!serial||!context||!players||!players->id||!save||!save->live||save->failed||
        !menu||!menu->source.data||!engine||engine->max_players!=4||engine->save_slots!=1||!engine->share_save_per_account||
        save->save.player_index!=0||save->save.save_slot!=0||!title||!title->ready||!p->controller||!p->owns_title_visit||
        !p->remove_all_players||!p->read_available_local_id||!p->register_player_controller||!p->owns_registered_controller||
        !p->set_player_context_ready||!p->set_context_controller||!p->context_ready||
        !p->show_eula_popup||!p->popup_read_cursor||!p->popup_move)return fail(o);
    *o=(MarvelNativeTitleJoin){.ops=p,.players=players,.save=save,.menu=menu,.engine=engine,.title=title,
        .serial=serial,.context=context,.ready=true};return true;
}
static bool scan(TmnxOriginalPadSample p[4])
{for(unsigned i=0;i<4;++i)if(!tmnxOriginalPadRead(i,p+i))return false;return true;}
bool marvel_native_title_read_press(void*ctx,uint64_t context,uint64_t visit,MarvelFrontendTitlePress*out)
{
    MarvelNativeTitleJoin*o=ctx;bool disabled;
    if(!live(o)||o->prepared||context!=o->context||!visit||visit<=o->visit||!out||
        !o->ops->owns_title_visit(o->ops->ctx,context,visit,&disabled))return fail(o);
    TmnxOriginalPadSample pads[4];MarvelFrontendTitlePress r={0};
    if(!scan(pads)||pads[0].scan_epoch<=o->last_scan||!marvel_source_title_press_from_scan(pads,visit,&r))return fail(o);
    o->last_scan=pads[0].scan_epoch;o->scan_epoch=pads[0].scan_epoch;o->visit=visit;
    if(disabled){r=(MarvelFrontendTitlePress){.visit=visit,.input_type=11};}
    o->press=r;*out=r;return true;
}
static bool press_same(const MarvelFrontendTitlePress*a,const MarvelFrontendTitlePress*b)
{return a&&b&&a->pressed&&b->pressed&&a->visit==b->visit&&a->attachment_generation==b->attachment_generation&&
    a->native_seat==b->native_seat&&a->input_type==b->input_type;}
bool marvel_native_title_prepare_join(void*ctx,const MarvelFrontendTitlePress*r,unsigned*id,uint64_t*c,uint64_t*s)
{
    MarvelNativeTitleJoin*o=ctx;bool disabled;TmnxOriginalPadSample pads[4];MarvelFrontendTitlePress again={0};
    if(!live(o)||o->prepared||!id||!c||!s||!press_same(r,&o->press)||
        !o->ops->owns_title_visit(o->ops->ctx,o->context,r->visit,&disabled)||disabled||
        !scan(pads)||pads[0].scan_epoch!=o->scan_epoch||!marvel_source_title_press_from_scan(pads,r->visit,&again)||
        !press_same(r,&again)||!o->ops->remove_all_players(o->ops->ctx,o->players)||o->players->count!=0||
        !o->ops->read_available_local_id(o->ops->ctx,id)||*id>=4||o->save->save.used)return fail(o);
    if(!marvel_source_controller_create(&o->controller,o->serial,r->native_seat,r->attachment_generation,o->menu,o->ops->controller)||
        !o->ops->register_player_controller(o->ops->ctx,&o->controller,r->input_type,0)||
        !o->ops->owns_registered_controller(o->ops->ctx,&o->controller))return fail(o);
    *c=o->controller.id;*s=o->save->save.id;o->prepared=true;return true;
}
static bool before_reset(void*ctx,MarvelSourcePlayer*p)
{
    MarvelNativeTitleJoin*o=ctx;
    return live(o)&&p&&p->controller==o->controller.id&&p->save==o->save->save.id&&
        o->ops->set_player_context_ready(o->ops->ctx,p,o->context)&&
        marvel_source_save_mark_used(o->save,p->save,p->id);
}
bool marvel_native_title_add_player(void*ctx,uint64_t visit,unsigned id,uint64_t c,uint64_t s,MarvelSourcePlayer**out)
{
    MarvelNativeTitleJoin*o=ctx;
    if(!live(o)||!o->prepared||o->joined||!out||visit!=o->visit||c!=o->controller.id||s!=o->save->save.id||
        !o->ops->owns_registered_controller(o->ops->ctx,&o->controller)||
        !marvel_source_players_add_local_ordered(o->players,visit,id,c,s,before_reset,o,out)||!*out)return fail(o);
    o->participant=(*out)->id;o->joined=true;return true;
}
bool marvel_native_title_set_controller(void*ctx,uint64_t context,const MarvelSourcePlayer*p)
{
    MarvelNativeTitleJoin*o=ctx;
    return (live(o)&&o->joined&&context==o->context&&p&&p->id==o->participant&&marvel_source_player(o->players,p->id)==p&&
        o->ops->set_context_controller(o->ops->ctx,context,p,&o->controller)&&marvel_source_frontend_title_pressed(o->title))||fail(o);
}
bool marvel_native_title_controller_ready(void*ctx,uint64_t c,uint64_t s,bool*loaded,bool*accepted)
{
    MarvelNativeTitleJoin*o=ctx;bool ready=false;
    if(!live(o)||!o->joined||!loaded||!accepted||c!=o->controller.id||s!=o->save->save.id||
        !o->ops->owns_registered_controller(o->ops->ctx,&o->controller)||!marvel_source_player(o->players,o->participant)||
        !marvel_source_save_read_ready(o->save,s,loaded,accepted)||!o->ops->context_ready(o->ops->ctx,o->context,&ready))return fail(o);
    *loaded=*loaded&&ready;return true;
}
bool marvel_native_title_show_eula(void*ctx,uint64_t context,uint64_t c,const char*t,const char*m,const char*a,const char*r,uint64_t*out)
{
    MarvelNativeTitleJoin*o=ctx;bool ready,accepted;
    if(!live(o)||o->popup||!out||!t||!m||!a||!r||strcmp(t,"eulaTitle")||strcmp(m,"eulaMessage")||
        strcmp(a,"mnuAccept")||strcmp(r,"mnuRefuse")||context!=o->context||
        !marvel_native_title_controller_ready(o,c,o->save->save.id,&ready,&accepted)||!ready||accepted||
        !o->ops->show_eula_popup(o->ops->ctx,context,c,t,m,a,r,&o->popup)||!o->popup)return fail(o);
    *out=o->popup;return true;
}
bool marvel_native_title_popup_cursor(void*ctx,uint64_t popup,unsigned*out)
{MarvelNativeTitleJoin*o=ctx;return live(o)&&popup&&popup==o->popup&&o->ops->popup_read_cursor(o->ops->ctx,popup,out);}
bool marvel_native_title_popup_move(void*ctx,uint64_t popup,float x,float y)
{MarvelNativeTitleJoin*o=ctx;return live(o)&&popup&&popup==o->popup&&o->ops->popup_move(o->ops->ctx,popup,x,y);}
bool marvel_native_title_menu_direction(void*ctx,uint64_t c,uint64_t visit,float*x,float*y)
{MarvelNativeTitleJoin*o=ctx;return live(o)&&o->joined&&c==o->controller.id&&marvel_source_controller_menu_move(&o->controller,visit,x,y);}
bool marvel_native_title_controller_begin(MarvelNativeTitleJoin*o,uint64_t c,uint64_t v)
{return (live(o)&&o->joined&&marvel_source_controller_begin(&o->controller,c,v))||fail(o);}
void marvel_native_title_controller_end(MarvelNativeTitleJoin*o){if(o&&o->joined)marvel_source_controller_end(&o->controller);}
