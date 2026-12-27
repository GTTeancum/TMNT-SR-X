#include "marvel_product_mission_late_tail.h"
static bool fail(MarvelProductMissionLateTail*r){if(r)r->failed=true;return false;}
static bool live(const MarvelProductMissionLateTail*r)
{
 if(!r||!r->prepared||r->failed||!r->ops||!r->controller)return false;
 const MarvelProductMissionControllerScope*s=r->controller;
 const MarvelProductMissionIdleOwner*i=s->idle;
 return i&&i->attached&&!i->failed&&i->last_accept==r->visit&&i->launch->complete&&i->launch->requested&&
    s->frame_live&&!s->rows_live&&!s->rows_done&&!s->opening&&s->sample_bound&&s->visit==r->visit&&
    s->binding->app->contexts->pending&&marvel_product_mission_controller_owns_frame(s,s->context,s->visit)&&
    r->ops->owns_actual_after_accept(r->ops->ctx,r);
}
bool marvel_product_mission_late_tail_prepare(MarvelProductMissionLateTail*r,MarvelProductMissionControllerScope*s,const MarvelProductMissionLateTailOps*h)
{
 if(!r||r->prepared||!s||!s->prepared||!h||!h->ctx||!h->owns_actual_after_accept||!h->read_actual_clicked_button)return false;
 *r=(MarvelProductMissionLateTail){.ops=h,.controller=s,.prepared=true};return true;
}
static bool same(const MarvelSourceMenuButtonSample*a,const MarvelSourceMenuButtonSample*b)
{return a->visit==b->visit&&a->controller==b->controller&&a->scan_epoch==b->scan_epoch&&a->attachment_generation==b->attachment_generation&&
 a->current==b->current&&a->previous==b->previous&&a->connected==b->connected&&a->previous_connected==b->previous_connected&&a->swap_accept_cancel==b->swap_accept_cancel;}
static bool action(MarvelProductMissionLateTail*r,const char*k,bool*out)
{
 if(!out||!live(r))return false;
 MarvelProductMissionControllerScope*s=r->controller;MarvelSourceControllerOwner*c=&s->title->controller;
 MarvelSourceMenuButtonSample actual={0};
 if(!marvel_source_menu_just_triggered(c->catalog,&c->input.menu,c->id,k,&actual,out)||!same(&actual,&s->sample))return false;
 ++r->action_reads;return true;
}
static bool clicked_or_action(MarvelProductMissionLateTail*r,unsigned k,const char*a,bool*out)
{
 if(!out||!live(r))return false;
 unsigned clicked=0;MarvelProductMenuContext*m=&r->controller->idle->map->init->frontend->menu;
 if(!r->ops->read_actual_clicked_button(r->ops->ctx,m,&clicked))return false;
 ++r->button_reads;
 if(clicked==k){*out=true;return true;}return action(r,a,out);
}
bool marvel_product_mission_late_tail_owns_ui(const MarvelProductMissionLateTail*r,const MarvelProductMissionUIOwner*u,uint64_t v,float dt)
{
 return live(r)&&r->base_done&&r->ui_live&&r->phase==7&&u==r->controller->idle->ui&&v==r->visit&&dt==r->controller->dt;
}
bool marvel_product_mission_late_tail_run(MarvelProductMissionLateTail*r)
{
 if(!r||!r->prepared||r->failed||r->phase||r->base_done||r->ui_live||!r->controller||r->last_complete||
    !r->controller->visit)return fail(r);
 r->visit=r->controller->visit;r->phase=1;
 bool triggered=false;
 /* #13929 0x334 Cancel first: real simultaneous cancel would take
    distinct #1893 source modal/exit route, not supported here. */
 if(!clicked_or_action(r,32,"MenuCancel",&triggered)||triggered)goto bad;
 /* 0x398 and 0x3b6 independently reread LB/RB (not prior action
    dispatch). On actual trigger inherited #13946/#13947 literal ret.
    MissionSelect has no override. */
 r->phase=2;if(!action(r,"MenuActionLB",&triggered))goto bad;if(triggered)++r->literal_visits;
 r->phase=3;if(!action(r,"MenuActionRB",&triggered))goto bad;if(triggered)++r->literal_visits;
 /* Remaining inherited #13949/#13950/#13951 each literal ret. */
 r->phase=4;if(!clicked_or_action(r,8,"MenuBack",&triggered))goto bad;if(triggered)++r->literal_visits;
 r->phase=5;if(!clicked_or_action(r,256,"MenuPause",&triggered))goto bad;if(triggered)++r->literal_visits;
 r->phase=6;if(!clicked_or_action(r,512,"MenuStart",&triggered))goto bad;if(triggered)++r->literal_visits;
 r->base_done=true;r->phase=7;r->ui_live=true;
 if(!marvel_product_mission_ui_tick_tail_after_launch(r->controller->idle->ui,r,r->visit,r->controller->dt))goto bad;
 r->ui_live=false;r->phase=0;r->last_complete=r->visit;return true;
bad:r->ui_live=false;r->phase=0;return fail(r);
}
bool marvel_product_mission_late_tail_owns_completed(const MarvelProductMissionLateTail*r,uint64_t v)
{return live(r)&&r->base_done&&!r->ui_live&&!r->phase&&r->last_complete==v&&r->visit==v&&r->button_reads==4&&r->action_reads>=2&&r->action_reads<=6;}
