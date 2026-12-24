#include "marvel_stage01_native_boot_registry.h"
#include <math.h>
#include <string.h>
static bool fail(MarvelStage01NativeBootRegistry*r){if(r)r->failed=true;return false;}
static bool live(MarvelStage01NativeBootRegistry*r){
    return r&&r->prepared&&!r->failed&&r->manager&&r->session&&r->fields&&r->fields->ready&&r->generation&&r->serial&&r->ops&&
       r->ops->owns_actual_global(r->ops->ctx,r->fields,r->engine,r->generation);
}
static bool span(MarvelCookedBytes a,MarvelCookedBytes b){return a.data==b.data&&a.size==b.size&&a.data&&a.size;}
static bool equal(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static MarvelStage01NativeBootContextInfo*current(MarvelStage01NativeBootRegistry*r,uint64_t id){
    if(!live(r)||!r->current||!id||r->current->id!=id||!r->current->registered||r->current->retired)return NULL;
    return r->current;
}
static bool loader(MarvelStage01NativeBootRegistry*r,const MarvelStage01NativeBootContextInfo*c){
    return live(r)&&c&&r->manager->request_pending&&r->manager->worker==c->worker&&r->manager->next.ticket==c->ticket&&
       r->manager->next.target==c->kind&&r->ops->owns_actual_loader_worker(r->ops->ctx,c->worker,&r->manager->next);
}
bool marvel_stage01_native_boot_registry_prepare(MarvelStage01NativeBootRegistry*r,const MarvelStage01NativeBootRegistryOps*o,
    MarvelBootContextManager*m,MarvelStage01NativeBootSession*s,const MarvelSourceBootFrontendFields*f,MarvelCookedBytes engine,uint64_t gen,uint64_t*serial){
    if(!r||r->prepared||r->failed||!o||!m||!s||!f||!f->ready||!engine.data||!gen||!serial||
       !o->owns_actual_global||!o->owns_actual_loader_worker||!o->source_network_set_channel||!o->source_context_content_retired||
       !o->enter_actual_main||!o->owns_actual_main_ready||!o->main_context_fade_in||!o->draw_context_clear||
       !o->owns_actual_global(o->ctx,f,engine,gen))return false;
    *r=(MarvelStage01NativeBootRegistry){.ops=o,.manager=m,.session=s,.fields=f,.engine=engine,.generation=gen,.serial=serial,.prepared=true};
    return true;
}
bool marvel_stage01_native_boot_registry_register(MarvelStage01NativeBootRegistry*r,const MarvelBootContextRequest*q,
    uint64_t worker,const void*main,uint64_t*out){
    if(!live(r)||!q||!worker||!out||*out||r->current||r->count>=3||*r->serial==UINT64_MAX||
       !r->manager->request_pending||r->manager->worker!=worker||q->ticket!=r->manager->next.ticket||
       q->target!=r->manager->next.target||q->target!=(MarvelSourceBootKind)r->count||
       !equal(q->type,r->manager->next.type)||!r->ops->owns_actual_loader_worker(r->ops->ctx,worker,q))return fail(r);
    const void*object=NULL;
    if(q->target==MARVEL_BOOT_LOGO){
        if(r->count||!q->initial||q->source_context||main||!span(q->type,r->fields->entry))return fail(r);
        object=&r->session->logo;
    }else{
        const MarvelStage01NativeBootContextInfo*old=r->records+r->count-1;
        if(q->initial||!old->retired||old->id!=q->source_context||old->kind!=q->from)return fail(r);
        if(q->target==MARVEL_BOOT_VIDEO){
            if(main||!span(q->video_path,r->fields->opening_video)||!span(q->after_video,r->fields->main_menu))return fail(r);
            object=&r->session->opening;
        }else{
            if(!main||!span(q->type,r->fields->main_menu))return fail(r);
            object=main;
        }
    }
    MarvelStage01NativeBootContextInfo*c=r->records+r->count++;
    *c=(MarvelStage01NativeBootContextInfo){.type=q->type,.actual_source_object=object,.kind=q->target,
        .id=++*r->serial,.ticket=q->ticket,.worker=worker,.registered=true};
    r->current=c;*out=c->id;return true;
}
bool marvel_stage01_native_boot_registry_owns_registered(void*u,MarvelSourceBootKind k,uint64_t id,uint64_t t){
    MarvelStage01NativeBootRegistry*r=u;MarvelStage01NativeBootContextInfo*c=current(r,id);
    if(!c||!t||c->kind!=k||c->ticket!=t||!c->actual_source_object)return false;
    if(k==MARVEL_BOOT_LOGO)return c->actual_source_object==&r->session->logo;
    if(k==MARVEL_BOOT_VIDEO)return c->actual_source_object==&r->session->opening;
    return k==MARVEL_BOOT_MAIN&&c->actual_source_object!=&r->session->logo&&c->actual_source_object!=&r->session->opening;
}
bool marvel_stage01_native_boot_registry_owns_loaded(void*u,MarvelSourceBootKind k,uint64_t id,uint64_t t){
    MarvelStage01NativeBootRegistry*r=u;MarvelStage01NativeBootContextInfo*c=current(r,id);
    return c&&c->loaded&&c->base_init==1&&c->base_reset==1&&!c->base_uninit&&c->source_load==1&&c->regain_focus==1&&
        marvel_stage01_native_boot_registry_owns_registered(r,k,id,t);
}
bool marvel_stage01_native_boot_registry_owns_context(void*u,MarvelSourceBootKind k,uint64_t id){
    MarvelStage01NativeBootRegistry*r=u;MarvelStage01NativeBootContextInfo*c=current(r,id);
    return c&&marvel_stage01_native_boot_registry_owns_registered(r,k,id,c->ticket);
}
bool marvel_stage01_native_boot_registry_owns_global(void*u,const MarvelSourceBootFrontendFields*f,MarvelCookedBytes engine,uint64_t g){
    MarvelStage01NativeBootRegistry*r=u;return live(r)&&r->fields==f&&span(r->engine,engine)&&r->generation==g;
}
bool marvel_stage01_native_boot_registry_owns_fields(void*u,const MarvelSourceBootFrontendFields*f){
    MarvelStage01NativeBootRegistry*r=u;return live(r)&&r->fields==f;
}
bool marvel_stage01_native_boot_registry_owns_initial(void*u,uint64_t id,uint64_t t){
    MarvelStage01NativeBootRegistry*r=u;MarvelStage01NativeBootContextInfo*c=current(r,id);
    return c&&r->count==1&&loader(r,c)&&marvel_stage01_native_boot_registry_owns_registered(r,MARVEL_BOOT_LOGO,id,t);
}
bool marvel_stage01_native_boot_registry_owns_transition(void*u,MarvelSourceBootKind from,uint64_t old,MarvelSourceBootKind to,uint64_t id,uint64_t t){
    MarvelStage01NativeBootRegistry*r=u;MarvelStage01NativeBootContextInfo*c=current(r,id);
    if(!c||r->count<2||!loader(r,c)||!marvel_stage01_native_boot_registry_owns_registered(r,to,id,t))return false;
    const MarvelStage01NativeBootContextInfo*prior=c-1;
    return prior->retired&&prior->kind==from&&prior->id==old&&to==(MarvelSourceBootKind)(from+1);
}
bool marvel_stage01_native_boot_registry_owns_tick(void*u,uint64_t id,uint64_t visit,float dt){
    MarvelStage01NativeBootRegistry*r=u;MarvelStage01NativeBootContextInfo*c=current(r,id);
    return c&&c->loaded&&!c->base_uninit&&r->manager->current==id&&r->manager->current_kind==c->kind&&
       r->manager->ticking&&r->manager->last_visit==visit&&!r->manager->worker&&isfinite(dt)&&dt>=0;
}
bool marvel_stage01_native_boot_registry_base_init(void*u,uint64_t id){
    MarvelStage01NativeBootRegistry*r=u;MarvelStage01NativeBootContextInfo*c=current(r,id);
    /* Original Context.Init literal ret; record actual reached base visit
     * on source native class, not synthetic full subtype completion. */
    if(!c||!loader(r,c)||c->base_init||c->loaded)return fail(r);
    c->base_init=1;return true;
}
bool marvel_stage01_native_boot_registry_base_reset(void*u,uint64_t id){
    MarvelStage01NativeBootRegistry*r=u;MarvelStage01NativeBootContextInfo*c=current(r,id);
    /* Original Context.Reset literal ret. Video reaches during exact
     * source driver; Logo inherits Reset after its Init. */
    if(!c||!loader(r,c)||c->base_init!=1||c->base_reset||c->loaded)return fail(r);
    c->base_reset=1;return true;
}
bool marvel_stage01_native_boot_registry_base_tick(void*u,uint64_t id,float dt){
    MarvelStage01NativeBootRegistry*r=u;MarvelStage01NativeBootContextInfo*c=current(r,id);
    if(!c||!marvel_stage01_native_boot_registry_owns_tick(r,id,r->manager->last_visit,dt)||c->base_tick==UINT32_MAX)return fail(r);
    ++c->base_tick;return true; /* exact Context.Tick literal ret */
}
bool marvel_stage01_native_boot_registry_base_uninit(void*u,uint64_t id){
    MarvelStage01NativeBootRegistry*r=u;MarvelStage01NativeBootContextInfo*c=current(r,id);
    if(!c||!c->loaded||c->base_uninit||!r->manager->request_pending||!r->manager->worker||
       r->manager->next.source_context!=id||!r->ops->owns_actual_loader_worker(r->ops->ctx,r->manager->worker,&r->manager->next)||
       !r->ops->source_network_set_channel(r->ops->ctx,255))return fail(r);
    c->base_uninit=1;return true; /* exact Context.Uninit Network SetChannel(255), not guessed no-op */
}
bool marvel_stage01_native_boot_registry_enter_main(void*u,uint64_t id,uint64_t ticket,MarvelCookedBytes type){
    MarvelStage01NativeBootRegistry*r=u;MarvelStage01NativeBootContextInfo*c=current(r,id);
    if(!c||!loader(r,c)||c->kind!=MARVEL_BOOT_MAIN||c->ticket!=ticket||!span(type,r->fields->main_menu)||
       !r->ops->enter_actual_main(r->ops->ctx,id,ticket,type,c->actual_source_object)||
       !r->ops->owns_actual_main_ready(r->ops->ctx,id,c->actual_source_object))return fail(r);
    return true;
}
bool marvel_stage01_native_boot_registry_finish_load(MarvelStage01NativeBootRegistry*r,uint64_t id){
    MarvelStage01NativeBootContextInfo*c=current(r,id);
    if(!c||!loader(r,c)||c->loaded||c->source_load||c->regain_focus)return fail(r);
    MarvelStage01NativeBootSession*s=r->session;
    if(!s->prepared||s->failed||s->context!=id||s->kind!=c->kind)return fail(r);
    if(c->kind==MARVEL_BOOT_LOGO){
        if(!s->logo.live||s->logo.failed||s->logo.context!=id||!s->logo_visual||!s->logo_visual->prepared||
            s->logo_visual->failed||s->logo_visual->loads!=1||c->base_init!=1||c->base_reset||
            !marvel_stage01_native_boot_registry_base_reset(r,id))return fail(r);
    }else if(c->kind==MARVEL_BOOT_VIDEO){
        if(!s->opening.live||s->opening.failed||s->opening.context!=id||s->opening.phase!=MARVEL_VIDEO_IDLE||
            !s->video.prepared||s->video.failed||c->base_init!=1||c->base_reset!=1)return fail(r);
    }else if(!s->main_entered||!r->ops->owns_actual_main_ready(r->ops->ctx,id,c->actual_source_object)||
        c->base_init!=1||c->base_reset!=1)return fail(r);
    /* Original source class Logo/Video inherit literal-ret Context.Load
     * and Context.RegainFocus. Main actual provider owns full counterparts. */
    c->source_load=1;c->regain_focus=1;c->loaded=true;return true;
}
bool marvel_stage01_native_boot_registry_fade_in(void*u,uint64_t id){
    MarvelStage01NativeBootRegistry*r=u;MarvelStage01NativeBootContextInfo*c=current(r,id);
    if(!c||!c->loaded||c->context_fade_in||r->manager->current!=id||r->manager->loading_state!=4)return fail(r);
    if(c->kind==MARVEL_BOOT_MAIN&&!r->ops->main_context_fade_in(r->ops->ctx,id,c->actual_source_object))return fail(r);
    c->context_fade_in=1;return true; /* inherited literal-ret for Logo/Video */
}
bool marvel_stage01_native_boot_registry_retire(MarvelStage01NativeBootRegistry*r,uint64_t id){
    MarvelStage01NativeBootContextInfo*c=current(r,id);
    if(!c||!c->loaded||c->base_uninit!=1||c->kind==MARVEL_BOOT_MAIN||
       (c->kind==MARVEL_BOOT_LOGO?!r->session->logo_retired:!r->session->video_retired)||
       !r->ops->source_context_content_retired(r->ops->ctx,c->kind,id,c->actual_source_object))return fail(r);
    c->registered=false;c->retired=true;r->current=NULL;return true;
}
bool marvel_stage01_native_boot_registry_draw_base(void*u,uint64_t id,const uint8_t rgba[4]){
    MarvelStage01NativeBootRegistry*r=u;MarvelStage01NativeBootContextInfo*c=current(r,id);
    return c&&c->loaded&&!c->base_uninit&&rgba&&r->manager->current==id&&!r->manager->worker&&r->ops->draw_context_clear(r->ops->ctx,id,rgba);
}
