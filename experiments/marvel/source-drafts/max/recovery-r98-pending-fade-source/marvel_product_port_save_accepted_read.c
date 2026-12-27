#include "marvel_product_port_save_accepted_read.h"
#include <string.h>
static bool text_equal(MarvelPortSaveText a,MarvelCookedBytes b)
{return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
bool marvel_product_port_save_owns_persisted_accepted_read(const MarvelProductPortSaveOwner*n,const MarvelSourceSaveGame*s,uint64_t receipt)
{
 if(!n||!n->prepared||n->failed||!n->source||!n->source->owns_actual_root||
    !n->core||!n->core->prepared||!n->core->globals||!n->core->globals->data||
    !n->worker||!n->worker->system||!n->worker->system->lock||!s||!receipt)return false;
 const MarvelProductGlobalServices*g=n->core->globals;
 const MarvelProductLateSaveWorker*w=n->worker;
 if(SDL_ThreadID()!=w->system->main_thread||w->system!=n->core->saves||w->players!=g->data->player_saves||
    w->write_ops!=&n->ops||n->local!=g->local||!n->source->owns_actual_root(n->source->ctx,g)||
    !marvel_product_native_core_storage(n->core,g->storage,g->generation)||SDL_LockMutex(w->system->lock))return false;
 const MarvelSourceSaveOwner*o=&g->data->save;
 const MarvelSourcePlayerManager*m=&g->data->players;
 bool ok=s==&o->save&&w->system->player_rows[0]==s&&w->system->player_count==4&&
    w->players&&marvel_product_initial_save_owns_player(w->system,0,s,w->players->receipts[0])&&
    o->source_product_ctor&&o->source_ctor_complete&&o->source_load_complete&&!o->pending_source_load&&!o->visual_readonly&&
    m->count==1&&m->rows[0].live&&m->rows[0].local&&m->rows[0].source_net_info_assigned&&!m->rows[0].source_net_info&&
    !m->rows[0].initial_platform_player&&!m->rows[0].started&&m->rows[0].save==s->id&&m->rows[0].id==s->owner&&
    s->accepted_eula&&s->loaded&&s->ready&&s->is_local&&s->used&&!s->save_disabled&&!s->player_index&&!s->save_slot&&
    !s->request_save&&!s->request_load&&!s->request_merge&&!s->request_delete&&
    n->written==s&&n->receipt==receipt&&n->record_size&&n->write_count&&n->storage.persisted&&!n->storage.failed&&
    !w->thread&&!w->save_thread&&!w->write_current&&SDL_AtomicGet((SDL_atomic_t*)&w->state)==4&&SDL_AtomicGet((SDL_atomic_t*)&w->save_state)==0&&
    w->save_visits==w->save_joined_visits&&w->save_visits==w->save_completed&&w->save_completed==n->write_count;
 MarvelPortSaveLogical q={0};
 /* Do not infer persisted consent from the live backing field. Decode
    the exact retained writer bytes, independently verify real native
    file bytes, and require the accepted bit in that validated record.
    Current strict decoder rejects all accepted records (canonical
    encode rejects accepted_eula); no branch here modifies that policy. */
 if(ok)ok=marvel_port_save_decode(n->record,n->record_size,&q)&&q.accepted_eula&&q.source_version==o->source_version&&
    q.player_index==s->player_index&&q.save_slot==s->save_slot&&q.timestamp==s->source_timestamp&&
    q.vibration==s->vibration&&text_equal(q.player_name,s->player_name)&&text_equal(q.last_story,s->last_story_stage)&&
    marvel_port_save_readback(&n->storage,n->record,n->record_size);
 return SDL_UnlockMutex(w->system->lock)==0&&ok;
}
