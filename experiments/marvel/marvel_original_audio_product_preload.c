#include "marvel_original_audio_product_preload.h"
static bool source(const MarvelOriginalAudioProductPreload*p,uint64_t*id)
{
    return p&&p->prepared&&p->audio&&p->workers&&p->workers->prepared&&p->workers->generation==p->audio->generation&&
      !SDL_AtomicGet(&p->workers->failed)&&p->read_actual_manager_identity(p->ctx,p->audio,id)&&*id;
}
bool marvel_original_audio_product_preload_prepare(MarvelOriginalAudioProductPreload*p,MarvelOriginalAudioInitOwner*a,MarvelSourcePreloadOwner*w,void*ctx,
    bool(*read)(void*,const MarvelOriginalAudioInitOwner*,uint64_t*))
{
    if(!p||p->prepared||!a||!w||!read)return false;
    *p=(MarvelOriginalAudioProductPreload){.audio=a,.workers=w,.ctx=ctx,.read_actual_manager_identity=read,.prepared=true};return true;
}
bool marvel_original_audio_product_preload_current(void*u,const MarvelOriginalAudioInitOwner*a)
{
    MarvelOriginalAudioProductPreload*p=u;uint64_t id=0;
    if(!source(p,&id)||p->audio!=a||p->completion||!p->workers->ops||!p->workers->ops->owns_worker)return false;
    const MarvelSourcePreloadWorker*w=p->workers->workers+MARVEL_PRELOAD_AUDIO;
    return w->owner==p->workers&&w->role==MARVEL_PRELOAD_AUDIO&&w->id&&w->native_thread==SDL_ThreadID()&&
       SDL_AtomicGet((SDL_atomic_t*)&w->started)&&!SDL_AtomicGet((SDL_atomic_t*)&w->finished)&&!SDL_AtomicGet((SDL_atomic_t*)&w->failed)&&
       w->rows==0&&!w->completion_receipt&&p->workers->ops->owns_worker(p->workers->ops->ctx,w);
}
bool marvel_original_audio_product_preload_init(void*u,uint64_t*out)
{
    MarvelOriginalAudioProductPreload*p=u;uint64_t id=0;
    if(!out||!source(p,&id)||!marvel_original_audio_product_preload_current(p,p->audio)||
       !marvel_original_audio_init_worker(p->audio)||!marvel_original_audio_init_owns(p->audio))return false;
    uint64_t current=0;if(!source(p,&current)||current!=id)return false;
    p->actual_worker=p->workers->workers[MARVEL_PRELOAD_AUDIO].id;p->completion=id;*out=id;return true;
}
bool marvel_original_audio_product_preload_owns(void*u,uint64_t id)
{
    MarvelOriginalAudioProductPreload*p=u;uint64_t now=0;
    if(!id||!source(p,&now)||id!=now||id!=p->completion||!p->actual_worker||!marvel_original_audio_init_owns(p->audio))return false;
    const MarvelSourcePreloadWorker*w=p->workers->workers+MARVEL_PRELOAD_AUDIO;
    return w->owner==p->workers&&w->role==MARVEL_PRELOAD_AUDIO&&w->id==p->actual_worker&&
       SDL_AtomicGet((SDL_atomic_t*)&w->started)&&!SDL_AtomicGet((SDL_atomic_t*)&w->failed);
}
