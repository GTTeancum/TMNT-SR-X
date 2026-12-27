#include "marvel_product_mission_ui_owner.h"
#include "marvel_product_mission_late_tail.h"
#include "marvel_product_player_save_registry.h"
#include "marvel_product_source_singletons.h"
#include <limits.h>
#include <math.h>
#include <string.h>
enum {MAP_SETUP=4,MAP_TAIL=5};
static bool fail(MarvelProductMissionUIOwner*r){if(r)r->failed=true;return false;}
static MarvelProductMissionInitOwner*init(const MarvelProductMissionUIOwner*r){return r->map->init;}
static MarvelProductPostbootFrontend*f(const MarvelProductMissionUIOwner*r){return init(r)->frontend;}
static MarvelProductGlobalServices*g(const MarvelProductMissionUIOwner*r){return f(r)->binding->app->globals;}
static bool live(const MarvelProductMissionUIOwner*r)
{
 return r&&r->prepared&&!r->failed&&!r->retired&&r->map&&r->map->prepared&&!r->map->failed&&
    init(r)&&init(r)->init_tail_completed&&f(r)&&f(r)->prepared&&!f(r)->failed&&
    f(r)->binding&&f(r)->binding->app&&g(r)&&g(r)->data&&r->ops&&r->map->count==16&&
    r->map->count==g(r)->data->stage_catalog.count&&r->map->initialized&&r->map->current&&
    marvel_product_stage_data_runtime_owns_loaded(r->map->stage)&&r->map->profile&&r->map->host&&
    r->map->profile->save.id==r->map->host->save&&r->map->profile->save.owner==r->map->host->id&&
    r->map->profile->save.accepted_eula&&r->map->profile->save.loaded&&r->map->profile->save.source_progress&&
    r->map->ops->owns_actual_persisted_host_save(r->map->ops->ctx,r->map,r->map->host,r->map->profile);
}
static bool visit(const MarvelProductMissionUIOwner*r,MarvelMissionUIVisit k)
{return live(r)&&r->phase==k&&r->ops->owns_actual_visit(r->ops->ctx,r,k,r->visit,r->dt);}
static bool reset_scope(const MarvelProductMissionUIOwner*r,unsigned phase)
{return live(r)&&r->map->phase==phase&&!r->map->reset_complete&&f(r)->phase==7&&
    f(r)->info&&f(r)->info->base_reset==1&&marvel_product_postboot_registry_owns_entering(&f(r)->binding->registry,f(r)->info);}
