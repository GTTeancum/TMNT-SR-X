#include "marvel_product_stage_save_read_owner.h"
#include "marvel_product_source_singletons.h"
#include "scene.h"
#include <string.h>
static bool fail(MarvelProductStageSaveReadOwner*o){if(o)o->failed=true;return false;}
static bool live(const MarvelProductStageSaveReadOwner*o)
{
 return o&&!o->failed&&o->globals&&o->globals->constructed&&!o->globals->failed&&o->generation==o->globals->generation&&
   o->system&&o->system->globals==o->globals&&o->system->lock&&o->system->prepared&&!o->system->failed&&
   o->saves&&o->saves->globals==o->globals&&o->globals->data&&o->globals->data->player_saves==o->saves&&
   o->stage&&o->stage->globals==o->globals&&o->globals->stage_data_runtime==o->stage&&
   o->stage->children&&o->globals->stage_challenges==o->stage->children;
}
static MarvelSourceSaveOwner*save_row(const MarvelProductStageSaveReadOwner*o,unsigned i)
{
 if(!live(o)||i>=4||i>=o->system->player_count||i>=o->saves->registered)return NULL;
 const MarvelSourceSaveGame*s=o->system->player_rows[i];
 if(!s||!marvel_product_initial_save_owns_player(o->system,i,s,o->saves->receipts[i])||!s->id)return NULL;
 MarvelSourceSaveOwner*r=marvel_product_player_saves_find(o->saves,s->id);
 return r&&(&r->save==s)&&r->source_product_ctor&&r->source_ctor_complete&&r->source_load_complete&&
  r->live&&!r->failed&&!r->visual_readonly&&!r->pending_source_load&&s->generation==o->generation&&s->stages==&o->globals->data->stage_catalog?r:NULL;
}
static bool game(void*u,uint64_t generation,MarvelCookedBytes game_source)
{
 MarvelProductStageSaveReadOwner*o=u;
 return live(o)&&generation==o->generation&&game_source.data==o->globals->data->game_source.data&&
  game_source.size==o->globals->data->game_source.size&&
  marvel_stage01_product_global_content_owns(o->globals->content,(MarvelCookedBytes){(const uint8_t*)"Global/GameSettings",19},game_source,generation);
}
static bool fresh(void*u,const MarvelSourceSaveOwner*r)
{
 MarvelProductStageSaveReadOwner*o=u;
 return live(o)&&o->preparing_now&&!o->prepared&&o->preparing==o->bound&&o->preparing<4&&
   r==save_row(o,o->preparing)&&!r->save.loaded&&!r->save.last_story_stage.size&&!r->save.request_load&&
   o->saves->completed==4&&!o->saves->load_started&&o->late&&SDL_AtomicGet(&o->late->state)==4&&
   !o->late->thread&&o->late->joined_visits==1&&o->late->worker_visits==1;
}
static bool visit(void*u,const MarvelSourceSaveOwner*r,const MarvelStageDataObject*d,uint64_t v,MarvelCookedGuid id)
{
 MarvelProductStageSaveReadOwner*o=u;
 if(!live(o)||!o->prepared||o->bound!=4||SDL_ThreadID()!=o->system->main_thread||!r||r->save.player_index>=4||r!=save_row(o,r->save.player_index)||
    !o->globals->source_singletons||o->globals->source_singletons->player!=o->globals->data->player_manager||
    !marvel_product_source_game_info_owns(o->globals->source_singletons,o->globals->source_singletons->game_info)||
    !d||!v||o->stage->initial||!marvel_product_stage_data_runtime_owns_init(o->stage,d,v,false))return false;
 const MarvelStage01ProductChallengeOwner*c=o->stage->children;
 const MarvelStage01ProductChallenge*q=c->data_init_child;
 return q&&c->data_init_visit==v&&!c->data_init_getter&&q->stage==d&&
   q>=c->rows&&q<c->rows+c->count&&!memcmp(q->source.id.identity,id.identity,16)&&
   marvel_product_stage_data_runtime_owns_init_host_save(o->stage,&o->globals->data->players,&r->save);
}
/* Read owner deliberately cannot execute later GetOrCreate or reward
   source methods. Actual Stage.Reset provider must bind a separate
   reached mutation authority to these same real dictionaries. */
