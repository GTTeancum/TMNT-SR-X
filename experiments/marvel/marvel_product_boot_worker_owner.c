#include "marvel_product_boot_worker_owner.h"
static bool live(const MarvelProductBootWorkerOwner*w){return w&&w->prepared&&!w->failed&&w->ops&&w->globals&&w->registry&&w->manager&&w->generation&&
 w->globals->generation==w->generation&&w->globals->preload==&w->source&&w->ops->owns_original_context_manager(w->ops->ctx,w->manager,w->generation);}
static bool context(void*u,uint64_t id,uint64_t gen){MarvelProductBootWorkerOwner*w=u;return live(w)&&id==w->manager&&gen==w->generation;}
static bool start(void*u,uint64_t id,uint64_t gen){MarvelProductBootWorkerOwner*w=u;return context(w,id,gen)&&w->leaves&&w->leaves->ready&&w->leaves->workers==&w->source&&
 marvel_product_global_services_step_current(w->globals,MARVEL_GLOBAL_PRELOAD_START);}
static bool inventory(void*u,const MarvelOriginalPreloadRole*r,size_t n){
 MarvelProductBootWorkerOwner*w=u;
 return live(w)&&r&&n==4&&r[0]==MARVEL_PRELOAD_GAME_INFO&&r[1]==MARVEL_PRELOAD_ATTACK_LIST&&
   r[2]==MARVEL_PRELOAD_CHARACTER_MANAGER&&r[3]==MARVEL_PRELOAD_SPAWN_SEQUENCE_LIST&&w->ops->owns_custom_source_inventory(w->ops->ctx,r,n);
}
static bool enter(void*u,const MarvelSourcePreloadWorker*q,bool type2){
 MarvelProductBootWorkerOwner*w=u;
 if(!live(w)||!q||q->role>=MARVEL_PRELOAD_ROLE_COUNT||q!=w->source.workers+q->role||q->owner!=&w->source||!q->id||
    !q->native_thread||q->native_thread!=SDL_ThreadID()||!SDL_AtomicGet((SDL_atomic_t*)&q->started)||
    type2!=(q->role<=MARVEL_PRELOAD_GLOBAL_CONTENT||q->role==MARVEL_PRELOAD_GAME_INFO)||SDL_LockMutex(w->registry))return false;
 MarvelProductBootWorkerRow*r=w->row+q->role;unsigned cpu=0;
 bool ok=!r->registered&&w->ops->read_native_cpu_count(w->ops->ctx,&cpu)&&cpu==w->cpu_count&&cpu==1;
 if(ok){
    /* Original on actual single CPU source SetThreadType(2) returns
     * at IL0140 without changing affinity. Retain the true visit count. */
    for(size_t j=0;j<MARVEL_PRELOAD_ROLE_COUNT;j++)if(w->row[j].registered&&w->row[j].thread==q->native_thread&&!SDL_AtomicGet((SDL_atomic_t*)&w->row[j].worker->finished))ok=false;
    if(ok)*r=(MarvelProductBootWorkerRow){q,q->id,q->native_thread,type2,true};
 }
 return SDL_UnlockMutex(w->registry)==0&&ok;
}
static bool registered(MarvelProductBootWorkerOwner*w,const MarvelSourcePreloadWorker*q){
 if(!live(w)||!q||q->role>=MARVEL_PRELOAD_ROLE_COUNT||q!=w->source.workers+q->role||SDL_LockMutex(w->registry))return false;
 const MarvelProductBootWorkerRow*r=w->row+q->role;
 bool ok=r->registered&&r->worker==q&&r->id==q->id&&r->thread==q->native_thread&&r->source_affinity_visit==(q->role<=MARVEL_PRELOAD_GLOBAL_CONTENT||q->role==MARVEL_PRELOAD_GAME_INFO);
 return SDL_UnlockMutex(w->registry)==0&&ok;
}
bool marvel_product_boot_worker_owner_current(void*u,const MarvelSourcePreloadWorker*q){
 MarvelProductBootWorkerOwner*w=u;return registered(w,q)&&q->native_thread==SDL_ThreadID()&&!SDL_AtomicGet((SDL_atomic_t*)&q->finished);
}
bool marvel_product_boot_worker_owner_current_role(MarvelProductBootWorkerOwner*w,MarvelOriginalPreloadRole r){
 return live(w)&&r<MARVEL_PRELOAD_ROLE_COUNT&&marvel_product_boot_worker_owner_current(w,w->source.workers+r);
}
static bool singleton(void*u,MarvelOriginalPreloadRole r,bool*out){
 MarvelProductBootWorkerOwner*w=u;return live(w)&&marvel_product_boot_worker_owner_current_role(w,r)&&marvel_product_preload_leaves_read_singleton(w->leaves,r,out);
}
static bool visit(void*u,const MarvelSourcePreloadWorker*q,size_t i,MarvelOriginalPreloadResult*r,uint64_t*id){
 MarvelProductBootWorkerOwner*w=u;return marvel_product_boot_worker_owner_current(w,q)&&marvel_product_preload_leaves_visit(w->leaves,q,i,r,id);
}
static bool result(void*u,const MarvelSourcePreloadWorker*q,size_t i,MarvelOriginalPreloadResult r,uint64_t id){
 MarvelProductBootWorkerOwner*w=u;return marvel_product_boot_worker_owner_current(w,q)&&marvel_product_preload_leaves_owns_result(w->leaves,q,i,r,id);
}
static bool completed(void*u,const MarvelSourcePreloadWorker*q,size_t rows,uint64_t id){
 MarvelProductBootWorkerOwner*w=u;
 /* Completion proof may later be read by the actual outer/main thread:
  * stable source worker identity is independent of current executing thread. */
 return registered(w,q)&&marvel_product_preload_leaves_owns_completed(w->leaves,q,rows,id);
}
static bool suspend(void*u,uint64_t manager,bool v){MarvelProductBootWorkerOwner*w=u;
 return live(w)&&manager==w->manager&&w->ops->owns_suspend_visit(w->ops->ctx,manager,v);}
bool marvel_product_boot_worker_owner_suspend(void*u,bool v){
 MarvelProductBootWorkerOwner*w=u;return live(w)&&marvel_source_preload_suspend(&w->source,v);
}
bool marvel_product_boot_worker_owner_prepare(MarvelProductBootWorkerOwner*w,const MarvelProductBootWorkerOwnerOps*o,MarvelProductGlobalServices*g,
 MarvelProductPreloadLeaves*l,uint64_t manager,uint64_t gen,uint64_t*serial){
 unsigned cpu=0;
 if(!w||w->prepared||w->failed||!o||!g||!g->prepared||g->preload!=&w->source||!l||!manager||!gen||g->generation!=gen||!serial||
    !o->owns_original_context_manager||!o->owns_custom_source_inventory||!o->read_native_cpu_count||!o->owns_suspend_visit||
    !o->owns_original_context_manager(o->ctx,manager,gen)||!o->read_native_cpu_count(o->ctx,&cpu)||cpu!=1)return false;
 w->ops=o;w->globals=g;w->leaves=l;w->manager=manager;w->generation=gen;w->cpu_count=cpu;
 w->registry=SDL_CreateMutex();if(!w->registry)return false;
 w->prepared=true;w->source_ops=(MarvelSourcePreloadOps){w,context,start,inventory,enter,marvel_product_boot_worker_owner_current,singleton,visit,result,completed,suspend};
 if(!marvel_source_preload_prepare(&w->source,&w->source_ops,manager,gen,serial)){w->failed=true;return false;}
 return true;
}
