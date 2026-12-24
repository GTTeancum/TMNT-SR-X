#include "marvel_stage01_source_preload_worker.h"
#include <SDL_timer.h>
#include <string.h>
static const unsigned sourcebits[5]={2,1,16,4,8};
static const char*const names[MARVEL_PRELOAD_ROLE_COUNT]={
    "Preload: PreloadAudio","Preload: CacheJsonFiles","Preload: CacheReflectionInfo",
    "Preload: PreloadPoolObjects","Preload: LoadGlobalContent","Preload: GameInfoPreloadables",
    "Preload: AttackListPreload","Preload: CharacterManagerPreload","Preload: SpawnSequenceListPreload"};
static const MarvelOriginalPreloadRole custom[]={MARVEL_PRELOAD_GAME_INFO,MARVEL_PRELOAD_ATTACK_LIST,
    MARVEL_PRELOAD_CHARACTER_MANAGER,MARVEL_PRELOAD_SPAWN_SEQUENCE_LIST};
static bool failed(MarvelSourcePreloadOwner*o){return !o||SDL_AtomicGet(&o->failed)!=0;}
static bool fail(MarvelSourcePreloadOwner*o){if(o)SDL_AtomicSet(&o->failed,1);return false;}
static bool live(MarvelSourcePreloadOwner*o){return o&&o->prepared&&!failed(o)&&o->ops&&
    o->ops->owns_context_manager(o->ops->ctx,o->manager,o->generation);}
