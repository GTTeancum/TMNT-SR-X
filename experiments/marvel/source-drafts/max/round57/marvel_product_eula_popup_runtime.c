#include "marvel_product_eula_popup_runtime.h"
#include <string.h>
static bool live(const MarvelProductEulaPopupRuntime*r){
 return r&&r->prepared&&!r->failed&&r->source&&r->request.prepared&&!r->request.failed&&
 r->native.prepared&&!r->native.failed&&r->native.request==&r->request&&r->buttons.prepared&&r->buttons.popup==&r->native&&r->request.title&&r->request.title->eula_popup==&r->request;
}
static bool popup_layout(void*u,MarvelProductEulaPopupOwner*q,uint64_t*out){
 MarvelProductEulaPopupRuntime*r=u;return live(r)&&q==&r->request&&marvel_product_eula_popup_native_layout(&r->native,q,out);
}
static bool popup_owns(void*u,const MarvelProductEulaPopupOwner*q,uint64_t receipt){
 MarvelProductEulaPopupRuntime*r=u;return live(r)&&q==&r->request&&marvel_product_eula_popup_native_owns(&r->native,q,receipt);
}
static bool tick_owns(void*u,const MarvelProductEulaPopupNative*p,uint64_t v,float dt){
 MarvelProductEulaPopupRuntime*r=u;return live(r)&&p==&r->native&&r->source->owns_actual_popup_tick(r->source->ctx,p,v,dt);
}
static bool draw_owns(void*u,const MarvelProductEulaPopupNative*p,uint64_t context){
 MarvelProductEulaPopupRuntime*r=u;return live(r)&&p==&r->native&&r->source->owns_actual_popup_draw(r->source->ctx,p,context);
}
static bool flash(void*u,uint64_t c,int32_t b,float*t,bool*d,bool*f){
 MarvelProductEulaPopupRuntime*r=u;return live(r)&&r->source->read_actual_button_flash(r->source->ctx,c,b,t,d,f);
}
static bool keep(void*u,bool*k,float*w,float*h){
 MarvelProductEulaPopupRuntime*r=u;return live(r)&&r->source->read_actual_button_keep(r->source->ctx,k,w,h);
}
static bool button_layout(void*u,MarvelProductMenuContext*m){MarvelProductEulaPopupRuntime*r=u;return live(r)&&marvel_product_popup_button_layout(&r->buttons,m);}
static bool button_tick(void*u,MarvelProductMenuContext*m,float dt){MarvelProductEulaPopupRuntime*r=u;return live(r)&&marvel_product_popup_button_tick(&r->buttons,m,dt);}
static bool button_draw(void*u,MarvelProductMenuContext*m){MarvelProductEulaPopupRuntime*r=u;return live(r)&&marvel_product_popup_button_draw(&r->buttons,m);}
static bool sound(void*u,const MarvelProductEulaPopupNative*p,const char*k){
 MarvelProductEulaPopupRuntime*r=u;return live(r)&&p==&r->native&&r->source->actual_popup_sound(r->source->ctx,p,k);
}
static bool owns_nonaccept(void*u,const MarvelProductEulaPopupOwner*q,uint64_t v,unsigned result){
 MarvelProductEulaPopupRuntime*r=u;
 return live(r)&&q==&r->request&&marvel_product_eula_popup_native_owns_nonaccept(&r->native,q,v,result);
}
static MarvelProductMainBootOwner *actual_main(MarvelProductEulaPopupRuntime*r,const MarvelProductEulaPopupOwner*q,uint64_t v,unsigned result){
 if(!owns_nonaccept(r,q,v,result)||!q->title||!q->title->main)return NULL;
 MarvelProductMainBootOwner*m=q->title->main->main;MarvelFrontendFlow*f=m?m->flow:NULL;
 if(!m||!f||!m->entered||m->failed||m->context!=q->main_context||m->menu.controller!=q->controller||
    m->menu.state!=MARVEL_MAIN_WAIT_SAVE||f->main_state!=MARVEL_MAIN_WAIT_SAVE||!f->eula_prompt||f->popup!=q->id||f->controller!=q->controller||f->save!=q->save||
    !marvel_product_main_boot_source_current(m,q->main_context,&m->tree)||
    !marvel_product_native_title_input_owns_player(q->title,f->players,q->title->player))return NULL;
 return m;
}
static bool refuse(void*u,const MarvelProductEulaPopupOwner*q,uint64_t v){
 MarvelProductEulaPopupRuntime*r=u;MarvelProductMainBootOwner*m=actual_main(r,q,v,1);
 if(!m||v<=r->last_refuse||!r->source->actual_context_exit||!r->source->owns_actual_context_exit)return false;
 /* Game.exe #1855 only ContextManager.Exit(1f,Black) on result1.
  * ParisEngine #20081 source RequestFadeOut(1,Black,false), exiting=true.
  * No consent, settings or Save mutation; no immediate platform exit. */
 const uint8_t black[4]={0,0,0,255};
 if(!r->source->actual_context_exit(r->source->ctx,m->context,v,1.f,black,false)||
    !r->source->owns_actual_context_exit(r->source->ctx,m->context,v,1.f,black,false))return false;
 r->last_refuse=v;return true;
}
bool marvel_product_eula_popup_runtime_claim_title_music(MarvelProductEulaPopupRuntime*r,const char*k,uint64_t*out){
 if(!live(r)||!k||strcmp(k,"PressAnyButtonMusic")||!out||*out||!r->title_music_pending||r->title_music_claimed||
    !r->title_music_serial||!r->title_music_visit||
    !owns_nonaccept(r,&r->request,r->title_music_visit,8))return false;
 const MarvelProductMainBootOwner*m=r->request.title->main->main;
 if(!m||m->menu.state!=MARVEL_MAIN_TITLE||m->flow->main_state!=MARVEL_MAIN_TITLE||
    !m->main.delay_tick||m->main.title_timer!=0)return false;
 r->title_music_claimed=true;*out=r->title_music_serial;return true;
}
static bool return_title_music(MarvelProductEulaPopupRuntime*r,uint64_t v){
 if(!r->source->actual_return_title_music||r->title_music_pending||r->title_music_serial)return false;
 MarvelProductGlobalServices*g=r->native.root->globals;
 if(!marvel_product_global_services_identity_begin(g))return false;
 bool ok=*g->serial!=UINT64_MAX;if(ok)r->title_music_serial=++*g->serial;
 if(!marvel_product_global_services_identity_end(g)||!ok)return false;
 r->title_music_pending=true;r->title_music_visit=v;r->title_music_claimed=false;
 ok=r->source->actual_return_title_music(r->source->ctx,&r->native,"PressAnyButtonMusic")&&r->title_music_claimed;
 r->title_music_pending=false;r->title_music_claimed=false;r->title_music_serial=r->title_music_visit=0;
 return ok;
}
static bool cancel(void*u,const MarvelProductEulaPopupOwner*q,uint64_t v){
 MarvelProductEulaPopupRuntime*r=u;MarvelProductMainBootOwner*m=actual_main(r,q,v,8);
 if(!m||v<=r->last_cancel||m->main.delay_tick)return false;
 /* Original #1855 delayTick=true -> FSM.ChangeState(1) #9758, previous
  * Exit event literal ret, new Title Enter synchronously, then HasChanged.
  * Same actual PlayerInfo/Controller retained; source next Title raw press
  * (not this callback) reaches RemoveAllPlayers/AddPlayer. */
 m->main.delay_tick=true;
 m->menu.state=MARVEL_MAIN_TITLE;m->flow->main_state=MARVEL_MAIN_TITLE;
 if(!marvel_product_main_menu_title_enter_again(&m->main))return false;
 bool matches=false;
 if(!r->source->read_actual_title_music_matches(r->source->ctx,"PressAnyButtonMusic",&matches)||
    (!matches&&!return_title_music(r,v)))return false;
 m->menu.fsm_has_changed=true;r->last_cancel=v;return true;
}
static bool dequeue(void*u,const MarvelProductEulaPopupOwner*q,uint64_t v,unsigned result){
 MarvelProductEulaPopupRuntime*r=u;
 if(!owns_nonaccept(r,q,v,result)||(result==8?r->last_cancel!=v:r->last_refuse!=v)||
    !q->nonaccept_callback_complete)return false;
 if(!marvel_product_eula_popup_native_dequeue_nonaccept(&r->native,q,v,result))return false;
 /* Native frontend projection of actual Popup queue removal, never legal
  * state. Source WaitSave is allowed to read and Show again if reached. */
 MarvelFrontendFlow*f=q->title->main->main->flow;
 if(!f||f->popup!=q->id||!f->eula_prompt)return false;
 f->popup=0;f->eula_prompt=false;return true;
}
bool marvel_product_eula_popup_runtime_prepare(MarvelProductEulaPopupRuntime*r,const MarvelProductEulaPopupRuntimeOps*s,MarvelProductNativeTitleInput*t){
 if(!r||r->prepared||!s||!s->owns_actual_popup_tick||!s->owns_actual_popup_draw||!s->read_actual_button_flash||!s->read_actual_button_keep||
    !s->actual_popup_sound||!s->read_actual_title_music_matches||!t||!t->prepared)return false;
 r->source=s;
 r->request_ops=(MarvelProductEulaPopupOps){r,popup_layout,popup_owns,owns_nonaccept,refuse,cancel,dequeue};
 r->native_ops=(MarvelProductEulaPopupNativeOps){r,tick_owns,draw_owns,button_layout,button_tick,button_draw,sound};
 r->button_ops=(MarvelProductPopupButtonDisplayOps){r,flash,keep};
 /* Storage and genuine source identity binding only, after actual
  * Popup MenuContext.Init/Reset. No source action, popup Show or consent. */
 if(!marvel_product_eula_popup_prepare(&r->request,&r->request_ops,t)||
    !marvel_product_eula_popup_native_prepare(&r->native,&r->native_ops,&r->request)||
    !marvel_product_popup_button_prepare(&r->buttons,&r->button_ops,&r->native))return false;
 r->prepared=true;return live(r);
}
static bool rearm(MarvelProductEulaPopupRuntime*r,uint64_t context,uint64_t controller){
 MarvelProductEulaPopupOwner*q=&r->request;MarvelProductEulaPopupNative*p=&r->native;MarvelProductNativeTitleInput*t=q->title;
 MarvelFrontendFlow*f=t->main->main->flow;
 if(q->queued||q->visible||p->root->popup_queue_count||p->ticking||!p->ready||!q->id||!q->prepare_receipt||
    !p->result_pending||!marvel_product_eula_popup_supports_nonaccept(p->result)||p->receipt!=q->prepare_receipt||
    (p->result==8?r->last_cancel!=p->result_visit:r->last_refuse!=p->result_visit)||
    !t->wait_ready||t->wait_ready_eula||t->wait_ready_visit!=f->visit||!t->wait_ready_save||t->context!=context||
    t->controller.id!=controller||f->main_state!=MARVEL_MAIN_WAIT_SAVE||f->popup||f->eula_prompt||
    !marvel_product_native_title_input_owns_player(t,f->players,t->player))return false;
 /* Actual subsequent source Show on same retained Popup object. Last
  * queue item was already removed. New PreparePopup rebuilds its actual
  * TextSelectionItem list and layout. Keep source controls/Animator/views. */
 q->id=q->prepare_receipt=q->show_visit=q->save=q->controller=q->main_context=0;
 q->localized_title=(MarvelCookedBytes){0};q->localized_message=(MarvelCookedBytes){0};
 q->option_loc[0]=q->option_loc[1]=NULL;
 p->receipt=p->last_draw=p->last_draw_visit=p->draw_after_frame=0;
 p->result_pending=false;p->result=p->selected=0;p->result_visit=p->result_scan=p->result_attachment=p->result_frame=0;p->ready=false;
 return true;
}
bool marvel_product_eula_popup_runtime_show(void*u,uint64_t context,uint64_t controller,const char*title,const char*msg,const char*accept,const char*refuse_text,uint64_t*out){
 MarvelProductEulaPopupRuntime*r=u;if(!live(r)||!out||*out||!title||!msg||!accept||!refuse_text||
 strcmp(title,"eulaTitle")||strcmp(msg,"eulaMessage")||strcmp(accept,"mnuAccept")||strcmp(refuse_text,"mnuRefuse"))return false;
 if(r->request.id&&!rearm(r,context,controller))return false;
 return marvel_product_eula_popup_show(&r->request,context,controller,title,msg,accept,refuse_text,out);
}
bool marvel_product_eula_popup_runtime_tick(MarvelProductEulaPopupRuntime*r,uint64_t v,float dt,bool*out){
 if(!live(r)||!out)return false;
 if(r->native.root->popup_queue_count&&(!marvel_product_eula_popup_owns(&r->request)||!marvel_product_eula_popup_native_tick(&r->native,v,dt)))return false;
 return marvel_product_eula_popup_native_tick_base_context(&r->native,out);
}
bool marvel_product_eula_popup_runtime_draw(MarvelProductEulaPopupRuntime*r,uint64_t id){
 if(!live(r)||!id)return false;
 return r->native.root->popup_queue_count?marvel_product_eula_popup_native_draw(&r->native,id):(!r->request.queued&&!r->request.visible);
}
bool marvel_product_eula_popup_runtime_read_accept_candidate(const MarvelProductEulaPopupRuntime*r,MarvelProductEulaAcceptCandidate*out){
 if(!live(r)||!out||!marvel_product_eula_popup_owns(&r->request))return false;
 const MarvelProductEulaPopupNative*p=&r->native;const MarvelProductEulaPopupOwner*q=&r->request;
 const MarvelProductNativeTitleInput*t=q->title;const MarvelProductMainBootOwner*m=t->main->main;
 unsigned result=0;uint64_t scan=0,attachment=0;
 if(!p->result_pending||p->selected||!p->result_frame||!p->result_visit||p->result_visit<=q->show_visit||
    !marvel_product_eula_popup_native_result(p,p->result_visit,&result,&scan,&attachment)||result!=32||
    !m||!m->flow||m->context!=q->main_context||m->menu.state!=MARVEL_MAIN_WAIT_SAVE||m->flow->main_state!=MARVEL_MAIN_WAIT_SAVE||
    m->flow->popup!=q->id||m->flow->save!=q->save||m->flow->controller!=q->controller||!m->flow->eula_prompt||
    !marvel_product_native_title_input_owns_player(t,m->flow->players,t->player)||t->controller.attachment_generation!=attachment)return false;
 *out=(MarvelProductEulaAcceptCandidate){q->id,q->main_context,q->save,q->controller,p->result_visit,scan,attachment,p->result_frame};
 return true;
}
