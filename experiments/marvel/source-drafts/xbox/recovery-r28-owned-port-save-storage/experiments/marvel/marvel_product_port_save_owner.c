#include "marvel_product_port_save_owner.h"
#include <windows.h>
#include <math.h>
#include <string.h>
static bool live(const MarvelProductPortSaveOwner*n){
 return n&&n->prepared&&!n->failed&&n->source&&n->worker&&n->core&&n->core->prepared&&n->core->globals&&
  n->worker->system==n->core->saves&&n->worker->players==n->core->globals->data->player_saves&&
  n->local==n->core->globals->local&&n->achievement==n->core->globals->achievements&&
  n->source->owns_actual_root(n->source->ctx,n->core->globals)&&
  marvel_product_native_core_storage(n->core,n->core->globals->storage,n->core->globals->generation);
}
static bool outer(const MarvelProductPortSaveOwner*n,const MarvelProductLateSaveWorker*w){
 return live(n)&&w==n->worker&&SDL_ThreadID()==w->system->main_thread&&
 marvel_product_paris_tick_owns_source_visit(w->paris,MARVEL_PARIS_SAVE_TICK,w->last_outer,0,w->paris->source_dt);
}
static bool worker(const MarvelProductPortSaveOwner*n,const MarvelProductLateSaveWorker*w){
 return live(n)&&w==n->worker&&w->save_thread_id==SDL_ThreadID()&&SDL_TLSGet(w->tls)==w&&SDL_AtomicGet((SDL_atomic_t*)&w->save_state)==1;
}
static bool disabled(void*u,const MarvelProductLateSaveWorker*w,bool*out){
 MarvelProductPortSaveOwner*n=u;if(!out||!outer(n,w)||!w->system->source_save_flags_constructed)return false;
 *out=w->system->source_disabled;return true;
}
static bool master(void*u,const MarvelProductLateSaveWorker*w,bool*out){
 MarvelProductPortSaveOwner*n=u;if(!out||!(outer(n,w)||worker(n,w))||!w->system->source_save_flags_constructed)return false;
 *out=w->system->source_master_save_disabled;return true;
}
static bool loading(void*u,const MarvelProductLateSaveWorker*w,bool*out){
 MarvelProductPortSaveOwner*n=u;MarvelProductContextSnapshot s={0};
 if(!out||!outer(n,w)||!marvel_product_context_state_read(&n->core->process->source_context_state,&s)||
  s.generation!=n->core->globals->generation||s.manager!=n->core->process->context)return false;
 if(s.handed_off)return n->core->source->read_actual_postboot_loading&&n->core->source->read_actual_postboot_loading(n->core->source->ctx,out);
 *out=s.loading;return true;
}
bool marvel_product_port_save_owns_player_getter(const MarvelProductPortSaveOwner*n){
 return live(n)&&n->player_getter_live&&worker(n,n->worker)&&n->worker->write_current&&
  marvel_product_late_save_owns_native_write(n->worker,n->worker->write_current);
}
static bool local_host(MarvelProductPortSaveOwner*n,const MarvelSourceSaveGame*s,bool*out){
 if(!out||!worker(n,n->worker)||n->player_getter_live)return false;
 n->player_getter_live=true;bool ok=marvel_product_global_services_player_singleton(n->core->globals);n->player_getter_live=false;
 if(!ok)return false;
 MarvelSourcePlayerManager*m=&n->core->globals->data->players;
 /* First title source scope: one actual disconnected local joined player,
  * stable owner under same SaveSystem lock. No unsupported hotplug mutation,
  * no lock inversion (source LocalHostPlayer enumerates current list). */
 if(m->count!=1||!m->rows[0].local||!n->source->owns_actual_joined_local_player(n->source->ctx,m,m->rows))return false;
 *out=m->rows[0].save==s->id;return true;
}
static MarvelPortSaveText text(MarvelCookedBytes b){return (MarvelPortSaveText){b.data,b.size};}
static MarvelPortSaveText str(const char*s){return (MarvelPortSaveText){(const uint8_t*)s,s?strlen(s):0};}
static bool utc(int64_t*out){
 FILETIME t;GetSystemTimeAsFileTime(&t);uint64_t v=((uint64_t)t.dwHighDateTime<<32)|t.dwLowDateTime;
 if(!out||v>UINT64_C(3155378975999999999)-UINT64_C(504911232000000000))return false;
 *out=(int64_t)(v+UINT64_C(504911232000000000));return true;
}
static bool achievements(MarvelProductPortSaveOwner*n,MarvelSourceSaveGame*s,MarvelPortSaveLogical*q){
 MarvelProductAchievementOwner*a=n->achievement;bool steam=true;
 if(!a||!a->ready||a->failed||a->initialized!=35||a->count!=35||!a->lock||
  !marvel_product_native_core_read_steam(n->core,&steam)||steam||s->source_achievement_count!=35||!s->source_achievement_map||
  SDL_LockMutex(a->lock))return false;
 /* Actual #13325 calls InitAchievements, existing actual 35 rows only.
  * Every original key already registered: no newly-earned achievement or
  * extra feature. Serialize existing lock-state under original source lock. */
 bool ok=true;
 for(unsigned i=0;i<35&&ok;i++){
  if(!a->rows[i].name||s->source_achievement_key[i]!=a->rows[i].name){ok=false;break;}
  q->achievements[i]=(MarvelPortSaveAchievement){str(s->source_achievement_key[i]),s->source_achievement_state[i]};
 }
 if(SDL_UnlockMutex(a->lock))ok=false;
 if(ok)q->achievement_count=35;return ok;
}
static bool stats(MarvelProductPortSaveOwner*n,MarvelSourceSaveGame*s,MarvelPortSaveLogical*q){
 if(!s->source_stat_list_created||s->source_stat_count!=19||n->local->stat_count!=19||!n->local->stats_initialized||
  n->local->stats_ready||!n->local->receipt[MARVEL_GLOBAL_STATS_INIT])return false;
 for(unsigned i=0;i<19;i++){
  MarvelSourceSaveStat*r=s->source_stats+i;bool host=false,steam=true;
  if(r->key!=n->local->stats[i].id||r->type!=n->local->stats[i].source_type||
   !local_host(n,s,&host)||!marvel_product_native_core_read_steam(n->core,&steam)||steam)return false;
  /* #13318 GenerateStatList, #13325 WriteStats -> real Stat.Store for
   * each row. Original unavailable Steam branch accumulates both actual
   * native CLR values/increments, no external store. */
  (void)host;
  if(!isfinite(r->float_value)||!isfinite(r->float_increment))return false;
  r->float_value+=r->float_increment;r->float_increment=0.f;
  uint32_t bits=(uint32_t)r->int_value+(uint32_t)r->int_increment;memcpy(&r->int_value,&bits,4);r->int_increment=0;
  if(!isfinite(r->float_value))return false;
  uint32_t v=0,incr=0;
  if(r->type==1){memcpy(&v,&r->float_value,4);memcpy(&incr,&r->float_increment,4);}
  else if(!r->type){memcpy(&v,&r->int_value,4);memcpy(&incr,&r->int_increment,4);}else return false;
  q->stats[i]=(MarvelPortSaveStat){str(r->key),r->type,v,incr};
 }
 /* Original StatsManagerBase.Save reads same local list, StoreEpic literal
  * ret and derived Steam uninitialized. No external call or earned stat. */
 q->stat_count=19;return true;
}
static bool logical(MarvelProductPortSaveOwner*n,MarvelSourceSaveOwner*o,MarvelPortSaveLogical*q,bool repeat){
 MarvelSourceSaveGame*s=&o->save;MarvelStage01ProductGlobalData*d=n->core->globals->data;
 if(!o->live||o->failed||!o->source_product_ctor||!o->source_ctor_complete||!o->source_load_complete||o->source_version!=7||
  s->accepted_eula||s->player_index||s->save_slot||s->loaded!=repeat||!s->source_collections_constructed||!s->source_collections_reset||
  s->catalog!=&d->catalog||s->stages!=&d->stage_catalog||s->hero_count!=15||s->catalog->count!=15||s->stage_count!=16||
  d->engine.save_slots!=1||!d->engine.share_save_per_account||s->last_story_stage.size||s->last_stage.size||
  s->source_vault_count||s->source_corps_count)return false;
 *q=(MarvelPortSaveLogical){.source_version=7,.stats_version=1,.profile_version=1};
 if(!achievements(n,s,q)||!stats(n,s,q))return false;
 /* Original PlayerSave.Write #13365 passes false to WriteStageProperties
  * #13363: actual source writes the LastStagePlayed STRING. This supported
  * scope qualifies its real empty source value. MCPS v1 has its OWN
  * native-only sentinel byte255 mapping to that empty string; it is not
  * the original index-mode byte or a desktop-format claim. The retained
  * complete StageList is independently authenticated, not used as a
  * substitute source GetStageIndexByName occurrence. */
 for(unsigned i=0;i<s->stage_count;i++)if(!s->stage[i].stage||!s->stage[i].stage->occurrence.row.name.size||
   s->stage[i].stage!=marvel_stage_data_catalog_at(s->stages,i))return false;
 q->stage_index=255;q->player_index=(uint8_t)s->player_index;q->save_slot=(uint8_t)s->save_slot;q->accepted_eula=s->accepted_eula;
 /* Actual #431 LeaderboardManagerBase.GetSingleton twice, virtual
  * Username -> DefaultUsername -> String.Empty on genuine Steam absence. */
 bool steam=true;uint64_t lb=n->local->receipt[MARVEL_GLOBAL_LEADERBOARDS];
 if(!lb||!marvel_product_local_services_owns(n->local,MARVEL_GLOBAL_LEADERBOARDS,lb)||
 !marvel_product_local_services_owns(n->local,MARVEL_GLOBAL_LEADERBOARDS,lb)||
 !marvel_product_native_core_read_steam(n->core,&steam)||steam)return false;
 q->username_present=true;q->username=str("");q->player_name=text(s->player_name);q->vibration=s->vibration;
 for(unsigned i=0;i<15;i++){
  const MarvelStage01CharacterInfo*c=s->catalog->rows[i];const MarvelSourceSaveHero*r=s->heroes+i;
  if(!c||!c->internal_name.size||!r->id||r->character!=c->character_info||r->lock_state>2)return false;
  q->heroes[i]=(MarvelPortSaveHero){text(c->internal_name),r->complete,r->total_xp,(uint8_t)r->lock_state};
 }q->hero_count=15;
 bool empty=false;
 if(s->source_progress){
  if(!n->source->read_actual_empty_progress||!n->source->read_actual_empty_progress(n->source->ctx,o,s->source_progress,&empty)||!empty)return false;
 }else if(s->source_fresh_story_count||s->source_fresh_cube_count)return false;
 /* Actual original empty sparse objects (not StageList projection). */
 q->story_count=0;q->cube_count=0;q->vault_count=(uint32_t)s->source_vault_count;q->corps_count=(uint32_t)s->source_corps_count;
 /* #431 actual UtcNow + SetTimestamp, before retained last story and
  * collection/profile tail; no local wall time or fabricated frame tick. */
 if(!utc(&s->source_timestamp))return false;q->timestamp=s->source_timestamp;q->last_story=text(s->last_story_stage);
 /* Actual CustomGameConfig.GetSingleton first reached #431 tail creates
  * distinct local/active profiles. Retained instance must be shared with
  * later source Story/profile owner, never re-created per save. */
 if(!n->profile_constructed){marvel_arcade_live_profiles_reset(&n->profiles);n->profile_constructed=true;}
 for(unsigned i=0;i<11;i++){int32_t v;if(!marvel_arcade_live_local_value(&n->profiles,(int32_t)i,&v)||v<0||v>255)return false;q->profile[i]=(uint8_t)v;}
 return true;
}
/* Prior actual write receipt survives genuine title cancel/re-entry.
 * No existing-port restart source field load is admitted here. */
