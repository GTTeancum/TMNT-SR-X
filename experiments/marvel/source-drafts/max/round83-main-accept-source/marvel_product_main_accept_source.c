#include "marvel_product_main_accept_source.h"
#include <math.h>
static bool live(const MarvelProductMainAcceptSource*p){
 return p&&p->prepared&&!p->failed&&p->ops&&p->ops->owns_actual_accept_query&&p->story&&p->story->prepared&&!p->story->failed&&
    p->panel&&p->panel->prepared&&!p->panel->failed&&p->panel->story==p->story&&p->story->title&&p->story->title->prepared&&
    p->story->postboot&&p->story->postboot->bound&&!p->story->postboot->main_only&&!p->story->postboot->failed&&
    p->story->title->postboot==p->story->postboot&&p->story->title->main&&p->story->title->main->prepared&&!p->story->title->main->failed&&
    p->story->title->main->router&&p->story->title->main->router->prepared&&p->story->title->main->router->outer&&
    p->story->title->main->router->outer->paris&&p->story->title->main->main&&p->story->title->main->main==p->story->postboot->main&&
    p->story->title->main->main->flow&&p->story->title->main->main->globals&&p->story->title->main->main->globals->data;
}
static bool same(const MarvelSourceMenuButtonSample*a,const MarvelSourceMenuButtonSample*b){
 return a&&b&&a->visit==b->visit&&a->controller==b->controller&&a->attachment_generation==b->attachment_generation&&
    a->scan_epoch==b->scan_epoch&&a->previous==b->previous&&a->current==b->current&&a->connected==b->connected&&
    a->previous_connected==b->previous_connected&&a->swap_accept_cancel==b->swap_accept_cancel;
}
static bool scope(const MarvelProductMainAcceptSource*p){
 if(!live(p)||!p->visit||!isfinite(p->dt)||p->dt<0)return false;
 const MarvelProductNativeTitleInput*t=p->story->title;MarvelProductNativeOuterFrame*f=t->main->router->outer;
 const MarvelProductPostbootRootBinding*b=p->story->postboot;
 return t->joined&&!t->failed&&t->frame_live&&!t->ticking&&t->source_frame==p->visit&&t->controller.live&&!t->controller.failed&&
    t->controller.catalog&&t->controller.input.live&&!t->controller.input.failed&&t->controller.frame_active&&
    t->controller.visit==p->visit&&b->app&&b->app->handed_off&&b->app->in_context_visit&&b->app->last_context==p->visit&&
    b->loader.source_inflight&&!b->loader.popup_gate_live&&b->loader.last_visit==p->visit&&
    b->loader.main_thread==SDL_ThreadID()&&marvel_product_native_outer_owns_fixed(f,p->visit,p->dt)&&
    marvel_product_paris_tick_owns_source_visit(f->paris,MARVEL_PARIS_CONTEXT_TICK,f->outer,p->visit,p->dt)&&
    p->ops->owns_actual_accept_query(p->ops->ctx,p,p->visit,p->dt);
}
bool marvel_product_main_accept_source_prepare(MarvelProductMainAcceptSource*p,const MarvelProductMainAcceptSourceOps*o,MarvelProductMainStorySource*s,MarvelProductMainStoryPanel*panel){
 if(!p||p->prepared||!o||!o->owns_actual_accept_query||!s||!panel||panel->story!=s)return false;
 *p=(MarvelProductMainAcceptSource){.ops=o,.story=s,.panel=panel,.prepared=true};
 if(!live(p)){p->failed=true;return false;}return true;
}
bool marvel_product_main_accept_source_owns_story(void*u,const MarvelProductMainStorySource*s,const MarvelSourceMenuButtonSample*a){
 const MarvelProductMainAcceptSource*p=u;
 return scope(p)&&p->invoking&&!p->querying&&p->entry_state==MARVEL_MAIN_STORY&&s==p->story&&
    a&&a->visit==p->visit&&same(a,&p->sample)&&same(a,&s->title->controller.input.sample);
}
bool marvel_product_main_accept_source_owns_panel(void*u,const MarvelProductMainStoryPanel*panel,MarvelMainPanelOccurrence occurrence,const MarvelSourceMenuButtonSample*a){
 const MarvelProductMainAcceptSource*p=u;
 return scope(p)&&p->invoking&&!p->querying&&p->entry_state==MARVEL_MAIN_MENU&&panel==p->panel&&
   occurrence==MARVEL_MAIN_PANEL_SHOW&&a&&a->visit==p->visit&&same(a,&p->sample)&&same(a,&p->story->title->controller.input.sample);
}
bool marvel_product_main_accept_source_visit(MarvelProductMainAcceptSource*p,uint64_t v,float dt,bool*called,bool*source_return){
 if(!live(p)||!called||!source_return||called==source_return||!v||v<=p->last_visit||p->visit||p->querying||p->invoking||!isfinite(dt)||dt<0)return false;
 MarvelProductNativeTitleInput*t=p->story->title;MarvelProductMainBootOwner*m=t->main->main;
 const MarvelProductMenuContext*c=&m->menu;
 unsigned state=c->state;
 if((state!=MARVEL_MAIN_MENU&&state!=MARVEL_MAIN_STORY)||m->flow->main_state!=state||
    !marvel_product_main_story_source_owns_section_fixed(p->story,v,state)||!c->controller||c->controller!=t->controller.id||
    c->game_menu_controller!=c->controller||c->disable_input||c->button.active!=33||m->globals->data->engine.menu_allow_mouse)return false;
 p->visit=v;p->dt=dt;p->entry_state=state;p->querying=true;
 if(!scope(p))goto fail;
 const MarvelSourceMenuAction*a=marvel_source_menu_action(t->controller.catalog,"MenuAccept");
 MarvelSourceControllerAction*r=NULL;
 for(size_t i=0;i<t->controller.catalog->action_count;i++)if(t->controller.actions[i].source==a)r=&t->controller.actions[i];
 bool just=false,trigger=false;MarvelSourceMenuButtonSample sample={0};
 /* #13929 reaches actual virtual IsJustTriggered. Use original current
  * ActionID and real raw source controller, not arbitrary button bits. */
 if(!a||!r||!marvel_source_menu_just_triggered(t->controller.catalog,&t->controller.input.menu,t->controller.id,"MenuAccept",&sample,&just)||
    sample.visit!=v||!sample.scan_epoch||sample.controller!=t->controller.id||sample.attachment_generation!=t->controller.attachment_generation||
    !same(&sample,&t->controller.input.sample)||!marvel_source_menu_repeat_trigger(a,&r->repeat,just,&trigger))goto fail;
 p->querying=false;
 if(trigger){
  p->sample=sample;p->invoking=true;
  /* Actual #1849 state3 selected Story then #1843 ShowRightPanel(4,.3f);
   * state4 first HasStoryProgression then original Prologue/Continue.
   * These real source owners independently qualify active source selection,
   * accepted persisted same Save, genuine raw edge and exact FSM/action. */
  bool ok=state==MARVEL_MAIN_MENU?marvel_product_main_story_panel_show(p->panel,&p->sample):
                                  marvel_product_main_story_source_accept(p->story,&p->sample);
  p->invoking=false;
  if(!ok)goto fail;
  /* Original #1849 common tail IL0x39b invokes base Accept #13952
   * literal false. Outer #13929 pops the Boolean and continues all
   * subsequent actual Cancel/LB/RB/Back/Pause/Start queries. */
 }
 p->last_visit=v;p->visit=0;p->entry_state=0;*called=trigger;*source_return=false;return true;
fail:
 p->querying=p->invoking=false;p->visit=0;p->entry_state=0;p->failed=true;return false;
}
