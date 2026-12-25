/* Host contract fixture only: actual SDL threads and source ordering logic.
 * No actual original game content, source service readiness or native boot. */
#include "marvel_stage01_source_preload_worker.h"
#include <SDL_timer.h>
#include <assert.h>
#include <stdio.h>
typedef struct Fixture{
    MarvelSourcePreloadOwner owner;
    SDL_atomic_t json,pool,attack,spawn,release_failure;
    bool fail_character_visit;
    SDL_mutex *proof_lock;
    SDL_atomic_t holding_source,proof_entered;
    SDL_threadID holding_thread;
} Fixture;
static bool owns(void*u,uint64_t m,uint64_t g){return u&&m==4&&g==7;}
static bool inventory(void*u,const MarvelOriginalPreloadRole*r,size_t n){
    assert(u&&n==4&&r[0]==MARVEL_PRELOAD_GAME_INFO&&r[1]==MARVEL_PRELOAD_ATTACK_LIST&&
        r[2]==MARVEL_PRELOAD_CHARACTER_MANAGER&&r[3]==MARVEL_PRELOAD_SPAWN_SEQUENCE_LIST);return true;
}
static bool enter(void*u,const MarvelSourcePreloadWorker*w,bool type){
    assert(u&&w->id&&w->native_thread==SDL_ThreadID()&&type==(w->role<=MARVEL_PRELOAD_GAME_INFO));return true;
}
static bool worker(void*u,const MarvelSourcePreloadWorker*w){return u&&w->owner==&((Fixture*)u)->owner&&w->native_thread==SDL_ThreadID()&&w->id;}
static bool singleton(void*u,MarvelOriginalPreloadRole r,bool*out){
    Fixture*f=u;assert(r==MARVEL_PRELOAD_ATTACK_LIST||r==MARVEL_PRELOAD_SPAWN_SEQUENCE_LIST);
    *out=SDL_AtomicGet(r==MARVEL_PRELOAD_ATTACK_LIST?&f->attack:&f->spawn)!=0;return true;
}
static bool visit(void*u,const MarvelSourcePreloadWorker*w,size_t i,MarvelOriginalPreloadResult*r,uint64_t*receipt){
    Fixture*f=u;assert(worker(u,w));
    unsigned bits=(unsigned)SDL_AtomicGet(&f->owner.bits);
    if(f->fail_character_visit&&w->role==MARVEL_PRELOAD_CHARACTER_MANAGER){
        /* Host-only callback fixture: hold this actual native thread at
         * source visit, release intentional refusal after all threads
         * launched. Does not alter the production scheduler. */
        assert(i==0);
        while(!SDL_AtomicGet(&f->release_failure))SDL_Delay(1);
        return false;
    }
    if(w->role==MARVEL_PRELOAD_JSON){assert(i==0);SDL_Delay(12);SDL_AtomicSet(&f->json,1);}
    if(w->role==MARVEL_PRELOAD_POOL){assert(SDL_AtomicGet(&f->json)&&(bits&1));if(i==2)SDL_AtomicSet(&f->pool,1);}
    if(w->role==MARVEL_PRELOAD_GLOBAL_CONTENT)assert(SDL_AtomicGet(&f->json)&&(bits&1));
    if(w->role==MARVEL_PRELOAD_GAME_INFO)assert(SDL_AtomicGet(&f->pool)&&(bits&4));
    if(w->role==MARVEL_PRELOAD_ATTACK_LIST)assert(SDL_AtomicGet(&f->attack));
    if(w->role==MARVEL_PRELOAD_SPAWN_SEQUENCE_LIST)assert(SDL_AtomicGet(&f->spawn));
    size_t n=w->role==MARVEL_PRELOAD_AUDIO||w->role==MARVEL_PRELOAD_JSON?0:2;
    assert(i<=n);*r=i==n?MARVEL_PRELOAD_FINISHED:MARVEL_PRELOAD_ROW;
    *receipt=w->id*100+i+1;return true;
}
static bool result(void*u,const MarvelSourcePreloadWorker*w,size_t i,MarvelOriginalPreloadResult r,uint64_t rec){
    (void)r;return worker(u,w)&&rec==w->id*100+i+1;
}
static bool complete(void*u,const MarvelSourcePreloadWorker*w,size_t i,uint64_t rec){
    size_t n=w->role==MARVEL_PRELOAD_AUDIO||w->role==MARVEL_PRELOAD_JSON?0:2;
    Fixture*f=u;bool ok=f&&i==n&&rec==w->id*100+i+1;
    if(f&&f->proof_lock){
        /* This is the independent source-pool/content lock acquired by
         * actual ownership proof. It may be held by a different source
         * worker reading the original PreloadState getter. */
        if(SDL_ThreadID()!=f->holding_thread)SDL_AtomicSet(&f->proof_entered,1);
        if(SDL_LockMutex(f->proof_lock))return false;
        if(SDL_UnlockMutex(f->proof_lock))return false;
    }
    return ok;
}
static bool suspend(void*u,uint64_t m,bool b){(void)b;return u&&m==4;}
static int source_holder(void*u)
{
    Fixture*f=u;assert(!SDL_LockMutex(f->proof_lock));f->holding_thread=SDL_ThreadID();
    SDL_AtomicSet(&f->holding_source,1);
    while(!SDL_AtomicGet(&f->proof_entered))SDL_Delay(1);
    unsigned bits=0;assert(marvel_source_preload_read(&f->owner,&bits)&&bits==63);
    assert(!SDL_UnlockMutex(f->proof_lock));return 0;
}
static int independent_reader(void*u)
{
    Fixture*f=u;unsigned bits=0;assert(marvel_source_preload_read(&f->owner,&bits)&&bits==63);return 0;
}
static void test_source_lock_order(Fixture*f)
{
    /* Actual worker bits already published. Two real native host threads
     * establish the lock inversion schedule. Source holder must be able
     * to read PreloadState while reader verifies an immutable receipt. */
    assert((f->proof_lock=SDL_CreateMutex())!=NULL);
    SDL_Thread*a=SDL_CreateThread(source_holder,"source-holder",f);assert(a);
    while(!SDL_AtomicGet(&f->holding_source))SDL_Delay(1);
    SDL_Thread*b=SDL_CreateThread(independent_reader,"source-proof",f);assert(b);
    int ac=1,bc=1;SDL_WaitThread(a,&ac);SDL_WaitThread(b,&bc);assert(!ac&&!bc);
    SDL_DestroyMutex(f->proof_lock);f->proof_lock=NULL;
}
static void success(void){
    Fixture f={0};uint64_t serial=10;
    MarvelSourcePreloadOps ops={&f,owns,owns,inventory,enter,worker,singleton,visit,result,complete,suspend};
    assert(marvel_source_preload_prepare(&f.owner,&ops,4,7,&serial));
    assert(marvel_source_preload_start(&f.owner)&&marvel_source_preload_owns_start(&f.owner,11));
    unsigned bits=0,prior=0;
    for(unsigned i=0;i<100;++i){
        assert(marvel_source_preload_read(&f.owner,&bits)&&((bits&prior)==prior)&&!(bits&32));
        prior=bits;if((bits&31)==31)break;SDL_Delay(5);
    }
    assert((bits&31)==31&&!(bits&32));
    SDL_AtomicSet(&f.attack,1);SDL_AtomicSet(&f.spawn,1);
    for(unsigned i=0;i<100;++i){assert(marvel_source_preload_read(&f.owner,&bits));if(bits==63)break;SDL_Delay(5);}
    assert(bits==63&&marvel_source_preload_join(&f.owner,false));
    assert(marvel_source_preload_read(&f.owner,&bits)&&bits==63);
    for(unsigned i=0;i<MARVEL_PRELOAD_ROLE_COUNT;i++){
        MarvelSourcePreloadWorker*w=f.owner.workers+i;
        assert(SDL_AtomicGet(&w->started)&&SDL_AtomicGet(&w->finished)&&!SDL_AtomicGet(&w->failed));
        assert(SDL_AtomicGet(&w->diagnostic_phase)==100);
    }
    test_source_lock_order(&f);
    SDL_DestroyMutex(f.owner.lock);
}

