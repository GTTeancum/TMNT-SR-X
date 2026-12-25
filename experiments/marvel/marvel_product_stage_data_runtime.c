#include "marvel_product_stage_data_runtime.h"
#include "marvel_product_player_save_registry.h"
#include "marvel_product_source_singletons.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>
static bool fail(MarvelProductStageDataRuntime*o){if(o)o->failed=true;return false;}
static bool live(const MarvelProductStageDataRuntime*o)
{
 return o&&o->prepared&&!o->failed&&o->globals&&o->globals->constructed&&!o->globals->failed&&o->globals->data&&
    o->children&&o->children->globals==o->globals&&o->children->prepared&&!o->children->failed;
}
static bool next(MarvelProductStageDataRuntime*o,uint64_t*out)
{
 if(!out||!live(o)||!marvel_product_global_services_identity_begin(o->globals))return false;
 bool ok=*o->globals->serial<UINT64_MAX;
 if(ok)*out=++*o->globals->serial;
 return marvel_product_global_services_identity_end(o->globals)&&ok;
}
bool marvel_product_stage_data_runtime_prepare(MarvelProductStageDataRuntime*o,MarvelProductGlobalServices*g,MarvelStage01ProductChallengeOwner*q)
{
 if(!o||o->prepared||!g||!g->constructed||g->failed||g->data->stage_loaded||!q||q->globals!=g||!q->prepared||q->captured||
    !q->source||!q->source->owns_actual_data_init||!q->source->owns_actual_data_setup||
    !q->source->read_actual_current_stage_data||!q->source->check_existing_save_completion)return false;
 *o=(MarvelProductStageDataRuntime){.globals=g,.children=q,.prepared=true};return live(o);
}
static bool matches(MarvelCookedBytes a,MarvelCookedBytes b)
{return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static bool text(MarvelCookedBytes a,const char*b)
{return marvel_cooked_string_equals(a,b);}
static bool source_list(MarvelProductStageDataRuntime*o,MarvelCookedBytes s,MarvelProductStageIDList*l)
{
 /* ParisEngine #10739 new List<StageID> even if null/empty. Nonempty
    String.Split(',') preserves all tokens, including zero-length tokens.
    Source StageID..ctor #10746 invokes CollectionIDStringIndexed .ctor
    with stored string and _index=-1; no lookup occurs until GetStage. */
 if(!next(o,&l->identity)||(!s.data&&s.size))return false;
 if(!s.size)return true;
 size_t count=1;for(size_t i=0;i<s.size;++i)if(s.data[i]==','){if(count==SIZE_MAX)return false;++count;}
 if(count>SIZE_MAX/sizeof *l->rows)return false;
 l->rows=calloc(count,sizeof *l->rows);if(!l->rows)return false;l->allocated=count;
 size_t start=0;
 for(size_t end=0;end<=s.size;++end)if(end==s.size||s.data[end]==','){
    if(l->count>=count)return false;
    MarvelProductStageIDValue*r=l->rows+l->count;
    if(!next(o,&r->identity))return false;
    r->id=(MarvelCookedBytes){s.data+start,end-start};r->index=-1;++l->count;start=end+1;
 }
 return l->count==count;
}
static const MarvelProductStageDataRuntimeRow*find(const MarvelProductStageDataRuntime*o,const MarvelStageDataObject*d)
{
 if(!live(o)||!d||!o->catalog_generation||o->globals->data->stage_catalog.generation!=o->catalog_generation)return NULL;
 for(size_t i=0;i<o->count;++i)if(o->rows[i].actual==d)
    return marvel_stage_data_catalog_at(&o->globals->data->stage_catalog,i)==d?o->rows+i:NULL;
 return NULL;
}
const MarvelProductStageDataRuntimeRow*marvel_product_stage_data_runtime_find(const MarvelProductStageDataRuntime*o,const MarvelStageDataObject*d)
{return o&&o->first_complete?find(o,d):NULL;}
bool marvel_product_stage_data_runtime_owns_init(void*u,const MarvelStageDataObject*d,uint64_t v,bool initial)
{
 MarvelProductStageDataRuntime*o=u;
 return live(o)&&find(o,d)&&o->current==d&&o->current_visit==v&&v&&o->phase==1&&o->initial==initial&&
   (initial?marvel_product_global_services_step_current(o->globals,MARVEL_GLOBAL_STAGE_LIST):o->first_complete&&o->globals->data->current_stage==d);
}
bool marvel_product_stage_data_runtime_owns_setup(void*u,const MarvelStageDataObject*d,uint64_t v)
{
 MarvelProductStageDataRuntime*o=u;
 return live(o)&&find(o,d)&&o->current==d&&o->current_visit==v&&v&&o->phase==2&&o->initial&&
    o->initial_inits==o->count&&marvel_product_global_services_step_current(o->globals,MARVEL_GLOBAL_STAGE_LIST);
}
static bool init(MarvelProductStageDataRuntime*o,MarvelProductStageDataRuntimeRow*r,bool initial)
{
 if(!r||!r->actual||o->phase||r->init_visits!=(initial?0u:1u))return false;
 const MarvelCookedStageRow*d=&r->actual->occurrence.row;
 MarvelProductStageDataInit*i=r->init+r->init_visits;
 if(!d->name.data||!d->name.size||d->name.size>SIZE_MAX-4||i->visit||!next(o,&i->visit))return false;
 /* StageData.Init #10738 actual source LocID "lvl"+Name. Its source setter
    invalidates cached string index. Existing next/prereq List.Clear then
    assigns fresh list, in original order. Old list/children stay allocated
    to avoid invalidating any source UI views before context retirement. */
 i->loc_id=malloc(d->name.size+4);if(!i->loc_id)return false;
 memcpy(i->loc_id,"lvl",3);memcpy(i->loc_id+3,d->name.data,d->name.size);i->loc_length=d->name.size+3;i->loc_id[i->loc_length]=0;i->loc_index=-1;
 if(r->init_visits)r->init[r->init_visits-1].next.count=0;
 if(!source_list(o,d->next_stages,&i->next))return false;
 if(r->init_visits)r->init[r->init_visits-1].prerequisites.count=0;
 if(!source_list(o,d->prerequisites,&i->prerequisites))return false;
 o->phase=1;o->current=r->actual;o->current_visit=i->visit;o->initial=initial;
 bool ok=!d->game_stage||marvel_stage01_product_challenges_data_init(o->children,r->actual,i->visit,initial);
 o->phase=0;o->current=NULL;o->current_visit=0;o->initial=false;
 if(!ok)return false;++r->init_visits;return true;
}
static bool episode(MarvelCookedBytes name,int32_t*out)
{
 /* StageData.Setup #10737: IndexOf("Stage"), Substring suffix,
    Convert.ToInt32, source catches conversion exception. Actual shipped
    Stage names are ASCII; implement invariant signed decimal conversion
    without fabricating an episode for nonmatching or invalid suffix. */
 if(!name.data||!out)return false;
 size_t at=0;
 while(at+5<=name.size&&memcmp(name.data+at,"Stage",5))++at;
 if(at+5>name.size)return true;
 size_t i=at+5,end=name.size;
 while(i<end&&(name.data[i]==' '||name.data[i]=='\t'||name.data[i]=='\r'||name.data[i]=='\n'))++i;
 while(end>i&&(name.data[end-1]==' '||name.data[end-1]=='\t'||name.data[end-1]=='\r'||name.data[end-1]=='\n'))--end;
 bool neg=false;if(i<end&&(name.data[i]=='+'||name.data[i]=='-'))neg=name.data[i++]=='-';
 if(i==end)return true;
 int64_t n=0,limit=neg?-(int64_t)INT32_MIN:INT32_MAX;
 for(;i<end;++i){unsigned c=name.data[i];if(c<'0'||c>'9'||n>(limit-(c-'0'))/10)return true;n=n*10+(c-'0');}
 *out=(int32_t)(neg?-n:n);return true;
}
static bool setup(MarvelProductStageDataRuntime*o,MarvelProductStageDataRuntimeRow*r)
{
 if(!r||!r->actual||o->phase||r->init_visits!=1||r->setup_visits||!next(o,&r->setup_visit))return false;
 const MarvelCookedStageRow*d=&r->actual->occurrence.row;
 r->is_prologue=text(d->name,"Prologue");if(!episode(d->name,&r->episode_number))return false;
 o->phase=2;o->current=r->actual;o->current_visit=r->setup_visit;o->initial=true;
 bool ok=!d->game_stage||marvel_stage01_product_challenges_data_setup(o->children,r->actual,r->setup_visit);
 o->phase=0;o->current=NULL;o->current_visit=0;o->initial=false;
 if(!ok)return false;r->setup_visits=1;return true;
}
bool marvel_product_stage_data_runtime_load_setup(MarvelProductStageDataRuntime*o)
{
 if(!live(o)||o->first_complete||o->count||!marvel_product_global_services_step_current(o->globals,MARVEL_GLOBAL_STAGE_LIST)||
    !o->globals->data->stage_loaded||!marvel_stage01_product_challenges_owns(o->children))return fail(o);
 const MarvelStageDataCatalogOwner*c=&o->globals->data->stage_catalog;
 if(!c->live||c->count!=16||!c->generation||o->children->catalog!=c)return fail(o);
 o->catalog_generation=c->generation;o->count=c->count;
 /* Actual initial source StageData ctor #10732 owns empty List objects.
    Exact StageData.get_IsDebugOnly #10721 reads Name.StartsWith("Test").
    Current source names ASCII Stage01..15/Prologue have no such row, so
    original #10757 reverse check makes no removals. If a future source
    contains a debug row this fixed exact catalog path refuses it. */
 for(size_t i=0;i<o->count;++i){MarvelProductStageDataRuntimeRow*r=o->rows+i;r->actual=marvel_stage_data_catalog_at(c,i);
    if(!r->actual||!next(o,&r->initial_next_list)||!next(o,&r->initial_prerequisite_list))return fail(o);}
 for(size_t i=o->count;i-->0;){
    MarvelProductStageDataRuntimeRow*r=o->rows+i;
    MarvelCookedBytes name=r->actual->occurrence.row.name;
    if(!name.data)return fail(o);
    r->is_debug_only=name.size>=4&&!memcmp(name.data,"Test",4);
    if(r->is_debug_only)return fail(o);++o->debug_checks;
 }
 for(size_t i=0;i<o->count;++i){if(!init(o,o->rows+i,true))return fail(o);++o->initial_inits;}
 for(size_t i=0;i<o->count;++i){if(!setup(o,o->rows+i))return fail(o);++o->initial_setups;}
 o->first_complete=true;return marvel_product_stage_data_runtime_owns_loaded(o)||fail(o);
}
static bool owns_list(const MarvelProductStageDataRuntime*o,MarvelCookedBytes s,const MarvelProductStageIDList*l)
{
 if(!l->identity||l->count!=l->allocated||(!s.data&&s.size))return false;
 if(!s.size)return !l->allocated&&!l->rows;
 if(!l->rows||!l->count)return false;
 size_t start=0,index=0;
 for(size_t end=0;end<=s.size;++end)if(end==s.size||s.data[end]==','){
    if(index>=l->count)return false;
    const MarvelProductStageIDValue*r=l->rows+index;
    if(!r->identity||r->identity==l->identity||r->id.data!=s.data+start||r->id.size!=end-start)return false;
    for(size_t j=0;j<index;++j)if(l->rows[j].identity==r->identity)return false;
    if(r->index!=-1){
       bool actual=false;
       for(size_t j=0;j<o->count;++j){const MarvelStageDataObject*d=o->rows[j].actual;
          if(matches(d->occurrence.row.name,r->id)){actual=d->occurrence.row.index==r->index;break;}}
       if(!actual)return false;
    }
    ++index;start=end+1;
 }
 return index==l->count;
}
bool marvel_product_stage_data_runtime_owns_loaded(const MarvelProductStageDataRuntime*o)
{
 if(!live(o)||!o->first_complete||o->count!=16||o->debug_checks!=o->count||o->initial_inits!=o->count||o->initial_setups!=o->count||
    o->catalog_generation!=o->globals->data->stage_catalog.generation||!marvel_stage01_product_challenges_owns(o->children))return false;
 size_t children=0,child_inits=0;
 for(size_t i=0;i<o->count;++i){
    const MarvelProductStageDataRuntimeRow*r=o->rows+i;
    if(find(o,r->actual)!=r||r->is_debug_only||r->setup_visits!=1||!r->setup_visit||!r->initial_next_list||!r->initial_prerequisite_list||
       !r->init_visits||r->init_visits>2)return false;
    const MarvelProductStageDataInit*v=&r->init[r->init_visits-1];
    const MarvelCookedStageRow*d=&r->actual->occurrence.row;
    if(!v->visit||!v->loc_id||v->loc_length!=d->name.size+3||memcmp(v->loc_id,"lvl",3)||
       memcmp(v->loc_id+3,d->name.data,d->name.size)||v->loc_id[v->loc_length]||
       !owns_list(o,d->next_stages,&v->next)||!owns_list(o,d->prerequisites,&v->prerequisites))return false;
    if(r->init_visits==2&&(r->init[0].next.count||r->init[0].prerequisites.count||!r->init[0].visit))return false;
    if(d->game_stage){
       ++children;child_inits+=r->init_visits;
       size_t count=0;
       for(size_t j=0;j<o->children->count;++j){const MarvelStage01ProductChallenge*c=o->children->rows+j;
          if(c->stage!=r->actual)continue;
          if(c->ordinal!=count||c->challenge_id!=count||c->init_visits!=r->init_visits||!c->reset_visits)return false;
          ++count;}
       if(count!=d->challenge_count)return false;
    }
 }
 return o->children->data_setup_visits==children&&o->children->data_init_visits==child_inits;
}
bool marvel_product_stage_data_runtime_switch_init(MarvelProductStageDataRuntime*o,const MarvelProductPostbootLoader*l,const MarvelNYNativeCurrentContext*old,MarvelNYNativeContextKind target,uint64_t ticket)
{
 if(!marvel_product_stage_data_runtime_owns_loaded(o)||!l||!l->prepared||l->app->globals!=o->globals||!l->source_inflight||
    SDL_ThreadID()!=l->main_thread||!l->app->handed_off||!l->app->in_context_visit||!old||
    old->kind!=MARVEL_NY_NATIVE_ILLUSTRATION||target!=MARVEL_NY_NATIVE_STAGE||!ticket||l->thread||l->worker)return false;
 const MarvelNYNativeContextOwner*c=l->app->contexts;MarvelNYNativeAsyncState state={0};
 const MarvelStageDataObject*d=o->globals->data->current_stage;
 if(!c||!c->live||c->failed||!c->pending||c->pending_target!=target||c->pending_ticket!=ticket||
    c->loader_ticket!=ticket||c->loader_target!=target||!c->loader_worker||c->loader_old.actual_context!=old->actual_context||
    c->loader_old.kind!=old->kind||!c->story||c->story->phase!=MARVEL_NY_STORY_WAIT_STAGE||c->story->ticket!=ticket||
    !d||c->story->native_stage!=d->handle||!marvel_product_context_state_postboot_read_async(l->state,&state)||
    state.ticket!=ticket||state.worker||state.worker_alive||state.loading_state!=0)return false;
 MarvelProductStageDataRuntimeRow*r=(MarvelProductStageDataRuntimeRow*)find(o,d);
 return (r&&init(o,r,false)&&marvel_product_stage_data_runtime_owns_loaded(o))||fail(o);
}
bool marvel_product_stage_data_runtime_get_stage(MarvelProductStageDataRuntime*o,MarvelProductStageIDValue*v,
    void*ctx,bool(*owns_actual_get)(void*,const MarvelProductStageIDValue*),const MarvelStageDataObject**out)
{
 if(!out||!v||!owns_actual_get||!marvel_product_stage_data_runtime_owns_loaded(o))return false;
 bool member=false;
 for(size_t i=0;i<o->count;++i)for(unsigned j=0;j<o->rows[i].init_visits;++j){
    MarvelProductStageDataInit*r=o->rows[i].init+j;MarvelProductStageIDList*l[]={&r->next,&r->prerequisites};
    for(unsigned k=0;k<2;++k)for(size_t n=0;n<l[k]->allocated;++n)if(l[k]->rows+n==v){if(member)return false;member=true;}
 }
 if(!member||!v->identity||!owns_actual_get(ctx,v))return false;
 *out=NULL;if(!v->id.size)return true;
 /* Original StageID.GetStage #10748 lazily caches authored Index, not
    raw ordinal. GetStageIndexByName returns -1 for absent. Then actual
    GetStageDataByIndex returns first matching source stage or null. */
 if(v->index==-1)for(size_t i=0;i<o->count;++i){const MarvelStageDataObject*d=o->rows[i].actual;
    if(matches(d->occurrence.row.name,v->id)){v->index=d->occurrence.row.index;break;}}
 for(size_t i=0;i<o->count;++i)if(o->rows[i].actual->occurrence.row.index==v->index){*out=o->rows[i].actual;break;}
 return true;
}

static bool init_getter(MarvelProductStageDataRuntime*o,unsigned k)
{
 return live(o)&&o->phase==1&&o->current&&o->current_visit&&
    marvel_stage01_product_challenges_owns_data_init_getter(o->children,k)&&
    o->children->data_init_child->stage==o->current&&o->children->data_init_visit==o->current_visit&&
    marvel_product_stage_data_runtime_owns_init(o,o->current,o->current_visit,o->initial);
}
bool marvel_product_stage_data_runtime_owns_player_getter(void*u){return init_getter(u,1);}
bool marvel_product_stage_data_runtime_owns_gameinfo_getter(void*u){return init_getter(u,2);}
static bool host_save(MarvelProductStageDataRuntime*o,const MarvelSourcePlayerManager*m,const MarvelSourceSaveGame**out)
{
 if(!live(o)||!out||m!=&o->globals->data->players||m->failed||m->class_empty_only||
    m->count>MARVEL_SOURCE_MAX_PLAYERS||!o->globals->data->player_saves)return false;
 *out=NULL;
 for(size_t i=0;i<m->count;++i){
    const MarvelSourcePlayer*p=m->rows+i;if(!p->live)return false;
    if(!p->local)continue;
    /* Actual PlayerManager.LocalHostPlayer first IsLocalPlayer. Source
       PlayerInfo.Save refers to actual retained GameSave object. */
    if(!p->save)return true;
    MarvelSourceSaveOwner*s=marvel_product_player_saves_find(o->globals->data->player_saves,p->save);
    if(!s||s->save.id!=p->save)return false;
    *out=&s->save;return true;
 }
 return true;
}
bool marvel_product_stage_data_runtime_read_local_host_save(void*u,const MarvelSourcePlayerManager*m,const MarvelSourceSaveGame**out)
{
 MarvelProductStageDataRuntime*o=u;
 return init_getter(o,1)&&marvel_product_global_services_player_singleton(o->globals)&&host_save(o,m,out);
}
bool marvel_product_stage_data_runtime_owns_init_host_save(void*u,const MarvelSourcePlayerManager*m,const MarvelSourceSaveGame*s)
{
 MarvelProductStageDataRuntime*o=u;const MarvelSourceSaveGame*actual=NULL;
 return live(o)&&o->phase==1&&o->children->data_init_child&&o->children->data_init_visit==o->current_visit&&s&&host_save(o,m,&actual)&&actual==s;
}
bool marvel_product_stage_data_runtime_read_current_stage_data(void*u,const MarvelStageDataObject**out)
{
 MarvelProductStageDataRuntime*o=u;uint64_t id=0;
 if(!out||!init_getter(o,2)||!o->globals->source_singletons||
    !marvel_product_source_game_info_get(o->globals->source_singletons,&id)||
    !marvel_product_source_game_info_owns(o->globals->source_singletons,id))return false;
 const MarvelStageDataObject*d=o->globals->data->current_stage;
 if(d&&!find(o,d))return false;*out=d;return true;
}
