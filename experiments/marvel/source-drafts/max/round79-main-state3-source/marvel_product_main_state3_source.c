#include "marvel_product_main_state3_source.h"
#include "marvel_product_main_focus_native.h"
#include <math.h>
static MarvelProductNativeMainServices*native(const MarvelProductMainState3Source*s){return s->story->title->main;}
static MarvelProductMainBootOwner*main_owner(const MarvelProductMainState3Source*s){return native(s)->main;}
static bool live(const MarvelProductMainState3Source*s){
 return s&&s->prepared&&!s->failed&&s->ops&&s->story&&s->story->prepared&&!s->story->failed&&
   s->story->title&&s->story->title->prepared&&!s->story->title->failed&&s->story->title->main&&
   s->selection&&s->selection->prepared&&s->selection->story==s->story&&
   s->notifications&&s->notifications->prepared&&!s->notifications->failed&&
   s->notifications->title==s->story->title&&s->notifications->binding==s->story->postboot&&
   s->notifications->eula==s->story->eula&&native(s)->prepared&&!native(s)->failed&&
   native(s)->overlays&&native(s)->overlays->prepared&&!native(s)->overlays->failed&&
   native(s)->router&&native(s)->router->outer&&native(s)->audio&&main_owner(s)&&main_owner(s)->entered&&!main_owner(s)->failed;
}
static bool scope(const MarvelProductMainState3Source*s,MarvelMainSectionSourceReadPhase phase,uint64_t v,float event_dt){
 if(!live(s)||!v||!isfinite(event_dt)||event_dt<0||
    ((phase==MARVEL_MAIN_SECTION_STATE3_ENTER||phase==MARVEL_MAIN_SECTION_STATE3_EXIT)&&event_dt!=0))return false;
 const MarvelProductNativeOuterFrame*f=native(s)->router->outer;
 return (phase!=MARVEL_MAIN_SECTION_STATE3_TICK||event_dt==f->fixed_dt)&&
   marvel_product_main_section_source_read_authorize(s->story->title,s->story->postboot,s->story->eula,&s->ops->authority,phase,v)&&
   s->ops->owns_actual_event(s->ops->authority.ctx,s,phase,v,event_dt);
}
static bool fail(MarvelProductMainState3Source*s){if(s)s->failed=true;return false;}
static bool begin(MarvelProductMainState3Source*s,MarvelMainSectionSourceReadPhase p,uint64_t v,float dt){
 if(!s||s->in_event||!scope(s,p,v,dt))return false;
 s->in_event=true;s->phase=p;s->visit=v;s->event_dt=dt;return true;
}
static bool end(MarvelProductMainState3Source*s,bool ok){s->in_event=false;s->phase=0;s->visit=0;s->event_dt=0;return ok||fail(s);}
bool marvel_product_main_state3_source_prepare(MarvelProductMainState3Source*s,const MarvelProductMainState3SourceOps*o,MarvelProductMainStorySource*p,MarvelProductMainSelectionLogic*l,MarvelProductMainNotificationSource*n){
 if(!s||s->prepared||!o||!o->owns_actual_event||!o->owns_actual_visible_multidash_route||
    !o->read_actual_previous_state||!o->read_actual_next_state||!o->update_actual_main_description||
    !o->authority.owns_actual_source_occurrence||!o->authority.owns_actual_persisted_accepted_save||!p||!l||!n)return false;
 *s=(MarvelProductMainState3Source){.ops=o,.story=p,.selection=l,.notifications=n,.prepared=true};return live(s);
}
static MarvelProductMenuSelectionOwner*view(MarvelProductMainState3Source*s,MarvelNativeMenuControl*c,MarvelProductMenuControlRuntimeRow**row,MarvelProductMenuControlState**field){
 MarvelProductMainBootOwner*m=main_owner(s);MarvelProductNativeOverlayMenu*r=&native(s)->overlays->registered_main;
 if(!c||!c->live||c->ordinal>=m->tree.count||c->ordinal>=r->controls.capacity||c!=m->tree.node+c->ordinal||
    r->main_owner!=m||r->tree!=&m->tree||r->controls.tree!=&m->tree||m->menu.tree!=&m->tree||
    !m->menu.art||!m->menu.art->owns_control(m->menu.art->ctx,c))return NULL;
 *row=r->controls.row+c->ordinal;*field=m->menu.controls+c->ordinal;
 MarvelProductMenuSelectionOwner*q=(*row)->selection;
 return q&&q->tree==&m->tree&&q->control==c&&(*row)->node==c&&(*field)->control==c&&
    (*row)->has_focus==(*field)->has_focus&&(*field)->initialized&&
    marvel_product_menu_selection_owns(q,true)&&q->source_cursor_color_valid?q:NULL;
}
static bool set_focus(MarvelProductMainState3Source*s,bool main_focus){
 MarvelProductMainBootOwner*m=main_owner(s);MarvelProductMenuContext*g=&m->menu;
 if(!m->main.main_selection||!m->main.story_selection)return false;
 MarvelNativeMenuControl*next=main_focus?m->main.main_selection:NULL;
 uint64_t id=next?next->id:0;
 if(g->focus==id){
   if(!id)return true;
   MarvelProductMenuControlRuntimeRow*q=NULL;MarvelProductMenuControlState*f=NULL;
   return view(s,next,&q,&f)&&q->has_focus&&f->has_focus; /* source same object no reset */
 }
 MarvelNativeMenuControl*old=NULL;
 if(g->focus){
   old=g->focus==m->main.main_selection->id?m->main.main_selection:
       g->focus==m->main.story_selection->id?m->main.story_selection:NULL;
   MarvelProductMenuControlRuntimeRow*q=NULL;MarvelProductMenuControlState*f=NULL;
   MarvelProductMenuSelectionOwner*v=view(s,old,&q,&f);
   if(!v||!q->has_focus||!f->has_focus||v->focus_refresh_visits==UINT32_MAX)return false;
   /* #14006 old virtual set_IsMenuFocus(false) -> #15337 refresh. */
   q->has_focus=f->has_focus=false;v->previous_selection=v->selected;
   if(!marvel_product_main_selection_refresh_actual(m,v,old))return false;
   ++v->focus_refresh_visits;
 }
 g->focus=id; /* actual Focus backing write BETWEEN old and new virtual */
 if(next){
   MarvelProductMenuControlRuntimeRow*q=NULL;MarvelProductMenuControlState*f=NULL;
   MarvelProductMenuSelectionOwner*v=view(s,next,&q,&f);
   if(!v||q->has_focus||f->has_focus||v->focus_refresh_visits==UINT32_MAX)return false;
   q->has_focus=f->has_focus=true;v->previous_selection=v->selected;
   if(!marvel_product_main_selection_refresh_actual(m,v,next))return false;
   ++v->focus_refresh_visits;
 }
 g->just_switched_focus=true;
 return marvel_source_input_registry_menu_set_reset(&m->globals->data->input);
}
bool marvel_product_main_state3_source_owns_music(const MarvelProductMainState3Source*s,const MarvelFrontendFlow*f){
 return live(s)&&s->in_event&&s->music_live&&f==main_owner(s)->flow&&f->visit==s->visit&&
   (s->phase==MARVEL_MAIN_SECTION_STATE3_ENTER||s->phase==MARVEL_MAIN_SECTION_STATE3_TICK)&&
   scope(s,(MarvelMainSectionSourceReadPhase)s->phase,s->visit,s->event_dt);
}
static bool music(MarvelProductMainState3Source*s){
 bool same=false;
 /* Original logical CurrentMusicName, not native IsPlaying or a new
  * unconditional title music invocation. */
 if(!marvel_original_product_audio_app_root_menu_music_matches(native(s)->audio,"MainMenuMusic",&same))return false;
 if(same)return true;
#ifdef TMNX_MARVEL_PRODUCT_MAIN_STATE3_SOURCE
 if(s->music_live)return false;s->music_live=true;
 bool ok=marvel_frontend_flow_emit_main_state3_music(main_owner(s)->flow,s);s->music_live=false;return ok;
#else
 return false;
#endif
}
static bool visible_dash(MarvelProductMainState3Source*s,bool value){
 MarvelProductMultiDashOwner*d=native(s)->overlays->dash;
 if(!d||!marvel_product_multidash_owns(d)||
    (value&&!s->ops->owns_actual_visible_multidash_route(s->ops->authority.ctx,s)))return false;
 /* Original MultiplayerDash.Visible #1963 literal _visible store. */
 d->visible=value;return true;
}
static bool active_buttons(MarvelProductMainState3Source*s,unsigned n){
 if(n&&n!=33)return false;
 MarvelProductMenuContext*m=&main_owner(s)->menu;
 if(!m->initialized||m->failed)return false;
 m->button.active=n;m->button.layout_dirty=true;return true;
}
bool marvel_product_main_state3_source_enter(MarvelProductMainState3Source*s,uint64_t v,float event_dt){
 if(!s||s->active||v<=s->last_enter||!begin(s,MARVEL_MAIN_SECTION_STATE3_ENTER,v,event_dt))return false;
 MarvelProductMainBootOwner*m=main_owner(s);MarvelNativeMenuControl*c=m->main.main_selection;
 MarvelProductMenuControlRuntimeRow*q=NULL;MarvelProductMenuControlState*f=NULL;
 MarvelProductMenuSelectionOwner*a=view(s,c,&q,&f);
 unsigned prior=UINT32_MAX;
 bool ok=a&&m->main.main_group&&c->parent==m->main.main_group->id&&
   visible_dash(s,true)&&music(s)&&marvel_product_menu_context_set_visible(&m->menu,c,true)&&
   set_focus(s,true)&&marvel_product_menu_context_set_visible(&m->menu,m->main.main_group,true);
 if(ok){
   /* Original #1870 GameColors.MainMenuSelection is Color.White;
      original #15353 CursorColor setter forwards actual AnimColor. */
   a->source_cursor_color=0xffffffffu;
   ok=s->ops->read_actual_previous_state(s->ops->authority.ctx,s,&prior)&&prior<=9&&
      (prior!=0||marvel_product_main_selection_logic_reset(s->selection,c,v,native(s)->router->outer->fixed_dt,prior));
 }
 if(ok)ok=s->ops->update_actual_main_description(s->ops->authority.ctx,s,c,v)&&
   marvel_product_main_notification_source_update(s->notifications,MARVEL_MAIN_SECTION_STATE3_ENTER,v)&&active_buttons(s,33);
 if(ok){s->active=true;s->last_enter=v;}return end(s,ok);
}
bool marvel_product_main_state3_source_tick(MarvelProductMainState3Source*s,uint64_t v,float dt){
 if(!s||!s->active||v<=s->last_tick||!begin(s,MARVEL_MAIN_SECTION_STATE3_TICK,v,dt))return false;
 MarvelNativeMenuControl*c=main_owner(s)->main.main_selection;
 MarvelProductMenuControlRuntimeRow*q=NULL;MarvelProductMenuControlState*f=NULL;
 MarvelProductMenuSelectionOwner*a=view(s,c,&q,&f);
 bool ok=a&&music(s)&&(!a->changed||s->ops->update_actual_main_description(s->ops->authority.ctx,s,c,v));
 if(ok)s->last_tick=v;return end(s,ok);
}
bool marvel_product_main_state3_source_exit(MarvelProductMainState3Source*s,uint64_t v,float event_dt){
 if(!s||!s->active||v<=s->last_exit||!begin(s,MARVEL_MAIN_SECTION_STATE3_EXIT,v,event_dt))return false;
 unsigned next=UINT32_MAX;
 bool ok=active_buttons(s,0)&&s->ops->read_actual_next_state(s->ops->authority.ctx,s,&next)&&next<=9;
 /* Original #9758 stores NextState before old Exit and updates
  * Previous/Current only after it returns. #1870 exits visibility/focus
  * only for next=0 (FadeToSection). */
 if(ok&&!next)ok=visible_dash(s,false)&&set_focus(s,false);
 if(ok){s->active=false;s->last_exit=v;}return end(s,ok);
}
