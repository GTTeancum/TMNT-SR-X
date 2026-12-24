#include "marvel_stage01_native_boot_load_worker.h"
#include <limits.h>
#include <string.h>
static bool fail(MarvelStage01NativeBootLoadWorker*w){if(w)w->failed=true;return false;}
static int load(void*ctx){
    MarvelStage01NativeBootLoadWorker*w=ctx;
    uint64_t id=0;const MarvelStage01NativeBootLoadOps*o=w->ops;
    bool ok=o&&w->worker_tls&&!SDL_TLSSet(w->worker_tls,w,NULL)&&w->worker&&w->request.ticket&&o->owns_actual_request(o->ctx,&w->request)&&
        o->load_original_context(o->ctx,&w->request,w->worker,&id)&&id&&id!=w->request.source_context&&
        o->owns_actual_registered(o->ctx,w->request.target,id,w->request.ticket);
    /* Single publication from actual native worker. SDL atomic barrier +
     * SDL_WaitThread on main before reading actual ContextInfo identity. */
    w->actual_context=ok?id:0;
    if(w->worker_tls)SDL_TLSSet(w->worker_tls,NULL,NULL);
    SDL_AtomicSet(&w->status,ok?2:3);return ok?0:1;
}
bool marvel_stage01_native_boot_load_prepare(MarvelStage01NativeBootLoadWorker*w,
    const MarvelStage01NativeBootLoadOps*o,uint64_t*serial){
    if(!w||w->prepared||w->failed||!o||!serial||!o->owns_actual_request||
       !o->load_original_context||!o->owns_actual_registered||!o->tick_cutscene_finished)return false;
    SDL_TLSID tls=SDL_TLSCreate();if(!tls)return false;
    *w=(MarvelStage01NativeBootLoadWorker){.ops=o,.serial=serial,.worker_tls=tls,.prepared=true};
    SDL_AtomicSet(&w->status,0);return true;
}
bool marvel_stage01_native_boot_load_begin(void*ctx,const MarvelBootContextRequest*q,uint64_t*out){
    MarvelStage01NativeBootLoadWorker*w=ctx;
    if(!w||!w->prepared||w->failed||!q||!q->ticket||!out||*out||w->thread||!w->serial||
       *w->serial==UINT64_MAX||w->completed==UINT_MAX||
       (w->worker&&(!w->joined||!w->finished))||!w->ops->owns_actual_request(w->ops->ctx,q))return false;
    w->request=*q;w->actual_context=0;w->joined=false;w->finished=false;
    /* Original assigns loading-thread field before Thread.Start. Publish
     * actual source worker lifetime ID before starting actual SDL thread;
     * the worker can immediately bind its real registered ContextInfo. */
    w->worker=++*w->serial;*out=w->worker;
    SDL_AtomicSet(&w->status,1);
    w->thread=SDL_CreateThread(load,"Context Loader",w);
    if(!w->thread){SDL_AtomicSet(&w->status,3);w->worker=0;*out=0;return fail(w);}
    return true;
}
bool marvel_stage01_native_boot_load_observe(void*ctx,uint64_t id,MarvelBootContextLoadObservation*out){
    MarvelStage01NativeBootLoadWorker*w=ctx;
    if(!w||!w->prepared||w->failed||!id||id!=w->worker||!out||!w->ops)return false;
    int state=SDL_AtomicGet(&w->status);
    if(state==1){if(w->joined||!w->thread)return fail(w);
        *out=(MarvelBootContextLoadObservation){.worker=id,.alive=true};return true;}
    if(state!=2&&state!=3)return fail(w);
    if(!w->joined){
        if(!w->thread)return fail(w);
        int result=-1;SDL_WaitThread(w->thread,&result);w->thread=NULL;w->joined=true;
        if(result||state!=2)return fail(w);
    }
    if(state!=2||!w->actual_context||!w->ops->owns_actual_registered(w->ops->ctx,w->request.target,w->actual_context,w->request.ticket))return fail(w);
    if(!w->finished){
        bool finished=false;
        if(!w->ops->tick_cutscene_finished(w->ops->ctx,w->actual_context,&finished))return fail(w);
        if(finished){w->finished=true;++w->completed;}
    }
    *out=(MarvelBootContextLoadObservation){.worker=id,.actual_context=w->actual_context,.stopped=true,
        .source_tick_cutscene_finished=w->finished};return true;
}
bool marvel_stage01_native_boot_load_on_worker(void*u,uint64_t id,const MarvelBootContextRequest*q){
    MarvelStage01NativeBootLoadWorker*w=u;
    /* TLS comparison first: main thread cannot read concurrent worker
     * mutable source state or impersonate actual worker execution. */
    return w&&w->worker_tls&&SDL_TLSGet(w->worker_tls)==w&&SDL_AtomicGet(&w->status)==1&&
        w->prepared&&!w->failed&&id&&id==w->worker&&q&&q->ticket==w->request.ticket&&
        q->target==w->request.target&&q->source_context==w->request.source_context;
}
bool marvel_stage01_native_boot_load_release(MarvelStage01NativeBootLoadWorker*w){
    if(!w||!w->prepared||w->thread||(w->worker&&!w->joined))return false;
    memset(w,0,sizeof *w);return true;
}
