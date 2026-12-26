#include "marvel_product_main_story_panel.h"
#include <string.h>
#include <math.h>
static MarvelProductMainBootOwner*main_owner(const MarvelProductMainStoryPanel*p){return p->story->title->main->main;}
static MarvelProductNativeOverlayBoot*overlay(const MarvelProductMainStoryPanel*p){return p->story->title->main->overlays;}
static bool fail(MarvelProductMainStoryPanel*p){if(p)p->failed=true;return false;}
static bool live(const MarvelProductMainStoryPanel*p){
 return p&&p->prepared&&!p->failed&&p->ops&&p->story&&p->story->prepared&&!p->story->failed&&
   p->story->postboot&&p->story->postboot->bound&&!p->story->postboot->main_only&&p->story->title&&p->story->title->main&&
   p->story->title->main->main&&p->story->title->main->overlays&&main_owner(p)->entered&&!main_owner(p)->failed;
}
static MarvelNativeMenuControl*node(MarvelProductMainBootOwner*m,const char*name){
 MarvelNativeMenuControl*n=NULL;
 for(size_t i=0;i<m->tree.count;i++)if(marvel_cooked_string_equals(m->tree.node[i].source->base.name,name)){
  if(n)return NULL;n=m->tree.node+i;
 }
 return n&&n->live&&m->menu.art->owns_control(m->menu.art->ctx,n)?n:NULL;
}
static bool controls(const MarvelProductMainStoryPanel*p){
 if(!live(p))return false;MarvelProductMainBootOwner*m=main_owner(p);
 return p->right&&p->fade&&p->extras&&p->options&&p->story_group&&p->right==m->main.right_panel&&p->right==node(m,"RightPanel")&&p->fade==m->main.fade&&p->fade==node(m,"Fade")&&
   p->extras==node(m,"ExtrasGroup")&&p->options==node(m,"OptionsGroup")&&p->story_group==node(m,"StoryMenuGroup");
}
bool marvel_product_main_story_panel_prepare(MarvelProductMainStoryPanel*p,const MarvelProductMainStoryPanelOps*o,MarvelProductMainStorySource*s){
 if(!p||p->prepared||!o||!s||!s->prepared||!s->title||!s->title->main||!s->title->main->main||
    !o->owns_actual_virtual_action||!o->owns_actual_fsm_event||!o->change_actual_state||!o->read_actual_previous_state||
    !o->update_actual_notifications||!o->clear_actual_focus||!o->set_actual_active_buttons||!o->read_actual_right_panel_width)return false;
 MarvelProductMainBootOwner*m=s->title->main->main;
 if(!m->entered||m->failed||!m->menu.art||!m->menu.art->owns_control||!m->menu.art->set_control_position)return false;
 *p=(MarvelProductMainStoryPanel){.ops=o,.story=s,.right=node(m,"RightPanel"),.fade=node(m,"Fade"),.extras=node(m,"ExtrasGroup"),
    .options=node(m,"OptionsGroup"),.story_group=node(m,"StoryMenuGroup"),.prepared=true};
 return controls(p)||fail(p);
}
static bool visible(MarvelProductMainStoryPanel*p,MarvelNativeMenuControl*n,bool v){
 return marvel_product_menu_context_set_visible(&main_owner(p)->menu,n,v);
}
static bool fade(MarvelProductMainStoryPanel*p,float a){
 if(!isfinite(a)||a<0.f||a>.5f)return false;
 /* Original Color.Black.WithAlpha, actual existing ColoredBoxControl. */
 uint32_t c=(uint32_t)(a*255.f)<<24;
 return marvel_product_menu_controls_set_box(&overlay(p)->registered_main.controls,p->fade,c);
}
static bool position(MarvelProductMainStoryPanel*p,float x,bool set_z){
 MarvelProductMainBootOwner*m=main_owner(p);
 if(!isfinite(x)||!m->menu.art->set_control_position(m->menu.art->ctx,p->right,x,0.f)||p->right->x!=x||p->right->y!=0.f)return false;
 if(set_z)p->right->z=0.f; /* original #1877 Position Vector3 */
 return true;
}
static bool change_enter(MarvelProductMainStoryPanel*p,uint64_t v){
 p->changing=true;p->change_visit=v;
 bool ok=p->ops->change_actual_state(p->ops->ctx,p,MARVEL_MAIN_SLIDE)&&p->entered&&
   main_owner(p)->menu.state==MARVEL_MAIN_SLIDE&&main_owner(p)->flow->main_state==MARVEL_MAIN_SLIDE;
 p->changing=false;p->change_visit=0;return ok;
}
static bool begin(MarvelProductMainStoryPanel*p,const MarvelSourceMenuButtonSample*a,bool show){
 if(!controls(p)||!a||p->active||p->changing||a->visit<=p->last_tick||
    !marvel_product_main_story_source_owns_panel_action(p->story,a,show)||
    !p->ops->owns_actual_virtual_action(p->ops->ctx,p,show?MARVEL_MAIN_PANEL_SHOW:MARVEL_MAIN_PANEL_HIDE,a))return false;
 MarvelProductMainBootOwner*m=main_owner(p);
 p->previous=m->menu.state;p->entered=false;p->exited=false;
 /* #1843 ShowRightPanel versus #1844 HideRightPanel source order. */
 if(show&&!fade(p,0.f))return fail(p);
 p->next=show?MARVEL_MAIN_STORY:MARVEL_MAIN_MENU;p->timer=.3f;
 if(show){
  if(!position(p,(float)m->globals->data->engine.logical_resolution[0],false))return fail(p);
  p->start_x=p->right->x;
  if(!p->ops->update_actual_notifications(p->ops->ctx,p)||!visible(p,p->extras,false)||!visible(p,p->options,false)||
     !visible(p,p->story_group,false)||!visible(p,p->story_group,true))return fail(p);
 }else p->start_x=p->right->x;
 p->active=true;
 return change_enter(p,a->visit)||fail(p);
}
bool marvel_product_main_story_panel_show(MarvelProductMainStoryPanel*p,const MarvelSourceMenuButtonSample*a){return begin(p,a,true);}
bool marvel_product_main_story_panel_hide(MarvelProductMainStoryPanel*p,const MarvelSourceMenuButtonSample*a){return begin(p,a,false);}
bool marvel_product_main_story_panel_enter(MarvelProductMainStoryPanel*p,uint64_t v,float dt){
 unsigned previous=0;
 if(!controls(p)||!p->active||!p->changing||p->entered||p->change_visit!=v||
    !p->ops->owns_actual_fsm_event(p->ops->ctx,p,MARVEL_MAIN_PANEL_ENTER,v,dt)||
    !p->ops->read_actual_previous_state(p->ops->ctx,p,&previous)||previous!=p->previous||
    main_owner(p)->menu.state!=MARVEL_MAIN_SLIDE||main_owner(p)->flow->main_state!=MARVEL_MAIN_SLIDE)return false;
 /* Original #1877 Enter. Both supported Story transitions have previous
  * and next !=6; preserve source explicit guard, no synthetic focus. */
 if(!p->ops->clear_actual_focus(p->ops->ctx,p)||main_owner(p)->menu.focus||
    !visible(p,p->right,p->next!=6&&previous!=6)||
    !p->ops->set_actual_active_buttons(p->ops->ctx,p,33)||main_owner(p)->menu.button.active!=33)return false;
 p->entered=true;return true;
}
bool marvel_product_main_story_panel_tick(MarvelProductMainStoryPanel*p,uint64_t v,float dt){
 if(!controls(p)||!p->active||!p->entered||p->exited||p->changing||!v||v<=p->last_tick||
    !marvel_product_main_story_source_owns_section_fixed(p->story,v,MARVEL_MAIN_SLIDE)||
    !p->ops->owns_actual_fsm_event(p->ops->ctx,p,MARVEL_MAIN_PANEL_TICK,v,dt))return false;
 float width=0.f;
 if(p->next==MARVEL_MAIN_MENU){
  MarvelProductMainBootOwner*m=main_owner(p);MarvelProductMenuPresenterOwner*q=&overlay(p)->registered_main.presenter;
  if(!q->ready||q->tree!=&m->tree||p->right->ordinal>=m->tree.count)return fail(p);
  const MarvelFrontendPresentedControl*c=q->presenter.nodes+p->right->ordinal;
  const MarvelFrontendField*scale=marvel_cooked_frontend_field(p->right->typed,p->right->ordinal,"Scale");
  const MarvelFrontendField*flip=marvel_cooked_frontend_field(p->right->typed,p->right->ordinal,"StartHorizontalFlipped");
  const MarvelFrontendField*clip=marvel_cooked_frontend_field(p->right->typed,p->right->ordinal,"StartAnim");
  if(c->node!=p->right||!c->ready||!c->animated||!c->animation.view||c->animator.set!=c->animation.view||
     !marvel_cooked_string_equals(c->source_anim,"Animations\\Menu\\Panel\\Panel")||
     !scale||scale->kind!=MARVEL_FRONTEND_F32||scale->value.f[0]!=1.f||c->scale!=1.f||
     !flip||flip->kind!=MARVEL_FRONTEND_FLAG||flip->value.flag||c->flip||
     !clip||clip->kind!=MARVEL_FRONTEND_ANIMATION||!marvel_cooked_string_equals(clip->value.text,"Panelbgr")||
     !marvel_product_frontend_anim_owns(m->globals->frontend,c->source_anim,&c->animation)||
     c->animator.anim<0||animFind(c->animation.view,"Panelbgr")!=c->animator.anim)return fail(p);
  uint32_t f=animatorFrame(&c->animator);
  if(f>=c->animation.view->hdr->frameCount||c->animation.view->frames[f].rectW<=0||
     !p->ops->read_actual_right_panel_width(p->ops->ctx,p,c,&width)||width!=(float)c->animation.view->frames[f].rectW)return fail(p);
 }else if(p->next!=MARVEL_MAIN_STORY)return fail(p);
 MarvelOriginalMainPanelSlide s={0};
 if(!marvel_original_main_panel_slide(p->timer,dt,p->start_x,width,p->next==MARVEL_MAIN_MENU,&s))return fail(p);
 p->timer=s.remaining;
 if(!position(p,s.position_x,true)||!fade(p,s.black_alpha))return fail(p);
 p->last_tick=v;
 if(!s.change_state)return true;
 p->changing=true;p->change_visit=v;
 bool ok=p->ops->change_actual_state(p->ops->ctx,p,p->next)&&p->exited&&
   main_owner(p)->menu.state==p->next&&main_owner(p)->flow->main_state==p->next;
 p->changing=false;p->change_visit=0;p->active=false;return ok||fail(p);
}
bool marvel_product_main_story_panel_exit(MarvelProductMainStoryPanel*p,uint64_t v,float dt){
 if(!controls(p)||!p->active||!p->changing||!p->entered||p->exited||p->change_visit!=v||p->timer!=0.f||
    !p->ops->owns_actual_fsm_event(p->ops->ctx,p,MARVEL_MAIN_PANEL_EXIT,v,dt))return false;
 if(!visible(p,p->right,p->next!=3&&p->next!=6))return false;
 p->exited=true;return true;
}
