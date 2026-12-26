#include "marvel_product_eula_popup_owner.h"
#include <string.h>
static bool fail(MarvelProductEulaPopupOwner*p){if(p)p->failed=true;return false;}
static bool live(const MarvelProductEulaPopupOwner*p){
 if(!p||!p->prepared||p->failed||!p->ops||!p->title||!p->title->prepared||p->title->failed||!p->title->main||!p->title->main->overlays)return false;
 const MarvelProductNativeOverlayBoot*b=p->title->main->overlays;
 return b->prepared&&!b->failed&&p->popup==b->row+MARVEL_BOOT_OVERLAY_POPUP&&p->menu==&p->popup->menu&&
    p->popup->prepared&&p->menu->kind==MARVEL_PRODUCT_MENU_POPUP&&p->menu->tree==p->popup->tree&&marvel_product_menu_context_owns(p->menu,true);
}
bool marvel_product_eula_popup_prepare(MarvelProductEulaPopupOwner*p,const MarvelProductEulaPopupOps*o,MarvelProductNativeTitleInput*t){
 if(!p||p->prepared||!o||!o->prepare_actual_popup||!o->owns_actual_popup||!o->owns_actual_nonaccept||
    !o->actual_refuse_exit_black||!o->actual_cancel_return_title_delay||!o->actual_dequeue_and_reset_action||
    !t||!t->prepared||!t->main||!t->main->overlays)return false;
 MarvelProductNativeOverlayMenu*r=t->main->overlays->row+MARVEL_BOOT_OVERLAY_POPUP;
 *p=(MarvelProductEulaPopupOwner){.ops=o,.title=t,.popup=r,.menu=&r->menu,.prepared=true};
 return live(p);
}
static bool key(const char*a,const char*b){return a&&b&&!strcmp(a,b);}
static bool ready_visit(const MarvelProductEulaPopupOwner*p,uint64_t id,uint64_t ctl){
 const MarvelProductNativeTitleInput*t=p->title;const MarvelProductMainBootOwner*m=t->main->main;
 return m&&m->flow&&m->entered&&!m->failed&&m->context==id&&m->flow->main_state==MARVEL_MAIN_WAIT_SAVE&&
   m->flow->visit&&m->flow->current.actual_context==id&&m->menu.state==MARVEL_MAIN_WAIT_SAVE&&
   m->menu.controller==ctl&&m->flow->controller==ctl&&m->flow->save==t->wait_ready_save&&
   t->wait_ready_visit==m->flow->visit&&t->wait_ready&&!t->wait_ready_eula&&
   t->frame_live&&t->source_frame==m->flow->visit&&
   marvel_product_native_title_input_owns_player(t,m->flow->players,t->player);
}
static bool loc(MarvelProductFrontendContentOwner*f,const char*k,MarvelCookedBytes*out){
 return marvel_product_frontend_read_loc(f,(MarvelCookedBytes){(const uint8_t*)k,strlen(k)},out)&&out->data&&out->size;
}
bool marvel_product_eula_popup_show(void*u,uint64_t id,uint64_t controller,const char*title,const char*message,const char*accept,const char*refuse,uint64_t*out){
 MarvelProductEulaPopupOwner*p=u;if(!live(p)||!out||*out||p->queued||p->visible||p->id||
    !key(title,"eulaTitle")||!key(message,"eulaMessage")||!key(accept,"mnuAccept")||!key(refuse,"mnuRefuse")||
    !ready_visit(p,id,controller))return false;
 MarvelProductNativeOverlayBoot*b=p->title->main->overlays;MarvelProductGlobalServices*g=b->globals;
 if(b->popup_queue_count||!loc(g->frontend,title,&p->localized_title)||!loc(g->frontend,message,&p->localized_message)||
   !marvel_product_global_services_identity_begin(g))return false;
 bool ok=*g->serial!=UINT64_MAX;if(ok)p->id=++*g->serial;
 if(!marvel_product_global_services_identity_end(g)||!ok)return fail(p);
 p->priority=1;p->type=0;p->input_type=1;p->centered_text=true;
 p->main_context=id;p->controller=controller;p->save=p->title->wait_ready_save;p->show_visit=p->title->wait_ready_visit;
 p->option_loc[0]=accept;p->option_loc[1]=refuse;
 /* Original empty queue Insert then PreparePopup. Publish real queue before
  * callback; refuse unsupported native geometry without claiming readiness.
  * EULA Info/show warning=false: no warning sound. */
 p->queued=true;b->popup_queue_count=1;
 if(!p->ops->prepare_actual_popup(p->ops->ctx,p,&p->prepare_receipt)||!p->prepare_receipt||
    !p->ops->owns_actual_popup(p->ops->ctx,p,p->prepare_receipt))return fail(p);
 p->visible=true;*out=p->id;return true;
}
bool marvel_product_eula_popup_owns(const MarvelProductEulaPopupOwner*p){
 return live(p)&&p->queued&&p->visible&&p->id&&p->prepare_receipt&&p->title->main->overlays->popup_queue_count==1&&
   p->priority==1&&p->type==0&&p->input_type==1&&!p->tick_base_context&&!p->play_warning_sound&&p->centered_text&&
   key(p->option_loc[0],"mnuAccept")&&key(p->option_loc[1],"mnuRefuse")&&p->ops->owns_actual_popup(p->ops->ctx,p,p->prepare_receipt);
}
bool marvel_product_eula_popup_supports_nonaccept(unsigned r){return r==1||r==8;}
bool marvel_product_eula_popup_nonaccept(MarvelProductEulaPopupOwner*p,uint64_t visit,unsigned result){
 /* Explicitly refuse to synthesize or persist acceptance. Actual source
  * ConfirmEULA(32) requires independent explicit user's legal action. */
 if(!marvel_product_eula_popup_supports_nonaccept(result)||!visit||!marvel_product_eula_popup_owns(p)||
    !p->ops->owns_actual_nonaccept(p->ops->ctx,p,visit,result))return false;
 bool ok=result==8?p->ops->actual_cancel_return_title_delay(p->ops->ctx,p,visit):p->ops->actual_refuse_exit_black(p->ops->ctx,p,visit);
 if(!ok||!p->ops->actual_dequeue_and_reset_action(p->ops->ctx,p,visit,result))return fail(p);
 /* Original Popup DequeueMessage has been reached by actual callback. */
 if(p->title->main->overlays->popup_queue_count!=0)return fail(p);
 p->queued=false;p->visible=false;return true;
}