static void actual_callback_refusal(void)
{
    Fixture f={.fail_character_visit=true};uint64_t serial=10;
    MarvelSourcePreloadOps ops={&f,owns,owns,inventory,enter,worker,singleton,visit,result,complete,suspend};
    assert(marvel_source_preload_prepare(&f.owner,&ops,4,7,&serial));
    assert(marvel_source_preload_start(&f.owner));
    MarvelSourcePreloadWorker *w=f.owner.workers+MARVEL_PRELOAD_CHARACTER_MANAGER;
    for(unsigned i=0;i<200&&SDL_AtomicGet(&w->diagnostic_phase)!=6;i++)SDL_Delay(1);
    assert(SDL_AtomicGet(&w->diagnostic_phase)==6&&SDL_AtomicGet(&w->started)&&!SDL_AtomicGet(&w->finished));
    SDL_AtomicSet(&f.release_failure,1);
    for(unsigned i=0;i<200&&!SDL_AtomicGet(&f.owner.failed);i++)SDL_Delay(1);
    assert(SDL_AtomicGet(&f.owner.failed)&&SDL_AtomicGet(&w->failed)&&!SDL_AtomicGet(&w->finished));
    assert(SDL_AtomicGet(&w->diagnostic_phase)==6);
    unsigned bits=0;assert(!marvel_source_preload_read(&f.owner,&bits));
    assert(!(SDL_AtomicGet(&f.owner.bits)&32));
    assert(marvel_source_preload_join(&f.owner,true));
    assert(SDL_AtomicGet(&w->diagnostic_phase)==6&&!w->completion_receipt&&!w->rows);
    for(unsigned i=0;i<MARVEL_PRELOAD_ROLE_COUNT;i++)assert(!f.owner.workers[i].thread);
    SDL_DestroyMutex(f.owner.lock);
}
int main(void)
{
    for(unsigned i=0;i<10;i++){success();actual_callback_refusal();}
    puts("host actual SDL worker scheduler: 10 complete paths and source-lock interleaves; 10 actual refused visits retain phase6 and no custom completion");
    return 0;
}
