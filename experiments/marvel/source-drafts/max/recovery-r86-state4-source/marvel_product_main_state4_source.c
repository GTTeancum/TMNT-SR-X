#include "marvel_product_main_state4_source.h"
#include <math.h>
#include <string.h>
static MarvelProductMainBootOwner* owner(const MarvelProductMainState4Source*s){return s->story->title->main->main;}
static bool live4(const MarvelProductMainState4Source*s){return s&&s->prepared&&!s->failed&&s->ops&&s->story&&s->story->prepared&&!s->story->failed&&s->story->title&&s->story->title->main&&s->story->title->main->main&&s->story->title->main->overlays&&s->story->postboot&&s->story->postboot->bound&&!s->story->postboot->main_only&&s->panel&&s->panel->prepared&&!s->panel->failed&&s->panel->story==s->story&&s->selection&&s->selection->prepared&&s->selection->story==s->story&&owner(s)->entered&&!owner(s)->failed;}
static bool scope4(const MarvelProductMainState4Source*s,MarvelMainState4Event e,uint64_t v,float dt){
 if(!live4(s)||!v||!isfinite(dt)||dt<0||e<MARVEL_MAIN_STATE4_ENTER||e>MARVEL_MAIN_STATE4_EXIT||(e!=MARVEL_MAIN_STATE4_TICK&&dt!=0.f))return false;
 MarvelProductMainStorySource*t=s->story;MarvelProductMainBootOwner*m=owner(s);MarvelProductNativeOverlayBoot*b=t->title->main->overlays;const MarvelProductNativeOuterFrame*f=t->title->main->router->outer;
 if(!f||m->menu.state!=MARVEL_MAIN_STORY||m->flow->main_state!=MARVEL_MAIN_STORY||(e==MARVEL_MAIN_STATE4_TICK&&dt!=f->fixed_dt)||!marvel_product_main_story_source_owns_accepted_save(t)||!s->ops->owns_actual_event(s->ops->ctx,s,e,v,dt))return false;
 if(e==MARVEL_MAIN_STATE4_ENTER&&t->restoring_story)return marvel_product_main_story_source_owns_cancel_enter(t,v);
 if(e==MARVEL_MAIN_STATE4_EXIT&&t->in_accept&&t->popup)return !t->in_notice&&!t->restoring_story&&b->popup_queue_count==1&&t->receipt&&t->show_visit==v&&m->flow->popup==t->popup&&t->ops->owns_actual_prologue_queue(t->ops->ctx,t,t->popup,t->receipt)&&marvel_product_main_story_switch_owns_occurrence(t->transition,MARVEL_MAIN_STORY_PROMPT_SHOW);
 if(!marvel_product_main_story_source_owns_section_fixed(t,v,MARVEL_MAIN_STORY))return false;
 if(e==MARVEL_MAIN_STATE4_ENTER)return !b->popup_queue_count&&!t->popup&&s->panel->active&&s->panel->changing&&s->panel->entered&&s->panel->exited&&s->panel->change_visit==v&&s->panel->next==MARVEL_MAIN_STORY;
 if(e==MARVEL_MAIN_STATE4_TICK)return !b->popup_queue_count&&!t->popup;
 return !b->popup_queue_count&&!t->popup&&s->panel->active&&s->panel->changing&&s->panel->change_visit==v&&s->panel->next==MARVEL_MAIN_MENU;
}
bool marvel_product_main_state4_source_owns_event(const MarvelProductMainState4Source*s,MarvelMainState4Event e){return s&&s->in_event&&s->phase==e&&scope4(s,e,s->visit,s->event_dt);}
static bool begin4(MarvelProductMainState4Source*s,MarvelMainState4Event e,uint64_t v,float dt){if(!s||s->in_event||!scope4(s,e,v,dt))return false;s->in_event=true;s->phase=e;s->visit=v;s->event_dt=dt;return true;}
static bool end4(MarvelProductMainState4Source*s,bool ok){s->in_event=s->getter_live=false;s->phase=0;s->visit=0;s->event_dt=0;if(!ok)s->failed=true;return ok;}
static MarvelProductMenuSelectionOwner* view4(const MarvelProductMainState4Source*s,MarvelNativeMenuControl*c){
 MarvelProductMainBootOwner*m=owner(s);MarvelProductNativeOverlayMenu*r=&s->story->title->main->overlays->registered_main;
 if(!c||c!=m->main.story_selection||!c->live||c->ordinal>=m->tree.count||c->ordinal>=r->controls.capacity||c!=m->tree.node+c->ordinal||r->tree!=&m->tree||r->main_owner!=m||r->controls.tree!=&m->tree||!m->menu.art->owns_control(m->menu.art->ctx,c))return NULL;
 MarvelProductMenuControlRuntimeRow*q=r->controls.row+c->ordinal;MarvelProductMenuSelectionOwner*a=q->selection;
 return q->node==c&&a&&a->control==c&&a->tree==&m->tree&&marvel_product_menu_selection_owns(a,true)?a:NULL;
}
static bool buttons4(MarvelProductMainState4Source*s,unsigned mask){MarvelProductMenuContext*m=&owner(s)->menu;if(!m->initialized||m->failed||(mask&&mask!=33))return false;m->button.active=mask;m->button.layout_dirty=true;return true;}
bool marvel_product_main_state4_source_owns_player_getter(const MarvelProductMainState4Source*s){return s&&s->getter_live&&s->in_event&&s->phase==MARVEL_MAIN_STATE4_ENTER&&scope4(s,s->phase,s->visit,s->event_dt);}
static bool progress4(MarvelProductMainState4Source*s,bool*out){
 if(!out||!s->in_event||s->phase!=MARVEL_MAIN_STATE4_ENTER||s->getter_live)return false;
 MarvelProductMainBootOwner*m=owner(s);MarvelProductNativeTitleInput*t=s->story->title;MarvelStage01ProductGlobalData*d=m->globals->data;
 s->getter_live=true;bool ok=marvel_product_global_services_player_singleton(m->globals);s->getter_live=false;if(!ok)return false;
 const MarvelSourcePlayer*host=NULL;for(size_t i=0;i<d->players.count;i++){const MarvelSourcePlayer*p=d->players.rows+i;if(!p->live)return false;if(p->local){host=p;break;}}
 /* #1852 source host absent originally returns false; this narrow actual
    accepted/persisted owner refuses unsupported absent host, not fake false. */
 if(!host||host!=t->player||!marvel_product_native_title_input_owns_player(t,&d->players,host)||!t->starter->core->saves->lock||SDL_LockMutex(t->starter->core->saves->lock))return false;
 MarvelSourceSaveOwner*o=&d->save;MarvelCookedBytes last={0};
 ok=o->save.id==host->save&&o->save.owner==host->id&&o->save.used&&o->save.loaded&&o->save.accepted_eula&&!o->save.request_save&&!o->save.request_load&&!o->save.request_merge&&!o->save.request_delete&&marvel_product_player_saves_find(t->starter->saves,host->save)==o&&marvel_source_save_read_story(o,host->save,out,&last);
 if(SDL_UnlockMutex(t->starter->core->saves->lock))ok=false;
 return ok&&marvel_product_main_story_source_owns_accepted_save(s->story);
}
bool marvel_product_main_state4_source_prepare(MarvelProductMainState4Source*s,const MarvelProductMainState4SourceOps*o,MarvelProductMainStorySource*t,MarvelProductMainStoryPanel*p,MarvelProductMainSelectionLogic*l){if(!s||s->prepared||!o||!o->owns_actual_event||!o->read_actual_previous_state||!o->set_actual_story_focus||!o->update_actual_right_description||!t||!p||!l)return false;*s=(MarvelProductMainState4Source){.ops=o,.story=t,.panel=p,.selection=l,.prepared=true};if(!live4(s)){s->failed=true;return false;}return true;}
bool marvel_product_main_state4_source_enter(MarvelProductMainState4Source*s,uint64_t v,float dt){
 if(!s||s->active||v<=s->last_enter||!begin4(s,MARVEL_MAIN_STATE4_ENTER,v,dt))return false;
 MarvelProductMainBootOwner*m=owner(s);MarvelNativeMenuControl*c=m->main.story_selection;MarvelProductMainMenuItem*i=NULL;bool progress=false;unsigned prior=UINT32_MAX;
 if(!view4(s,c)||m->main.story_count!=2||!buttons4(s,33))return end4(s,false);
 for(size_t j=0;j<m->main.count;j++){MarvelProductMainMenuItem*q=m->main.items+j;if(q->control==c->id&&!q->source_index){if(i)return end4(s,false);i=q;}}
 if(!i||!i->id||i->type!=MARVEL_MAIN_TEXT_ITEM||!i->loc||strcmp(i->loc,"mnuContinue")||!progress4(s,&progress))return end4(s,false);
 /* #1871 item0.set_Disabled(!progress), original pure backing setter. */
 i->enabled=progress;
 if(!s->ops->read_actual_previous_state(s->ops->ctx,s,&prior)||(prior!=MARVEL_MAIN_SLIDE&&prior!=MARVEL_MAIN_POPUP)||(prior==MARVEL_MAIN_POPUP)!=s->story->restoring_story)return end4(s,false);
 if(prior!=MARVEL_MAIN_POPUP&&!marvel_product_main_selection_logic_reset(s->selection,c,v,s->story->title->main->router->outer->fixed_dt,prior))return end4(s,false);
 bool ok=s->ops->set_actual_story_focus(s->ops->ctx,s,c)&&m->menu.focus==c->id&&s->ops->update_actual_right_description(s->ops->ctx,s,c,v);
 if(ok){s->active=true;s->last_enter=v;}return end4(s,ok);
}
bool marvel_product_main_state4_source_tick(MarvelProductMainState4Source*s,uint64_t v,float dt){if(!s||!s->active||v<=s->last_tick||!begin4(s,MARVEL_MAIN_STATE4_TICK,v,dt))return false;MarvelNativeMenuControl*c=owner(s)->main.story_selection;MarvelProductMenuSelectionOwner*a=view4(s,c);bool ok=a&&(!a->changed||s->ops->update_actual_right_description(s->ops->ctx,s,c,v));if(ok)s->last_tick=v;return end4(s,ok);}
bool marvel_product_main_state4_source_exit(MarvelProductMainState4Source*s,uint64_t v,float dt){if(!s||!s->active||v<=s->last_exit||!begin4(s,MARVEL_MAIN_STATE4_EXIT,v,dt))return false;bool ok=buttons4(s,0);if(ok){s->active=false;s->last_exit=v;}return end4(s,ok);}
