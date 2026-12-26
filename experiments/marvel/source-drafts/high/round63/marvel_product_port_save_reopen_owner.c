#include "marvel_product_port_save_reopen_owner.h"
#include <string.h>
static bool fail(MarvelProductPortSaveReopenOwner*o){if(o)o->failed=true;return false;}
static bool root(const MarvelProductPortSaveReopenOwner*o)
{
 const MarvelProductGlobalServices*g=o&&o->core?o->core->globals:NULL;
 return o&&o->prepared&&!o->failed&&o->source&&o->source->owns_actual_root&&g&&g->data&&
   o->worker&&o->worker->prepared&&o->worker->system&&o->worker->players&&o->worker->system==o->core->saves&&o->worker->players==g->data->player_saves&&
   o->worker->system->globals==g&&o->worker->system->lock&&g->data->engine.share_save_per_account&&
   g->data->engine.max_players==4&&g->data->engine.save_slots==1&&
   o->source->owns_actual_root(o->source->ctx,g)&&marvel_product_native_core_storage(o->core,g->storage,g->generation);
}
bool marvel_product_port_save_reopen_prepare(MarvelProductPortSaveReopenOwner*o,MarvelProductLateSaveWorker*w,MarvelProductNativeCoreServices*c,const MarvelProductPortSaveOps*source)
{
 if(!o||o->prepared||o->failed||o->reads||!w||!w->system||!w->players||!c||!source||!source->owns_actual_root||
    w->system!=c->saves||SDL_ThreadID()!=w->system->main_thread||SDL_AtomicGet(&w->state)||w->thread||w->save_thread||
    w->players->completed||w->system->player_count!=4)return false;
 *o=(MarvelProductPortSaveReopenOwner){.worker=w,.core=c,.source=source,.prepared=true};
 return root(o)||fail(o);
}
static bool current(const MarvelProductPortSaveReopenOwner*o,const MarvelSourceSaveOwner*s)
{
 if(!root(o)||!s||!s->source_product_ctor||!s->source_ctor_complete||s->source_load_complete||
    !s->live||s->failed||s->visual_readonly||!s->pending_source_load||!s->save.request_load||s->save.loaded||
    s->save.ready||s->save.accepted_eula||s->save.player_index>=4||s->save.save_slot||s->save.source_progress||
    !s->save.source_collections_constructed||!s->save.source_collections_reset||
    s->save.source_fresh_story_count||s->save.source_fresh_cube_count||s->save.source_vault_count||s->save.source_corps_count)return false;
 const MarvelProductGlobalServices*g=o->core->globals;const MarvelProductLateSaveWorker*w=o->worker;
 unsigned i=s->save.player_index;
 /* This existing source visit predicate establishes exact same live Load
    worker/TLS, registered row and current_loading. Despite historical
    name missing(), it neither reads nor asserts actual file absence.
    Original Load owns the actual SaveSystem mutex across this callback. */
 return marvel_product_late_save_missing((void*)w,i,&s->save)&&w->players->current_loading==&s->save&&
   s==marvel_product_player_saves_find(w->players,s->save.id)&&s->save.catalog==&g->data->catalog&&
   s->save.stages==&g->data->stage_catalog&&s->save.storage==g->storage&&s->save.generation==g->generation&&
   !g->data->story&&!g->data->current_stage;
}
static MarvelPortSaveText str(const char*s){return (MarvelPortSaveText){(const uint8_t*)s,s?strlen(s):0};}
static bool keys(const MarvelProductPortSaveReopenOwner*o,const MarvelSourceSaveOwner*s,MarvelPortSaveReopenKeys*k)
{
 const MarvelSourceSaveGame*r=&s->save;const MarvelProductGlobalServices*g=o->core->globals;
 const MarvelProductAchievementOwner*a=g->achievements;const MarvelProductLocalServices*l=g->local;
 if(!a||!a->ready||a->failed||a->count!=35||a->initialized!=35||!a->lock||!l||l->stat_count!=19||
    !r->source_achievement_map||r->source_achievement_count!=35||!r->source_stat_list_created||r->source_stat_count!=19||
    r->hero_count!=15||r->catalog->count!=15||SDL_LockMutex(a->lock))return false;
 bool ok=true;
 for(unsigned i=0;i<35&&ok;++i){
    const char*name=r->source_achievement_key[i];ok=name&&name==a->rows[i].name;
    if(ok)k->achievements[i]=str(name);
 }
 if(SDL_UnlockMutex(a->lock))ok=false;
 for(unsigned i=0;i<19&&ok;++i){
    const MarvelSourceSaveStat*n=r->source_stats+i;ok=n->key&&n->key==l->stats[i].id&&n->type==l->stats[i].source_type&&n->type<=1;
    if(ok){k->stats[i]=str(n->key);k->stat_type[i]=n->type;}
 }
 for(unsigned i=0;i<15&&ok;++i){
    const MarvelStage01CharacterInfo*c=r->catalog->rows[i];ok=c&&c->internal_name.data&&c->internal_name.size&&
       r->heroes[i].id&&r->heroes[i].character==c->character_info;
    if(ok)k->heroes[i]=(MarvelPortSaveText){c->internal_name.data,c->internal_name.size};
 }
 return ok;
}
bool marvel_product_port_save_reopen_read_current(MarvelProductPortSaveReopenOwner*o,const MarvelSourceSaveOwner*s,const MarvelPortSaveLogical**out)
{
 if(!out||!current(o,s)||o->reads!=s->save.player_index||o->reads>=4)return fail(o);
 MarvelProductPortSaveReopenRow*r=o->rows+o->reads;MarvelPortSaveReopenKeys k={0};
 if(r->read||r->source||r->size||!keys(o,s,&k)||!marvel_port_save_open_owned(&r->storage,r->record,sizeof r->record,&r->size)||
    !marvel_port_save_reopen_projection(r->record,r->size,&k,&r->logical))return fail(o);
 /* ShareSavePerAccount: original Load independently opens same file for
    each actual registered SaveGame object. Require exact bytes stable for
    this supported same source batch, not a cache standing in for four reads. */
 if(o->reads&&(r->size!=o->rows[0].size||memcmp(r->record,o->rows[0].record,r->size)))return fail(o);
 if(!current(o,s)||!marvel_port_save_readback(&r->storage,r->record,r->size))return fail(o);
 r->source=s;r->source_save=s->save.id;r->read=true;++o->reads;*out=&r->logical;return true;
}
bool marvel_product_port_save_reopen_owns_current(const MarvelProductPortSaveReopenOwner*o,const MarvelSourceSaveOwner*s,const MarvelPortSaveLogical*q)
{
 if(!current(o,s)||o->reads!=s->save.player_index+1)return false;
 const MarvelProductPortSaveReopenRow*r=o->rows+s->save.player_index;
 return r->read&&r->source==s&&r->source_save==s->save.id&&q==&r->logical&&r->storage.opened&&
   r->storage.persisted&&marvel_port_save_readback(&r->storage,r->record,r->size);
}