bool marvel_product_port_save_owns_repeat_title(const MarvelProductPortSaveOwner*n,const MarvelSourceSaveGame*s)
{
 if(!live(n)||!s||n->written!=s||!n->receipt||!n->write_count||!n->storage.persisted||
    n->storage.failed||!n->profile_constructed)return false;
 MarvelProductLateSaveWorker*w=n->worker;
 if(SDL_ThreadID()!=w->system->main_thread||w->system->player_rows[0]!=s||w->system->player_count!=4||
    w->thread||w->save_thread||w->write_current||SDL_AtomicGet(&w->state)!=4||SDL_AtomicGet(&w->save_state)!=0||
    w->save_completed!=n->write_count||w->save_joined_visits!=n->write_count||w->save_visits!=n->write_count||
    !marvel_product_initial_save_owns_player(w->system,0,s,w->players->receipts[0])||
    !s->loaded||!s->ready||!s->used||!s->owner||s->accepted_eula||s->save_slot||s->player_index||
    s->request_save||s->request_load||s->request_merge||s->request_delete||
    n->core->globals->data->story||n->core->globals->data->current_stage)return false;
 MarvelSourcePlayerManager*m=&n->core->globals->data->players;
 if(m->count!=1||!m->rows[0].local||m->rows[0].save!=s->id||
    !n->source->owns_actual_joined_local_player(n->source->ctx,m,m->rows))return false;
 bool ready=false;
 return marvel_product_late_save_ready(w,&ready)&&ready&&
    marvel_port_save_readback(&n->storage,n->record,n->record_size);
}
static bool write_save(void*u,MarvelProductLateSaveWorker*w,MarvelSourceSaveOwner*o,uint64_t*out)
{
 MarvelProductPortSaveOwner*n=u;MarvelPortSaveLogical q;
 if(!out||*out||!o||!worker(n,w)||!marvel_product_late_save_owns_native_write(w,&o->save)||
    w->save_joined_visits!=n->write_count||w->save_completed!=n->write_count||
    w->save_visits!=n->write_count+1)return false;
 const bool repeat=n->write_count!=0;
 /* Original #431 is a real virtual Write each time the original source
  * pending SaveSystem Save reaches this row. Only the already-written
  * same source SaveGame and actual previous worker's durable receipt
  * qualify a repeated unaccepted title write. New participant derives
  * from genuine source Remove5/Add3, not reused old identity. */
 if(repeat){
  if(n->written!=&o->save||!n->receipt||!n->storage.persisted||n->storage.failed||
     !o->save.loaded||!n->profile_constructed||
     !marvel_port_save_readback(&n->storage,n->record,n->record_size))return false;
 }else if(n->written||n->receipt||!marvel_port_save_slot_absent(&n->storage))return false;
 size_t next_size=0;
 if(!logical(n,o,&q,repeat)||!marvel_port_save_encode(&q,n->next_record,sizeof n->next_record,&next_size))return false;
 /* Exact reached source #431 final Loaded=true after logical Write.
  * Disk failure below retains request pending, not success/Ready. */
 o->save.loaded=true;
 const bool persisted=repeat?marvel_port_save_replace_owned(&n->storage,n->record,n->record_size,n->next_record,next_size):
    marvel_port_save_store_new(&n->storage,n->next_record,next_size);
 if(!persisted)return false;
 memcpy(n->record,n->next_record,next_size);n->record_size=next_size;
 n->written=&o->save;
 MarvelProductGlobalServices*g=n->core->globals;
 if(!marvel_product_global_services_identity_begin(g))return false;
 bool ok=*g->serial!=UINT64_MAX;if(ok)*out=n->receipt=++*g->serial;
 if(!marvel_product_global_services_identity_end(g)||!ok)return false;
 ++n->write_count;return true;
}
static bool owns_write(void*u,const MarvelProductLateSaveWorker*w,const MarvelSourceSaveGame*s,uint64_t receipt){
 MarvelProductPortSaveOwner*n=u;
 return worker(n,w)&&n->write_count==w->save_visits&&n->write_count==w->save_completed+1&&
 n->written==s&&receipt&&receipt==n->receipt&&s->loaded&&!s->accepted_eula&&
 marvel_product_late_save_owns_native_write(w,s)&&n->storage.persisted&&
 marvel_port_save_readback(&n->storage,n->record,n->record_size);
}
bool marvel_product_port_save_prepare(MarvelProductPortSaveOwner*n,const MarvelProductPortSaveOps*o,MarvelProductLateSaveWorker*w,MarvelProductNativeCoreServices*c,MarvelProductLocalServices*l,MarvelProductAchievementOwner*a){
 if(!n||n->prepared||!o||!o->ctx||!o->owns_actual_root||!o->owns_actual_joined_local_player||!w||!c||!l||!a)return false;
 *n=(MarvelProductPortSaveOwner){.source=o,.worker=w,.core=c,.local=l,.achievement=a,.prepared=true};
 n->ops=(MarvelProductNativeSaveWriteOps){n,disabled,master,loading,write_save,owns_write};
 return live(n)&&marvel_product_late_save_bind_native_write(w,&n->ops);
}
