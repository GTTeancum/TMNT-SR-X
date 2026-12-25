#include "marvel_product_postboot_registry.h"
#include "marvel_product_boot_shared_identity.h"
#include "marvel_stage01_native_boot_registry.h"
static bool fail(MarvelProductPostbootRegistry*r){if(r)SDL_AtomicSet(&r->failed,1);return false;}
static bool root(const MarvelProductPostbootRegistry*r)
{
 return r&&r->prepared&&!SDL_AtomicGet((SDL_atomic_t*)&r->failed)&&r->source&&r->app&&r->app->constructor_complete&&r->app->boot_prepared&&!r->app->failed&&
    r->loader&&r->loader->prepared&&r->loader->app==r->app&&r->loader->state==r->state&&r->state==r->app->boot->source_context_state&&
    r->source->owns_actual_application(r->source->ctx,r->app);
}
static bool worker(const MarvelProductPostbootRegistry*r,uint64_t ticket,uint64_t w)
{
 return root(r)&&r->app->handed_off&&SDL_ThreadID()!=r->loader->main_thread&&
    r->loader->ticket==ticket&&r->loader->worker==w&&
    marvel_product_postboot_loader_owns_worker(r->loader,ticket,w);
}
static bool span(MarvelCookedBytes a,MarvelCookedBytes b)
{return a.data&&a.size&&a.data==b.data&&a.size==b.size;}
bool marvel_product_postboot_registry_prepare(MarvelProductPostbootRegistry*r,MarvelStage01ProductApplicationOwner*a,MarvelProductPostbootLoader*l,const MarvelProductPostbootRegistryOps*h)
{
 if(!r||r->prepared||!a||!l||!h||!h->ctx||!h->owns_actual_application||!h->read_actual_request_path||
   !h->create_actual_content_manager||!h->owns_actual_content_manager||!h->construct_actual_context||!h->owns_actual_context_object||
   !h->uninit_actual_main||!h->dispose_actual_main||!h->unload_actual_main_content||!h->dispose_actual_main_content||
   !h->uninit_actual_context||!h->dispose_actual_context||!h->unload_actual_content||!h->dispose_actual_content||
   !h->owns_actual_base_visit||!h->set_actual_channel255||!h->owns_actual_init_reset||!h->load_actual_context||
   !h->regain_actual_context_focus||!h->finish_actual_load_tail)return false;
 *r=(MarvelProductPostbootRegistry){.source=h,.app=a,.loader=l,.state=l->state,.prepared=true};return root(r)||fail(r);
}
static const MarvelStage01NativeBootContextInfo*main_row(const MarvelProductPostbootRegistry*r,const MarvelProductContextSnapshot*s)
{
 if(!root(r)||r->main_retired||s->kind!=MARVEL_BOOT_MAIN||!s->context||!s->ticket||!s->actual_source_object||
    (s->handed_off&&(!s->postboot_bound||s->postboot_kind!=MARVEL_NY_NATIVE_MAIN_MENU)))return NULL;
 const MarvelStage01NativeBootRegistry*b=&r->app->boot->registry;
 const MarvelStage01NativeBootContextInfo*m=b->records+MARVEL_BOOT_MAIN;
 if(!b->prepared||b->failed||b->count!=3||b->current!=m||m->id!=s->context||m->ticket!=s->ticket||
    m->actual_source_object!=s->actual_source_object||!m->registered||!m->loaded||m->retired||m->base_init!=1||
    m->base_reset!=1||m->base_uninit>1||m->source_load!=1||m->regain_focus!=1||m->context_fade_in!=1||
    (s->handed_off&&!span(s->postboot_type,m->type)))return NULL;
 return m;
}
static bool current_info(const MarvelProductPostbootRegistry*r,const MarvelProductContextSnapshot*s,const MarvelProductPostbootInfo*i)
{
 return i&&i==r->current&&i>=r->rows&&i<r->rows+r->count&&i->appended&&!i->retired&&s->postboot_bound&&s->handed_off&&
    s->context==i->context&&s->ticket==i->ticket&&s->postboot_kind==i->kind&&(i->path_assigned?span(s->postboot_type,i->path):(!s->postboot_type.data&&!s->postboot_type.size));
}
/* Phase values: 1=ContentManager ctor, 2=Context ctor, 3=Uninit virtual,
   4=Context.Dispose, 5=Content.Unload, 6=Content.Dispose, 7=Load,8=RegainFocus. */
