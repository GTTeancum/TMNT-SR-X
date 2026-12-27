#include "marvel_product_mission_idle_owner.h"
#include "marvel_product_source_singletons.h"
#include "marvel_stage01_mission_map_view.h"
#include <limits.h>
#include <math.h>
#include <string.h>
static bool fail(MarvelProductMissionIdleOwner*r){if(r)r->failed=true;return false;}
static MarvelProductPostbootFrontend*f(const MarvelProductMissionIdleOwner*r){return r->map->init->frontend;}
static MarvelProductGlobalServices*g(const MarvelProductMissionIdleOwner*r){return f(r)->binding->app->globals;}
static bool root(const MarvelProductMissionIdleOwner*r)
{
 return r&&r->prepared&&!r->failed&&r->ops&&r->map&&marvel_product_mission_map_owns_completed(r->map)&&
    r->ui&&r->ui->map==r->map&&r->ui->reset_tail&&!r->ui->retired&&!r->ui->failed&&r->message&&r->message->map==r->map&&!r->message->failed&&
    r->launch&&r->launch->prepared&&!r->launch->failed&&r->launch->frontend==f(r)&&r->launch->flow==r->flow&&
    r->launch->stage_data==r->map->stage&&r->flow&&!r->flow->failed&&r->flow->actual_mission_launch_ctx==r->launch&&r->flow->actual_mission_launch&&
    r->flow->contexts==f(r)->binding->app->contexts&&r->flow->players==&g(r)->data->players&&r->flow->stages==&g(r)->data->stage_catalog&&
    r->flow->participant==r->map->host->id&&r->flow->controller==r->map->host->controller&&r->flow->save==r->map->profile->save.id;
}
static bool current(const MarvelProductMissionIdleOwner*r,bool pending)
{
 if(!root(r))return false;
 const MarvelProductPostbootFrontend*z=f(r);const MarvelProductPostbootRootBinding*b=z->binding;
 const MarvelStage01ProductApplicationOwner*a=b->app;const MarvelNYNativeContextOwner*c=a->contexts;
 MarvelProductPostbootRegistrySnapshot s={0};
 if(!z->entered||!z->focused||z->phase||!z->info||!a->handed_off||!c||c->main_only||c->loader_worker||
    b->loader.main_thread!=SDL_ThreadID()||b->loader.worker||b->loader.thread||!marvel_product_postboot_registry_read(&b->registry,&s)||!s.loaded||
    s.kind!=MARVEL_NY_NATIVE_MISSION_SELECT||s.source.context!=z->info->context||s.source.ticket!=z->info->ticket||
    s.source.actual_source_object!=z||s.source.worker||s.source.exiting)return false;
 if(!pending)return !c->pending&&(s.source.loading_state==4||s.source.loading_state==5);
 /* Only actual later Accept continuation after source CharacterSelect
    request. Original old Mission object remains current until worker. */
 return r->phase==MARVEL_MISSION_IDLE_ACCEPT&&c->pending&&c->pending_is_frontend&&
    c->pending_target==MARVEL_NY_NATIVE_CHARACTER_SELECT&&c->pending_ticket&&
    c->pending_frontend.source_context==z->info->context&&c->pending_frontend.source_visit==r->visit&&s.source.loading_state==0;
}
static bool fixed(const MarvelProductMissionIdleOwner*r,bool pending)
{
 if(!current(r,pending)||!r->attached||!r->visit||!isfinite(r->dt)||r->dt<0||
    r->flow->current.kind!=MARVEL_NY_NATIVE_MISSION_SELECT||r->flow->current.actual_context!=f(r)->info->context||
    r->flow->tree!=&f(r)->tree||r->flow->visit!=r->visit)return false;
 const MarvelProductPostbootRootBinding*b=f(r)->binding;const MarvelStage01ProductApplicationOwner*a=b->app;
 return a->in_context_visit&&a->last_context==r->visit&&a->last_dispatch==r->visit&&
    b->loader.source_inflight&&b->loader.last_visit==r->visit&&f(r)->menu.state==0;
}
static bool idle_phase(const MarvelProductMissionIdleOwner*r,MarvelMissionIdlePhase p)
{return fixed(r,false)&&r->phase==p&&r->ops->owns_actual_idle_tick(r->ops->ctx,r,r->visit,r->dt);}
bool marvel_product_mission_idle_owns_phase(const MarvelProductMissionIdleOwner*r,MarvelMissionIdlePhase p)
{return p>=MARVEL_MISSION_IDLE_MODE_ARCADE&&p<=MARVEL_MISSION_IDLE_POSITION&&idle_phase(r,p);}
bool marvel_product_mission_idle_owns_gameinfo_getter(const MarvelProductMissionIdleOwner*r)
{return r&&(idle_phase(r,MARVEL_MISSION_IDLE_MODE_ARCADE)||idle_phase(r,MARVEL_MISSION_IDLE_MODE_STORY));}
static bool mode_story(MarvelProductMissionIdleOwner*r,MarvelMissionIdlePhase p)
{
 MarvelProductSourceSingletons*s=g(r)->source_singletons;uint64_t id=0;r->phase=p;
 return s&&marvel_product_mission_idle_owns_gameinfo_getter(r)&&marvel_product_source_game_info_get(s,&id)&&id==s->game_info&&s->game_mode==0;
}
bool marvel_product_mission_idle_prepare(MarvelProductMissionIdleOwner*r,MarvelProductMissionMapOwner*m,MarvelProductMissionUIOwner*u,MarvelProductMissionMessageOwner*msg,MarvelProductMissionLaunch*l,MarvelFrontendFlow*flow,const MarvelProductMissionIdleOps*h)
{
 if(!r||r->prepared||!m||!u||!msg||!l||!flow||!h||!h->ctx||!h->owns_actual_attach||!h->owns_actual_idle_tick||
    !h->read_actual_disable_input||!h->read_actual_resolution_x||!h->read_actual_bg_frame_rect||!h->set_actual_position||
    !h->play_actual_move_sound||!h->owns_actual_late_accept||!h->dispatch_actual_launch||!h->direction)return false;
 *r=(MarvelProductMissionIdleOwner){.ops=h,.map=m,.ui=u,.message=msg,.launch=l,.flow=flow,.prepared=true};return true;
}
/* Adapter fields only. No new item IDs, no duplicate native controls,
   no legacy Flow.MissionEnter/Reset/Tick or second selection search.
   Positions borrow same actual native controls' stored current pose;
   actual original position getter occurrences stay in source owner. */