static bool fixed(const MarvelProductMissionUIOwner*r,uint64_t v,float dt)
{
 if(!live(r)||!r->reset_tail||!r->map->reset_complete||!v||!isfinite(dt)||dt<0)return false;
 const MarvelProductPostbootFrontend*z=f(r);const MarvelProductPostbootRootBinding*b=z->binding;
 const MarvelStage01ProductApplicationOwner*a=b->app;MarvelProductPostbootRegistrySnapshot s={0};
 return z->entered&&z->focused&&!z->phase&&a->handed_off&&a->in_context_visit&&a->last_context==v&&a->last_dispatch==v&&
    b->loader.source_inflight&&b->loader.last_visit==v&&b->loader.main_thread==SDL_ThreadID()&&!b->loader.worker&&!b->loader.thread&&
    a->contexts&&!a->contexts->pending&&!a->contexts->loader_worker&&marvel_product_postboot_registry_read(&b->registry,&s)&&s.loaded&&
    s.kind==MARVEL_NY_NATIVE_MISSION_SELECT&&s.source.context==z->info->context&&s.source.ticket==z->info->ticket&&
    s.source.actual_source_object==z&&!s.source.worker&&(s.source.loading_state==4||s.source.loading_state==5);
}
static bool visibility(MarvelProductMissionUIOwner*r,MarvelNativeMenuControl*n,bool v)
{return marvel_product_menu_context_set_visible(&f(r)->menu,n,v);}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static bool guid_eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,sizeof a.identity);}
bool marvel_product_mission_ui_prepare(MarvelProductMissionUIOwner*r,MarvelProductMissionMapOwner*m,MarvelProductMissionArcadeCtorO*a,MarvelProductMissionFloatOwner*t,const MarvelProductMissionUIOps*h)
{
 if(!r||r->prepared||!m||!a||!t||!h||!h->ctx||!h->owns_actual_visit||!h->set_actual_stage_name_id||!h->set_actual_location_text||
    !h->set_actual_animation||!h->read_actual_animation_color||!h->set_actual_animation_alpha||!h->set_actual_active_buttons||
    !h->read_actual_challenge_title||!h->play_actual_challenge_dialog||!h->end_actual_challenge_block||
    !h->read_actual_position||!h->write_actual_position||!h->read_actual_dimensions||!h->write_actual_dimensions||!h->read_actual_resolution_x||
    !h->set_actual_fsm_state0||!h->set_actual_dash_visible||!h->set_actual_online_presence||!h->owns_actual_reset_receipt||!h->read_actual_renderer||!h->draw_actual_line)return false;
 *r=(MarvelProductMissionUIOwner){.ops=h,.map=m,.arcade=a,.time=t,.prepared=true};return true;
}
bool marvel_product_mission_ui_owns_player_getter(const MarvelProductMissionUIOwner*r)
{return r&&r->player_getter&&((r->phase==MARVEL_MISSION_UI_STAGE_INFO&&r->player_getter==1&&visit(r,MARVEL_MISSION_UI_STAGE_INFO))||
    (r->phase==MARVEL_MISSION_UI_TICK_TAIL&&r->player_getter<=4&&visit(r,MARVEL_MISSION_UI_TICK_TAIL)));}
bool marvel_product_mission_ui_owns_gameinfo_getter(const MarvelProductMissionUIOwner*r)
{return r&&r->gameinfo_getter&&visit(r,MARVEL_MISSION_UI_TICK_TAIL);}
static bool player_get(MarvelProductMissionUIOwner*r,unsigned occurrence)
{
 if(r->player_getter)return false;r->player_getter=occurrence;
 bool ok=marvel_product_mission_ui_owns_player_getter(r)&&marvel_product_global_services_player_singleton(g(r));
 r->player_getter=0;return ok;
}
static bool mode_story(MarvelProductMissionUIOwner*r)
{
 MarvelProductSourceSingletons*s=g(r)->source_singletons;uint64_t id=0;
 if(!s||r->gameinfo_getter)return false;r->gameinfo_getter=true;
 bool ok=marvel_product_mission_ui_owns_gameinfo_getter(r)&&marvel_product_source_game_info_get(s,&id)&&id==s->game_info;
 r->gameinfo_getter=false;return ok&&s->game_mode==0;
}
/* Exact original Stage index formatting only: shipped typed Index0..15.
   No synthetic key unrelated to the actual current highlighted object. */
