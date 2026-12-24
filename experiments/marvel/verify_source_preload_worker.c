/* Host contract fixture only: actual SDL threads and source ordering logic.
 * No actual original game content, source service readiness or native boot. */
#include "marvel_stage01_source_preload_worker.h"
#include <SDL_timer.h>
#include <assert.h>
typedef struct Fixture{
    MarvelSourcePreloadOwner owner;
    SDL_atomic_t json,pool,attack,spawn;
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
    return u&&i==n&&rec==w->id*100+i+1;
}
static bool suspend(void*u,uint64_t m,bool b){(void)b;return u&&m==4;}
int main(void){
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
    SDL_DestroyMutex(f.owner.lock);return 0;
}