static bool no_reward(void*u,const MarvelStageDataObject*d,MarvelCookedGuid id,MarvelCookedBytes b)
{(void)u;(void)d;(void)id;(void)b;return false;}
static bool no_unlock(void*u,const MarvelSourceSaveOwner*r,const MarvelStageDataObject*d,uint64_t v,MarvelCookedGuid id)
{(void)u;(void)r;(void)d;(void)v;(void)id;return false;}
static bool no_allocate(void*u,uint64_t*out){(void)u;(void)out;return false;}
bool marvel_product_stage_save_read_prepare(MarvelProductStageSaveReadOwner*o,MarvelProductGlobalServices*g,MarvelProductInitialSaveOwner*s,MarvelProductPlayerSaveRegistry*r,MarvelProductLateSaveWorker*l,MarvelProductStageDataRuntime*t,MarvelStage01NativeBootRuntime*b,MarvelProductMainBootOwner*m)
{
 if(!o||o->prepared||o->failed||o->bound||!g||!s||!r||!l||!t||!b||!m||
   s->globals!=g||r->globals!=g||l->system!=s||l->players!=r||t->globals!=g||g->stage_data_runtime!=t||
   !g->data||g->data->story||g->data->current_stage||!marvel_stage01_product_global_ready(g->data)||
   !marvel_product_stage_data_runtime_owns_loaded(t)||!marvel_product_player_saves_owns_requests(r)||
   !s->prepared||s->failed||!s->loaded||!s->joined||s->loading||s->load_thread||s->player_count!=4||
   r->completed!=4||r->load_started||!l->prepared||SDL_AtomicGet(&l->state)!=4||l->thread||
   l->joined_visits!=1||l->worker_visits!=1||SDL_ThreadID()!=s->main_thread||
   !b->prepared||b->handed_off||!b->global.initialized||b->manager.worker||b->manager.request_pending||
   b->manager.ticking||b->manager.current_kind!=MARVEL_BOOT_MAIN||b->manager.loading_state!=5||
   b->manager.just_done_loading||!b->registry.current||!b->registry.current->loaded||
   b->registry.current->actual_source_object!=m||b->registry.current->id!=m->context||
   b->registry.current->ticket!=m->ticket||b->manager.current!=m->context||m->globals!=g||
   m->registry!=&b->registry||!m->faded||!marvel_product_main_boot_ready(m,m->context,m))return false;
 MarvelStage01NativeBootFadeSnapshot fade={0};MarvelProductContextSnapshot context={0};
 if(!b->source_context_state||!marvel_product_context_state_owns_boot(b->source_context_state,b,g)||
    !marvel_product_context_state_read(b->source_context_state,&context)||context.kind!=MARVEL_BOOT_MAIN||
    context.context!=m->context||context.ticket!=m->ticket||context.actual_source_object!=m||context.generation!=g->generation||
    context.loading_state!=5||context.loading||context.worker||context.worker_alive||context.just_done||context.handed_off||
    !marvel_stage01_native_boot_runtime_read_fade(b,&fade)||fade.state!=FADER_FADED_IN||!s->lock||SDL_LockMutex(s->lock))return false;
 *o=(MarvelProductStageSaveReadOwner){.globals=g,.system=s,.saves=r,.late=l,.stage=t,.boot=b,.main=m,
  .main_context=m->context,.main_ticket=m->ticket,.generation=g->generation,.preparing_now=true};
 o->ops=(MarvelSourceSaveProgressOps){.ctx=o,.owns_actual_fresh_dictionary=fresh,.owns_game_settings=game,
  .owns_actual_stage_visit=visit,.owns_actual_reward=no_reward,.owns_actual_unlock_visit=no_unlock,.next_actual_identity=no_allocate};
 bool ok=true;
 for(unsigned i=0;i<4&&ok;i++){
    o->preparing=i;MarvelSourceSaveOwner*actual=save_row(o,i);
    ok=actual&&marvel_source_save_progress_prepare(&o->progress[i],&o->ops,actual,s->lock)&&
      !o->progress[i].dictionary_count&&!o->progress[i].cubes_unlocked;
    if(ok)++o->bound;
 }
 o->preparing_now=false;
 if(SDL_UnlockMutex(s->lock))ok=false;
 if(!ok||o->bound!=4)return fail(o);
 o->prepared=true;return true;
}
bool marvel_product_stage_save_read_existing(void*u,const MarvelSourceSaveGame*s,const MarvelStageDataObject*d,uint64_t v,MarvelCookedGuid id,bool*out)
{
 MarvelProductStageSaveReadOwner*o=u;
 if(!live(o)||!o->prepared||!s||s->player_index>=4||!out)return false;
 MarvelSourceSaveOwner*r=save_row(o,s->player_index);
 MarvelSourceSaveProgressOwner*p=&o->progress[s->player_index];
 return r&&(&r->save==s)&&p->prepared&&p->save_owner==r&&p->source_save_lock==o->system->lock&&
    visit(o,r,d,v,id)&&marvel_source_save_progress_read_existing(p,d,v,id,out);
}