bool marvel_product_postboot_registry_owns_info(const MarvelProductPostbootRegistry*r,const MarvelProductPostbootInfo*i,unsigned phase)
{
 MarvelProductContextSnapshot s={0};
 return r&&i&&worker(r,r->loader->ticket,r->loader->worker)&&r->inflight==phase&&r->inflight_context==i->context&&
    marvel_product_context_state_read(r->state,&s)&&current_info(r,&s,i)&&
    s.actual_source_object==i->object&&
    (phase==1?(!i->content_ready&&!i->content&&!i->content_object&&!i->path_assigned&&!i->object):
      (i->content_ready&&i->content&&i->content_object&&i->path_assigned));
}
static bool phase(MarvelProductPostbootRegistry*r,unsigned n,uint64_t id)
{
 if(!r||r->inflight||!id)return false;r->inflight=n;r->inflight_context=id;return true;
}
static void clear_phase(MarvelProductPostbootRegistry*r){r->inflight=0;r->inflight_context=0;}
bool marvel_product_postboot_registry_create(void*u,MarvelNYNativeContextKind k,uint64_t ticket,uint64_t w,MarvelProductPostbootCreated*out)
{
 MarvelProductPostbootRegistry*r=u;MarvelProductContextSnapshot s={0};
 static const MarvelNYNativeContextKind order[]={MARVEL_NY_NATIVE_MISSION_SELECT,MARVEL_NY_NATIVE_CHARACTER_SELECT,MARVEL_NY_NATIVE_ILLUSTRATION,MARVEL_NY_NATIVE_STAGE};
 if(!out||!worker(r,ticket,w)||r->inflight||!r->main_retired||r->current||r->count>=4||k!=order[r->count]||
    !marvel_product_context_state_read(r->state,&s)||s.context||s.actual_source_object||s.ticket||!s.worker_alive||s.worker!=w)return fail(r);
 MarvelProductPostbootInfo*i=r->rows+r->count;uint64_t id=0;MarvelCookedBytes path={0};
 if(!r->source->read_actual_request_path(r->source->ctx,k,ticket,w,&path)||!path.data||!path.size||
    !marvel_product_boot_next_identity(r->state,r->app->serial,&id)||!id)return fail(r);
 /* #20079 0x10d..0x124: actual ContextInfo ctor+Add before actual
    local ContentManager ctor. Original Path field stored only afterward. */
 *i=(MarvelProductPostbootInfo){.context=id,.ticket=ticket,.worker=w,.kind=k,.path=path,.appended=true};
 r->current=i;++r->count;
 if(!marvel_product_context_state_postboot_add_info(r->state,id,ticket,w,k)||!phase(r,1,id))return fail(r);
 uint64_t content=0;const void*manager=NULL;
 bool ok=r->source->create_actual_content_manager(r->source->ctx,i,&content,&manager);
 clear_phase(r);
 if(!ok||!content||content==id||!manager)return fail(r);
 i->content=content;i->content_object=manager;i->content_ready=true;
 if(!marvel_product_context_state_postboot_set_path(r->state,id,w,path))return fail(r);
 i->path_assigned=true;
 if(!r->source->owns_actual_content_manager(r->source->ctx,i)||!phase(r,2,id))return fail(r);
 const void*object=NULL;
 ok=r->source->construct_actual_context(r->source->ctx,i,&object);
 clear_phase(r);
 if(!ok||!object||object==manager||i->object)return fail(r);
 i->object=object;i->constructed=true;
 if(!marvel_product_context_state_postboot_set_object(r->state,id,w,object)||
    !r->source->owns_actual_context_object(r->source->ctx,i)||!r->source->owns_actual_content_manager(r->source->ctx,i))return fail(r);
 *out=(MarvelProductPostbootCreated){id,object,path};return true;
}
bool marvel_product_postboot_registry_base_visit(MarvelProductPostbootRegistry*r,uint64_t id,MarvelNYNativeContextKind kind,unsigned visit)
{
 MarvelProductContextSnapshot s={0};
 if(!r||!id||!worker(r,r->loader->ticket,r->loader->worker)||!marvel_product_context_state_read(r->state,&s)||s.context!=id||
    !s.actual_source_object||!r->source->owns_actual_base_visit(r->source->ctx,id,kind,visit))return false;
 if(kind==MARVEL_NY_NATIVE_MAIN_MENU){
    const MarvelStage01NativeBootContextInfo*m=main_row(r,&s);
    if(visit!=3||!m||m->base_uninit||r->inflight!=3||r->inflight_context!=id)return false;
    MarvelStage01NativeBootRegistry*b=&r->app->boot->registry;
    if(b->source_uninit_channel_live)return false;
    b->source_uninit_channel_live=true;bool ok=r->source->set_actual_channel255(r->source->ctx,id,kind);b->source_uninit_channel_live=false;
    if(ok)b->current->base_uninit=1;return ok;
 }
 MarvelProductPostbootInfo*i=r->current;
 if(!current_info(r,&s,i)||kind!=i->kind||!i->constructed||i->object!=s.actual_source_object||!r->source->owns_actual_context_object(r->source->ctx,i))return false;
 if(visit==1){if(r->inflight||i->base_init||i->base_reset||i->loaded)return false;i->base_init=1;return true;}
 if(visit==2){if(r->inflight||i->base_init!=1||i->base_reset||i->loaded)return false;i->base_reset=1;return true;}
 if(visit!=3||r->inflight!=3||r->inflight_context!=id||!i->loaded||i->base_uninit||
    !r->source->set_actual_channel255(r->source->ctx,id,kind))return false;
 i->base_uninit=1;return true;
}
#define RUN_PHASE(r,n,id,call) (phase((r),(n),(id))&&((call)?(clear_phase(r),true):(clear_phase(r),false)))
bool marvel_product_postboot_registry_kill(void*u,const MarvelNYNativeCurrentContext*old)
{
 MarvelProductPostbootRegistry*r=u;MarvelProductContextSnapshot s={0};
 if(!old||!old->actual_context||!r||!worker(r,r->loader->ticket,r->loader->worker)||r->inflight||
    !marvel_product_context_state_read(r->state,&s)||s.context!=old->actual_context||s.postboot_kind!=old->kind||!s.actual_source_object)return fail(r);
 uint64_t id=s.context,w=s.worker;
 /* Original #20096 0x3b..0x98: Uninit, Dispose, Context=null,
    local Content.Unload, Dispose, Content=null, RemoveAt. */
 if(old->kind==MARVEL_NY_NATIVE_MAIN_MENU){
    const MarvelStage01NativeBootContextInfo*m=main_row(r,&s);if(!m||m->base_uninit||r->current)return fail(r);
    if(!RUN_PHASE(r,3,id,r->source->uninit_actual_main(r->source->ctx,m))||m->base_uninit!=1||
       !RUN_PHASE(r,4,id,r->source->dispose_actual_main(r->source->ctx,m))||
       !marvel_product_context_state_postboot_clear_object(r->state,id,w,s.actual_source_object)||
       !RUN_PHASE(r,5,id,r->source->unload_actual_main_content(r->source->ctx,m))||
       !RUN_PHASE(r,6,id,r->source->dispose_actual_main_content(r->source->ctx,m)))return fail(r);
    MarvelStage01NativeBootRegistry*b=&r->app->boot->registry;
    if(b->current!=m||!m->registered||m->retired)return fail(r);
    b->current->registered=false;b->current->retired=true;b->current=NULL;r->main_retired=true;return true;
 }
 MarvelProductPostbootInfo*i=r->current;
 if(!current_info(r,&s,i)||!i->loaded||!i->constructed||i->object!=s.actual_source_object||i->base_uninit||
    !r->source->owns_actual_content_manager(r->source->ctx,i)||!r->source->owns_actual_context_object(r->source->ctx,i)||
    !RUN_PHASE(r,3,id,r->source->uninit_actual_context(r->source->ctx,i))||i->base_uninit!=1||
    !RUN_PHASE(r,4,id,r->source->dispose_actual_context(r->source->ctx,i))||
    !marvel_product_context_state_postboot_clear_object(r->state,id,w,i->object))return fail(r);
 i->object=NULL;
 if(!RUN_PHASE(r,5,id,r->source->unload_actual_content(r->source->ctx,i))||
    !RUN_PHASE(r,6,id,r->source->dispose_actual_content(r->source->ctx,i)))return fail(r);
 i->content_object=NULL;i->content=0;i->content_ready=false;i->retired=true;r->current=NULL;return true;
}
bool marvel_product_postboot_registry_finish_load(void*u,MarvelNYNativeContextKind k,uint64_t ticket,uint64_t id)
{
 MarvelProductPostbootRegistry*r=u;MarvelProductContextSnapshot s={0};MarvelProductPostbootInfo*i=r?r->current:NULL;
 if(!r||!i||!worker(r,ticket,r->loader->worker)||i->kind!=k||i->context!=id||i->ticket!=ticket||i->loaded||
    i->base_init!=1||i->base_reset!=1||i->base_uninit||i->source_load||i->regain_focus||
    !marvel_product_context_state_read(r->state,&s)||!current_info(r,&s,i)||s.actual_source_object!=i->object||
    !r->source->owns_actual_init_reset(r->source->ctx,i)||!r->source->owns_actual_context_object(r->source->ctx,i)||
    !RUN_PHASE(r,7,id,r->source->load_actual_context(r->source->ctx,i)))return fail(r);
 i->source_load=1;
 if(!RUN_PHASE(r,8,id,r->source->regain_actual_context_focus(r->source->ctx,i)))return fail(r);
 i->regain_focus=1;i->loaded=true;
 return r->source->finish_actual_load_tail(r->source->ctx,i)||fail(r);
}
bool marvel_product_postboot_registry_read(const MarvelProductPostbootRegistry*r,MarvelProductPostbootRegistrySnapshot*out)
{
 MarvelProductContextSnapshot s={0};
 if(!out||!root(r)||!marvel_product_context_state_read(r->state,&s))return false;
 *out=(MarvelProductPostbootRegistrySnapshot){.source=s,.kind=s.handed_off?(MarvelNYNativeContextKind)s.postboot_kind:MARVEL_NY_NATIVE_MAIN_MENU};
 if(!s.context)return true;
 if(s.worker_alive&&!worker(r,r->loader->ticket,s.worker))return true; /* actual loading snapshot only; no native row read */
 if(!s.handed_off||s.postboot_kind==MARVEL_NY_NATIVE_MAIN_MENU){
    if(s.handed_off&&!s.actual_source_object&&s.worker_alive){
       /* Original old Context cleared before local Content.Unload. Only
          actual loader may see this native row and source info. */
       const MarvelStage01NativeBootRegistry*b=&r->app->boot->registry;
       const MarvelStage01NativeBootContextInfo*m=b->current;
       return m&&m==b->records+MARVEL_BOOT_MAIN&&m->id==s.context&&m->ticket==s.ticket&&m->base_uninit==1&&
          m->registered&&!m->retired&&span(s.postboot_type,m->type);
    }
    const MarvelStage01NativeBootContextInfo*m=main_row(r,&s);
    if(!m)return false;out->loaded=m->base_uninit==0;return true;
 }
 const MarvelProductPostbootInfo*i=r->current;
 if(!current_info(r,&s,i)||i->object!=s.actual_source_object)return false;
 if(!i->object)return true; /* exact source ContextInfo ctor / disposal window */
 if(!i->constructed||!r->source->owns_actual_context_object(r->source->ctx,i))return false;
 out->loaded=i->loaded&&i->source_load==1&&i->regain_focus==1&&i->base_init==1&&i->base_reset==1&&!i->base_uninit;
 return true;
}
bool marvel_product_postboot_registry_read_active(void*u,MarvelNYNativeCurrentContext*out)
{
 MarvelProductPostbootRegistry*r=u;MarvelProductPostbootRegistrySnapshot s={0};
 if(!out||!marvel_product_postboot_registry_read(r,&s)||!s.source.context||!s.source.actual_source_object||
    (s.source.worker_alive&&!worker(r,r->loader->ticket,s.source.worker))||(!s.loaded&&!s.source.worker_alive))return false;
 *out=(MarvelNYNativeCurrentContext){s.kind,s.source.context};return true;
}
