#include "marvel_stage01_native_boot_input.h"
#include <string.h>
static bool fail(MarvelStage01NativeBootInput*i){if(i)i->failed=true;return false;}
bool marvel_stage01_native_boot_input_actual_xid_topology(void*u){
    (void)u;unsigned slots=0;bool xid=false;
    return tmnxOriginalPadTopology(&slots,&xid)&&slots==4&&xid;
}
bool marvel_source_boot_should_swap_accept(unsigned type,bool japanese,bool*out){
    if(!out||type>8)return false;
    /* Original ShouldSwapAcceptCancel source IL:
     * Japanese applies only button families 1,2,3; families 5,6,7,8
     * always swap; default Windows/Xbox family0 and type4 never swap. */
    *out=(japanese&&type>=1&&type<=3)||(type>=5&&type<=8);return true;
}
bool marvel_stage01_native_boot_input_prepare(MarvelStage01NativeBootInput*i,const MarvelStage01NativeBootInputOps*o){
    if(!i||i->prepared||i->failed||!o||!o->owns_actual_visit||!o->owns_native_topology||!o->read_original_button_type||
       !o->owns_native_topology(o->ctx))return false;
    *i=(MarvelStage01NativeBootInput){.ops=o,.prepared=true};return true;
}
static bool same_sample(const TmnxOriginalPadSample*a,const TmnxOriginalPadSample*b){
    return a->scan_epoch==b->scan_epoch&&a->attachment_generation==b->attachment_generation&&
        a->attached==b->attached&&a->previous_attached==b->previous_attached&&a->port==b->port&&a->instance==b->instance&&
        a->current.buttons==b->current.buttons&&a->previous.buttons==b->previous.buttons&&
        !memcmp(a->current.axis,b->current.axis,sizeof a->current.axis)&&!memcmp(a->previous.axis,b->previous.axis,sizeof a->previous.axis);
}
bool marvel_stage01_native_boot_input_begin(MarvelStage01NativeBootInput*i,MarvelSourceBootKind kind,uint64_t id,uint64_t visit){
    if(!i||!i->prepared||i->failed||!id||!visit||visit<=i->visit||(kind!=MARVEL_BOOT_LOGO&&kind!=MARVEL_BOOT_VIDEO)||
       !i->ops->owns_native_topology(i->ops->ctx))return fail(i);
    TmnxOriginalPadSample p[4]={{0}};
    for(unsigned n=0;n<4;n++)if(!tmnxOriginalPadRead(n,p+n)||!p[n].scan_epoch||
       p[n].scan_epoch!=p[0].scan_epoch||(p[n].attached&&(!p[n].attachment_generation||!p[n].port)))return fail(i);
    /* Source slot order is native stable seat. Physical verified root
     * labels are independent (Xbox roots are not zero-based seat IDs).
     * Reject duplicate actual attached port/instance identities. */
    for(unsigned n=0;n<4;n++)for(unsigned j=0;j<n;j++)if(p[n].attached&&p[j].attached&&
       (p[n].port==p[j].port||p[n].instance==p[j].instance))return fail(i);
    if(p[0].scan_epoch<=i->scan_epoch||
       !i->ops->owns_actual_visit(i->ops->ctx,kind,id,visit,p[0].scan_epoch))return fail(i);
    memcpy(i->pads,p,sizeof p);i->kind=kind;i->context=id;i->visit=visit;i->scan_epoch=p[0].scan_epoch;i->queried=false;return true;
}
static bool check(MarvelStage01NativeBootInput*i,MarvelSourceBootKind kind,uint64_t id,bool*out){
    if(!i||!i->prepared||i->failed||i->queried||!out||i->kind!=kind||i->context!=id||!i->visit||
       !i->ops->owns_native_topology(i->ops->ctx)||!i->ops->owns_actual_visit(i->ops->ctx,kind,id,i->visit,i->scan_epoch))return false;
    /* Verify the still-current actual native raw scan (no re-scan).
     * Original InputManager reads current and previous FNA values. */
    for(unsigned n=0;n<4;n++){TmnxOriginalPadSample p;if(!tmnxOriginalPadRead(n,&p)||!same_sample(&p,i->pads+n))return false;}
    i->queried=true;*out=false;return true;
}
static uint32_t just(const TmnxOriginalPadSample*p){
    if(!p->attached)return 0;
    uint32_t previous=p->previous_attached?p->previous.buttons:0;
    return p->current.buttons&~previous;
}
bool marvel_stage01_native_boot_input_someone_pressed(void*u,uint64_t id,bool a,bool b,bool*out){
    MarvelStage01NativeBootInput*i=u;
    if(!a||b||!check(i,MARVEL_BOOT_LOGO,id,out))return fail(i);
    /* Source SomeonePressedSomething(true,false): raw A,B,X,Y,Back,
     * Start edge first across source slots. Source directional/shoulder
     * branches disabled by false second arg. Actual Xbox topology lacks
     * keyboard/mouse and extra FNA PC controller slots, independently
     * proved by native platform owner, not by this branch. */
    for(unsigned n=0;n<4;n++)if(just(i->pads+n)&0x3fu){*out=true;return true;}
    return true;
}
bool marvel_stage01_native_boot_input_a_or_start(void*u,uint64_t id,bool*out){
    MarvelStage01NativeBootInput*i=u;
    if(!check(i,MARVEL_BOOT_VIDEO,id,out))return fail(i);
    /* Source VideoContext.CheckSkip calls SomeonePressedA(false,false)
     * first (source per-port ApplySwapAcceptCancelSetting), then only
     * if no A edge, SomeonePressedStart(false,false) raw Start edge.
     * Native source A/B swap must be actual effective, not inferred. */
    for(unsigned n=0;n<4;n++){
        const TmnxOriginalPadSample*p=i->pads+n;if(!p->attached)continue;
        bool swap,japanese;unsigned type;
        if(!i->ops->read_original_button_type(i->ops->ctx,n,p,&type,&japanese)||
           !marvel_source_boot_should_swap_accept(type,japanese,&swap))return fail(i);
        if(just(p)&(swap?2u:1u)){*out=true;return true;}
    }
    for(unsigned n=0;n<4;n++)if(just(i->pads+n)&16u){*out=true;return true;}
    return true;
}
