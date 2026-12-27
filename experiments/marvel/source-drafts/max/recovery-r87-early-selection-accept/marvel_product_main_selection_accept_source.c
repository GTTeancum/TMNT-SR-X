#include "marvel_product_main_selection_accept_source.h"
#include <math.h>
#include <string.h>
static bool same(const MarvelSourceMenuButtonSample*a,const MarvelSourceMenuButtonSample*b){return a&&b&&a->visit==b->visit&&a->controller==b->controller&&a->attachment_generation==b->attachment_generation&&a->scan_epoch==b->scan_epoch&&a->previous==b->previous&&a->current==b->current&&a->connected==b->connected&&a->previous_connected==b->previous_connected&&a->swap_accept_cancel==b->swap_accept_cancel;}
static bool live(const MarvelProductMainSelectionAcceptSource*p){return p&&p->prepared&&!p->failed&&p->ops&&p->ops->owns_actual_game_menu_query&&p->ops->play_actual_selection_sound&&p->story&&p->story->prepared&&!p->story->failed&&p->story->title&&p->story->title->prepared&&!p->story->title->failed&&p->story->title->main&&p->story->title->main->prepared&&!p->story->title->main->failed&&p->story->postboot&&p->story->postboot->bound&&!p->story->postboot->main_only&&!p->story->postboot->failed&&p->story->title->postboot==p->story->postboot;}
static bool scope(const MarvelProductMainSelectionAcceptSource*p){
 if(!live(p)||!p->visit||!isfinite(p->dt)||p->dt<0)return false;
 const MarvelProductNativeTitleInput*t=p->story->title;const MarvelProductPostbootRootBinding*b=p->story->postboot;const MarvelProductNativeMainServices*n=t->main;
 if(!n->router||!n->router->outer||!n->router->outer->paris||n->router->app!=b->app||!n->main||n->main!=b->main||!n->main->flow||!n->main->globals||!n->main->globals->data)return false;
 MarvelProductNativeOuterFrame*f=n->router->outer;const MarvelProductMenuContext*g=&n->main->menu;
 return (p->state==MARVEL_MAIN_MENU||p->state==MARVEL_MAIN_STORY)&&g->state==p->state&&n->main->flow->main_state==p->state&&g->controller&&g->controller==t->controller.id&&g->game_menu_controller==g->controller&&!g->disable_input&&g->button.active==33&&!n->main->globals->data->engine.menu_allow_mouse&&t->joined&&t->frame_live&&!t->ticking&&t->source_frame==p->visit&&t->controller.live&&!t->controller.failed&&t->controller.catalog&&t->controller.input.live&&!t->controller.input.failed&&t->controller.frame_active&&t->controller.visit==p->visit&&b->app&&b->app->handed_off&&b->app->in_context_visit&&b->app->last_context==p->visit&&b->loader.source_inflight&&!b->loader.popup_gate_live&&b->loader.last_visit==p->visit&&b->loader.main_thread==SDL_ThreadID()&&marvel_product_native_outer_owns_fixed(f,p->visit,p->dt)&&marvel_product_paris_tick_owns_source_visit(f->paris,MARVEL_PARIS_CONTEXT_TICK,f->outer,p->visit,p->dt)&&marvel_product_main_story_source_owns_section_fixed(p->story,p->visit,p->state)&&marvel_product_main_story_source_owns_accepted_save(p->story)&&p->ops->owns_actual_game_menu_query(p->ops->ctx,p,p->visit,p->dt);
}
static const MarvelFrontendField*field(const MarvelNativeMenuControl*c,const char*k,MarvelFrontendFieldKind kind){const MarvelFrontendField*f=marvel_cooked_frontend_field(c->typed,c->ordinal,k);return f&&f->kind==kind&&f->count==1?f:NULL;}
static bool view(const MarvelProductMainSelectionAcceptSource*p,const MarvelNativeMenuControl**c,MarvelProductMenuSelectionOwner**s){
 if(!scope(p))return false;MarvelProductNativeMainServices*n=p->story->title->main;MarvelProductMainBootOwner*m=n->main;MarvelProductMenuContext*g=&m->menu;
 if(!n->overlays||!n->overlays->prepared||n->overlays->failed||!g->initialized||g->failed||g->tree!=&m->tree||!g->art)return false;
 MarvelProductNativeOverlayMenu*r=&n->overlays->registered_main;unsigned k=p->state==MARVEL_MAIN_MENU?4:14;
 const MarvelNativeMenuControl*q=p->state==MARVEL_MAIN_MENU?m->main.main_selection:m->main.story_selection;
 if(!q||q->ordinal!=k||k>=m->tree.count||k>=r->controls.capacity||q!=m->tree.node+k||!q->live||!q->visible||q->id!=g->focus||!marvel_cooked_string_equals(q->source->base.reader_name,"ParisSerializer.GameSelectionMenuControlReadWriter")||!g->art->owns_control(g->art->ctx,q)||r->main_owner!=m||r->tree!=&m->tree||r->controls.tree!=&m->tree||!r->controls.prepared||r->controls.failed)return false;
 MarvelProductMenuControlRuntimeRow*row=r->controls.row+k;MarvelProductMenuControlState*f=g->controls+k;
 if(row->node!=q||!row->has_focus||f->control!=q||!f->has_focus||!f->initialized||!row->selection||row->selection->tree!=&m->tree||row->selection->control!=q||!marvel_product_menu_selection_owns(row->selection,true))return false;
 const MarvelFrontendField*a=field(q,"AllowSelectingDisabled",MARVEL_FRONTEND_FLAG);if(!a||a->value.flag)return false;*c=q;*s=row->selection;return true;
}
static bool selected(const MarvelProductMainSelectionAcceptSource*p,const MarvelNativeMenuControl*c,const MarvelProductMainMenuItem**out){
 const MarvelNativeMenuControl*q=NULL;MarvelProductMenuSelectionOwner*s=NULL;if(!out||!view(p,&q,&s)||q!=c)return false;
 MarvelProductMainBootOwner*m=p->story->title->main->main;const MarvelProductMainMenuItem*item=NULL;size_t count=0;bool any=false;
 for(size_t j=0;j<m->main.count;j++){const MarvelProductMainMenuItem*i=m->main.items+j;if(i->control!=c->id)continue;if(!i->id||i->source_index!=count||(i->type!=MARVEL_MAIN_TEXT_ITEM&&i->type!=MARVEL_MAIN_NOTIFICATION_ITEM))return false;if(i->enabled&&!i->hidden)any=true;if(s->selected>=0&&(size_t)s->selected==count)item=i;++count;}
 if(count!=(p->state==MARVEL_MAIN_MENU?m->main.main_count:m->main.story_count)||s->selected<0)return false;
 *out=count&&any&&(size_t)s->selected<count?item:NULL;return !count||!any||(size_t)s->selected>=count||item!=NULL;
}
bool marvel_product_main_selection_accept_prepare(MarvelProductMainSelectionAcceptSource*p,const MarvelProductMainSelectionAcceptOps*o,MarvelProductMainStorySource*s){if(!p||p->prepared||!o||!o->owns_actual_game_menu_query||!o->play_actual_selection_sound||!s||!s->prepared||s->failed||!s->postboot||s->postboot->main_only)return false;*p=(MarvelProductMainSelectionAcceptSource){.ops=o,.story=s,.prepared=true};return true;}
bool marvel_product_main_selection_claim_confirm(MarvelProductMainSelectionAcceptSource*p,const char*key,uint64_t*serial){
 const MarvelProductMainMenuItem*i=NULL;
 if(!scope(p)||!key||strcmp(key,"MenuConfirmSound")||!serial||!p->invoking||p->querying||!p->sound_live||p->claimed||!p->serial||p->state!=MARVEL_MAIN_MENU||!p->focus||!p->selected||!selected(p,p->focus,&i)||i!=p->selected||i->source_index!=0||strcmp(i->loc,"mnuStory")||!i->can_accept||!i->enabled||i->hidden||i->select_callback||i->callback||!same(&p->sample,&p->story->title->controller.input.sample))return false;
 p->claimed=true;*serial=p->serial;return true;
}
bool marvel_product_main_selection_accept_visit(MarvelProductMainSelectionAcceptSource*p,uint64_t v,float dt,bool*called){
 if(!live(p)||!called||!v||v<=p->last_visit||p->visit||p->querying||p->invoking||p->sound_live||!isfinite(dt)||dt<0)return false;
 MarvelProductNativeTitleInput*t=p->story->title;MarvelProductMainBootOwner*m=t->main->main;if(!m)return false;p->visit=v;p->dt=dt;p->state=m->menu.state;p->querying=true;
 const MarvelNativeMenuControl*c=NULL;MarvelProductMenuSelectionOwner*s=NULL;if(!view(p,&c,&s))goto fail;
 const MarvelSourceMenuAction*a=marvel_source_menu_action(t->controller.catalog,"MenuAccept");MarvelSourceControllerAction*r=NULL;for(size_t i=0;i<t->controller.catalog->action_count;i++)if(t->controller.actions[i].source==a)r=&t->controller.actions[i];
 bool just=false,trigger=false;MarvelSourceMenuButtonSample sample={0};
 if(!a||!r||!marvel_source_menu_just_triggered(t->controller.catalog,&t->controller.input.menu,t->controller.id,"MenuAccept",&sample,&just)||sample.visit!=v||!sample.scan_epoch||sample.controller!=t->controller.id||sample.attachment_generation!=t->controller.attachment_generation||!same(&sample,&t->controller.input.sample)||!marvel_source_menu_repeat_trigger(a,&r->repeat,just,&trigger))goto fail;
 p->querying=false;
 if(trigger){const MarvelNativeMenuControl*again=NULL;MarvelProductMenuSelectionOwner*ss=NULL;const MarvelProductMainMenuItem*i=NULL;p->invoking=true;p->sample=sample;
  /* #14020 first Focus already read; second independently before virtual. #14094 literal ret. */
  if(!view(p,&again,&ss)||again!=c||ss!=s||!selected(p,c,&i))goto fail;
  p->focus=c;
  if(i){if(!selected(p,c,&i)||!i)goto fail; /* actual CanAccept getter */
   if(i->can_accept){if(!selected(p,c,&i)||!i||i->type!=MARVEL_MAIN_TEXT_ITEM||!i->loc||i->select_callback||i->callback)goto fail;
    /* #15311 actual null callback return; real nonnull unsupported. Narrow Main route only actual Story, no forced cursor. */
    if(p->state==MARVEL_MAIN_MENU&&(i->source_index!=0||strcmp(i->loc,"mnuStory")))goto fail;
    const MarvelFrontendField*play=field(c,"PlayConfirmSound",MARVEL_FRONTEND_FLAG);if(!play||play->value.flag!=(p->state==MARVEL_MAIN_MENU))goto fail;
    if(play->value.flag){const MarvelProductMainMenuItem*after=NULL;if(!selected(p,c,&after)||!after||after!=i)goto fail; /* original post-Select Disabled getter */
     if(!after->enabled)goto fail; /* actual MenuDeniedSound branch not supported by R99 */
     const MarvelFrontendField*sound=field(c,"ConfirmSound",MARVEL_FRONTEND_SOUND);if(!sound||sound->value.text.size||after->hidden||p->serial==UINT64_MAX)goto fail; /* actual own SoundID.IsEmpty */
     p->selected=after;p->sound_live=true;p->claimed=false;++p->serial;
     bool ok=p->ops->play_actual_selection_sound(p->ops->ctx,p,"MenuConfirmSound");p->sound_live=false;
     if(!ok||!p->claimed)goto fail;
    }
   }
  }
  p->invoking=false;
 }
 p->last_visit=v;p->visit=0;p->state=0;p->focus=NULL;p->selected=NULL;p->claimed=false;*called=trigger;return true;
fail:p->querying=p->invoking=p->sound_live=p->claimed=false;p->visit=0;p->state=0;p->focus=NULL;p->selected=NULL;p->failed=true;return false;
}
