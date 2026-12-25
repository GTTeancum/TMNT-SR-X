#include "marvel_original_boot_menu_anim_messages.h"
#include "marvel_stage01_product_application_owner.h"
#include <string.h>
static bool live(const MarvelOriginalBootMenuAnimMessages*r){
    return r&&r->prepared&&!r->failed&&r->app&&r->app->prepared&&r->app->constructor_complete&&!r->app->failed&&
       r->app->source&&r->provider==r->app->source->actual_global_provider&&r->provider&&r->provider->globals==r->app->globals&&
       r->app->globals->constructed&&!r->app->globals->failed&&r->app->generation==r->generation&&
       r->app->source->owns_actual_application(r->app->source->ctx,r->generation);
}
static bool lease_same(const MarvelFrontendAnimLease*a,const MarvelFrontendAnimLease*b){
    return a&&b&&a->resource&&a->lease&&a->resource==b->resource&&a->lease==b->lease&&
       a->source_generation==b->source_generation&&a->view==b->view&&a->palette==b->palette&&a->texture_variant==b->texture_variant;
}
static bool exact_view(MarvelOriginalBootMenuAnimMessages*r,const MarvelFrontendAnimLease*l,MarvelCookedBytes*out){
    if(!live(r)||!l||!out||!l->view||!l->view->hdr||!l->view->marvelClipMeta||l->view->hdr->msgCount)return false;
    MarvelProductFrontendContentOwner*f=r->app->globals->frontend;
    if(!f||!f->prepared||f->failed||!f->views.ready||!f->views.entries)return false;
    const MarvelFrontendRetainedAnimEntry*match=NULL;
    for(size_t i=0;i<f->views.capacity;i++){
       const MarvelFrontendRetainedAnimEntry*e=f->views.entries+i;
       if(!e->used||!lease_same(&e->lease,l))continue;
       if(match)return false;match=e;
    }
    if(!match||!match->source_key.size||!marvel_product_frontend_anim_owns(f,match->source_key,l))return false;
    *out=match->source_key;return true;
}
static const MarvelOriginalBootMenuAnimSlot*find(const MarvelOriginalBootMenuAnimMessages*r,const Animator*a){
    const MarvelOriginalBootMenuAnimSlot*m=NULL;
    if(!live(r)||!a)return NULL;
    for(size_t i=0;i<r->count;i++)if(r->slot[i].used&&r->slot[i].animator==a){if(m)return NULL;m=r->slot+i;}
    return m;
}
/* No actual message may reach this callback: successful bind requires the
 * complete bounded immutable source v4 set has message count zero.
 * Returning false deliberately faults a corrupt/unimplemented callback,
 * not a fabricated "messages disabled" result. */
static bool impossible_gate(void*u,const Animator*a,bool*enabled){
    MarvelOriginalBootMenuAnimMessages*r=u;(void)enabled;
    if(find(r,a))++r->unexpected_dispatch;
    return false;
}
static bool impossible_message(void*u,const Animator*a,const AnimSet*origin,uint32_t kind,int32_t custom,const char*data){
    MarvelOriginalBootMenuAnimMessages*r=u;(void)origin;(void)kind;(void)custom;(void)data;
    if(find(r,a))++r->unexpected_dispatch;
    return false;
}
bool marvel_original_boot_menu_anim_messages_prepare(MarvelOriginalBootMenuAnimMessages*r,
    MarvelStage01ProductApplicationOwner*a,MarvelProductNativeOverlayBoot*o){
    if(!r||r->prepared||!a||!a->constructor_complete||!a->source||!a->source->actual_global_provider||!o)return false;
    *r=(MarvelOriginalBootMenuAnimMessages){.app=a,.provider=a->source->actual_global_provider,.overlays=o,
        .generation=a->generation,.prepared=true};
    r->ops=(AnimMarvelMessageOps){.ctx=r,.gate=impossible_gate,.canDeliver=impossible_message,.deliver=impossible_message};
    return live(r);
}
static const AnimMarvelMessageOps*bind(MarvelOriginalBootMenuAnimMessages*r,const MarvelNativeMenuControl*n,
    const MarvelFrontendAnimLease*l,const Animator*a,bool cursor){
    MarvelCookedBytes key={0};
    if(!a||!l||a->set!=l->view||!exact_view(r,l,&key))return NULL;
    const MarvelOriginalBootMenuAnimSlot*existing=find(r,a);
    if(existing){
       if(existing->control!=n||existing->cursor!=cursor||!lease_same(&existing->lease,l))return NULL;
       return &r->ops;
    }
    if(r->count==sizeof r->slot/sizeof r->slot[0])return NULL;
    r->slot[r->count++]=(MarvelOriginalBootMenuAnimSlot){.animator=a,.control=n,.lease=*l,.key=key,.cursor=cursor,.used=true};
    ++r->qualified;return &r->ops;
}
const AnimMarvelMessageOps*marvel_original_boot_menu_anim_messages_control(void*u,const MarvelNativeMenuControl*n,
    const MarvelFrontendAnimLease*l,const Animator*a){
    MarvelOriginalBootMenuAnimMessages*r=u;
    if(!live(r)||!n||!r->overlays||!r->overlays->prepared||r->overlays->failed||r->overlays->globals!=r->app->globals)return NULL;
    const MarvelProductNativeOverlayMenu*row=NULL;
    for(unsigned i=0;i<4;i++){
       const MarvelProductNativeOverlayMenu*m=r->overlays->row+i;
       if(!m->tree||n->ordinal>=m->tree->count||m->tree->node+n->ordinal!=n)continue;
       if(row||m->typed!=n->typed||n->source!=m->typed->nodes+n->ordinal)return NULL;
       if(m->active_control!=n&&(!m->tree->constructing_source||m->tree->source_constructed!=n->ordinal))return NULL;
       row=m;
    }
    if(!row)return NULL;
    MarvelSourceGlobalBootStep step=row->kind==MARVEL_BOOT_OVERLAY_DLC?MARVEL_GLOBAL_DLC_INIT:MARVEL_GLOBAL_CONTEXT_MANAGER_INIT;
    if(!marvel_product_global_services_step_current(r->app->globals,step))return NULL;
    return bind(r,n,l,a,false);
}
const AnimMarvelMessageOps*marvel_original_boot_menu_anim_messages_cursor(void*u,const Animator*a){
    MarvelOriginalBootMenuAnimMessages*r=u;
    if(!live(r)||a!=&r->provider->cursor||r->provider->cursor_ready||
       !marvel_product_global_services_step_current(r->app->globals,MARVEL_GLOBAL_CURSOR))return NULL;
    return bind(r,NULL,&r->provider->cursor_lease,a,true);
}