static bool clip(char out[24],const char*prefix,const MarvelStageDataObject*s)
{
 size_t n=strlen(prefix);if(n+9>=24)return false;memcpy(out,prefix,n);
 int32_t x=s?s->occurrence.row.index:0;
 if(x<=0){memcpy(out+n,"Prologue",9);return true;}
 if(x>15)return false;out[n]='0'+x/10;out[n+1]='0'+x%10;out[n+2]=0;return true;
}
static bool actual_host(MarvelProductMissionUIOwner*r)
{
 if(!player_get(r,1))return false;
 MarvelSourcePlayerManager*m=&g(r)->data->players;const MarvelSourcePlayer*p=NULL;
 for(size_t j=0;j<m->count;j++)if(m->rows[j].live&&m->rows[j].local){p=m->rows+j;break;}
 /* Current strictly admitted local accepted route. Missing/non-Game
    Save original skip is outside this actual first Mission scope. */
 if(!p||p!=r->map->host||m->count!=1||!p->source_net_info_assigned||p->source_net_info)return false;
 MarvelSourceSaveOwner*s=marvel_product_player_saves_find(g(r)->data->player_saves,p->save);
 return s&&s==r->map->profile&&s->save.owner==p->id;
}
typedef struct InfoRead {
 MarvelProductMissionUIOwner*r;
 const MarvelStageDataObject*stage;
 const MarvelStage01ProductChallenge*child[3];
 size_t count;
 bool completed[3],cube;
} InfoRead;
static bool snapshot_owns(void*u,const MarvelSourceSaveGame*s,const MarvelSourceSaveProgressOwner*p)
{
 InfoRead*q=u;MarvelProductMissionUIOwner*r=q?q->r:NULL;
 /* Called inside the actual SaveSystem mutex: no storage IO, root
    callback or lock reacquisition. Source visit was authenticated
    immediately before opening this synchronous read. */
 return r&&r->snapshot_live&&!r->failed&&r->phase==MARVEL_MISSION_UI_STAGE_INFO&&r->info_node&&r->info_node->stage==q->stage&&
    r->map->profile&&r->map->host&&s==&r->map->profile->save&&s->owner==r->map->host->id&&
    s->accepted_eula&&s->loaded&&p==s->source_progress;
}
static bool snapshot_read(void*u,const MarvelSourceSaveGame*s,const MarvelSourceStageCompletion*const*rows,size_t count,const MarvelCookedBytes*cubes,size_t cube_count)
{
 InfoRead*q=u;if(!snapshot_owns(q,s,s->source_progress))return false;
 /* Source GetStageProgressInfo (noncreating). Read actual cube list
    and ChallengesCompleted.Contains from same source save lock;
    no state mutation, reward, new dictionary or fake completion. */
 const MarvelSourceStageCompletion*p=NULL;for(size_t j=0;j<count;j++)if(rows[j]->stage==q->stage){p=rows[j];break;}
 MarvelCookedBytes id=q->stage->occurrence.row.cosmic_cube_id;q->cube=false;
 if(id.size)for(size_t j=0;j<cube_count;j++)if(eq(id,cubes[j])){q->cube=true;break;}
 for(size_t j=0;j<q->count;j++){
    q->completed[j]=false;if(p)for(size_t k=0;k<p->challenge_count;k++)if(guid_eq(p->challenges_completed[k],q->child[j]->source.id)){q->completed[j]=true;break;}
 }
 return true;
}
static bool set_buttons(MarvelProductMissionUIOwner*r,unsigned b)
{return r->ops->set_actual_active_buttons(r->ops->ctx,&f(r)->menu,b)&&f(r)->menu.button.active==b;}
static bool update_info(MarvelProductMissionUIOwner*r,const MarvelProductMissionMapOwner*m,const MarvelProductMissionMapNode*n,uint64_t visit_id,float dt)
{
 if(!live(r)||m!=r->map||r->phase||r->snapshot_live||!n||n!=m->current||!marvel_product_mission_map_owns_node((void*)m,m,n)||
    !n->selected||(visit_id?!fixed(r,visit_id,dt):!reset_scope(r,MAP_SETUP)))return fail(r);
 r->phase=MARVEL_MISSION_UI_STAGE_INFO;r->visit=visit_id;r->dt=dt;r->info_node=n;
 if(!visit(r,MARVEL_MISSION_UI_STAGE_INFO))goto bad;
 MarvelProductMissionInitOwner*i=init(r);const MarvelProductMissionUIOps*h=r->ops;
 const MarvelStageDataObject*s=n->stage;const MarvelProductStageDataRuntimeRow*d=marvel_product_stage_data_runtime_find(m->stage,s);
 if(!d||!d->init_visits||d->init_visits>2)goto bad;
 const MarvelProductStageDataInit*di=d->init+d->init_visits-1;
 /* #1899 stageName.Text.ID = Stage.LocationName.ID; distinct
    DialogControl.Text = actual Stage.StageName LocID object. */
 if(!h->set_actual_stage_name_id(h->ctx,i->stage_name,s,s->occurrence.row.location_name)||
    !h->set_actual_location_text(h->ctx,i->location,s,di)||!h->set_actual_animation(h->ctx,i->stage_info,"MissionPanel"))goto bad;
 for(size_t j=0;j<3;j++)if(!visibility(r,i->challenge_icons[j],false)||!visibility(r,i->panel_icons[j],false)||!visibility(r,i->panel_desc[j],false))goto bad;
 if(!actual_host(r)||!s->occurrence.row.game_stage)goto bad;
 InfoRead q={.r=r,.stage=s,.count=s->occurrence.row.challenge_count<3?s->occurrence.row.challenge_count:3};
 MarvelStage01ProductChallengeOwner*c=m->stage->children;
 if(!c||!marvel_stage01_product_challenges_owns(c))goto bad;
 for(size_t j=0;j<q.count;j++){
    for(size_t k=0;k<c->count;k++)if(c->rows[k].stage==s&&c->rows[k].ordinal==j){q.child[j]=c->rows+k;break;}
    if(!q.child[j])goto bad;
 }
 r->snapshot_live=true;
 bool read_ok=marvel_source_save_progress_visit_snapshot(m->profile->save.source_progress,&m->profile->save,&q,snapshot_owns,snapshot_read);
 r->snapshot_live=false;
 if(!read_ok||!visibility(r,i->cube,q.cube))goto bad;
 unsigned buttons=f(r)->menu.button.active;
 if(q.count){if(!set_buttons(r,buttons|2u))goto bad;}
 else if(!h->set_actual_animation(h->ctx,i->stage_info,"MissionPanelNoChallenges")||!set_buttons(r,buttons&~2u)||!visibility(r,i->challenges,false))goto bad;
 for(size_t j=0;j<q.count;j++){
    MarvelCookedBytes title={0};
    if(!visibility(r,i->challenge_icons[j],q.completed[j])||!visibility(r,i->panel_icons[j],q.completed[j]))goto bad;
    r->challenge=q.child[j]; /* actual original GetChallengeTitle(0/3) */
    bool ok=h->read_actual_challenge_title(h->ctx,r->challenge,q.completed[j]?3u:0u,&title);
    if(!ok||!title.data||!title.size||!h->play_actual_challenge_dialog(h->ctx,i->panel_desc[j],title)||
       !visibility(r,i->panel_desc[j],true)||!h->end_actual_challenge_block(h->ctx,i->panel_desc[j]))goto bad;
    r->challenge=NULL;
 }
 char name[24];if(!clip(name,"Level",s)||!h->set_actual_animation(h->ctx,i->location_icon,name))goto bad;
 r->info_node=NULL;r->phase=0;r->visit=0;r->dt=0;return true;
bad:r->snapshot_live=false;r->challenge=NULL;r->info_node=NULL;r->phase=0;r->visit=0;r->dt=0;return fail(r);
}
bool marvel_product_mission_ui_update_info(MarvelProductMissionUIOwner*r,const MarvelProductMissionMapOwner*m,const MarvelProductMissionMapNode*n)
{return update_info(r,m,n,0,0);}
bool marvel_product_mission_ui_update_info_at(MarvelProductMissionUIOwner*r,const MarvelProductMissionMapOwner*m,const MarvelProductMissionMapNode*n,uint64_t v,float dt)
{return v&&update_info(r,m,n,v,dt);}
static bool bg(MarvelProductMissionUIOwner*r,bool animate)
{
 char name[24];MarvelProductMissionInitOwner*i=init(r);const MarvelProductMissionUIOps*h=r->ops;
 if(!clip(name,"BGLevel",r->map->current?r->map->current->stage:NULL))return false;
 if(!animate)return h->set_actual_animation(h->ctx,i->bg,name)&&visibility(r,i->bg_fade,false);
 r->fade_timer=.3f;
 return h->set_actual_animation(h->ctx,i->bg_fade,name)&&visibility(r,i->bg_fade,true)&&
    h->set_actual_animation_alpha(h->ctx,i->bg_fade,UINT32_MAX,0.f);
}
bool marvel_product_mission_ui_set_bg(MarvelProductMissionUIOwner*r,const MarvelProductMissionMapOwner*m,bool animate)
{
 if(!reset_scope(r,MAP_TAIL)||m!=r->map||r->phase||animate)return fail(r);
 r->phase=MARVEL_MISSION_UI_BG;bool ok=visit(r,MARVEL_MISSION_UI_BG)&&bg(r,false);r->phase=0;return ok||fail(r);
}
bool marvel_product_mission_ui_set_bg_at(MarvelProductMissionUIOwner*r,const MarvelProductMissionMapOwner*m,uint64_t v,float dt)
{
 if(!fixed(r,v,dt)||m!=r->map||r->phase)return fail(r);
 r->phase=MARVEL_MISSION_UI_BG;r->visit=v;r->dt=dt;
 bool ok=visit(r,MARVEL_MISSION_UI_BG)&&bg(r,true);r->phase=0;r->visit=0;r->dt=0;return ok||fail(r);
}
static bool getpos(MarvelProductMissionUIOwner*r,const MarvelNativeMenuControl*n,bool recursive,float p[3])
{return r->ops->read_actual_position(r->ops->ctx,n,recursive,p)&&isfinite(p[0])&&isfinite(p[1])&&isfinite(p[2]);}
static bool dims(MarvelProductMissionUIOwner*r,const MarvelNativeMenuControl*n,int32_t q[4])
{return r->ops->read_actual_dimensions(r->ops->ctx,n,q)&&q[2]>=0&&q[3]>=0;}
static bool int_width(int64_t x,int32_t*out)
{if(x<0||x>INT32_MAX)return false;*out=(int32_t)x;return true;}
static bool resolution(MarvelProductMissionUIOwner*r,float*out)
{return r->ops->read_actual_resolution_x(r->ops->ctx,out)&&isfinite(*out)&&*out>0&&*out==g(r)->data->engine.logical_resolution[0];}
bool marvel_product_mission_ui_finish_reset(MarvelProductMissionUIOwner*r,const MarvelProductMissionMapOwner*m)
{
 if(!reset_scope(r,MAP_TAIL)||m!=r->map||r->phase||r->reset_tail||r->time->init!=m->init||!r->time->reset||m->timer!=15.f)return fail(r);
 r->phase=MARVEL_MISSION_UI_RESET_TAIL;
 if(!visit(r,MARVEL_MISSION_UI_RESET_TAIL))goto bad;
 MarvelProductMissionInitOwner*i=init(r);const MarvelProductMissionUIOps*h=r->ops;
 int32_t a[4],b[4],d[4],shadow[4];float p[3],q[3],w;
 /* #1882 actual two separate selection-zone reads. Rectangle.Right
    and WithX/WithWidth use original integer/float source expressions. */
 if(!i->ops->read_actual_selection_zone(i->ops->ctx,i->time_left_text,a)||!marvel_product_mission_float_selection_zone(r->time,b)||
    !getpos(r,i->timer_shadow,false,p))goto bad;
 p[0]=(float)((int64_t)a[0]-4);if(!h->write_actual_position(h->ctx,i->timer_shadow,false,p)||
    !dims(r,i->timer_shadow,d)||!int_width((int64_t)b[0]+b[2]-a[0]+8,&d[2])||
    !h->write_actual_dimensions(h->ctx,i->timer_shadow,d)||!getpos(r,i->timer_box,true,p)||!getpos(r,i->timer_shadow,true,q))goto bad;
 p[0]=q[0]+1.f; /* source deliberately reads recursive Position then writes NonRecursivePosition */
 if(!h->write_actual_position(h->ctx,i->timer_box,false,p)||!dims(r,i->timer_box,d)||
    !dims(r,i->timer_shadow,shadow)||!int_width((int64_t)shadow[2]-2,&d[2])||
    !h->write_actual_dimensions(h->ctx,i->timer_box,d)||!getpos(r,i->timer_shadow,true,p)||!resolution(r,&w)||
    w*.5f>=2147483648.0f||!dims(r,i->timer_shadow,shadow))goto bad;
 p[0]=(float)(int32_t)(w*.5f)-(float)shadow[2]*.5f;
 if(!h->write_actual_position(h->ctx,i->timer_shadow,true,p)||!h->set_actual_fsm_state0(h->ctx,r)||
    f(r)->menu.state!=0||!h->set_actual_dash_visible(h->ctx,r,true)||!h->set_actual_online_presence(h->ctx,r,2,0,0.f))goto bad;
 r->reset_tail=true;r->phase=0;return h->owns_actual_reset_receipt(h->ctx,r)||fail(r);
bad:r->phase=0;return fail(r);
}
bool marvel_product_mission_ui_owns_reset(const MarvelProductMissionUIOwner*r,const MarvelProductMissionMapOwner*m)
{return live(r)&&m==r->map&&r->reset_tail&&!r->phase&&r->ops->owns_actual_reset_receipt(r->ops->ctx,r);}
static bool players(MarvelProductMissionUIOwner*r)
{
 MarvelProductMissionInitOwner*i=init(r);MarvelProductLocalNetwork*n=g(r)->local?g(r)->local->network:NULL;
 bool connected=true;
 /* #1884 actual disconnected local source branch does NOT read
    Controller.MenuActionLB. No remote name or network action. */
 if(!n||!marvel_product_local_network_connected(n,&connected)||connected||!visibility(r,i->docked,true)||!visibility(r,i->active,false))return false;
 MarvelSourcePlayerManager*m=&g(r)->data->players;
 if(m->count!=1||m->rows!=r->map->host||!m->rows[0].local||!m->rows[0].live||!m->rows[0].source_net_info_assigned||m->rows[0].source_net_info||
    i->player_ids_count!=4||i->player_details_count!=4||i->player_names_count!=4)return false;
 for(unsigned j=0;j<i->player_ids_count;j++){
    if(!player_get(r,j+1))return false;const MarvelSourcePlayer*p=NULL;
    for(size_t k=0;k<m->count;k++)if(m->rows[k].live&&m->rows[k].player_id==j){p=m->rows+k;break;}
    if(!visibility(r,i->player_ids[j],p!=NULL)||!visibility(r,i->player_details[j],false)||!visibility(r,i->player_names[j],false))return false;
 }
 return true;
}
static bool tick_tail(MarvelProductMissionUIOwner*r,const MarvelProductMissionLateTail*late,uint64_t v,float dt)
{
 if(!(late?marvel_product_mission_late_tail_owns_ui(late,r,v,dt):fixed(r,v,dt))||r->phase||f(r)->menu.state!=0)return fail(r);
 r->visit=v;r->dt=dt;r->phase=MARVEL_MISSION_UI_TICK_TAIL;
 if(!visit(r,MARVEL_MISSION_UI_TICK_TAIL)||!players(r))goto bad;
 MarvelProductMissionInitOwner*i=init(r);const MarvelProductMissionUIOps*h=r->ops;
 if(i->bg_fade->visible!=f(r)->menu.controls[i->bg_fade->ordinal].visible)goto bad;
 if(i->bg_fade->visible){
    r->fade_timer-=dt;float alpha=1.f-fmaxf(0.f,r->fade_timer/.3f);uint32_t color;
    if(!isfinite(alpha)||alpha<0||alpha>1||!h->read_actual_animation_color(h->ctx,i->bg_fade,&color)||
       !h->set_actual_animation_alpha(h->ctx,i->bg_fade,color,alpha)||(r->fade_timer<0&&!bg(r,false)))goto bad;
 }
 float p[3],w;
 if(!getpos(r,i->stages,true,p)||!visibility(r,i->arrow_left,-p[0]>i->left_most_node)||
    !getpos(r,i->stages,true,p)||!resolution(r,&w)||!visibility(r,i->arrow_right,-p[0]+w<r->map->right_most_node))goto bad;
 /* #1904 independent actual GameInfo.GameMode read. Story short-circuit
    hides timer and resets backing timer15, no redundant FloatString set. */
 if(!mode_story(r)||!visibility(r,i->timer_shadow,false))goto bad;r->map->timer=15.f;
 for(unsigned j=0;j<2;j++)if(!marvel_product_mission_arcade_tick_unentered_story(r->arcade,j,v,dt))goto bad;
 r->phase=0;r->visit=0;r->dt=0;return true;
bad:r->phase=0;r->visit=0;r->dt=0;return fail(r);
}
bool marvel_product_mission_ui_tick_tail(MarvelProductMissionUIOwner*r,uint64_t v,float dt)
{return tick_tail(r,NULL,v,dt);}
bool marvel_product_mission_ui_tick_tail_after_launch(MarvelProductMissionUIOwner*r,const MarvelProductMissionLateTail*late,uint64_t v,float dt)
{return late&&tick_tail(r,late,v,dt);}
bool marvel_product_mission_ui_render_lines(MarvelProductMissionUIOwner*r,uint64_t v)
{
 if(!live(r)||!r->reset_tail||!r->map->reset_complete||r->phase||!v)return fail(r);
 r->phase=MARVEL_MISSION_UI_RENDER_LINES;r->visit=v;
 uint64_t renderer=0;
 if(!visit(r,MARVEL_MISSION_UI_RENDER_LINES)||!r->ops->read_actual_renderer(r->ops->ctx,r,&renderer)||!renderer)goto bad;
 /* #1885 real same RenderStepControl delegate: dictionary pair order,
    original per-node IsCompleted color, then each NextStages child
    through dictionary[child.Stage.ID]. Same native actual renderer. */
 MarvelProductMissionMapOwner*m=r->map;
 for(size_t j=0;j<m->count;j++){
    const MarvelProductMissionMapNode*n=m->nodes+j;
    if(!marvel_product_mission_map_owns_node(m,m,n))goto bad;
    uint32_t c=n->completed?init(r)->path_complete:init(r)->path_incomplete;
    for(size_t k=0;k<n->next_count;k++){
       const MarvelProductMissionMapNode*t=n->next[k],*lookup=NULL;
       if(!marvel_product_mission_map_owns_node(m,m,t))goto bad;
       for(size_t z=0;z<m->count;z++)if(eq(m->nodes[z].stage->occurrence.row.name,t->stage->occurrence.row.name)){lookup=m->nodes+z;break;}
       float a[3],b[3];if(lookup!=t||!marvel_product_mission_map_read_position(m,n,a)||!marvel_product_mission_map_read_position(m,t,b)||
          !isfinite(a[0])||!isfinite(a[1])||!isfinite(b[0])||!isfinite(b[1])||
          !r->ops->draw_actual_line(r->ops->ctx,r,renderer,a,b,2,c,0.f))goto bad;
    }
 }
 r->phase=0;r->visit=0;return true;
bad:r->phase=0;r->visit=0;return fail(r);
}
bool marvel_product_mission_ui_uninit_after_base(MarvelProductMissionUIOwner*r)
{
 /* Original #1897 base Uninit already executed, so no art/control
    dereference here. Original item #1926 only Stage=null and clears
    Next/Previous lists; dictionary.Clear then MultiDash.Visible=false. */
 if(!r||!r->prepared||r->failed||r->retired||r->phase||!r->map||!r->map->reset_complete||!r->map->current||
    !f(r)||!f(r)->info||f(r)->info->base_uninit!=1)return fail(r);
 r->phase=MARVEL_MISSION_UI_UNINIT;
 if(!r->ops->owns_actual_visit(r->ops->ctx,r,MARVEL_MISSION_UI_UNINIT,0,0))goto bad;
 for(size_t j=0;j<r->map->count;j++){
    MarvelProductMissionMapNode*n=r->map->nodes+j;if(!n->live||!n->stage)goto bad;
    n->stage=NULL;n->next_count=0;n->previous_count=0;n->live=false;
 }
 r->map->count=0; /* original dictionary.Clear, old current pointer retained but no live Stage */
 if(!r->ops->set_actual_dash_visible(r->ops->ctx,r,false))goto bad;
 r->retired=true;r->phase=0;return true;
bad:r->phase=0;return fail(r);
}
