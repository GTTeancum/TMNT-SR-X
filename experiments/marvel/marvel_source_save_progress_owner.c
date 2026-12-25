#include "marvel_source_save_progress_owner.h"
#include <stdlib.h>
#include <string.h>
static bool fail(MarvelSourceSaveProgressOwner*p){if(p)p->failed=true;return false;}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static bool live(const MarvelSourceSaveProgressOwner*p){
 const MarvelSourceSaveOwner*o=p?p->save_owner:NULL;const MarvelSourceSaveGame*s=o?&o->save:NULL;
 return p&&p->prepared&&!p->failed&&p->ops&&o&&o->live&&!o->failed&&!o->visual_readonly&&o->source_product_ctor&&o->source_ctor_complete&&o->source_load_complete&&s->id==p->save_identity&&s->generation==p->generation&&s->stages==p->stages&&s->stages->live&&s->settings&&s->settings->source.data==p->game_source.data&&s->settings->source.size==p->game_source.size&&
 o->ops&&o->ops->owns_catalog(o->ops->ctx,s->catalog,s->stages,s->settings)&&p->ops->owns_game_settings(p->ops->ctx,p->generation,p->game_source)&&p->source_save_lock&&p->dictionary_count<=64&&p->cubes_unlocked<=p->cube_count;
}
typedef struct CubeRead{MarvelCookedBytes rows[64];size_t count,seen;bool declared;}CubeRead;
static bool cubes(void*u,const MarvelCookedGlobalField*f){
 CubeRead*x=u;
 if(!f->list&&!strcmp(f->owner,"GameSettings")&&!strcmp(f->name,"CosmicCubePickups")){
  if(x->declared||f->kind!=MARVEL_GLOBAL_LIST_COUNT||f->u.count>64)return false;x->declared=true;x->count=f->u.count;return true;
 }
 if(f->list&&!strcmp(f->list,"CosmicCubePickups")){
  if(!x->declared||strcmp(f->owner,"String")||strcmp(f->name,"Value")||f->kind!=MARVEL_GLOBAL_STRING||f->width!=1||f->index!=x->seen||f->index>=x->count||!f->u.text[0].size)return false;
  x->rows[x->seen++]=f->u.text[0];
 }
 return true;
}
bool marvel_source_save_progress_prepare(MarvelSourceSaveProgressOwner*p,const MarvelSourceSaveProgressOps*ops,MarvelSourceSaveOwner*o,SDL_mutex*lock){
 if(!p||p->prepared||p->failed||!ops||!o||!lock||!o->live||o->failed||o->visual_readonly||!o->source_product_ctor||!o->source_ctor_complete||!o->source_load_complete||o->save.loaded||!o->save.stages||!o->save.stages->live||o->save.last_story_stage.size||!o->save.settings||!o->save.settings->ready||
 !ops->owns_actual_fresh_dictionary||!ops->owns_game_settings||!ops->owns_actual_stage_visit||!ops->owns_actual_reward||!ops->owns_actual_unlock_visit||!ops->next_actual_identity||
 !ops->owns_actual_fresh_dictionary(ops->ctx,o)||!ops->owns_game_settings(ops->ctx,o->save.generation,o->save.settings->source))return false;
 for(size_t j=0;j<o->save.stage_count;j++)if(o->save.stage[j].completed)return false;
 CubeRead read={0};MarvelCookedGameSettingsOps read_ops={.ctx=&read,.field=cubes};MarvelCookedStage01Globals game={0};
 if(marvel_cooked_game_settings_read(o->save.settings->source,&read_ops,&game,NULL)!=MARVEL_GAME_SETTINGS_OK||!read.declared||read.seen!=read.count)return false;
 *p=(MarvelSourceSaveProgressOwner){.ops=ops,.save_owner=o,.stages=o->save.stages,.save_identity=o->save.id,.generation=o->save.generation,.game_source=o->save.settings->source,.cube_count=read.count,.source_save_lock=lock,.prepared=true};
 memcpy(p->cube_catalog,read.rows,read.count*sizeof read.rows[0]);return live(p)||fail(p);
}
static bool stage_live(const MarvelSourceSaveProgressOwner*p,const MarvelStageDataObject*s){
 if(!live(p)||!s||!s->handle||!s->occurrence.row.name.data||!s->occurrence.row.name.size)return false;
 for(size_t i=0;i<p->stages->count;i++)if(marvel_stage_data_catalog_at(p->stages,i)==s)return true;return false;
}
const MarvelSourceStageCompletion *marvel_source_save_progress_find(const MarvelSourceSaveProgressOwner*p,const MarvelStageDataObject*s){
 if(!stage_live(p,s))return NULL;
 for(size_t i=0;i<p->dictionary_count;i++){MarvelSourceStageCompletion*r=p->dictionary[i];if(r&&same(r->stage->occurrence.row.name,s->occurrence.row.name))return r->stage==s?r:NULL;}return NULL;
}
static MarvelSourceStageCompletion *get_or_create(MarvelSourceSaveProgressOwner*p,const MarvelStageDataObject*s){
 MarvelSourceStageCompletion*r=(MarvelSourceStageCompletion*)marvel_source_save_progress_find(p,s);if(r)return r;
 if(!stage_live(p,s)||p->dictionary_count>=64)return NULL;
 /* Original constructor creates independent List<Guid>, CLR fields zero;
  * original GetOrCreate explicitly sets CompletionCount=0 before Add. */
 r=calloc(1,sizeof*r);if(!r)return NULL;
 if(!p->ops->next_actual_identity(p->ops->ctx,&r->identity)||!r->identity){free(r);return NULL;}
 r->stage=s;r->completion_count=0;p->dictionary[p->dictionary_count++]=r;return r;
}
static bool contains(const MarvelSourceStageCompletion*r,MarvelCookedGuid id){
 for(size_t i=0;i<r->challenge_count;i++)if(!memcmp(r->challenges_completed[i].identity,id.identity,16))return true;return false;
}
static bool cube(MarvelSourceSaveProgressOwner*p,MarvelCookedBytes id){
 /* Original CosmicCubeID.IsEmpty or GetCosmicCubeIndex()<0 returns without
  * mutation. Original List<string>.Contains/Add preserves exact ID. */
 if(!id.size)return true;size_t i=0;
 for(;i<p->cube_count;i++)if(same(p->cube_catalog[i],id))break;
 if(i==p->cube_count)return true;
 for(size_t j=0;j<p->cubes_unlocked;j++)if(same(p->unlocked_cubes[j],p->cube_catalog[i]))return true;
 if(p->cubes_unlocked>=p->cube_count)return false;
 p->unlocked_cubes[p->cubes_unlocked++]=p->cube_catalog[i];return true;
}
bool marvel_source_save_progress_check(MarvelSourceSaveProgressOwner*p,const MarvelStageDataObject*s,uint64_t v,MarvelCookedGuid id,bool*out){
 if(!out||!stage_live(p,s)||!v||!p->ops->owns_actual_stage_visit(p->ops->ctx,p->save_owner,s,v,id)||SDL_LockMutex(p->source_save_lock))return false;
 MarvelSourceStageCompletion*r=get_or_create(p,s);bool ok=r!=NULL;
 if(ok)*out=contains(r,id);
 if(SDL_UnlockMutex(p->source_save_lock))ok=false;return ok||fail(p);
}
bool marvel_source_save_progress_unlock_checked(MarvelSourceSaveProgressOwner*p,const MarvelStageDataObject*s,uint64_t v,MarvelCookedGuid id,MarvelCookedBytes reward){
 if(!stage_live(p,s)||!v||!p->ops->owns_actual_reward(p->ops->ctx,s,id,reward)||
 !p->ops->owns_actual_unlock_visit(p->ops->ctx,p->save_owner,s,v,id)||SDL_LockMutex(p->source_save_lock))return false;
 const MarvelSourceStageCompletion*r=marvel_source_save_progress_find(p,s);
 bool ok=r&&contains(r,id)&&cube(p,reward);
 if(SDL_UnlockMutex(p->source_save_lock))ok=false;return ok||fail(p);
}
