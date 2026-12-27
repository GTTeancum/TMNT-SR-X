#include "marvel_product_process_player_root.h"
static bool root(const MarvelProductProcessPlayerRoot*r)
{
 if(!r||!r->prepared||!r->source||!r->source->owns_actual_root||!r->port||!r->port->prepared||!r->save||
    !r->tail||!r->rows.prepared||r->rows.failed||!r->rows.runtime||!r->rows.runtime->outer||
    r->rows.runtime->outer->thread!=SDL_ThreadID()||!r->rows.binding||!r->rows.title||!r->rows.manager||!r->rows.player)return false;
 const MarvelProductParisRuntimeOwner*p=r->rows.runtime;
 const MarvelProductGlobalServices*g=r->rows.title->canonical_globals;
 return g&&g->data&&r->save==&g->data->save&&r->port->core==p->core&&p->core&&p->core->globals==g&&
    r->port->worker==p->save&&p->save&&p->save->system==p->core->saves&&r->port->worker->write_ops==&r->port->ops&&
    p->occurrence&&p->occurrence->tail==r->tail&&r->rows.binding->app==p->app&&
    marvel_product_native_title_input_owns_process_row(r->rows.title,r->rows.manager,r->rows.player)&&
    r->source->owns_actual_root(r->source->ctx,r);
}
static bool read_save(const MarvelProductProcessPlayerRoot*r,uint64_t*receipt)
{
 const MarvelProductLateSaveWorker*w=r->port->worker;
 const MarvelSourceSaveOwner*o=r->save;const MarvelSourceSaveGame*s=&o->save;
 if(!receipt||!w||!w->system||!w->system->lock||SDL_LockMutex(w->system->lock))return false;
 bool ok=w->system->player_rows[0]==s&&r->rows.player->save==s->id&&
    o->source_product_ctor&&o->source_ctor_complete&&o->source_load_complete&&!o->pending_source_load&&!o->visual_readonly&&
    s->accepted_eula&&s->loaded&&s->is_local&&s->used&&s->owner==r->rows.player->id&&!s->save_disabled&&
    !s->request_load&&!s->request_save&&!s->request_merge&&!s->request_delete&&
    r->port->written==s&&r->port->receipt&&r->port->record_size&&r->port->write_count&&
    !w->save_thread&&!w->write_current&&SDL_AtomicGet((SDL_atomic_t*)&w->save_state)==0&&
    w->save_visits==w->save_joined_visits&&w->save_visits==w->save_completed&&w->save_completed==r->port->write_count;
 if(ok)*receipt=r->port->receipt;
 return SDL_UnlockMutex(w->system->lock)==0&&ok;
}
static bool accepted(void*u,const MarvelProductProcessPlayerRowsScope*s)
{
 MarvelProductProcessPlayerRoot*r=u;
 return root(r)&&s==&r->rows&&r->source->owns_actual_accepted_request(r->source->ctx,r,s->old_context,s->ticket,s->accepted_visit);
}
static bool persisted(void*u,const MarvelProductProcessPlayerRowsScope*s)
{
 MarvelProductProcessPlayerRoot*r=u;uint64_t before=0,after=0;
 /* No invented acceptance. The native persisted readback provider is
    independent of a true source bit; never call it with the row lock held. */
 return root(r)&&s==&r->rows&&read_save(r,&before)&&
    r->source->owns_actual_persisted_accepted_save(r->source->ctx,r->port,&r->save->save,before)&&
    root(r)&&read_save(r,&after)&&before==after;
}
static bool complete(void*u,const MarvelProductProcessPlayerRowsScope*s)
{MarvelProductProcessPlayerRoot*r=u;return root(r)&&s==&r->rows&&marvel_product_process_player_rows_tail_complete(s,r->tail);}
bool marvel_product_process_player_root_prepare(MarvelProductProcessPlayerRoot*r,const MarvelProductProcessPlayerRootOps*h,
 MarvelProductNativeTitleInput*t,MarvelProductParisRuntimeOwner*p,MarvelProductPostbootRootBinding*b,MarvelProductPortSaveOwner*port,
 uint64_t old,uint64_t ticket,uint64_t accepted_visit)
{
 if(!r||r->prepared||!h||!h->ctx||!h->owns_actual_root||!h->owns_actual_accepted_request||!h->owns_actual_persisted_accepted_save||
    !t||!t->canonical_globals||!t->canonical_globals->data||!p||!p->occurrence||!p->occurrence->tail||!b||!port)return false;
 *r=(MarvelProductProcessPlayerRoot){.source=h,.port=port,.save=&t->canonical_globals->data->save,.tail=p->occurrence->tail,.prepared=true};
 r->row_ops=(MarvelProductProcessPlayerRowsScopeOps){r,accepted,persisted,complete};
 if(!marvel_product_process_player_rows_prepare(&r->rows,&r->row_ops,t,p,b,old,ticket,accepted_visit)||
    !persisted(r,&r->rows)||!marvel_product_native_title_input_bind_process_rows(t,&r->rows)){
    r->prepared=false;return false;
 }
 return true;
}
bool marvel_product_process_player_root_owns_accepted_persisted(const MarvelProductProcessPlayerRoot*r)
{
 return r&&accepted((void*)r,&r->rows)&&persisted((void*)r,&r->rows);
}
bool marvel_product_process_player_root_tick(MarvelProductProcessPlayerRoot*r,MarvelSourcePlayerManager*m,uint64_t outer,uint64_t fixed,float dt)
{return root(r)&&m==r->rows.manager&&marvel_product_native_title_input_player_tick_worker(r->rows.title,outer,fixed,dt);}
bool marvel_product_process_player_root_owns_player(const MarvelProductProcessPlayerRoot*r,const MarvelSourcePlayerManager*m,const MarvelSourcePlayer*p)
{return root(r)&&m==r->rows.manager&&p==r->rows.player&&marvel_product_process_player_rows_owns_tail(&r->rows,r->rows.outer,r->rows.visit,r->rows.dt);}
bool marvel_product_process_player_root_owns_tail(void*u,const MarvelSourcePlayerManager*m,uint64_t outer,uint64_t fixed,float dt)
{MarvelProductProcessPlayerRoot*r=u;return root(r)&&m==r->rows.manager&&marvel_product_process_player_rows_owns_tail(&r->rows,outer,fixed,dt);}
bool marvel_product_process_player_root_read_tail(void*u,const MarvelSourcePlayerManager*m,uint64_t outer,uint64_t fixed,float dt,bool*out)
{if(!out||!marvel_product_process_player_root_owns_tail(u,m,outer,fixed,dt))return false;*out=true;return true;}
bool marvel_product_process_player_root_finish_tail(void*u,const MarvelSourcePlayerManager*m,uint64_t outer,uint64_t fixed,float dt)
{MarvelProductProcessPlayerRoot*r=u;return marvel_product_process_player_root_owns_tail(u,m,outer,fixed,dt)&&marvel_product_process_player_rows_consume_tail(&r->rows);}
bool marvel_product_process_player_root_set_ready(void*u,MarvelSourcePlayer*p,uint64_t context,MarvelCookedBytes name)
{MarvelProductProcessPlayerRoot*r=u;return root(r)&&marvel_product_process_player_rows_set_ready(&r->rows,r->tail,p,context,name);}
