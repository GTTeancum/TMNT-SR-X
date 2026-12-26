#include "marvel_product_main_section_fade_source.h"
#include <math.h>
static MarvelProductMainStorySource*story(const MarvelProductMainSectionFadeSource*f){return f->state3->story;}
static MarvelProductMainBootOwner*main_owner(const MarvelProductMainSectionFadeSource*f){return story(f)->title->main->main;}
static bool live(const MarvelProductMainSectionFadeSource*f){
 return f&&f->prepared&&!f->failed&&f->ops&&f->state3&&f->state3->prepared&&!f->state3->failed&&
    f->state3->story&&f->state3->story->prepared&&!f->state3->story->failed&&
    f->state3->story->title&&f->state3->story->title->main&&main_owner(f)&&main_owner(f)->entered&&!main_owner(f)->failed;
}
static bool fail(MarvelProductMainSectionFadeSource*f){if(f)f->failed=true;return false;}
static bool scope(const MarvelProductMainSectionFadeSource*f,MarvelMainFadeOccurrence p,uint64_t v,float dt){
 if(!live(f)||!v||!isfinite(dt)||dt<0||(p!=MARVEL_MAIN_FADE_TICK&&dt!=0))return false;
 MarvelProductMainStorySource*s=story(f);
 return marvel_product_main_section_source_read_authorize(s->title,s->postboot,s->eula,&f->ops->authority,
    p==MARVEL_MAIN_FADE_GOTO?MARVEL_MAIN_SECTION_ALREADY_ACCEPTED_GOTO:MARVEL_MAIN_SECTION_FADE_TICK,v)&&
    f->ops->owns_actual_occurrence(f->ops->authority.ctx,f,p,v,dt);
}
bool marvel_product_main_section_fade_prepare(MarvelProductMainSectionFadeSource*f,const MarvelProductMainSectionFadeOps*o,MarvelProductMainState3Source*s){
 if(!f||f->prepared||!o||!o->authority.owns_actual_source_occurrence||!o->authority.owns_actual_persisted_accepted_save||
    !o->owns_actual_occurrence||!o->write_actual_next_section||!o->read_actual_next_section||!o->change_actual_state||
    !o->request_actual_fade_out||!o->request_actual_fade_in||!o->read_actual_fade_state||!s)return false;
 *f=(MarvelProductMainSectionFadeSource){.ops=o,.state3=s,.prepared=true};return live(f);
}
bool marvel_product_main_section_fade_goto(MarvelProductMainSectionFadeSource*f,uint64_t v){
 if(!f||f->in_goto||f->active||f->changing||v<=f->last_goto||!scope(f,MARVEL_MAIN_FADE_GOTO,v,0))return false;
 /* Source #1865 exact accepted ordinary WaitSave route; not ConfirmEULA
  * result32 and never a setter of AcceptedEULA. */
 f->in_goto=true;f->visit=v;f->entered=false;f->changing=true;
 bool ok=marvel_product_main_notification_source_update(f->state3->notifications,MARVEL_MAIN_SECTION_ALREADY_ACCEPTED_GOTO,v)&&
   f->ops->write_actual_next_section(f->ops->authority.ctx,f,3)&&
   f->ops->change_actual_state(f->ops->authority.ctx,f,0)&&f->entered&&f->active&&
   main_owner(f)->menu.state==MARVEL_MAIN_FADE_TO_SECTION&&main_owner(f)->flow->main_state==MARVEL_MAIN_FADE_TO_SECTION;
 f->changing=false;f->in_goto=false;f->visit=0;if(ok)f->last_goto=v;return ok||fail(f);
}
bool marvel_product_main_section_fade_enter(MarvelProductMainSectionFadeSource*f,uint64_t v,float dt){
 if(!f||!f->in_goto||!f->changing||f->entered||f->active||f->visit!=v||!scope(f,MARVEL_MAIN_FADE_ENTER,v,dt))return false;
 /* Actual source #1868 Enter: FadeOut then same MainMenu._localTimer=0.
  * Existing title_timer is this SAME original field, not second timer. */
 const uint8_t black[4]={0,0,0,255};
 if(!f->ops->request_actual_fade_out(f->ops->authority.ctx,f,.5f,black,false))return fail(f);
 main_owner(f)->main.title_timer=0;f->entered=f->active=true;return true;
}
static bool read_next(MarvelProductMainSectionFadeSource*f,unsigned*out){
 return f->ops->read_actual_next_section(f->ops->authority.ctx,f,out)&&*out==3;
}
static bool tick_source(MarvelProductMainSectionFadeSource*f,uint64_t v,float dt){
 MarvelProductMainBootOwner*m=main_owner(f);MarvelNativeMenuControl*t=m->main.title,*p=m->main.press,*g=m->main.main_group;
 if(!t||!p||!g||!m->main.main_selection||m->main.main_selection->parent!=g->id)return false;
 unsigned next=0;
 if(t->visible){
  if(!read_next(f,&next))return false;MarvelOriginalMainSectionFlash flash={0};
  if(!marvel_original_main_section_flash(m->main.title_timer,dt,true,next,&flash)||!flash.write)return false;
  m->main.title_timer=flash.timer;
  if(!marvel_product_menu_context_set_visible(&m->menu,p,flash.visible))return false;
 }
 unsigned state=99;
 /* Original #1868 first actual ContextManager.get_Fadestate. */
 if(!f->ops->read_actual_fade_state(f->ops->authority.ctx,f,&state)||state>3)return false;
 if(state==1){
   if(!read_next(f,&next)||!marvel_product_menu_context_set_visible(&m->menu,t,next==1)||
      !read_next(f,&next)||!marvel_product_menu_context_set_visible(&m->menu,g,next==3))return false;
   /* Opaque branch returns after real FadeIn. No second getter. */
   return f->ops->request_actual_fade_in(f->ops->authority.ctx,f,.5f);
 }
 /* Original second actual getter only on nonopaque branch; do not cache
    first value, substitute fadeRequested flag, or infer transparent. */
 state=99;if(!f->ops->read_actual_fade_state(f->ops->authority.ctx,f,&state)||state>3)return false;
 if(state!=0)return true;
 if(!read_next(f,&next))return false;
 f->changing=true;
 bool ok=f->ops->change_actual_state(f->ops->authority.ctx,f,next)&&
   m->menu.state==MARVEL_MAIN_MENU&&m->flow->main_state==MARVEL_MAIN_MENU&&f->state3->active;
 f->changing=false;if(ok)f->active=false;return ok;
}
bool marvel_product_main_section_fade_tick(MarvelProductMainSectionFadeSource*f,uint64_t v,float dt){
 if(!f||!f->active||!f->entered||f->in_goto||f->changing||f->ticking||v<=f->last_tick||v<=f->last_goto||
    !scope(f,MARVEL_MAIN_FADE_TICK,v,dt)||dt!=story(f)->title->main->router->outer->fixed_dt)return false;
 f->visit=v;f->ticking=true;bool ok=tick_source(f,v,dt);f->ticking=false;f->visit=0;if(ok)f->last_tick=v;return ok||fail(f);
}
