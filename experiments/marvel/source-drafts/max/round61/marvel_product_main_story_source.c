#include "marvel_product_main_story_source.h"
#include "marvel_product_main_story_switch.h"
#include <string.h>
static MarvelProductMainBootOwner*main_owner(const MarvelProductMainStorySource*s){return s->title->main->main;}
static MarvelFrontendFlow*flow(const MarvelProductMainStorySource*s){return main_owner(s)->flow;}
static MarvelProductNativeOverlayBoot*overlay(const MarvelProductMainStorySource*s){return s->title->main->overlays;}
static bool live(const MarvelProductMainStorySource*s){
 if(!s||!s->prepared||s->failed||!s->ops||!s->title||!s->title->prepared||s->title->failed||
    !s->title->main||!s->title->main->main||!s->title->main->overlays||!s->title->main->router||!s->title->main->router->outer||!s->eula||!s->eula->prepared||
    s->eula->request.title!=s->title||!s->postboot||!s->postboot->bound||s->postboot->failed||s->postboot->main_only||
    !s->postboot->app||s->postboot->app->main_only||s->postboot->main!=main_owner(s)||!s->transition)return false;
 MarvelStage01ProductApplicationOwner*a=s->postboot->app;
 return !a->failed&&a->postboot_bound&&a->boot&&a->boot->prepared&&a->globals==overlay(s)->globals&&
   a->contexts&&a->source&&flow(s)&&a->contexts==flow(s)->contexts&&a->source->actual_main_flow==flow(s)&&
   s->transition->prepared&&!s->transition->failed&&s->transition->ops==&s->switch_ops&&s->transition->binding==s->postboot&&s->transition->title==s->title&&s->transition->flow==flow(s)&&!flow(s)->failed&&main_owner(s)->entered&&!main_owner(s)->failed&&
   s->title->eula_popup==&s->eula->request;
}
static bool fixed(const MarvelProductMainStorySource*s,uint64_t v,bool popup){
 if(!live(s)||!v)return false;
 MarvelStage01ProductApplicationOwner*a=s->postboot->app;MarvelProductNativeOuterFrame*f=s->title->main->router->outer;
 MarvelProductPostbootLoader*l=&s->postboot->loader;
 return a->handed_off&&a->in_context_visit&&a->last_context==v&&a->boot->handed_off&&
   flow(s)->boot_main_handed_off&&l->source_inflight&&l->main_thread==SDL_ThreadID()&&l->last_visit==v&&
   l->popup_gate_live==popup&&marvel_product_native_outer_owns_fixed(f,v,f->fixed_dt)&&
   marvel_product_paris_tick_owns_source_visit(f->paris,MARVEL_PARIS_CONTEXT_TICK,f->outer,v,f->fixed_dt)&&
   s->title->frame_live&&s->title->source_frame==v&&s->title->controller.frame_active&&s->title->controller.visit==v;
}
static bool current(const MarvelProductMainStorySource*s,unsigned state,bool allow_pending){
 if(!live(s))return false;
 MarvelProductMainBootOwner*m=main_owner(s);MarvelFrontendFlow*f=flow(s);MarvelProductPostbootRegistrySnapshot x={0};
 return f->main_state==state&&m->menu.state==state&&m->context==f->current.actual_context&&
   m->menu.controller==s->title->controller.id&&m->menu.game_menu_controller==m->menu.controller&&
   !m->menu.disable_input&&!f->eula_prompt&&!s->eula->request.queued&&!s->eula->request.visible&&
   marvel_product_postboot_registry_read(&s->postboot->registry,&x)&&x.loaded&&x.kind==MARVEL_NY_NATIVE_MAIN_MENU&&
   x.source.context==m->context&&x.source.ticket==m->ticket&&x.source.actual_source_object==m&&
   x.source.generation==m->globals->generation&&
   ((!f->contexts->pending&&x.source.loading_state==5&&!x.source.loading)||
     (allow_pending&&s->in_accept&&s->transition->requested&&s->transition->ticket&&
      f->request_live&&f->requested_ticket==s->transition->ticket&&f->contexts->pending&&
      f->contexts->pending_ticket==s->transition->ticket&&f->contexts->pending_is_frontend&&
      f->contexts->pending_target==MARVEL_NY_NATIVE_MISSION_SELECT&&x.source.loading_state==0&&x.source.loading))&&
   !x.source.worker&&!x.source.worker_alive&&!x.source.just_done&&!x.source.exiting&&x.source.handed_off&&
   !f->contexts->loader_worker&&
   marvel_product_main_boot_ready(m,m->context,m);
}
static bool authorized_save(const MarvelProductMainStorySource*s,bool*out){
 if(!live(s))return false;
 MarvelProductNativeTitleInput*t=s->title;MarvelFrontendFlow*f=flow(s);
 MarvelSourcePlayer*p=t->player;MarvelStage01ProductGlobalData*d=overlay(s)->globals->data;
 MarvelSourceSaveOwner*o=&d->save;
 if(!p||p->started||f->participant!=p->id||f->controller!=p->controller||f->save!=p->save||
    !marvel_product_native_title_input_owns_player(t,&d->players,p)||
    !t->starter->core->saves->lock||SDL_LockMutex(t->starter->core->saves->lock))return false;
 const MarvelSourceSaveGame*x=&o->save;
 bool ok=o->live&&!o->failed&&!o->visual_readonly&&o->source_product_ctor&&o->source_ctor_complete&&o->source_load_complete&&
   x->id==p->save&&x->owner==p->id&&x->used&&x->is_local&&x->accepted_eula&&
   !x->request_load&&!x->request_save&&!x->request_merge&&!x->request_delete&&
   marvel_product_player_saves_find(t->starter->saves,x->id)==o;
 MarvelCookedBytes last={0};if(ok&&out)ok=marvel_source_save_read_story(o,x->id,out,&last);
 if(SDL_UnlockMutex(t->starter->core->saves->lock)||!ok)return false;
 /* Actual accepted save must independently be real persisted native
  * source state. Current unaccepted product cannot pass this callback. */
 return s->ops->owns_actual_persisted_accepted_save(s->ops->ctx,x);
}
static bool same_sample(const MarvelSourceMenuButtonSample*a,const MarvelSourceMenuButtonSample*b){
 return a&&b&&a->visit==b->visit&&a->controller==b->controller&&a->attachment_generation==b->attachment_generation&&
  a->scan_epoch==b->scan_epoch&&a->previous==b->previous&&a->current==b->current&&a->connected==b->connected&&
  a->previous_connected==b->previous_connected&&a->swap_accept_cancel==b->swap_accept_cancel;
}
static bool same_raw(const TmnxOriginalPadSample*a,const TmnxOriginalPadSample*b){
 if(!a||!b||a->attachment_generation!=b->attachment_generation||a->scan_epoch!=b->scan_epoch||a->instance!=b->instance||
    a->port!=b->port||a->previous_attached!=b->previous_attached||a->attached!=b->attached||
    a->previous.buttons!=b->previous.buttons||a->current.buttons!=b->current.buttons)return false;
 for(unsigned i=0;i<TMNX_ORIGINAL_PAD_AXES;i++)if(a->previous.axis[i]!=b->previous.axis[i]||a->current.axis[i]!=b->current.axis[i])return false;
 return true;
}
static bool actual_edge(const MarvelProductMainStorySource*s,const MarvelSourceMenuButtonSample*a,const TmnxOriginalPadSample*record,bool accept){
 const MarvelSourceControllerOwner*c=&s->title->controller;TmnxOriginalPadSample raw={0};
 return a&&a->controller==c->id&&a->visit==c->visit&&c->input.live&&!c->input.failed&&
   same_sample(a,&c->input.sample)&&tmnxOriginalPadRead(c->native_seat,&raw)&&same_raw(&raw,&c->input.raw)&&
   (!record||same_raw(&raw,record))&&raw.previous_attached&&a->previous_connected&&
   (a->previous&0x7fffu)==raw.previous.buttons&&(a->current&0x7fffu)==raw.current.buttons&&
   marvel_product_eula_popup_result_edge(a,&raw,accept,c->attachment_generation);
}
static const MarvelProductMenuSelectionOwner*story_control(const MarvelProductMainStorySource*s){
 MarvelProductMainBootOwner*m=main_owner(s);MarvelProductNativeOverlayMenu*r=&overlay(s)->registered_main;
 MarvelNativeMenuControl*c=m->main.story_selection;
 if(!c||!c->visible||r->main_owner!=m||r->tree!=&m->tree||r->controls.tree!=&m->tree||
    c->ordinal>=m->tree.count||c!=m->tree.node+c->ordinal||m->menu.focus!=c->id||
    !m->menu.controls[c->ordinal].has_focus||!m->menu.art->owns_control(m->menu.art->ctx,c))return NULL;
 const MarvelProductMenuControlRuntimeRow*n=r->controls.row+c->ordinal;
 const MarvelProductMenuSelectionOwner*q=n->selection;
 return n->node==c&&q&&q->control==c&&q->tree==&m->tree&&marvel_product_menu_selection_owns(q,true)?q:NULL;
}
static bool selection(const MarvelProductMainStorySource*s,unsigned*out){
 const MarvelProductMenuSelectionOwner*q=story_control(s);MarvelProductMainBootOwner*m=main_owner(s);
 if(!out||!q||q->selected<0||q->selected>1||flow(s)->story_index!=(unsigned)q->selected)return false;
 const MarvelProductMainMenuItem*i=NULL;
 for(size_t j=0;j<m->main.count;j++)if(m->main.items[j].control==q->control->id&&m->main.items[j].source_index==(unsigned)q->selected){
  if(i)return false;i=m->main.items+j;
 }
 if(!i||!i->id||!i->enabled||i->hidden)return false;
 *out=(unsigned)q->selected;return true;
}
static bool prologue_stage(void*u,const MarvelProductMainStorySwitch*b,const MarvelStageDataObject**out){
 MarvelProductMainStorySource*s=u;
 return s&&b==s->transition&&out&&s->in_notice&&s->notice.result==32&&
    marvel_product_main_story_switch_owns_occurrence(b,MARVEL_MAIN_STORY_PROMPT_YES_STAGE)&&
    s->ops->read_actual_prologue_stage(s->ops->ctx,s,out)&&*out&&marvel_cooked_string_equals((*out)->occurrence.row.name,"Prologue");
}
static bool prologue_switch(void*u,const MarvelProductMainStorySwitch*b,const MarvelStageDataObject*d,bool intro,bool arcade){
 MarvelProductMainStorySource*s=u;
 return s&&b==s->transition&&d&&intro&&!arcade&&s->in_notice&&s->notice.result==32&&
    marvel_cooked_string_equals(d->occurrence.row.name,"Prologue")&&
    marvel_product_main_story_switch_owns_occurrence(b,MARVEL_MAIN_STORY_PROMPT_YES_SWITCH)&&
    s->ops->visit_actual_prologue(s->ops->ctx,s,d,intro,arcade);
}
bool marvel_product_main_story_source_prepare(MarvelProductMainStorySource*s,const MarvelProductMainStorySourceOps*o,MarvelProductNativeTitleInput*t,MarvelProductEulaPopupRuntime*e,MarvelProductPostbootRootBinding*p,struct MarvelProductMainStorySwitch*b,MarvelProductStageSelectionStore*store){
 if(!s||s->prepared||!o||!o->owns_actual_main_accept||!o->owns_actual_persisted_accepted_save||
    !o->read_actual_button_background||!o->show_actual_prologue||!o->owns_actual_prologue_queue||
    !o->read_actual_prologue_notice||!o->owns_actual_prologue_notice||!o->change_actual_story_fsm||
    !o->read_actual_prologue_stage||!o->visit_actual_prologue||!t||!e||!p||!b||!store)return false;
 *s=(MarvelProductMainStorySource){.ops=o,.title=t,.eula=e,.postboot=p,.transition=b,.prepared=true};
 s->switch_ops=(MarvelProductMainStorySwitchOps){.ctx=s,
    .owns_actual_continue=marvel_product_main_story_source_owns_continue,
    .read_actual_story_progression=marvel_product_main_story_source_read_progression,
    .read_actual_story_selection=marvel_product_main_story_source_read_selection,
    .show_actual_prologue_prompt=marvel_product_main_story_source_show_prologue,
    .owns_actual_prologue_result=marvel_product_main_story_source_owns_prologue,
    .restore_actual_story_state=marvel_product_main_story_source_restore_story,
    .play_actual_confirm=marvel_product_main_story_source_confirm_sound,
    .read_actual_prologue_stage=prologue_stage,.visit_actual_prologue=prologue_switch};
 return marvel_product_main_story_switch_prepare(b,p,t,store,&s->switch_ops)&&live(s);
}
static bool show_prologue(MarvelProductMainStorySource*s){
 MarvelProductMainBootOwner*m=main_owner(s);MarvelFrontendFlow*f=flow(s);uint64_t id=0,receipt=0;
 MarvelProductPrologueShow q={.context=m->context,.controller=s->title->controller.id,.visit=s->accept.visit,
    .origin={m->menu.button.origin[0],m->menu.button.origin[1]},.background_top_left={0,2},.background_bottom_right={0,-1},
    .title="",.message="mnuDoPrologue",.yes="mnuYes",.no="mnuNo",.priority=1,.type=0,.input_type=1};
 /* #1848 actual source ButtonDisplay origin/background and actual
  * distinct Popup.Show message/Yes–No list. ParisEngine #9826
  * delegates #9827 with empty title, warning=(type==1), centered=false. */
 if(s->popup||s->receipt||f->popup||overlay(s)->popup_queue_count||
    !s->ops->read_actual_button_background(s->ops->ctx,&m->menu,&q.background)||
    !s->ops->show_actual_prologue(s->ops->ctx,s,&q,&id,&receipt)||!id||!receipt||
    overlay(s)->popup_queue_count!=1||!s->ops->owns_actual_prologue_queue(s->ops->ctx,s,id,receipt))return false;
 s->popup=id;s->receipt=receipt;s->show_visit=s->accept.visit;f->popup=id;
 /* Original #1848 invokes FSM.ChangeState(8) AFTER actual Show. */
 return s->ops->change_actual_story_fsm(s->ops->ctx,s,MARVEL_MAIN_POPUP)&&
    m->menu.state==MARVEL_MAIN_POPUP&&f->main_state==MARVEL_MAIN_POPUP;
}
bool marvel_product_main_story_source_accept(MarvelProductMainStorySource*s,const MarvelSourceMenuButtonSample*a){
 if(!current(s,MARVEL_MAIN_STORY,false)||!a||a->visit<=s->last_accept||s->in_accept||s->in_notice||
    !fixed(s,a->visit,false)||flow(s)->visit!=a->visit||!actual_edge(s,a,NULL,true)||
    !story_control(s)||!s->ops->owns_actual_main_accept(s->ops->ctx,s,a)||!authorized_save(s,NULL))return false;
 s->accept=*a;s->in_accept=true;s->confirm_emitted=false;s->progress=false;s->progress_visit=0;
 /* #1849 exact actual source Accept owner performs progress getter,
  * then fresh Prologue prompt or selected Continue getter. */
 bool ok=marvel_product_main_story_switch_continue(s->transition,a);
 s->in_accept=false;if(ok)s->last_accept=a->visit;else s->failed=true;
 return ok;
}
bool marvel_product_main_story_source_owns_continue(void*u,const struct MarvelProductMainStorySwitch*b,const MarvelSourceMenuButtonSample*a){
 MarvelProductMainStorySource*s=u;
 return s&&b==s->transition&&s->in_accept&&current(s,MARVEL_MAIN_STORY,true)&&same_sample(a,&s->accept)&&
   fixed(s,a->visit,false)&&actual_edge(s,a,NULL,true)&&story_control(s)&&
   s->ops->owns_actual_main_accept(s->ops->ctx,s,a);
}
bool marvel_product_main_story_source_read_progression(void*u,const struct MarvelProductMainStorySwitch*b,bool*out){
 MarvelProductMainStorySource*s=u;
 if(!s||b!=s->transition||!out||!s->in_accept||s->progress_visit||
    !marvel_product_main_story_switch_owns_occurrence(b,MARVEL_MAIN_STORY_CONTINUE_PROGRESS)||
    !authorized_save(s,&s->progress))return false;
 /* Exactly one actual #1852 HasStoryProgression source read, before
  * any selected-row getter. */
 s->progress_visit=s->accept.visit;*out=s->progress;return true;
}
bool marvel_product_main_story_source_read_selection(void*u,const struct MarvelProductMainStorySwitch*b,unsigned*out){
 MarvelProductMainStorySource*s=u;
 return s&&b==s->transition&&s->in_accept&&s->progress_visit==s->accept.visit&&s->progress&&
   marvel_product_main_story_switch_owns_occurrence(b,MARVEL_MAIN_STORY_CONTINUE_SELECTION)&&selection(s,out);
}
bool marvel_product_main_story_source_show_prologue(void*u,const struct MarvelProductMainStorySwitch*b){
 MarvelProductMainStorySource*s=u;
 return s&&b==s->transition&&s->in_accept&&s->progress_visit==s->accept.visit&&!s->progress&&
   marvel_product_main_story_switch_owns_occurrence(b,MARVEL_MAIN_STORY_PROMPT_SHOW)&&show_prologue(s);
}
static bool notice_live(const MarvelProductMainStorySource*s,const MarvelProductPrologueNotice*n){
 if(!current(s,MARVEL_MAIN_POPUP,false)||!n||!s->popup||!s->receipt||
    n->popup!=s->popup||n->prepare_receipt!=s->receipt||flow(s)->popup!=s->popup||
    n->context!=main_owner(s)->context||n->controller!=s->title->controller.id||
    !s->title->player||n->player!=s->title->player->id||n->save!=s->title->player->save||n->join!=s->title->player->join_visit||
    !n->selected_item||n->selected>1||!n->draw_visit||n->draw_visit<s->show_visit||n->draw_visit>=n->visit||
    !n->completed_frame||n->visit<=s->last_result||n->visit<=s->show_visit||n->source.visit!=n->visit||
    !fixed(s,n->visit,true)||overlay(s)->popup_queue_count!=1||!s->ops->owns_actual_prologue_queue(s->ops->ctx,s,s->popup,s->receipt))return false;
 /* Original #9833 selected index0=32, index1=1; #9834 Cancel=8,
  * regardless of selected index. Never pass arbitrary result values. */
 if(n->result!=8&&n->result!=(n->selected?1u:32u))return false;
 const MarvelProductBootRenderer*r=&overlay(s)->render->renderer;
 return r->completed_context==n->context&&r->completed_frame==n->completed_frame&&r->completed_rendered_current&&
    r->completed_pixels==480u*270u&&actual_edge(s,&n->source,&n->raw,n->result!=8)&&
    s->ops->owns_actual_prologue_notice(s->ops->ctx,s,n);
}
bool marvel_product_main_story_source_popup_callback(MarvelProductMainStorySource*s){
 MarvelProductPrologueNotice n={0};
 if(!live(s)||s->in_accept||s->in_notice||!s->ops->read_actual_prologue_notice(s->ops->ctx,s,&n)||
    !notice_live(s,&n)||!authorized_save(s,NULL))return false;
 s->notice=n;s->in_notice=true;
 bool ok=marvel_product_main_story_switch_prologue_result(s->transition,n.visit,n.popup,n.result);
 s->in_notice=false;if(ok)s->last_result=n.visit;else s->failed=true;
 return ok;
}
bool marvel_product_main_story_source_owns_prologue(void*u,const struct MarvelProductMainStorySwitch*b,uint64_t popup,uint64_t visit,unsigned result){
 MarvelProductMainStorySource*s=u;
 return s&&b==s->transition&&s->in_notice&&s->notice.popup==popup&&s->notice.visit==visit&&s->notice.result==result&&notice_live(s,&s->notice);
}
bool marvel_product_main_story_source_restore_story(void*u,const struct MarvelProductMainStorySwitch*b){
 MarvelProductMainStorySource*s=u;
 return s&&b==s->transition&&s->in_notice&&s->notice.result==8&&marvel_product_main_story_switch_owns_occurrence(b,MARVEL_MAIN_STORY_PROMPT_CANCEL_STATE)&&notice_live(s,&s->notice)&&
  s->ops->change_actual_story_fsm(s->ops->ctx,s,MARVEL_MAIN_STORY)&&main_owner(s)->menu.state==MARVEL_MAIN_STORY&&flow(s)->main_state==MARVEL_MAIN_STORY;
}
bool marvel_product_main_story_source_owns_confirm(const MarvelProductMainStorySource*s,const MarvelFrontendFlow*f){
 return live(s)&&s->in_accept&&!s->in_notice&&!s->confirm_emitted&&f==flow(s)&&
  fixed(s,s->accept.visit,false)&&f->visit==s->accept.visit&&f->main_state==MARVEL_MAIN_STORY&&
  f->request_live&&f->requested.target==MARVEL_NY_NATIVE_MISSION_SELECT&&f->requested.source_context==main_owner(s)->context&&
  f->requested.source_visit==s->accept.visit&&f->requested_ticket;
}
bool marvel_product_main_story_source_confirm_sound(void*u,const struct MarvelProductMainStorySwitch*b){
 MarvelProductMainStorySource*s=u;
 if(!s||b!=s->transition||!marvel_product_main_story_switch_owns_occurrence(b,MARVEL_MAIN_STORY_CONTINUE_CONFIRM)||!marvel_product_main_story_source_owns_confirm(s,flow(s)))return false;
 if(!marvel_frontend_flow_emit_story_confirm(flow(s),s))return false;
 s->confirm_emitted=true;return true;
}
bool marvel_product_main_story_source_finish_dequeue(MarvelProductMainStorySource*s){
 if(!live(s)||s->in_accept||s->in_notice||!s->last_result||s->last_result!=s->notice.visit||
    !fixed(s,s->last_result,true)||!s->popup||!s->receipt||flow(s)->popup!=s->popup||overlay(s)->popup_queue_count)return false;
 flow(s)->popup=0;s->popup=s->receipt=s->show_visit=0;s->notice=(MarvelProductPrologueNotice){0};return true;
}