static bool wait_bit(MarvelSourcePreloadOwner*o,unsigned bit)
{
    while(!failed(o)&&!(SDL_AtomicGet(&o->bits)&(int)bit))SDL_Delay(10);
    return live(o);
}
static bool wait_suspended(MarvelSourcePreloadOwner*o,unsigned ms)
{
    while(!failed(o)&&SDL_AtomicGet(&o->suspended))SDL_Delay(ms);
    return live(o);
}
static bool singleton(MarvelSourcePreloadWorker*w)
{
    MarvelSourcePreloadOwner*o=w->owner;bool have=false;
    do{
        if(!live(o)||!o->ops->read_singleton(o->ops->ctx,w->role,&have))return false;
        if(!have)SDL_Delay(100);
    }while(!have);
    return true;
}
static bool deposit(MarvelSourcePreloadWorker*w)
{
    MarvelSourcePreloadOwner*o=w->owner;
    if(!live(o)||SDL_LockMutex(o->lock))return false;
    bool ok=!failed(o);
    if(ok){
        SDL_AtomicSet(&w->finished,1);
        unsigned bit=w->role<5?sourcebits[w->role]:0;
        if(w->role>=5){
            bool all=true;for(unsigned i=5;i<MARVEL_PRELOAD_ROLE_COUNT;++i)
                all=all&&SDL_AtomicGet(&o->workers[i].finished);
            if(all)bit=32;
        }
        SDL_AtomicSet(&o->bits,SDL_AtomicGet(&o->bits)|(int)bit);
    }
    if(SDL_UnlockMutex(o->lock))ok=false;
    return ok;
}
static bool execute(MarvelSourcePreloadWorker*w)
{
    MarvelSourcePreloadOwner*o=w->owner;const MarvelSourcePreloadOps*p=o->ops;
    const bool source_type2=w->role<=MARVEL_PRELOAD_GLOBAL_CONTENT||w->role==MARVEL_PRELOAD_GAME_INFO;
    if(!live(o)||!w->native_thread||w->native_thread!=SDL_ThreadID()||
        !p->enter_worker(p->ctx,w,source_type2)||!p->owns_worker(p->ctx,w))return false;
    if((w->role==MARVEL_PRELOAD_POOL||w->role==MARVEL_PRELOAD_GLOBAL_CONTENT)&&!wait_bit(o,1))return false;
    if(w->role==MARVEL_PRELOAD_GAME_INFO&&!wait_bit(o,4))return false;
    if((w->role==MARVEL_PRELOAD_ATTACK_LIST||w->role==MARVEL_PRELOAD_SPAWN_SEQUENCE_LIST)&&!singleton(w))return false;
    while(live(o)&&p->owns_worker(p->ctx,w)){
        /* Source pool enumerator moves first then waits before subsequent
         * MoveNext; Reflection/global names wait before each source row. */
        if(w->role==MARVEL_PRELOAD_POOL&&w->rows&&!wait_suspended(o,10))return false;
        if((w->role==MARVEL_PRELOAD_REFLECTION||w->role==MARVEL_PRELOAD_GLOBAL_CONTENT)&&!wait_suspended(o,50))return false;
        MarvelOriginalPreloadResult res;uint64_t receipt=0;
        if(!p->visit(p->ctx,w,w->rows,&res,&receipt)||!receipt||
            (res!=MARVEL_PRELOAD_ROW&&res!=MARVEL_PRELOAD_FINISHED)||
            !p->owns_result(p->ctx,w,w->rows,res,receipt))return false;
        if(res==MARVEL_PRELOAD_FINISHED){
            if(!p->owns_completed(p->ctx,w,w->rows,receipt))return false;
            w->completion_receipt=receipt;return deposit(w);
        }
        /* Actual single visits (Audio.Init and CacheJsonFiles) must return
         * the independently verified completion, not arbitrary row loops. */
        if(w->role==MARVEL_PRELOAD_AUDIO||w->role==MARVEL_PRELOAD_JSON||w->rows==SIZE_MAX)return false;
        ++w->rows;
    }
    return false;
}
static int worker(void*ctx)
{
    MarvelSourcePreloadWorker*w=ctx;w->native_thread=SDL_ThreadID();SDL_AtomicSet(&w->started,1);
    if(execute(w))return 0;
    SDL_AtomicSet(&w->failed,1);fail(w->owner);return 1;
}
bool marvel_source_preload_prepare(MarvelSourcePreloadOwner*o,const MarvelSourcePreloadOps*p,uint64_t manager,uint64_t generation,uint64_t*serial)
{
    if(!o||o->prepared||!p||!manager||!generation||!serial||!p->owns_context_manager||!p->owns_start||
        !p->owns_custom_inventory||!p->enter_worker||!p->owns_worker||!p->read_singleton||
        !p->visit||!p->owns_result||!p->owns_completed||!p->owns_suspend_write||
        !p->owns_context_manager(p->ctx,manager,generation))return false;
    o->ops=p;o->manager=manager;o->generation=generation;o->serial=serial;o->lock=SDL_CreateMutex();
    if(!o->lock)return fail(o);
    o->prepared=true;return true;
}
bool marvel_source_preload_start(MarvelSourcePreloadOwner*o)
{
    if(!live(o)||o->starting||o->started||SDL_AtomicGet(&o->bits)||
        *o->serial>UINT64_MAX-MARVEL_PRELOAD_ROLE_COUNT||
        !o->ops->owns_start(o->ops->ctx,o->manager,o->generation)||
        !o->ops->owns_custom_inventory(o->ops->ctx,custom,sizeof custom/sizeof*custom))return fail(o);
    o->starting=true;
    /* Allocate stable identities before thread creation. The actual bit32
     * can publish only after all four registered source custom workers,
     * even if a fast native worker finishes during launch. */
    for(unsigned i=0;i<MARVEL_PRELOAD_ROLE_COUNT;++i){MarvelSourcePreloadWorker*w=o->workers+i;
        w->owner=o;w->role=(MarvelOriginalPreloadRole)i;w->id=++*o->serial;}
    for(unsigned i=0;i<MARVEL_PRELOAD_ROLE_COUNT;++i){
        MarvelSourcePreloadWorker*w=o->workers+i;
        if(failed(o)||!(w->thread=SDL_CreateThread(worker,names[i],w)))return fail(o);
    }
    o->starting=false;o->started=true;return true;
}
bool marvel_source_preload_owns_start(MarvelSourcePreloadOwner*o,uint64_t receipt)
{
    if(!live(o)||!o->started||o->starting||receipt!=o->workers[0].id)return false;
    for(unsigned i=0;i<MARVEL_PRELOAD_ROLE_COUNT;++i)if(!o->workers[i].id||(!o->joined&&!o->workers[i].thread))return false;
    return true;
}
bool marvel_source_preload_read(void*ctx,unsigned*out)
{
    MarvelSourcePreloadOwner*o=ctx;if(!live(o)||!out||!o->started||SDL_LockMutex(o->lock))return false;
    const unsigned bits=(unsigned)SDL_AtomicGet(&o->bits);
    unsigned exact=0;bool custom_done=true,ok=true;
    for(unsigned i=0;i<MARVEL_PRELOAD_ROLE_COUNT;++i){
        MarvelSourcePreloadWorker*w=o->workers+i;
        if(SDL_AtomicGet(&w->finished)){
            if(!w->completion_receipt||!o->ops->owns_completed(o->ops->ctx,w,w->rows,w->completion_receipt)){ok=false;break;}
            if(i<5)exact|=sourcebits[i];
        }else if(i>=5)custom_done=false;
    }
    if(custom_done)exact|=32;
    if(SDL_UnlockMutex(o->lock))ok=false;
    if(!ok||exact!=bits)return fail(o);
    *out=bits;return true;
}
bool marvel_source_preload_suspend(MarvelSourcePreloadOwner*o,bool value)
{
    if(!live(o)||!o->started||!!SDL_AtomicGet(&o->suspended)==value||
        !o->ops->owns_suspend_write(o->ops->ctx,o->manager,value))return fail(o);
    SDL_AtomicSet(&o->suspended,value?1:0);return true;
}
bool marvel_source_preload_join(MarvelSourcePreloadOwner*o,bool abort_failed)
{
    if(!o||!o->prepared||o->joined)return false;
    if(abort_failed)fail(o);
    if(!abort_failed&&SDL_AtomicGet(&o->bits)!=63)return false;
    bool ok=!failed(o);
    for(unsigned i=0;i<MARVEL_PRELOAD_ROLE_COUNT;++i){
        MarvelSourcePreloadWorker*w=o->workers+i;
        if(w->thread){int rc=1;SDL_WaitThread(w->thread,&rc);w->thread=NULL;if(rc)ok=false;}
    }
    o->joined=true;return abort_failed?true:ok;
}
