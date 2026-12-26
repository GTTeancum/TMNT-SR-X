/* HOST-only ownership/result contracts; no actual Popup input, exit,
 * EULA acceptance or Save write. Fixture callbacks track calls only. */
#include "marvel_product_eula_popup_owner.h"
#include <assert.h>
#include <stdio.h>
static MarvelProductEulaPopupOwner p;
static MarvelProductNativeTitleInput t;
static MarvelProductNativeMainServices s;
static MarvelProductNativeOverlayBoot b;
static MarvelNativeMenuTree tree;
static unsigned checked,refused,cancelled,closed;
static bool allow=true;
bool marvel_product_menu_context_owns(const MarvelProductMenuContext*m,bool reset){return reset&&m==&b.row[MARVEL_BOOT_OVERLAY_POPUP].menu&&m->initialized;}
static bool owns(void*u,const MarvelProductEulaPopupOwner*x,uint64_t receipt){return u==&p&&x==&p&&receipt==55;}
static bool proof(void*u,const MarvelProductEulaPopupOwner*x,uint64_t visit,unsigned r){++checked;return allow&&u==&p&&x==&p&&visit==10&&(r==1||r==8);}
static bool refuse(void*u,const MarvelProductEulaPopupOwner*x,uint64_t v){assert(u==&p&&x==&p&&v==10);++refused;return true;}
static bool cancel(void*u,const MarvelProductEulaPopupOwner*x,uint64_t v){assert(u==&p&&x==&p&&v==10);++cancelled;return true;}
static bool close(void*u,const MarvelProductEulaPopupOwner*x,uint64_t v,unsigned r){assert(u==&p&&x==&p&&v==10&&(r==1||r==8));++closed;b.popup_queue_count=0;return true;}
static const MarvelProductEulaPopupOps o={.ctx=&p,.owns_actual_popup=owns,.owns_actual_nonaccept=proof,.actual_refuse_exit_black=refuse,.actual_cancel_return_title_delay=cancel,.actual_dequeue_and_reset_action=close};
static void reset(void){p.queued=p.visible=true;b.popup_queue_count=1;}
int main(void){
 MarvelProductNativeOverlayMenu*r=b.row+MARVEL_BOOT_OVERLAY_POPUP;r->prepared=true;r->tree=&tree;r->menu.kind=MARVEL_PRODUCT_MENU_POPUP;r->menu.tree=&tree;r->menu.initialized=true;
 b.prepared=true;t.prepared=true;t.main=&s;s.overlays=&b;
 p=(MarvelProductEulaPopupOwner){.ops=&o,.title=&t,.popup=r,.menu=&r->menu,.prepared=true,.id=15,.prepare_receipt=55,.priority=1,.type=0,.input_type=1,.centered_text=true,.option_loc={"mnuAccept","mnuRefuse"}};
 reset();assert(marvel_product_eula_popup_owns(&p));assert(!marvel_product_eula_popup_nonaccept(&p,10,32)&&checked==0);
 assert(!marvel_product_eula_popup_nonaccept(&p,10,2)&&checked==0);
 assert(!marvel_product_eula_popup_nonaccept(&p,9,1)&&checked==1);
 allow=false;assert(!marvel_product_eula_popup_nonaccept(&p,10,8)&&checked==2);allow=true;
 p.prepare_receipt=56;assert(!marvel_product_eula_popup_nonaccept(&p,10,1)&&checked==2);p.prepare_receipt=55;
 assert(marvel_product_eula_popup_nonaccept(&p,10,1)&&refused==1&&closed==1&&!p.queued);
 reset();assert(marvel_product_eula_popup_nonaccept(&p,10,8)&&cancelled==1&&closed==2&&!p.queued);
 puts("HOST Popup nonaccept authority fixture: refuses 32 and unsupported result/wrong owner/visit; exact source callback order 1/8 only; no native input/legal write");
 return 0;
}