static bool projection(MarvelProductMissionIdleOwner*r,bool first)
{
 MarvelProductMissionMapOwner*m=r->map;MarvelFrontendFlow*z=r->flow;size_t selected=SIZE_MAX;
 if(m->count!=16||(first?z->item_count!=0:z->item_count!=m->count))return false;
 for(size_t j=0;j<m->count;j++){
    MarvelProductMissionMapNode*n=m->nodes+j;MarvelFrontendMissionItem*p=z->items+j;
    if(!marvel_product_mission_map_owns_node(m,m,n)||n->selected!=(n==m->current))return false;
    if(!first&&(!p->live||p->stage!=n->stage||p->item!=n->identity||p->control!=n->control->id))return false;
    *p=(MarvelFrontendMissionItem){.stage=n->stage,.control=n->control->id,.item=n->identity,
       .x=n->control->x,.y=n->control->y,.z=n->control->z,.locked=n->locked,.live=true};
    if(n==m->current)selected=j;
 }
 if(selected==SIZE_MAX)return false;z->item_count=m->count;z->selected=selected;return true;
}
bool marvel_product_mission_idle_attach_flow(MarvelProductMissionIdleOwner*r)
{
 if(!current(r,false)||r->attached||r->phase||r->flow->item_count||!r->flow->request_live||
    r->flow->current.kind!=MARVEL_NY_NATIVE_MAIN_MENU||r->flow->requested.target!=MARVEL_NY_NATIVE_MISSION_SELECT||
    r->flow->requested_ticket!=f(r)->info->ticket||!r->ops->owns_actual_attach(r->ops->ctx,r))return fail(r);
 /* Real new published Mission ContextInfo/Load/RegainFocus; never old
    Main tree dereference. Prior accepted request independently proven. */
 if(!projection(r,true))return fail(r);
 r->flow->current=(MarvelNYNativeCurrentContext){MARVEL_NY_NATIVE_MISSION_SELECT,f(r)->info->context};
 r->flow->tree=&f(r)->tree;r->flow->request_live=false;r->flow->mission_move_remaining=0;r->attached=true;return true;
}
bool marvel_product_mission_idle_owns_animation(const MarvelProductMissionIdleOwner*r,const MarvelProductMissionMapNode*n)
{
 if(!r||!n||!idle_phase(r,MARVEL_MISSION_IDLE_ANIMATION)||!r->winner||r->map->current!=r->winner)return false;
 return r->anim_selecting?n==r->winner:r->anim_index<r->map->count&&n==r->map->nodes+r->anim_index;
}
static bool selected(MarvelProductMissionIdleOwner*r,MarvelProductMissionMapNode*n,bool b)
{
 if(!marvel_product_mission_idle_owns_animation(r,n))return false;
 n->selected=b;
 const char*name=n->selected?"Nodeactive":n->locked?"Nodelocked":"Nodeunlocked";
 return r->map->ops->set_actual_start_anim_id(r->map->ops->ctx,n,name)&&
    r->map->ops->set_actual_current_anim(r->map->ops->ctx,n,name);
}
static bool center(const MarvelProductMissionMapNode*n,float xy[2])
{
 if(!n||n->zone[2]<0||n->zone[3]<0)return false;
 int64_t x=(int64_t)n->zone[0]+n->zone[2]/2,y=(int64_t)n->zone[1]+n->zone[3]/2;
 if(x<INT32_MIN||x>INT32_MAX||y<INT32_MIN||y>INT32_MAX)return false;
 xy[0]=(float)x;xy[1]=(float)y;return true;
}
static bool change(MarvelProductMissionIdleOwner*r,MarvelProductMissionMapNode*n)
{
 MarvelProductMissionMapOwner*m=r->map;
 if(!n||n==m->current||n->locked||!marvel_product_mission_map_owns_node(m,m,n)||
    !center(m->current,m->init->transition_start))return false;
 /* #1906 original Previous.SelectionZone.Center, timer0.2, backing
    currentSelection write. Winner came only from actual direction query. */
 r->previous=m->current;r->winner=n;r->timer=.2f;m->current=n;
 r->phase=MARVEL_MISSION_IDLE_ANIMATION;r->anim_selecting=false;
 for(r->anim_index=0;r->anim_index<m->count;r->anim_index++)if(!selected(r,m->nodes+r->anim_index,false))return false;
 r->anim_selecting=true;if(!selected(r,n,true))return false;r->anim_selecting=false;
 if(!projection(r,false))return false;
 r->phase=MARVEL_MISSION_IDLE_INFO;
 if(!idle_phase(r,MARVEL_MISSION_IDLE_INFO)||!marvel_product_mission_ui_update_info_at(r->ui,m,n,r->visit,r->dt))return false;
 r->phase=MARVEL_MISSION_IDLE_BG;
 if(!idle_phase(r,MARVEL_MISSION_IDLE_BG)||!marvel_product_mission_ui_set_bg_at(r->ui,m,r->visit,r->dt))return false;
 r->phase=MARVEL_MISSION_IDLE_PACKET;uint64_t writer=0;
 if(!idle_phase(r,MARVEL_MISSION_IDLE_PACKET)||!marvel_product_mission_message_create(r->message,f(r)->info->context,0,&writer)||
    !m->current||!marvel_product_mission_message_write(r->message,writer,m->current->stage->occurrence.row.name)||
    !marvel_product_mission_message_send(r->message,writer,r->visit))return false;
 r->phase=MARVEL_MISSION_IDLE_SOUND;
 if(!idle_phase(r,MARVEL_MISSION_IDLE_SOUND)||!r->ops->play_actual_move_sound(r->ops->ctx,r))return false;
 r->previous=r->winner=NULL;return true;
}
static bool position(MarvelProductMissionIdleOwner*r)
{
 const MarvelProductMissionIdleOps*h=r->ops;MarvelProductMissionMapOwner*m=r->map;float xy[2],w,x,p[3];int32_t rect[4];
 r->phase=MARVEL_MISSION_IDLE_POSITION;
 if(!idle_phase(r,MARVEL_MISSION_IDLE_POSITION)||!center(m->current,xy)||!h->read_actual_resolution_x(h->ctx,&w)||
    w!=g(r)->data->engine.logical_resolution[0]||!h->read_actual_bg_frame_rect(h->ctx,m->init->bg,true,rect)||
    !marvel_source_mission_map_offset(m->init->transition_start[0],xy[0],r->timer,w,rect[2],&x))return false;
 p[0]=x;p[1]=p[2]=0;
 /* Actual Stages.Position write precedes new current.Position read:
    never reuse pre-scroll world pose for cursor. */
 return h->set_actual_position(h->ctx,m->init->stages,p)&&marvel_product_mission_map_read_position(m,m->current,p)&&
    isfinite(p[0])&&isfinite(p[1])&&isfinite(p[2])&&h->set_actual_position(h->ctx,m->init->cursor,p)&&projection(r,false);
}
bool marvel_product_mission_idle_tick(MarvelProductMissionIdleOwner*r,uint64_t v,float dt)
{
 if(!current(r,false)||!r->attached||r->phase||!v||v<=r->last_tick||v<=r->flow->visit||!isfinite(dt)||dt<0||
    !r->map->initialized||!r->map->current||r->flow->request_live)return fail(r);
 r->visit=v;r->dt=dt;r->flow->visit=v;
 /* #1901 independent mode read Story short-circuits Arcade, then
    #1906 independent currentSelection/non-Arcade GameInfo getter. */
 if(!mode_story(r,MARVEL_MISSION_IDLE_MODE_ARCADE)||!r->map->current||!mode_story(r,MARVEL_MISSION_IDLE_MODE_STORY))goto bad;
 if(r->timer>0)r->timer-=dt;if(r->timer<0)r->timer=0;
 r->phase=MARVEL_MISSION_IDLE_HOST;bool host=false,disabled=false;
 if(!idle_phase(r,MARVEL_MISSION_IDLE_HOST)||!marvel_product_local_network_read_is_host(r->message->network,&host))goto bad;
 if(host){
    r->phase=MARVEL_MISSION_IDLE_DISABLE;
    if(!idle_phase(r,MARVEL_MISSION_IDLE_DISABLE)||!r->ops->read_actual_disable_input(r->ops->ctx,r,&disabled))goto bad;
    if(!disabled){
       const void*winner=NULL;r->phase=MARVEL_MISSION_IDLE_DIRECTION;
       if(!idle_phase(r,MARVEL_MISSION_IDLE_DIRECTION)||!marvel_product_mission_direction_choose(r->map->init,r->ops->direction,v,dt,r->map->current,&winner))goto bad;
       if(winner&&!change(r,(MarvelProductMissionMapNode*)winner))goto bad;
    }
 }
 /* Even real disabled-input branch reaches source map/cursor pose. */
 if(!position(r))goto bad;
 r->last_tick=v;r->phase=0;return true;
bad:r->phase=0;r->previous=r->winner=NULL;r->anim_selecting=false;return fail(r);
}
static bool sample_eq(const MarvelSourceMenuButtonSample*a,const MarvelSourceMenuButtonSample*b)
{
 return a&&b&&a->visit==b->visit&&a->controller==b->controller&&a->attachment_generation==b->attachment_generation&&
    a->scan_epoch==b->scan_epoch&&a->previous==b->previous&&a->current==b->current&&a->connected==b->connected&&
    a->previous_connected==b->previous_connected&&a->swap_accept_cancel==b->swap_accept_cancel;
}
bool marvel_product_mission_idle_owns_launch(const MarvelProductMissionIdleOwner*r,const MarvelSourceMenuButtonSample*s)
{
 if(!r||!s||r->phase!=MARVEL_MISSION_IDLE_ACCEPT||!sample_eq(s,&r->accept_sample)||!s->connected||!s->attachment_generation||!s->scan_epoch||
    s->controller!=r->flow->controller||s->visit!=r->visit||r->last_tick!=r->visit||r->last_accept>=r->visit)return false;
 bool p=f(r)->binding->app->contexts->pending;
 return fixed(r,p)&&r->ops->owns_actual_late_accept(r->ops->ctx,r,s);
}
/* Borrowed adapter identity proof, NOT an original getter occurrence.
   #1892 actual selected/Locked read is admitted separately below,
   after real original Mode and FSM checks in R63. */
