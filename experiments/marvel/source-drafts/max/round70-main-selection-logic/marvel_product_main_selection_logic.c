#include "marvel_product_main_selection_logic.h"
#include "marvel_original_main_selection_logic.h"
#include "marvel_product_main_focus_native.h"
#include <math.h>
typedef struct LogicView{
 MarvelProductNativeMainServices*n;
 MarvelProductMainBootOwner*m;
 MarvelProductMenuSelectionOwner*s;
 MarvelProductMainMenuItem*items[MARVEL_MAIN_SELECTION_PLAN_MAX];
 MarvelOriginalSelectionFlags flags[MARVEL_MAIN_SELECTION_PLAN_MAX];
 size_t count;
 unsigned kind;
 int32_t max;
 bool focus,none;
} LogicView;
static const MarvelFrontendField*field(const MarvelNativeMenuControl*n,const char*k,MarvelFrontendFieldKind kind){
 const MarvelFrontendField*f=marvel_cooked_frontend_field(n->typed,n->ordinal,k);return f&&f->kind==kind&&f->count==1?f:NULL;
}
static bool flag(const MarvelNativeMenuControl*n,const char*k,bool value){const MarvelFrontendField*f=field(n,k,MARVEL_FRONTEND_FLAG);return f&&f->value.flag==value;}
static bool live(MarvelProductMainSelectionLogic*p,MarvelNativeMenuControl*c,uint64_t visit,float dt,LogicView*out){
 if(!p||!p->prepared||!p->ops||!p->story||!p->story->prepared||p->story->failed||!p->story->title||
   !p->story->title->main||!p->story->postboot||!p->story->postboot->bound||p->story->postboot->main_only||
   !c||!visit||!out||!isfinite(dt)||dt<0)return false;
 MarvelProductNativeMainServices*n=p->story->title->main;MarvelProductMainBootOwner*m=n->main;
 if(!n->prepared||n->failed||!m||!m->entered||m->failed||!n->overlays||!n->router||
    !n->router->outer||n->router->app!=p->story->postboot->app||!n->router->app->handed_off||
    !n->router->app->in_context_visit||n->router->app->last_context!=visit||
    !p->story->postboot->loader.source_inflight||p->story->postboot->loader.popup_gate_live||
    !marvel_product_native_outer_owns_fixed(n->router->outer,visit,dt)||
    !marvel_product_paris_tick_owns_source_visit(n->router->outer->paris,MARVEL_PARIS_CONTEXT_TICK,n->router->outer->outer,visit,dt)||
    !marvel_product_main_story_source_owns_accepted_save(p->story)||
    (c!=m->main.main_selection&&c!=m->main.story_selection)||!c->live||c->ordinal>=m->tree.count||
    c!=m->tree.node+c->ordinal||!m->menu.art->owns_control(m->menu.art->ctx,c))return false;
 MarvelProductPostbootRegistrySnapshot x={0};MarvelProductNativeOverlayMenu*r=&n->overlays->registered_main;
 if(!marvel_product_postboot_registry_read(&p->story->postboot->registry,&x)||!x.loaded||
    x.kind!=MARVEL_NY_NATIVE_MAIN_MENU||x.source.actual_source_object!=m||x.source.context!=m->context||x.source.ticket!=m->ticket||
    !x.source.handed_off||!x.source.postboot_bound||x.source.loading||x.source.loading_state!=5||x.source.worker||x.source.worker_alive||
    x.source.just_done||x.source.exiting||r->main_owner!=m||r->tree!=&m->tree||r->controls.tree!=&m->tree||c->ordinal>=r->controls.capacity)return false;
 MarvelProductMenuControlRuntimeRow*q=r->controls.row+c->ordinal;MarvelProductMenuControlState*f=m->menu.controls+c->ordinal;
 MarvelProductMenuSelectionOwner*s=q->selection;
 const MarvelFrontendField*max=field(c,"MaxShownItems",MARVEL_FRONTEND_I32);
 if(!s||s->tree!=&m->tree||s->control!=c||!marvel_product_menu_selection_owns(s,true)||
    !s->source_ready||!s->source_cursor_offset_valid||q->has_focus!=f->has_focus||
    f->control!=c||q->node!=c||!f->initialized||!max||max->value.i[0]<=0||
    !flag(c,"CanSelectionLoop",true)||!flag(c,"ShowSelection",true)||!flag(c,"AllowSelectingDisabled",false)||!flag(c,"DropdownMode",false)||
    !s->source_offset_list||s->source_offset_list!=1)return false;
 LogicView g={.n=n,.m=m,.s=s,.kind=c==m->main.main_selection?0:1,.max=max->value.i[0],.focus=f->has_focus,.none=true};
 for(size_t j=0;j<m->main.count;j++){
  MarvelProductMainMenuItem*i=m->main.items+j;if(i->control!=c->id)continue;
  if(!i->id||g.count==MARVEL_MAIN_SELECTION_PLAN_MAX||i->source_index!=g.count||
    (i->type!=MARVEL_MAIN_TEXT_ITEM&&i->type!=MARVEL_MAIN_NOTIFICATION_ITEM))return false;
  g.items[g.count]=i;g.flags[g.count++]=(MarvelOriginalSelectionFlags){i->hidden,!i->enabled};
  if(!i->hidden&&i->enabled)g.none=false;
 }
 if(g.count!=(g.kind?m->main.story_count:m->main.main_count)||!g.count||s->selected<0||(size_t)s->selected>=g.count||
    s->base_position<0||(size_t)s->base_position>=g.count)return false;
 *out=g;return true;
}
static bool base(LogicView*v,MarvelNativeMenuControl*c,int32_t b){
 v->s->base_position=b; /* original #15404 setter does RefreshPositioning even when unchanged */
 return marvel_product_main_selection_refresh_actual(v->m,v->s,c);
}
static bool select_internal(LogicView*v,MarvelNativeMenuControl*c,int32_t request){
 MarvelOriginalSelectionPlan p;
 if(!marvel_original_main_selection_plan(v->flags,v->count,v->max,v->s->selected,v->s->base_position,request,&p))return false;
 /* Actual #15384 recursion writes all selected backings on descent,
  * and each Stop/UpdateBasePosition setter on unwind. No source
  * user action, Sound/Accept, or independent HasChanged write. */
 for(size_t i=0;i<p.selected_count;i++)v->s->selected=p.selected[i];
 for(size_t i=0;i<p.base_count;i++)if(!base(v,c,p.base[i]))return false;
 if(v->s->selected!=p.result||v->s->base_position!=p.result_base)return false;
 if(v->kind)v->m->flow->story_index=(unsigned)v->s->selected;else v->m->flow->main_index=(unsigned)v->s->selected;
 return true;
}
bool marvel_product_main_selection_logic_prepare(MarvelProductMainSelectionLogic*p,const MarvelProductMainSelectionLogicOps*o,MarvelProductMainStorySource*s){
 if(!p||p->prepared||!o||!o->owns_occurrence||!s||!s->prepared||s->failed||!s->postboot||s->postboot->main_only)return false;
 *p=(MarvelProductMainSelectionLogic){.ops=o,.story=s,.prepared=true};return true;
}
bool marvel_product_main_selection_logic_reset(MarvelProductMainSelectionLogic*p,MarvelNativeMenuControl*c,uint64_t visit,float dt,unsigned previous){
 LogicView v={0};
 if(!live(p,c,visit,dt,&v)||visit<=p->reset_visit[v.kind]||
    v.m->menu.state!=(v.kind?MARVEL_MAIN_STORY:MARVEL_MAIN_MENU)||v.m->flow->main_state!=v.m->menu.state||
    previous!=(v.kind?MARVEL_MAIN_SLIDE:MARVEL_MAIN_FADE_TO_SECTION)||
    !p->ops->owns_occurrence(p->ops->ctx,p,c,v.kind?MARVEL_MAIN_SELECTION_RESET_STORY:MARVEL_MAIN_SELECTION_RESET_MAIN,visit,dt,previous))return false;
 /* #15435 ResetSelection exact source: property BasePosition=0 (refresh
  * old actual selection), backing _selectedItem=0, set_Selection(0),
  * and HasChanged=false. If actual fresh Story disables Continue,
  * original setter may internally move cursor to NewGame. Not accept. */
 if(!base(&v,c,0))return false;v.s->selected=0;
 if(!select_internal(&v,c,0))return false;
 v.s->changed=false;p->reset_visit[v.kind]=visit;return true;
}
bool marvel_product_main_selection_logic_tick_tail(MarvelProductMainSelectionLogic*p,MarvelNativeMenuControl*c,uint64_t visit,float dt){
 LogicView v={0};
 if(!live(p,c,visit,dt,&v)||!c->visible||v.s->changed||visit<=p->tick_visit[v.kind]||
    !p->ops->owns_occurrence(p->ops->ctx,p,c,MARVEL_MAIN_SELECTION_TICK_TAIL,visit,dt,0))return false;
 /* #15418 after original base child/Cursor/OffCursor ticks; actual
  * MenuAllowMouse=false branch. Real source focused disabled selection
  * can move via original setter; this is not a fabricated input edge. */
 if(v.m->globals->data->engine.menu_allow_mouse)return false;
 if(v.focus&&!v.none&&v.flags[v.s->selected].disabled&&!select_internal(&v,c,v.s->selected+1))return false;
 for(size_t j=0;j<v.count;j++){
  MarvelProductMainMenuItem*i=v.items[j];i->changed=false; /* #15316 actual SelectionItem.Tick */
  if(i->type==MARVEL_MAIN_NOTIFICATION_ITEM){
   /* #2264 always ticks same original independently constructed icon,
    * regardless of actual notification flag or hidden/disabled state. */
   MarvelNativeMainNotification*q=v.n->notifications;
   if(v.kind||i->source_index!=2||q->item!=i||!q->initialized||!q->lease.view||q->animator.set!=q->lease.view||
      !v.m->main.ops->owns_notification||!v.m->main.ops->owns_notification(v.m->main.ops->ctx,&v.m->main,i,i->notification_receipt))return false;
   animatorTick(&q->animator,dt);if(animatorMarvelMessageFault(&q->animator))return false;
  }
 }
 p->tick_visit[v.kind]=visit;return true;
}
