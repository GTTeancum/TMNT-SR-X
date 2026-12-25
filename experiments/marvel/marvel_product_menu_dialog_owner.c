#include "marvel_product_menu_dialog_owner.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
static const char*const refs[15]={"MenuMove","MenuMoveSecondary","MenuAccept","MenuCancel","MenuMoveUp","MenuMoveDown","MenuMOveLeft","MenuMoveRight","MenuPause","MenuStart","MenuBack","MenuActionX","MenuActionY","MenuActionLB","MenuActionRB"};
static unsigned fold(unsigned c){return c>='A'&&c<='Z'?c+32:c;}
static bool equal_name(MarvelCookedBytes b,const char*s){size_t n=strlen(s);if(n!=b.size)return false;for(size_t i=0;i<n;++i)if(fold(b.data[i])!=fold((unsigned char)s[i]))return false;return true;}
static uint64_t target(const MarvelSourceInputRegistry*r,unsigned i){
 if(i<2){for(size_t j=0;j<r->menu.direction_count;++j)if(equal_name(r->menu.directions[j].name,refs[i]))return r->direction_identity[j];return 0;}
 for(size_t j=0;j<r->record_count;++j)if(equal_name(r->record[j].action->name,refs[i]))return r->record[j].identity;return 0;
}
bool marvel_product_menu_default_get(MarvelProductMenuDefaultController*p,MarvelProductGlobalServices*g,uint64_t*out){
 if(!p||!g||!g->constructed||g->failed||!out||!marvel_source_input_owns_menu(&g->data->input,&g->data->input.menu))return false;
 MarvelSourceInputRegistry*r=&g->data->input;
 if(!p->created){
  /* Original MenuController.get_DefaultController lazy singleton ctor then
   * virtual Reset creates exact 15 typed wrappers. Default InputType CLR0,
   * active set Menu, TestControllerDisconnection=true. */
  if(p->identity||!marvel_product_global_services_identity_begin(g))return false;
  bool ok=*g->serial<=UINT64_MAX-16;
  if(ok){p->globals=g;p->identity=++*g->serial;for(unsigned i=0;i<15;++i){p->wrappers[i]=++*g->serial;p->target[i]=target(r,i);}p->test_disconnection=p->created=true;}
  if(!marvel_product_global_services_identity_end(g)||!ok)return false;
 }
 if(p->globals!=g||!p->identity||!p->test_disconnection)return false;
 for(unsigned i=0;i<15;++i)if(!p->wrappers[i]||p->target[i]!=target(r,i))return false;
 *out=p->identity;return true;
}
static bool fail(MarvelProductMenuDialogOwner*p){if(p)p->failed=true;return false;}
static bool live(const MarvelProductMenuDialogOwner*p){return p&&p->initialized&&!p->failed&&p->ops&&p->node&&p->node->live&&p->ops->owns_actual_control(p->ops->ctx,p->node)&&p->controller&&p->controller->globals;}
static const MarvelFrontendField*field(const MarvelNativeMenuControl*n,const char*k){return marvel_cooked_frontend_field(n->typed,n->ordinal,k);}
static bool typed(const MarvelNativeMenuControl*n,const char*k,MarvelFrontendFieldKind kind,const MarvelFrontendField**out){const MarvelFrontendField*f=field(n,k);if(!f||f->kind!=kind)return false;*out=f;return true;}
bool marvel_product_menu_dialog_ctor_getters(MarvelProductMenuDefaultController*d,MarvelProductGlobalServices*g,const MarvelProductMenuDialogOps*o,const MarvelNativeMenuTree*t,const MarvelNativeMenuControl*n){
 if(!d||!g||!o||!o->owns_actual_constructor||!t||!t->constructing_source||t->live||!n||n->ordinal!=t->source_constructed||n!=t->node+n->ordinal||
 !marvel_cooked_string_equals(n->source->base.reader_name,"ParisSerializer.DialogControlReadWriter")||!o->owns_actual_constructor(o->ctx,t,n))return false;
 /* Source DialogControl ctor sets BoxSize(208,48), invokes ResetText
  * BEFORE source typed serialized property setters and GameMenu.Init.
  * At this exact source occurrence LocID/override empty, original
  * DefaultController and PlayerManager getters are still reached; no
  * legal consent or selected participant occurs. */
 uint64_t ctl=0;return marvel_product_menu_default_get(d,g,&ctl)&&ctl&&marvel_product_global_services_player_singleton(g);
}
bool marvel_product_menu_dialog_init(MarvelProductMenuDialogOwner*p,const MarvelProductMenuDialogOps*o,MarvelProductMenuDefaultController*d,const MarvelNativeMenuControl*n){
 if(!p||p->initialized||!o||!d||!d->globals||!n||!marvel_cooked_string_equals(n->source->base.reader_name,"ParisSerializer.DialogControlReadWriter")||
 !o->owns_actual_control||!o->owns_actual_init||!o->owns_actual_reset_text||!o->read_actual_button_family||!o->set_actual_button_render_controller||!o->read_actual_font_count||!o->read_actual_localized||!o->read_actual_font||!o->read_actual_text_sound_looped||!o->update_actual_parent_size||!o->owns_actual_init(o->ctx,n))return false;
 const MarvelFrontendField *box,*off,*line,*sound,*arrow;
 if(!typed(n,"BoxSize",MARVEL_FRONTEND_F32,&box)||box->count!=2||!typed(n,"TextOffset",MARVEL_FRONTEND_F32,&off)||off->count!=2||
 !typed(n,"LineOffset",MARVEL_FRONTEND_F32,&line)||line->count!=2||!typed(n,"TextSound",MARVEL_FRONTEND_SOUND,&sound)||
 !typed(n,"MoreArrowPath",MARVEL_FRONTEND_STRING,&arrow)||arrow->value.text.size)return false;
 float w=box->value.f[0]-2.f*off->value.f[0],h=box->value.f[1]-2.f*off->value.f[1],dy=line->value.f[1];
 if(!isfinite(w)||!isfinite(h)||!isfinite(dy)||dy<=0||(double)h/dy>(double)INT_MAX||(double)h/dy<(double)INT_MIN)return false;
 int lines=(int)(h/dy);if(lines<1)lines=1;
 bool looped=false;if(!o->read_actual_text_sound_looped(o->ctx,sound->value.text,&looped))return false;
 /* Original Dialog.Init priority1, empty more-arrow aligned screen,
  * actual UpdateTextWidth and early current source AudioManager IsLooped. */
 *p=(MarvelProductMenuDialogOwner){.ops=o,.controller=d,.node=n,.text_width=w,.lines_per_box=(float)lines,.looped_sound=looped,.initialized=true,.clear_on_done=true};return true;
}
static bool raw(MarvelProductMenuDialogOwner*p,MarvelCookedBytes*out){
 const MarvelFrontendField*over,*loc;if(!typed(p->node,"OverrideString",MARVEL_FRONTEND_STRING,&over)||!typed(p->node,"Text",MARVEL_FRONTEND_STRING,&loc))return false;
 if(over->value.text.size){*out=over->value.text;return true;}
 if(!loc->value.text.size){*out=(MarvelCookedBytes){0};return true;}
 if(p->ops->read_actual_localized(p->ops->ctx,loc->value.text,out))return true;
 /* Before original Loc.Init the actual retained list is empty; LocID
  * GetStringIndex returns -1, GetString emits literal invalid prefix.
  * No fallback after actual original Loc Init or while tables populated. */
 MarvelProductFrontendContentOwner*f=p->controller->globals->frontend;
 if(!f||f->loc.loaded||f->loc_ready||f->loc.initialized)return false;
 static const char prefix[]="INVALID STRING: ";size_t k=loc->value.text.size;if(!loc->value.text.data||k>1000)return false;
 p->text=malloc(sizeof prefix-1+k+1);if(!p->text)return false;memcpy(p->text,prefix,sizeof prefix-1);memcpy(p->text+sizeof prefix-1,loc->value.text.data,k);p->text[sizeof prefix-1+k]=0;
 *out=(MarvelCookedBytes){(const uint8_t*)p->text,sizeof prefix-1+k};return true;
}
bool marvel_product_menu_dialog_set_clear_on_done(MarvelProductMenuDialogOwner*p,bool b){if(!live(p))return false;p->clear_on_done=b;return true;}
bool marvel_product_menu_dialog_reset(MarvelProductMenuDialogOwner*p){
 if(!live(p)||!p->ops->owns_actual_reset_text(p->ops->ctx,p->node))return fail(p);
 MarvelProductGlobalServices*g=p->controller->globals;uint64_t ctl=0;
 if(!marvel_product_menu_default_get(p->controller,g,&ctl)||!marvel_product_global_services_player_singleton(g))return fail(p);
 MarvelSourcePlayerManager*m=&g->data->players;
 if(m->count){if(!marvel_product_global_services_player_singleton(g)||!m->rows[0].live)return fail(p);if(m->rows[0].controller)ctl=m->rows[0].controller;}
 if(!p->ops->read_actual_button_family(p->ops->ctx,ctl,&p->controller_type,&p->button_family,&p->dual_stick))return fail(p);p->actual_controller=ctl;
 free(p->text);p->text=NULL;p->text_size=0;MarvelCookedBytes text={0};if(!raw(p,&text))return fail(p);
 if(text.size&&!p->text){p->text=malloc(text.size+1);if(!p->text)return fail(p);memcpy(p->text,text.data,text.size);p->text[text.size]=0;}p->text_size=text.size;
 const MarvelFrontendField *resize,*font,*mode;
 if(!typed(p->node,"ResizeParentBoxVertical",MARVEL_FRONTEND_FLAG,&resize)||
 !typed(p->node,"TextFont",MARVEL_FRONTEND_FONT,&font)||!typed(p->node,"Case",MARVEL_FRONTEND_I32,&mode))return fail(p);
 size_t font_count=0;if(!p->ops->read_actual_font_count(p->ops->ctx,&font_count))return fail(p);
 if(p->plan.ready)marvel_native_dialog_ordinary_release(&p->plan);
 p->played=text.size!=0;p->done=!p->played;p->wait_for_next=false;p->early_empty=false;
 p->current_block=p->current_letter=p->current_line=0;
 if(p->played){
  if(!font_count){
   /* Exact source ParseText returns BEFORE clear/measurement/controller
    * assignment when FontCount==0. Initial actual list empty; source
    * GoToEndOfBlock sets currentLine=-1 and waitForNext=true. */
   p->current_line=-1;p->wait_for_next=true;p->early_empty=true;
  }else{
   MarvelNativePagedFont*f=p->ops->read_actual_font(p->ops->ctx,font->value.text);
   if(!f||!p->ops->set_actual_button_render_controller(p->ops->ctx,ctl)||
      !marvel_native_dialog_ordinary_parse(&p->plan,f,(MarvelCookedBytes){(const uint8_t*)p->text,p->text_size},p->text_width,(unsigned)mode->value.i[0]))return fail(p);
   size_t n=p->plan.count,limit=(size_t)p->lines_per_box,line=n<limit?n:limit;
   p->current_line=(int32_t)line-1;
   if(n&&n<=limit&&!p->clear_on_done){p->current_letter=(int32_t)p->plan.lines[n-1].size;p->done=true;}
   else p->wait_for_next=true;
  }
 }
 if(resize->value.flag&&!p->ops->update_actual_parent_size(p->ops->ctx,p->node,&p->plan,p->early_empty))return fail(p);
 return true;
}
bool marvel_product_menu_dialog_read_state(const MarvelProductMenuDialogOwner*p,MarvelNativeFrontendTextState*out){
 if(!out||!live(p))return false;
 /* Native ordinary source display only once actual parsed full block exists.
  * A real early empty parse produces no rendered text, not a fabricated line. */
 *out=(MarvelNativeFrontendTextState){.has_text=true,.raw_text={(const uint8_t*)p->text,p->early_empty?0:p->text_size},.dialog_fully_disclosed=p->done||!p->played||p->early_empty||(p->wait_for_next&&p->plan.ready&&p->plan.count<=(size_t)p->lines_per_box)};return true;
}