static const MarvelFrontendMissionItem*projected_item(MarvelProductMissionIdleOwner*r)
{
 if(!r||!marvel_product_mission_idle_owns_launch(r,&r->accept_sample)||r->flow->selected>=r->map->count)return NULL;
 const MarvelProductMissionMapNode*n=r->map->nodes+r->flow->selected;
 const MarvelFrontendMissionItem*i=r->flow->items+r->flow->selected;
 if(n!=r->map->current||!n->selected||!i->live||i->item!=n->identity||i->stage!=n->stage||i->control!=n->control->id)return NULL;
 return i;
}
bool marvel_product_mission_idle_read_selected(void*u,const MarvelFrontendMissionItem**out,bool*locked)
{
 MarvelProductMissionIdleOwner*r=u;
 if(!out||!locked||!r||!r->launch||!r->launch->in_accept||r->launch->occurrence!=MARVEL_MISSION_ACCEPT_SELECTION)return false;
 const MarvelFrontendMissionItem*i=projected_item(r);
 if(!i||i->locked!=r->map->current->locked)return false;
 *out=i;*locked=r->map->current->locked;return true;
}
static bool owns_flow_sound(void*u,const MarvelFrontendFlow*flow,const MarvelFrontendMissionItem*i,uint64_t v)
{
 const MarvelProductMissionIdleOwner*r=u;
 return r&&flow==r->flow&&v==r->visit&&idle_phase(r,MARVEL_MISSION_IDLE_SOUND)&&r->winner&&r->winner==r->map->current&&
    flow->selected<r->map->count&&i==flow->items+flow->selected&&i->item==r->winner->identity&&i->stage==r->winner->stage;
}
bool marvel_product_mission_idle_play_flow_sound(void*u,const MarvelProductMissionIdleOwner*r)
{
 return r&&r->ops&&u==r->ops->ctx&&r->flow->selected<r->map->count&&marvel_frontend_flow_actual_mission_move_sound(r->flow,r->flow->items+r->flow->selected,r->visit,(void*)r,owns_flow_sound);
}
static bool owns_flow_accept(void*u,const MarvelFrontendFlow*flow,const MarvelFrontendMissionItem*i,const MarvelSourceMenuButtonSample*s)
{
 MarvelProductMissionIdleOwner*r=u;
 return r&&flow==r->flow&&marvel_product_mission_idle_owns_launch(r,s)&&i==projected_item(r);
}
bool marvel_product_mission_idle_dispatch_flow_launch(void*u,const MarvelProductMissionIdleOwner*r,const MarvelFrontendMissionItem*i,const MarvelSourceMenuButtonSample*s)
{
 return r&&r->ops&&u==r->ops->ctx&&marvel_frontend_flow_actual_mission_accept(r->flow,i,s,(void*)r,owns_flow_accept);
}
bool marvel_product_mission_idle_accept(MarvelProductMissionIdleOwner*r,const MarvelSourceMenuButtonSample*s,bool*accepted)
{
 if(!accepted||!r||!s||r->phase||!fixed(r,false)||r->last_tick!=r->visit||r->last_accept>=r->visit||
    s->visit!=r->visit||r->flow->request_live||r->launch->in_accept||r->launch->requested||r->launch->complete)return fail(r);
 r->accept_sample=*s;r->phase=MARVEL_MISSION_IDLE_ACCEPT;
 if(!marvel_product_mission_idle_owns_launch(r,s))goto bad;
 const MarvelFrontendMissionItem*i=projected_item(r);
 if(!i||!r->ops->dispatch_actual_launch(r->ops->ctx,r,i,s)||
    r->launch->visit!=r->visit||r->launch->in_accept||r->launch->failed||r->launch->complete!=r->launch->requested)goto bad;
 /* Existing R63 actual #1892 mode/FSM/current/host/sound+Launch
    owner decides true versus genuine false; no duplicate reads/actions. */
 *accepted=r->launch->complete;r->last_accept=r->visit;r->phase=0;return true;
bad:r->phase=0;return fail(r);
}
