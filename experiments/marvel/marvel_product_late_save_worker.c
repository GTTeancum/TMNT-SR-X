#include "marvel_product_late_save_worker.h"
#include <SDL.h>
#include <windows.h>
#include <math.h>
static bool root(const MarvelProductLateSaveWorker*w)
{
 return w&&w->prepared&&w->system&&w->players&&w->paris&&w->system->prepared&&!w->system->failed&&
    w->system->loaded&&w->system->joined&&w->system->completed==2&&!w->system->loading&&!w->system->load_thread&&w->system->lock&&
    w->players->globals==w->system->globals&&w->system->globals&&w->system->globals->constructed&&!w->system->globals->failed&&
    w->system->globals->data->player_saves==w->players&&w->players->initialized&&!w->players->failed&&
    w->system->player_count==4&&w->players->registered==4&&w->system->count==2&&w->tls&&
    SDL_AtomicGet((SDL_atomic_t*)&w->state)!=3;
}
static bool row(const MarvelProductLateSaveWorker*w,unsigned i,const MarvelSourceSaveGame*s)
{
 if(!root(w)||i>=4||!s||w->system->player_rows[i]!=s||!w->system->player_receipts[i]||
    !marvel_product_initial_save_owns_player(w->system,i,s,w->players->receipts[i])||
    s->player_index!=i||s->save_slot||!s->is_local||s->accepted_eula||s->request_save||s->request_merge||s->request_delete)return false;
 /* Used may be set by genuinely reached original initial-controller
    AddPlayer. Neither LoadAllSaves nor original missing-file completion
    requires an unclaimed save, and this source worker never selects a
    participant or changes Used. Original MarkSaveUsed and load share the
    real SaveSystem lock; no torn participant-owner read here. */
 return true;
}
bool marvel_product_late_save_prepare(MarvelProductLateSaveWorker*w,MarvelProductInitialSaveOwner*s,MarvelProductPlayerSaveRegistry*p,MarvelProductParisTick*paris)
{
 if(!w||w->prepared||!s||!p||!paris||!s->loaded||!s->joined||p->globals!=s->globals||!p->initialized||
    s->player_count!=4||p->registered!=4)return false;
 SDL_TLSID tls=SDL_TLSCreate();if(!tls)return false;
 *w=(MarvelProductLateSaveWorker){.system=s,.players=p,.paris=paris,.tls=tls,.prepared=true};SDL_AtomicSet(&w->state,0);
 return root(w);
}
bool marvel_product_late_save_request(void*u,unsigned i,const MarvelSourceSaveGame*s)
{
 MarvelProductLateSaveWorker*w=u;
 return row(w,i,s)&&SDL_ThreadID()==w->system->main_thread&&SDL_AtomicGet(&w->state)==0&&
    marvel_product_global_services_step_current(w->system->globals,MARVEL_GLOBAL_LOAD_ALL_SAVES)&&
    w->players->request_started&&w->players->requested==i&&!s->request_load&&!s->loaded;
}
bool marvel_product_late_save_missing(void*u,unsigned i,const MarvelSourceSaveGame*s)
{
 MarvelProductLateSaveWorker*w=u;
 return row(w,i,s)&&SDL_TLSGet(w->tls)==w&&SDL_AtomicGet(&w->state)==1&&w->worker_thread==SDL_ThreadID()&&
    w->players->load_started&&w->players->completed==i&&w->players->current_loading==s&&s->request_load&&!s->loaded;
}
bool marvel_product_late_save_missing_global(void*u,const MarvelSourceSaveGame*s)
{return s&&marvel_product_late_save_missing(u,s->player_index,s);}
static int load(void*u)
{
 MarvelProductLateSaveWorker*w=u;bool ok=false;
 if(root(w)&&SDL_AtomicGet(&w->state)==1&&!SDL_TLSSet(w->tls,w,NULL)&&
    SDL_ThreadID()!=w->system->main_thread){
    w->worker_thread=SDL_ThreadID();
    /* Source SaveSystem.Load #13465 enters actual same ThreadLock,
       then base Load #13449 SetThreadType(4); actual single CPU returns
       from original affinity method, not fake added worker. */
    SYSTEM_INFO info={0};
    if(!SDL_LockMutex(w->system->lock)){
       GetSystemInfo(&info);
       if(info.dwNumberOfProcessors==1&&w->worker_thread){
          ++w->worker_visits;
          ok=marvel_product_global_services_save_complete(w->system->globals)&&
             w->players->completed==4&&w->system->globals->data->save_ready;
       }
       if(SDL_UnlockMutex(w->system->lock))ok=false;
    }
    SDL_TLSSet(w->tls,NULL,NULL);
 }
 SDL_AtomicSet(&w->state,ok?2:3);return ok?0:-1;
}
bool marvel_product_late_save_tick(MarvelProductLateSaveWorker*w,uint64_t outer,float dt)
{
 if(!root(w)||SDL_ThreadID()!=w->system->main_thread||!outer||outer<=w->last_outer||!isfinite(dt)||dt<0||
    !marvel_product_paris_tick_owns_source_visit(w->paris,MARVEL_PARIS_SAVE_TICK,outer,0,dt))return false;
 w->last_outer=outer;int state=SDL_AtomicGet(&w->state);
 /* Original SaveSystemBase.Tick #13442: non-null LoadThread first,
    alive return; stopped clear thread field and return this visit. */
 if(w->thread){
    if(state==1)return true;
    int code=-1;SDL_WaitThread(w->thread,&code);w->thread=NULL;
    if(code||state!=2)return false;
    ++w->joined_visits;SDL_AtomicSet(&w->state,4);return true;
 }
 if(state!=0&&state!=4)return false;
 /* Exact source singleton owns same two earlier Save rows (no pending)
    and four actual registered local PlayerSave rows. Source boot route
    forbids any requested save/delete/merge; never silently accept EULA. */
 if(w->system->rows[0].request_load||w->system->rows[1].request_load)return false;
 bool pending=false;
 for(unsigned i=0;i<4;++i){const MarvelSourceSaveGame*s=w->system->player_rows[i];
    if(!row(w,i,s))return false;if(s->request_load)pending=true;}
 if(!pending)return true;
 bool threaded=false;
 if(state||!w->system->globals->data->save_requested||!marvel_product_player_saves_owns_requests(w->players)||
    !w->system->ops->read_actual_threaded_save_system(w->system->ops->ctx,&threaded)||!threaded)return false;
 /* Actual source SaveSystemBase.DoLoad #13445 CanLoad literal true,
    original fresh Disabled CLR false (no setter in reached boot).
    Creates true native Load thread, does not wait on main. */
 SDL_AtomicSet(&w->state,1);w->thread=SDL_CreateThread(load,"Load",w);
 if(!w->thread){SDL_AtomicSet(&w->state,3);return false;}return true;
}
bool marvel_product_late_save_loading(void*u,bool*out)
{
 MarvelProductLateSaveWorker*w=u;if(!root(w)||!out)return false;
 int state=SDL_AtomicGet(&w->state);*out=state==1;
 return state==0||state==1||state==2||state==4;
}
bool marvel_product_late_save_saving(void*u,const MarvelProductInitialSaveOwner*s,bool*out)
{
 MarvelProductLateSaveWorker*w=u;
 /* Actual source no SaveThread created in this read-only boot owner,
    not inferred from user selection. Actual save request supported
    separately only after real user action, this scope fails closed. */
 if(!root(w)||!out||s!=w->system)return false;
 for(unsigned i=0;i<4;++i)if(w->system->player_rows[i]->request_save||w->system->player_rows[i]->request_delete)return false;
 *out=false;return true;
}
