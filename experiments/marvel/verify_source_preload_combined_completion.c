#include "marvel_stage01_source_preload_worker.h"
#include <SDL_timer.h>
#include <assert.h>
#include <stdio.h>
typedef struct Fixture {
    MarvelSourcePreloadOwner o;
    SDL_threadID main;
    SDL_atomic_t visits[MARVEL_PRELOAD_ROLE_COUNT],results[MARVEL_PRELOAD_ROLE_COUNT],strict_worker[MARVEL_PRELOAD_ROLE_COUNT],
        strict_reader[MARVEL_PRELOAD_ROLE_COUNT],combined[MARVEL_PRELOAD_ROLE_COUNT],reject_role;
} Fixture;
static bool owner(void*u,uint64_t id,uint64_t g){return u&&id==10&&g==20;}
static bool types(void*u,const MarvelOriginalPreloadRole*r,size_t n){return u&&n==4&&r[0]==MARVEL_PRELOAD_GAME_INFO&&r[1]==MARVEL_PRELOAD_ATTACK_LIST&&r[2]==MARVEL_PRELOAD_CHARACTER_MANAGER&&r[3]==MARVEL_PRELOAD_SPAWN_SEQUENCE_LIST;}
static bool current(void*u,const MarvelSourcePreloadWorker*w){Fixture*f=u;return f&&w&&w->owner==&f->o&&w->id&&w->native_thread==SDL_ThreadID()&&!SDL_AtomicGet((SDL_atomic_t*)&w->finished);}
static bool enter(void*u,const MarvelSourcePreloadWorker*w,bool type){return current(u,w)&&type==(w->role<=MARVEL_PRELOAD_GAME_INFO);}
static bool singleton(void*u,MarvelOriginalPreloadRole r,bool*out){(void)r;*out=true;return u!=NULL;}
static bool visit(void*u,const MarvelSourcePreloadWorker*w,size_t i,MarvelOriginalPreloadResult*r,uint64_t*id)
{Fixture*f=u;if(!current(u,w)||i)return false;SDL_AtomicAdd(f->visits+w->role,1);*r=MARVEL_PRELOAD_FINISHED;*id=w->id*10+1;return true;}
static bool exact_leaf(void*u,const MarvelSourcePreloadWorker*w,size_t i,uint64_t id)
{Fixture*f=u;return f&&w->owner==&f->o&&!i&&id==w->id*10+1&&SDL_AtomicGet(f->visits+w->role)==1&&SDL_AtomicGet(&f->reject_role)!=(int)w->role+1;}
static bool result(void*u,const MarvelSourcePreloadWorker*w,size_t i,MarvelOriginalPreloadResult r,uint64_t id)
{Fixture*f=u;if(!current(u,w)||r!=MARVEL_PRELOAD_FINISHED)return false;SDL_AtomicAdd(f->results+w->role,1);return exact_leaf(u,w,i,id);}
static bool completed(void*u,const MarvelSourcePreloadWorker*w,size_t i,uint64_t id)
{Fixture*f=u;SDL_AtomicAdd((SDL_ThreadID()==f->main?f->strict_reader:f->strict_worker)+w->role,1);return exact_leaf(u,w,i,id);}
static bool combined(void*u,const MarvelSourcePreloadWorker*w,size_t i,uint64_t id)
{Fixture*f=u;if(!current(u,w))return false;SDL_AtomicAdd(f->combined+w->role,1);return exact_leaf(u,w,i,id)&&current(u,w);}
static bool suspend(void*u,uint64_t id,bool v){(void)v;return u&&id==10;}
static void check(bool combine,bool reject)
{
 Fixture f={0};f.main=SDL_ThreadID();uint64_t serial=0;
 MarvelSourcePreloadOps p={.ctx=&f,.owns_context_manager=owner,.owns_start=owner,.owns_custom_inventory=types,
   .enter_worker=enter,.owns_worker=current,.read_singleton=singleton,.visit=visit,.owns_result=result,.owns_completed=completed,
   .owns_suspend_write=suspend,.owns_finished_result=combine?combined:NULL};
 if(reject)SDL_AtomicSet(&f.reject_role,MARVEL_PRELOAD_CHARACTER_MANAGER+1);
 assert(marvel_source_preload_prepare(&f.o,&p,10,20,&serial));
 bool started=marvel_source_preload_start(&f.o);
 assert(started||reject); /* real source failure may be during launch */
 for(unsigned t=0;t<1000&&SDL_AtomicGet(&f.o.bits)!=63&&!SDL_AtomicGet(&f.o.failed);t++)SDL_Delay(1);
 if(reject){
   assert(SDL_AtomicGet(&f.o.failed)&&!(SDL_AtomicGet(&f.o.bits)&32));
   assert(SDL_AtomicGet(&f.o.workers[MARVEL_PRELOAD_CHARACTER_MANAGER].failed));
   assert(!SDL_AtomicGet(&f.o.workers[MARVEL_PRELOAD_CHARACTER_MANAGER].finished));
   assert(marvel_source_preload_join(&f.o,true));
 }else{
   assert(SDL_AtomicGet(&f.o.bits)==63);unsigned bits=0;
   assert(marvel_source_preload_read(&f.o,&bits)&&bits==63);
   assert(marvel_source_preload_join(&f.o,false));
   for(size_t i=0;i<MARVEL_PRELOAD_ROLE_COUNT;i++){
     assert(SDL_AtomicGet(f.visits+i)==1&&SDL_AtomicGet(f.strict_reader+i)==1);
     assert(SDL_AtomicGet(f.results+i)==(combine?0:1)&&SDL_AtomicGet(f.strict_worker+i)==(combine?0:1)&&SDL_AtomicGet(f.combined+i)==(combine?1:0));
   }
 }
 SDL_DestroyMutex(f.o.lock);
}
int main(void){for(unsigned i=0;i<10;i++){check(false,false);check(true,false);check(false,true);check(true,true);}puts("PASS 40 actual SDL scheduler fixtures: single combined exact current leaf or both legacy proofs, unchanged independent final read, source refusal never deposits bit32.");}
