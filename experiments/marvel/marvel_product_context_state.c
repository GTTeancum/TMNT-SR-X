#include "marvel_product_context_state.h"
#include "marvel_stage01_native_boot_runtime.h"
#include "marvel_stage01_product_global_services.h"
#include "animdata.h"
static bool live(const MarvelProductContextState*s){return s&&s->ready&&!SDL_AtomicGet((SDL_atomic_t*)&s->failed)&&s->mutex&&s->boot&&s->globals&&s->manager&&s->generation;}
static bool source_loading(const MarvelProductContextState*s){return s->just_done||s->worker_alive||(s->loading_state!=5&&s->loading_state!=3);}
static bool begin(MarvelProductContextState*s){return live(s)&&!SDL_LockMutex(s->mutex);}
static bool end(MarvelProductContextState*s,bool ok){
 if(!ok)SDL_AtomicSet(&s->failed,1);
 /* Source native Animator audio gate must see same original Loading value,
  * including loader's registry-before-Init overlap. High native product
  * atomic global opt-in avoids cross-thread unsynchronized reads. */
 if(ok)gContextLoading=source_loading(s);
 return SDL_UnlockMutex(s->mutex)==0&&ok;
}
bool marvel_product_context_state_prepare(MarvelProductContextState*s,const MarvelStage01NativeBootRuntime*b,const MarvelProductGlobalServices*g,uint64_t manager,uint64_t gen,void*ctx,bool(*write)(void*,bool)){
 if(!s||s->ready||SDL_AtomicGet(&s->failed)||!b||!g||!g->prepared||g->generation!=gen||!manager||!gen||!write||b->manager.prepared||b->manager.current||b->manager.loading_state!=5||b->registry.current)return false;
 SDL_mutex*m=SDL_CreateMutex();if(!m)return false;
 *s=(MarvelProductContextState){.boot=b,.globals=g,.manager=manager,.generation=gen,.source=ctx,.owns_actual_use_global_write=write,.loading_state=5,.mutex=m,.ready=true};
 SDL_AtomicSet(&s->use_global_content,0);gContextLoading=false;return true;
}
bool marvel_product_context_state_owns_boot(const MarvelProductContextState*s,const MarvelStage01NativeBootRuntime*b,const MarvelProductGlobalServices*g){
 if(!live(s)||s->boot!=b||s->globals!=g||g->generation!=s->generation)return false;
 MarvelProductContextSnapshot out;return marvel_product_context_state_read(s,&out)&&out.manager==s->manager&&out.generation==g->generation;
}
bool marvel_product_context_state_read(const MarvelProductContextState*cs,MarvelProductContextSnapshot*out){
 MarvelProductContextState*s=(MarvelProductContextState*)cs;if(!out||!begin(s))return false;
 const bool loading=source_loading(s);
 /* Direct snapshot cannot lie about source native Animator gate. */
 bool ok=s->handed_off||gContextLoading==loading;
 if(ok)*out=(MarvelProductContextSnapshot){.context=s->context,.ticket=s->ticket,.worker=s->worker,.manager=s->manager,.generation=s->generation,.kind=s->kind,.loading_state=s->loading_state,.loading=loading,.use_global_content=SDL_AtomicGet(&s->use_global_content)!=0,.worker_alive=s->worker_alive,.just_done=s->just_done,.handed_off=s->handed_off,.actual_source_object=s->actual_source_object};
 return SDL_UnlockMutex(s->mutex)==0&&ok;
}
bool marvel_product_context_state_use_global(MarvelProductContextState*s,bool value){
 if(!live(s)||!s->owns_actual_use_global_write(s->source,value)||!begin(s))return false;
 /* Original source volatile shared field, independent of thread. */
 SDL_AtomicSet(&s->use_global_content,value?1:0);return SDL_UnlockMutex(s->mutex)==0;
}
bool marvel_product_context_state_request(MarvelProductContextState*s,uint64_t ticket,uint64_t prior,MarvelSourceBootKind target){
 if(!begin(s))return false;bool ok=!s->handed_off&&s->loading_state==5&&!s->pending_ticket&&!s->worker&&!s->just_done&&ticket&&prior==s->context&&target<=MARVEL_BOOT_MAIN&&
  (prior?(target==(MarvelSourceBootKind)(s->kind+1)):target==MARVEL_BOOT_LOGO);
 if(ok){s->pending_ticket=ticket;s->source_context=prior;s->pending_kind=target;s->loading_state=0;}
 return end(s,ok);
}
bool marvel_product_context_state_worker_begin(MarvelProductContextState*s,uint64_t worker,uint64_t ticket){
 if(!begin(s))return false;bool ok=!s->handed_off&&worker&&ticket&&ticket==s->pending_ticket&&!s->worker&&!s->worker_alive&&s->loading_state==0;
 if(ok){s->worker=worker;s->worker_alive=true;}return end(s,ok);
}
bool marvel_product_context_state_worker_end(MarvelProductContextState*s,uint64_t worker){
 if(!begin(s))return false;bool ok=!s->handed_off&&s->worker_alive&&worker&&worker==s->worker&&s->loading_state==0;
 if(ok)s->worker_alive=false;return end(s,ok);
}
bool marvel_product_context_state_register(MarvelProductContextState*s,uint64_t id,uint64_t ticket,uint64_t worker,MarvelSourceBootKind kind,const void*obj){
 if(!begin(s))return false;bool ok=!s->handed_off&&s->worker_alive&&s->loading_state==0&&worker&&worker==s->worker&&ticket&&ticket==s->pending_ticket&&kind==s->pending_kind&&id&&obj&&!s->context&&!s->actual_source_object;
 if(ok){s->context=id;s->ticket=ticket;s->kind=kind;s->actual_source_object=obj;}
 return end(s,ok);
}
bool marvel_product_context_state_retire(MarvelProductContextState*s,uint64_t id){
 if(!begin(s))return false;bool ok=!s->handed_off&&s->worker_alive&&s->loading_state==0&&s->pending_ticket&&id&&id==s->context&&id==s->source_context&&s->actual_source_object;
 if(ok){s->context=0;s->ticket=0;s->actual_source_object=NULL;}
 return end(s,ok);
}
bool marvel_product_context_state_done(MarvelProductContextState*s,uint64_t worker,uint64_t ticket,uint64_t id){
 if(!begin(s))return false;bool ok=!s->handed_off&&s->loading_state==0&&!s->worker_alive&&worker&&worker==s->worker&&ticket&&ticket==s->pending_ticket&&id&&id==s->context&&ticket==s->ticket&&s->actual_source_object;
 if(ok){s->worker=0;s->pending_ticket=0;s->source_context=0;s->just_done=true;s->loading_state=4;}
 return end(s,ok);
}
bool marvel_product_context_state_clear_done(MarvelProductContextState*s){
 if(!begin(s))return false;bool ok=!s->handed_off&&s->just_done&&s->loading_state==4;
 if(ok)s->just_done=false;return end(s,ok);
}
bool marvel_product_context_state_faded(MarvelProductContextState*s){
 if(!begin(s))return false;bool ok=!s->handed_off&&!s->just_done&&s->loading_state==4&&!s->worker&&!s->pending_ticket&&s->context;
 if(ok)s->loading_state=5;return end(s,ok);
}
bool marvel_product_context_state_handoff(MarvelProductContextState*s,uint64_t id,uint64_t ticket){
 if(!begin(s))return false;bool ok=!s->handed_off&&!source_loading(s)&&s->loading_state==5&&s->context==id&&id&&s->ticket==ticket&&ticket&&s->kind==MARVEL_BOOT_MAIN&&!s->worker&&!s->pending_ticket;
 if(ok)s->handed_off=true;return end(s,ok);
}
