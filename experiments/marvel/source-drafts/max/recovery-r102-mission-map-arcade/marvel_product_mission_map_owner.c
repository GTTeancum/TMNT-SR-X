#include "marvel_product_mission_map_owner.h"
#include "marvel_product_source_singletons.h"
#include "marvel_product_player_save_registry.h"
#include <limits.h>
#include <math.h>
#include <string.h>
#define T(x) "ParisSerializer." #x "ReadWriter"
enum {RESET_MODE=1,RESET_NODES,RESET_LINKS,RESET_SETUP,RESET_TAIL};
static bool fail(MarvelProductMissionMapOwner*r){if(r)r->failed=true;return false;}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b)
{return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static MarvelProductGlobalServices*globals(const MarvelProductMissionMapOwner*r)
{return r->init->frontend->binding->app->globals;}
static bool root(const MarvelProductMissionMapOwner*r)
{
 return r&&r->prepared&&!r->failed&&r->ops&&r->init&&r->init->prepared&&!r->init->failed&&
    r->init->frontend&&r->init->frontend->prepared&&!r->init->frontend->failed&&
    r->init->frontend->binding&&r->init->frontend->binding->app&&globals(r)&&globals(r)->data&&r->stage&&r->stage->globals==globals(r)&&
    globals(r)->stage_data_runtime==r->stage&&r->ops->owns_actual_owner(r->ops->ctx,r);
}
static bool reset_scope(const MarvelProductMissionMapOwner*r)
{
 if(!root(r)||!r->dictionary_constructed||r->init->node_dictionary!=r||!r->init->init_tail_completed)return false;
 const MarvelProductPostbootFrontend*f=r->init->frontend;
 return f->phase==7&&f->info&&f->info->base_init==1&&f->info->base_reset==1&&f->menu.reset_visits==1&&
    marvel_product_postboot_registry_owns_entering(&f->binding->registry,f->info)&&
    marvel_product_postboot_frontend_owns_menu_context((void*)f,&f->menu);
}
static bool next_identity(MarvelProductMissionMapOwner*r,uint64_t*out)
{
 MarvelProductGlobalServices*g=globals(r);
 if(!out||*out||!marvel_product_global_services_identity_begin(g))return false;
 bool ok=*g->serial<UINT64_MAX;if(ok)*out=++*g->serial;
 return marvel_product_global_services_identity_end(g)&&ok;
}
bool marvel_product_mission_map_prepare(MarvelProductMissionMapOwner*r,MarvelProductMissionInitOwner*i,MarvelProductStageDataRuntime*s,const MarvelProductMissionMapOps*h)
{
 if(!r||r->prepared||!i||!s||!h||!h->ctx||!h->owns_actual_owner||!h->owns_actual_story_request||
    !h->read_actual_frame_rect||!h->set_actual_start_anim_id||!h->set_actual_current_anim||!h->read_actual_cheat51||
    !h->owns_actual_persisted_host_save||!h->write_actual_timer_value||!h->update_actual_stage_info_tail||!h->set_actual_bg||
    !h->read_actual_map_music_matches||!h->play_actual_map_music||!h->finish_actual_story_reset||!h->owns_actual_story_reset_tail||
    !marvel_product_stage_data_runtime_owns_loaded(s))return false;
 *r=(MarvelProductMissionMapOwner){.ops=h,.init=i,.stage=s,.prepared=true};return root(r)||fail(r);
}
bool marvel_product_mission_map_construct_dictionary(void*u,const MarvelProductMissionInitOwner*i,const void**out)
{
 MarvelProductMissionMapOwner*r=u;
 if(!root(r)||!out||*out||i!=r->init||r->dictionary_constructed||r->count||
    !marvel_product_mission_init_owns_dictionary_ctor(i)||!next_identity(r,&r->dictionary_identity))return fail(r);
 r->dictionary_constructed=true;*out=r;return true;
}
bool marvel_product_mission_map_owns_dictionary(void*u,const MarvelProductMissionInitOwner*i,const void*d,bool empty)
{
 MarvelProductMissionMapOwner*r=u;
 return root(r)&&i==r->init&&d==r&&r->dictionary_constructed&&r->dictionary_identity&&r->count<=16&&(!empty||!r->count);
}
bool marvel_product_mission_map_owns_gameinfo_getter(const MarvelProductMissionMapOwner*r)
{return reset_scope(r)&&((r->phase==RESET_MODE&&(r->gameinfo_getter==1||r->gameinfo_getter==2))||(r->phase==RESET_TAIL&&r->gameinfo_getter==3));}
bool marvel_product_mission_map_owns_player_getter(const MarvelProductMissionMapOwner*r)
{return reset_scope(r)&&r->phase==RESET_SETUP&&r->player_getter==1;}
static bool mode(MarvelProductMissionMapOwner*r,unsigned occurrence,unsigned*out)
{
 MarvelProductSourceSingletons*s=globals(r)->source_singletons;uint64_t id=0;
 if(!s||!out||r->gameinfo_getter)return false;
 r->gameinfo_getter=occurrence;
 bool ok=marvel_product_mission_map_owns_gameinfo_getter(r)&&marvel_product_source_game_info_get(s,&id)&&id==s->game_info;
 r->gameinfo_getter=0;if(ok)*out=s->game_mode;return ok;
}
static MarvelNativeMenuControl*child(MarvelNativeMenuTree*t,uint64_t parent,MarvelCookedBytes name)
{
 for(size_t i=0;i<t->count;i++){
    MarvelNativeMenuControl*n=t->node+i;if(n->parent!=parent)continue;
    if(eq(n->source->base.name,name))return n;
    MarvelNativeMenuControl*q=child(t,n->id,name);if(q)return q;
 }
 return NULL;
}
static MarvelProductMissionMapNode*lookup(MarvelProductMissionMapOwner*r,MarvelCookedBytes id)
{
 for(size_t i=0;i<r->count;i++)if(eq(r->nodes[i].stage->occurrence.row.name,id))return r->nodes+i;
 return NULL;
}
static bool own_node(const MarvelProductMissionMapOwner*r,const MarvelProductMissionMapNode*n)
{
 if(!root(r)||!n)return false;
 for(size_t i=0;i<r->count;i++)if(n==r->nodes+i)return n->live&&n->identity&&n->next_identity&&n->previous_identity&&
    n->stage&&marvel_product_stage_data_runtime_find(r->stage,n->stage)&&n->control&&n->control->live&&
    n->next_count<=16&&n->previous_count<=16;
 return false;
}
static bool edge_value(MarvelProductMissionMapOwner*r,const MarvelNativeMenuControl*n,bool left,float*out)
{
 float p[3];int32_t rect[4];
 if(!r->init->ops->read_actual_position(r->init->ops->ctx,n,p)||!isfinite(p[0])||
    !r->ops->read_actual_frame_rect(r->ops->ctx,n,rect)||rect[2]<0||rect[3]<0)return false;
 int64_t right=(int64_t)rect[0]+rect[2];if(right>INT32_MAX||right<INT32_MIN)return false;
 *out=left?p[0]+(float)right:p[0]-(float)rect[0];return isfinite(*out);
}
static bool construct_nodes(MarvelProductMissionMapOwner*r)
{
 const MarvelStageDataCatalogOwner*c=&globals(r)->data->stage_catalog;
 MarvelProductMissionInitOwner*i=r->init;MarvelNativeMenuTree*t=&i->frontend->tree;
 for(size_t j=0;j<c->count;j++){
    const MarvelStageDataObject*s=marvel_stage_data_catalog_at(c,j);if(!s)return false;
    MarvelNativeMenuControl*a=child(t,i->stages->id,s->occurrence.row.name);
    /* Original first scoped child lookup then isinst AnimatedObjectControl;
       genuine miss or wrong type skips this source StageData row. */
    if(!a||!marvel_cooked_string_equals(a->source->base.reader_name,T(AnimatedObjectControl)))continue;
    if(r->count==16||lookup(r,s->occurrence.row.name)||!i->frontend->menu.art->owns_control(i->frontend->menu.art->ctx,a))return false;
    MarvelProductMissionMapNode*n=r->nodes+r->count;
    /* #1909 new distinct item, Empty Rectangle, two new lists, actual
       Anim/Stage backing fields, then actual GetSelectionZone. */
    if(!next_identity(r,&n->identity)||!next_identity(r,&n->next_identity)||!next_identity(r,&n->previous_identity))return false;
    n->control=a;n->stage=s;
    if(!i->ops->read_actual_selection_zone(i->ops->ctx,a,n->zone))return false;
    n->live=true;++r->count; /* Original dictionary Add happens after ctor. */
    float v;
    if(!edge_value(r,a,true,&v))return false;
    if(v<i->left_most_node){if(!edge_value(r,a,true,&i->left_most_node))return false;}
    if(!edge_value(r,a,false,&v))return false;
    if(v>r->right_most_node){if(!edge_value(r,a,false,&r->right_most_node))return false;}
 }
 return r->count==16; /* independently verified complete original shipped map */
}
static MarvelProductStageIDList*stage_list(MarvelProductMissionMapOwner*r,const MarvelStageDataObject*s,bool next)
{
 const MarvelProductStageDataRuntimeRow*d=marvel_product_stage_data_runtime_find(r->stage,s);
 if(!d||!d->init_visits||d->init_visits>2)return NULL;
 /* StageData owns mutable List<StageID> cache; only exact current list. */
 size_t row=(size_t)(d-r->stage->rows);if(row>=r->stage->count)return NULL;
 MarvelProductStageDataInit*i=r->stage->rows[row].init+d->init_visits-1;
 return next?&i->next:&i->prerequisites;
}
static bool link_nodes(MarvelProductMissionMapOwner*r)
{
 for(size_t j=0;j<r->count;j++){
    MarvelProductMissionMapNode*n=r->nodes+j;const MarvelProductStageIDList*l=stage_list(r,n->stage,true);
    if(!l||!l->identity||l->count>l->allocated)return false;
    for(size_t k=0;k<l->count;k++){
       /* NextStageIDs.ID string -> Dictionary.TryGetValue; no GetStage
          or StageID cache mutation on this original source branch. */
       MarvelProductMissionMapNode*to=lookup(r,l->rows[k].id);if(!to)continue;
       if(n->next_count==16)return false;n->next[n->next_count++]=to;++r->forward_links;
       bool already=false;for(size_t m=0;m<to->previous_count;m++)if(to->previous[m]==n){already=true;break;}
       if(!already){if(to->previous_count==16)return false;to->previous[to->previous_count++]=n;++r->reverse_links;}
    }
 }
 return r->forward_links==20&&r->reverse_links==20; /* actual complete source link census */
}
static bool anim(MarvelProductMissionMapOwner*r,MarvelProductMissionMapNode*n)
{
 const char*clip=n->selected?"Nodeactive":n->locked?"Nodelocked":"Nodeunlocked";
 /* #1925 original StartAnim.ID setter then actual Animator.CurrentAnimationName. */
 return r->ops->set_actual_start_anim_id(r->ops->ctx,n,clip)&&r->ops->set_actual_current_anim(r->ops->ctx,n,clip);
}
static bool profile_scope(const MarvelProductMissionMapOwner*r)
{return reset_scope(r)&&r->phase==RESET_SETUP&&r->profile&&r->host&&r->profile->save.source_progress&&
 r->host->save==r->profile->save.id&&r->profile->save.owner==r->host->id&&r->profile->save.stages==&globals(r)->data->stage_catalog;}
static bool owns_snapshot(void*u,const MarvelSourceSaveGame*s,const MarvelSourceSaveProgressOwner*p)
{
 MarvelProductMissionMapOwner*r=u;return profile_scope(r)&&r->completion_stage&&s==&r->profile->save&&p==s->source_progress;
}
typedef struct CompletionRead {MarvelProductMissionMapOwner*map;bool complete;} CompletionRead;
/* visit_snapshot accepts one shared ctx; keep the exact source stage
 * pointer in the reached owner, and return result via this local visit. */
static bool snapshot_owns(void*u,const MarvelSourceSaveGame*s,const MarvelSourceSaveProgressOwner*p)
{CompletionRead*q=u;return q&&owns_snapshot(q->map,s,p);}
static bool snapshot_read(void*u,const MarvelSourceSaveGame*s,const MarvelSourceStageCompletion*const*rows,size_t count,const MarvelCookedBytes*cubes,size_t cube_count)
{
 (void)cubes;(void)cube_count;
 CompletionRead*q=u;MarvelProductMissionMapOwner*r=q->map;
 if(!snapshot_owns(q,s,s->source_progress))return false;
 q->complete=false;
 for(size_t i=0;i<count;i++)if(rows[i]->stage==r->completion_stage){q->complete=rows[i]->completion_count>0;break;}
 return true;
}
static bool completed(MarvelProductMissionMapOwner*r,const MarvelStageDataObject*s,bool*out)
{
 if(!out||!s||r->completion_stage||!profile_scope(r)||!marvel_product_stage_data_runtime_find(r->stage,s))return false;
 /* #417 ordinary ID branch, actual GetStageProgressInfo noncreating
    sparse dictionary then CompletionCount>0. No projected StageList flag. */
 CompletionRead q={r,false};r->completion_stage=s;
 bool ok=marvel_source_save_progress_visit_snapshot(r->profile->save.source_progress,&r->profile->save,&q,snapshot_owns,snapshot_read);
 r->completion_stage=NULL;if(ok)*out=q.complete;return ok;
}
static bool stage_id_get(void*u,const MarvelProductStageIDValue*v)
{MarvelProductMissionMapOwner*r=u;return profile_scope(r)&&v&&v==r->stage_id_live;}
static bool unlocked(MarvelProductMissionMapOwner*r,const MarvelStageDataObject*s,uint64_t seen,bool*out)
{
 if(!out||!profile_scope(r)||!s||r->cheat_stage||r->stage_id_live)return false;
 const MarvelProductStageDataRuntimeRow*row=marvel_product_stage_data_runtime_find(r->stage,s);
 if(!row)return false;size_t index=(size_t)(row-r->stage->rows);
 if(index>=64||(seen&(UINT64_C(1)<<index)))return false;
 seen|=UINT64_C(1)<<index;
 /* #420 independent CheatManager.IsActive(51) at every recursion. */
 bool cheat=false;r->cheat_stage=s;
 bool ok=r->ops->read_actual_cheat51(r->ops->ctx,r,&cheat);r->cheat_stage=NULL;
 if(!ok)return false;if(cheat){*out=true;return true;}
 MarvelProductStageIDList*l=stage_list(r,s,false);if(!l||!l->identity||l->count>l->allocated)return false;
 if(!l->count){*out=true;return true;}
 l=stage_list(r,s,false);if(!l||!l->rows)return false;
 for(size_t k=0;k<l->count;k++){
    const MarvelStageDataObject*prereq=NULL;r->stage_id_live=l->rows+k;
    ok=marvel_product_stage_data_runtime_get_stage(r->stage,r->stage_id_live,r,stage_id_get,&prereq);
    r->stage_id_live=NULL;if(!ok)return false;if(!prereq)continue;
    bool u=false,c=false;if(!unlocked(r,prereq,seen,&u))return false;
    if(!u){*out=false;return true;}
    if(!completed(r,prereq,&c))return false;if(!c){*out=false;return true;}
 }
 *out=true;return true;
}
static bool setup_nodes(MarvelProductMissionMapOwner*r)
{
 MarvelProductGlobalServices*g=globals(r);MarvelProductLocalNetwork*n=g->local?g->local->network:NULL;
 if(!n||r->player_getter)return false;
 r->player_getter=1;bool ok=marvel_product_global_services_player_singleton(g);r->player_getter=0;
 bool connected=true;
 /* #10300 NetworkedHostPlayer -> actual disconnected LocalHostPlayer
    first local row. This first Story route requires real accepted host. */
 if(!ok||!marvel_product_local_network_connected(n,&connected)||connected)return false;
 MarvelSourcePlayerManager*m=&g->data->players;if(m->count!=1||!m->rows[0].live||!m->rows[0].local||
    !m->rows[0].source_net_info_assigned||m->rows[0].source_net_info)return false;
 r->host=m->rows;r->profile=marvel_product_player_saves_find(g->data->player_saves,r->host->save);
 if(!r->profile||r->profile!=&g->data->save||!r->profile->save.accepted_eula||!r->profile->save.loaded||
    !r->ops->owns_actual_persisted_host_save(r->ops->ctx,r,r->host,r->profile)||!profile_scope(r))return false;
 r->initialized=true;bool host=false;
 if(!marvel_product_local_network_read_is_host(n,&host)||!host)return false;
 for(size_t j=0;j<r->count;j++){
    MarvelProductMissionMapNode*p=r->nodes+j;
    if(p->stage->occurrence.row.index==0){
       /* #1927 only original index0 DISPLAY state, not a Save completion. */
       p->completed=true;p->locked=false;if(!anim(r,p))return false;continue;
    }
    bool u=false,c=false;if(!unlocked(r,p->stage,0,&u))return false;
    p->locked=!u;if(!anim(r,p)||!completed(r,p->stage,&c))return false;p->completed=c;
 }
 MarvelCookedBytes last=r->profile->save.last_story_stage,first=g->data->game.first_stage;
 if(!first.data||!first.size||(!last.data&&last.size))return false;
 r->current=lookup(r,last.size?last:first);if(!r->current)return false;
 for(size_t hops=0;r->current->locked&&r->current->previous_count;hops++){
    if(hops>=r->count)return false;r->current=r->current->previous[0];if(!own_node(r,r->current))return false;
 }
 /* Highlight is original automatic StageSetup UI selection, never
    GameInfo.CurrentStageData or user Accept/Launch. */
 if(!marvel_product_menu_context_set_visible(&r->init->frontend->menu,r->init->cursor,true))return false;
 for(size_t j=0;j<r->count;j++){r->nodes[j].selected=false;if(!anim(r,r->nodes+j))return false;}
 r->current->selected=true;if(!anim(r,r->current))return false;
 return r->ops->update_actual_stage_info_tail(r->ops->ctx,r,r->current);
}
bool marvel_product_mission_map_reset_story(MarvelProductMissionMapOwner*r)
{
 if(!reset_scope(r)||r->phase||r->reset_complete||r->cleared||r->count||
    !r->ops->owns_actual_story_request(r->ops->ctx,r))return fail(r);
 MarvelProductMenuContext*m=&r->init->frontend->menu;unsigned game_mode=UINT_MAX;
 r->phase=RESET_MODE;
 if(!mode(r,1,&game_mode)||game_mode!=0||!marvel_product_menu_context_set_visible(m,r->init->story,true)||
    !mode(r,2,&game_mode)||game_mode!=0||!marvel_product_menu_context_set_visible(m,r->init->arcade,false)||
    !marvel_product_menu_context_set_visible(m,r->init->bg_fade,false))goto bad;
 /* First actual Reset: existing real dictionary Clear (empty ctor), then
    every original StageList.Items row, then second pass links. */
 r->count=0;r->cleared=true;r->phase=RESET_NODES;
 if(!construct_nodes(r)||!marvel_product_menu_context_set_visible(m,r->init->challenges,false))goto bad;
 r->phase=RESET_LINKS;if(!link_nodes(r))goto bad;
 r->timer=15.f;if(!r->ops->write_actual_timer_value(r->ops->ctx,r->init->time_left,15.f))goto bad;
 r->phase=RESET_SETUP;if(!setup_nodes(r))goto bad;
 r->phase=RESET_TAIL;bool match=false;
 if(!r->ops->set_actual_bg(r->ops->ctx,r,false)||!r->ops->read_actual_map_music_matches(r->ops->ctx,r,&match)||
    (!match&&!r->ops->play_actual_map_music(r->ops->ctx,r))||!mode(r,3,&game_mode)||game_mode!=0||
    !r->ops->finish_actual_story_reset(r->ops->ctx,r)||!r->ops->owns_actual_story_reset_tail(r->ops->ctx,r))goto bad;
 r->phase=0;r->reset_complete=true;return true;
bad:r->gameinfo_getter=r->player_getter=r->phase=0;return fail(r);
}
bool marvel_product_mission_map_owns_completed(const MarvelProductMissionMapOwner*r)
{
 return root(r)&&r->reset_complete&&!r->phase&&r->initialized&&r->cleared&&r->count==16&&r->forward_links==20&&r->reverse_links==20&&r->current&&own_node(r,r->current)&&
    r->ops->owns_actual_story_reset_tail(r->ops->ctx,r);
}
bool marvel_product_mission_map_owns_node(void*u,const void*d,const void*n)
{MarvelProductMissionMapOwner*r=u;return r&&d==r&&own_node(r,n);}
bool marvel_product_mission_map_read_list_count(void*u,const void*d,const void*from,MarvelMissionDirectionList k,size_t*out)
{
 MarvelProductMissionMapOwner*r=u;const MarvelProductMissionMapNode*n=from;
 if(!out||!marvel_product_mission_map_owns_node(u,d,n))return false;
 switch(k){case MARVEL_MISSION_PREVIOUS:*out=n->previous_count;return true;
 case MARVEL_MISSION_NEXT:*out=n->next_count;return true;
 case MARVEL_MISSION_DICTIONARY_VALUES:*out=r->count;return true;default:return false;}
}
bool marvel_product_mission_map_read_list_node(void*u,const void*d,const void*from,MarvelMissionDirectionList k,size_t index,const void**out)
{
 MarvelProductMissionMapOwner*r=u;const MarvelProductMissionMapNode*n=from;size_t count;
 if(!out||!marvel_product_mission_map_read_list_count(u,d,from,k,&count)||index>=count)return false;
 const MarvelProductMissionMapNode*q=k==MARVEL_MISSION_PREVIOUS?n->previous[index]:
    k==MARVEL_MISSION_NEXT?n->next[index]:r->nodes+index;
 if(!own_node(r,q))return false;*out=q;return true;
}
bool marvel_product_mission_map_read_locked(void*u,const void*n,bool*out)
{MarvelProductMissionMapOwner*r=u;const MarvelProductMissionMapNode*p=n;if(!out||!own_node(r,p))return false;*out=p->locked;return true;}
bool marvel_product_mission_map_read_position(void*u,const void*n,float xyz[3])
{MarvelProductMissionMapOwner*r=u;const MarvelProductMissionMapNode*p=n;return xyz&&own_node(r,p)&&r->init->ops->read_actual_position(r->init->ops->ctx,p->control,xyz);}
