/* HOST actual SDL background worker/joins with explicit fixture original
 * load callback. No game context/music/user action is fabricated or
 * reported as native guest. */
#include "marvel_stage01_native_boot_load_worker.h"
#include <SDL_timer.h>
#include <assert.h>
#include <stdio.h>
typedef struct {
    SDL_atomic_t allow,started;
    SDL_threadID main_thread;
    MarvelStage01NativeBootLoadWorker *worker_owner;
    uint64_t actual,actual_ticket;
    bool cutscene_finished;
    unsigned cutscene_checks;
} Fixture;
static bool owns_request(void*u,const MarvelBootContextRequest*q){(void)u;return q&&q->initial&&q->ticket==3&&q->target==MARVEL_BOOT_LOGO;}
static bool load(void*u,const MarvelBootContextRequest*q,uint64_t worker,uint64_t*out){
    Fixture*f=u;assert(worker&&SDL_ThreadID()!=f->main_thread&&q->ticket==3&&marvel_stage01_native_boot_load_on_worker(f->worker_owner,worker,q));
    SDL_AtomicSet(&f->started,1);
    while(!SDL_AtomicGet(&f->allow))SDL_Delay(1);
    f->actual=11;f->actual_ticket=q->ticket;*out=f->actual;return true;
}
static bool owns(void*u,MarvelSourceBootKind k,uint64_t id,uint64_t ticket){
    Fixture*f=u;return k==MARVEL_BOOT_LOGO&&id==f->actual&&ticket==f->actual_ticket;
}
static bool cutscene(void*u,uint64_t id,bool*out){
    Fixture*f=u;assert(id==f->actual&&SDL_ThreadID()==f->main_thread);f->cutscene_checks++;*out=f->cutscene_finished;return true;
}
int main(void){
    Fixture f={.main_thread=SDL_ThreadID()};uint64_t serial=10,id=0;
    MarvelStage01NativeBootLoadWorker w={0};f.worker_owner=&w;
    MarvelStage01NativeBootLoadOps ops={&f,owns_request,load,owns,cutscene};
    MarvelBootContextRequest q={.initial=true,.target=MARVEL_BOOT_LOGO,.ticket=3};
    assert(marvel_stage01_native_boot_load_prepare(&w,&ops,&serial));
    assert(marvel_stage01_native_boot_load_begin(&w,&q,&id)&&id==11);
    for(unsigned i=0;i<1000&&!SDL_AtomicGet(&f.started);++i)SDL_Delay(1);
    assert(SDL_AtomicGet(&f.started));assert(!marvel_stage01_native_boot_load_on_worker(&w,id,&q));
    MarvelBootContextLoadObservation v={0};
    assert(marvel_stage01_native_boot_load_observe(&w,id,&v)&&v.alive&&!v.stopped&&!v.actual_context&&!f.cutscene_checks);
    SDL_AtomicSet(&f.allow,1);
    for(unsigned i=0;i<1000;i++){
        assert(marvel_stage01_native_boot_load_observe(&w,id,&v));
        if(v.stopped)break;
        SDL_Delay(1);
    }
    assert(v.stopped&&!v.alive&&v.actual_context==11&&!v.source_tick_cutscene_finished&&w.joined&&f.cutscene_checks==1);
    f.cutscene_finished=true;
    assert(marvel_stage01_native_boot_load_observe(&w,id,&v)&&v.stopped&&v.source_tick_cutscene_finished&&w.completed==1&&f.cutscene_checks==2);
    assert(marvel_stage01_native_boot_load_observe(&w,id,&v)&&w.completed==1&&f.cutscene_checks==2);
    assert(marvel_stage01_native_boot_load_release(&w));
    puts("PASS actual SDL background thread/real join; cutscene finished separately observed; HOST fixture only");
}
