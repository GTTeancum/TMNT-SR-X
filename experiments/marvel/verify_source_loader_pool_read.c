/* Host actual SDL scheduling and receipt contract fixture. No actual game
 * assets, native boot, accepted legal state or selected source gameplay. */
#include "marvel_stage01_source_preload_worker.h"
#include <SDL_timer.h>
#include <assert.h>
#include <stdio.h>
typedef struct Fixture {
    MarvelSourcePreloadOwner owner;
    SDL_threadID main,loader;
    SDL_atomic_t attack,spawn,hold_char,refuse_role;
    SDL_atomic_t reads[MARVEL_PRELOAD_ROLE_COUNT];
} Fixture;
static bool owner(void*u,uint64_t m,uint64_t g){return u&&m==4&&g==7;}
static bool types(void*u,const MarvelOriginalPreloadRole*r,size_t n)
{return u&&n==4&&r[0]==MARVEL_PRELOAD_GAME_INFO&&r[1]==MARVEL_PRELOAD_ATTACK_LIST&&r[2]==MARVEL_PRELOAD_CHARACTER_MANAGER&&r[3]==MARVEL_PRELOAD_SPAWN_SEQUENCE_LIST;}
static bool current(void*u,const MarvelSourcePreloadWorker*w)
{Fixture*f=u;return f&&w&&w->id&&w->owner==&f->owner&&w->native_thread==SDL_ThreadID();}
static bool enter(void*u,const MarvelSourcePreloadWorker*w,bool type)
{return current(u,w)&&type==(w->role<=MARVEL_PRELOAD_GAME_INFO);}
static bool singleton(void*u,MarvelOriginalPreloadRole r,bool*out)
{Fixture*f=u;assert(r==MARVEL_PRELOAD_ATTACK_LIST||r==MARVEL_PRELOAD_SPAWN_SEQUENCE_LIST);*out=SDL_AtomicGet(r==MARVEL_PRELOAD_ATTACK_LIST?&f->attack:&f->spawn)!=0;return true;}
static bool visit(void*u,const MarvelSourcePreloadWorker*w,size_t row,MarvelOriginalPreloadResult*r,uint64_t*id)
{
    Fixture*f=u;if(!current(u,w)||row)return false;
    if(w->role==MARVEL_PRELOAD_CHARACTER_MANAGER)
        while(SDL_AtomicGet(&f->hold_char)&&!SDL_AtomicGet(&f->owner.failed))SDL_Delay(1);
    if(SDL_AtomicGet(&f->owner.failed))return false;
    *r=MARVEL_PRELOAD_FINISHED;*id=w->id*100+1;return true;
}
static bool result(void*u,const MarvelSourcePreloadWorker*w,size_t row,MarvelOriginalPreloadResult r,uint64_t id)
{return current(u,w)&&!row&&r==MARVEL_PRELOAD_FINISHED&&id==w->id*100+1;}
static bool complete(void*u,const MarvelSourcePreloadWorker*w,size_t row,uint64_t id)
{
    Fixture*f=u;if(!f||row||id!=w->id*100+1)return false;
    if(SDL_ThreadID()==f->main||SDL_ThreadID()==f->loader){
        SDL_AtomicAdd(f->reads+w->role,1);
        if(SDL_AtomicGet(&f->refuse_role)==(int)w->role+1)return false;
    }
    return true;
}
static bool suspend(void*u,uint64_t m,bool v){(void)v;return u&&m==4;}
static void wait_pending(Fixture*f)
{
    for(unsigned i=0;i<2000;++i){
        if((SDL_AtomicGet(&f->owner.bits)&31)==31&&
           SDL_AtomicGet(&f->owner.workers[MARVEL_PRELOAD_GAME_INFO].finished))return;
        SDL_Delay(1);
    }
    assert(!"source pending bit timeout");
}
static void setup(Fixture*f,MarvelSourcePreloadOps*o,uint64_t*serial)
{
    f->main=SDL_ThreadID();SDL_AtomicSet(&f->hold_char,1);
    *o=(MarvelSourcePreloadOps){.ctx=f,.owns_context_manager=owner,.owns_start=owner,
        .owns_custom_inventory=types,.enter_worker=enter,.owns_worker=current,.read_singleton=singleton,
        .visit=visit,.owns_result=result,.owns_completed=complete,.owns_suspend_write=suspend};
    assert(marvel_source_preload_prepare(&f->owner,o,4,7,serial));
    assert(marvel_source_preload_start(&f->owner));wait_pending(f);
}
static void release(Fixture*f)
{
    SDL_AtomicSet(&f->hold_char,0);SDL_AtomicSet(&f->attack,1);SDL_AtomicSet(&f->spawn,1);
    for(unsigned i=0;i<2000&&SDL_AtomicGet(&f->owner.bits)!=63;++i)SDL_Delay(1);
    assert(SDL_AtomicGet(&f->owner.bits)==63);
}
static void pending_and_final(bool refuse_final)
{
    Fixture f={0};MarvelSourcePreloadOps ops;uint64_t serial=10;setup(&f,&ops,&serial);
    /* An unrelated completed GameInfo current proof may be expensive or
     * unavailable while another source worker owns a different AddPool.
     * Pending original state is historical atomic bits; no bit32/full
     * authority appears. Pool bit4 current independent proof still runs. */
    SDL_AtomicSet(&f.refuse_role,MARVEL_PRELOAD_GAME_INFO+1);
    unsigned bits=0;
    for(unsigned i=0;i<16;++i)assert(marvel_source_preload_read_original_state(&f.owner,&bits)&&bits==31);
    for(unsigned i=0;i<MARVEL_PRELOAD_ROLE_COUNT;++i)
        assert(SDL_AtomicGet(f.reads+i)==(i==MARVEL_PRELOAD_POOL?16:0));
    if(!refuse_final)SDL_AtomicSet(&f.refuse_role,0);
    release(&f);
    if(refuse_final){
        assert(!marvel_source_preload_read_original_state(&f.owner,&bits));
        assert(SDL_AtomicGet(&f.owner.failed)&&SDL_AtomicGet(f.reads+MARVEL_PRELOAD_GAME_INFO)==1);
        assert(marvel_source_preload_join(&f.owner,true));
    }else{
        assert(marvel_source_preload_read_original_state(&f.owner,&bits)&&bits==63);
        for(unsigned i=0;i<MARVEL_PRELOAD_ROLE_COUNT;++i)
            assert(SDL_AtomicGet(f.reads+i)==(i==MARVEL_PRELOAD_POOL?17:1));
        assert(marvel_source_preload_join(&f.owner,false));
    }
    SDL_DestroyMutex(f.owner.lock);
}
typedef struct LoaderRead {
    Fixture *fixture; bool result; unsigned bits;
} LoaderRead;
static int loader(void*u)
{
    LoaderRead*q=u;q->fixture->loader=SDL_ThreadID();
    q->result=marvel_source_preload_read_loader_pool(&q->fixture->owner,&q->bits);
    return 0;
}
static LoaderRead run_loader(Fixture*f)
{
    LoaderRead q={.fixture=f};SDL_Thread*t=SDL_CreateThread(loader,"Context Loader",&q);
    assert(t);int status=-1;SDL_WaitThread(t,&status);assert(status==0&&f->loader);
    return q;
}
static void loader_final_and_strict(bool refuse_pool)
{
    Fixture f={0};MarvelSourcePreloadOps ops;uint64_t serial=10;setup(&f,&ops,&serial);
    release(&f);
    /* Genuine actual current worker deposits all63 before source loader;
     * unrelated mutable leaf may phase-transition. Source Loader only
     * depends on exact pool worker bit+proof. Main strict state still
     * rejects the unrelated refused current leaf. */
    SDL_AtomicSet(&f.refuse_role,(refuse_pool?MARVEL_PRELOAD_POOL:MARVEL_PRELOAD_CHARACTER_MANAGER)+1);
    LoaderRead q=run_loader(&f);
    assert(SDL_AtomicGet(f.reads+MARVEL_PRELOAD_POOL)==1);
    for(unsigned i=0;i<MARVEL_PRELOAD_ROLE_COUNT;++i)
        if(i!=MARVEL_PRELOAD_POOL)assert(SDL_AtomicGet(f.reads+i)==0);
    if(refuse_pool){
        assert(!q.result&&SDL_AtomicGet(&f.owner.failed));
        assert(SDL_AtomicGet(&f.owner.diagnostic_read_failed_role)==MARVEL_PRELOAD_POOL+1);
    }else{
        assert(q.result&&q.bits==63&&!SDL_AtomicGet(&f.owner.failed));
        unsigned bits=0;assert(!marvel_source_preload_read_original_state(&f.owner,&bits));
        assert(!bits&&SDL_AtomicGet(&f.owner.failed));
        assert(SDL_AtomicGet(&f.owner.diagnostic_read_failed_role)==MARVEL_PRELOAD_CHARACTER_MANAGER+1);
    }
    assert(marvel_source_preload_join(&f.owner,true));SDL_DestroyMutex(f.owner.lock);
}
static void actual_pool_refusal(void)
{
    Fixture f={0};MarvelSourcePreloadOps ops;uint64_t serial=10;setup(&f,&ops,&serial);
    SDL_AtomicSet(&f.refuse_role,MARVEL_PRELOAD_POOL+1);
    unsigned bits=0;assert(!marvel_source_preload_read_original_state(&f.owner,&bits));
    assert(SDL_AtomicGet(&f.owner.failed)&&SDL_AtomicGet(f.reads+MARVEL_PRELOAD_POOL)==1);
    assert(!(SDL_AtomicGet(&f.owner.bits)&32));
    assert(marvel_source_preload_join(&f.owner,true));SDL_DestroyMutex(f.owner.lock);
}
int main(void)
{
    for(unsigned i=0;i<10;++i){pending_and_final(false);pending_and_final(true);actual_pool_refusal();loader_final_and_strict(false);loader_final_and_strict(true);}
    puts("PASS 50 real SDL scheduler fixture paths: source loader reads exact published bits and pool4 at63, main all63 still requires every current proof, refused pool4/final source receipt fails with role diagnostic.");
    return 0;
}
