#include "marvel_product_main_button_display.h"
#include <string.h>
#include <math.h>
#define B(s) (MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1}
static const char*const action_keys[]={"MenuAccept","MenuCancel"};
static const char*const loc_keys[]={"mnuConfirm","mnuBack"};
static const unsigned indices[]={0,5},order_indices[]={6,9};
static MarvelCookedBytes str(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,s?strlen(s):0};}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static MarvelProductNativeMainServices*services(const MarvelProductMainButtonDisplay*p){return p->story->title->main;}
static MarvelProductNativeOverlayBoot*overlay(const MarvelProductMainButtonDisplay*p){return services(p)->overlays;}
static MarvelProductMenuContext*menu(const MarvelProductMainButtonDisplay*p){return &services(p)->main->menu;}
static bool live(const MarvelProductMainButtonDisplay*d,const MarvelProductMenuContext*m){
 if(!d||!d->prepared||!d->ops||!d->story||!d->story->prepared||d->story->failed||!d->story->title||!d->story->title->main||!d->paris||
    !d->paris->prepared||!d->story->postboot||!d->story->postboot->bound||d->story->postboot->main_only)return false;
 MarvelProductNativeMainServices*n=services(d);MarvelProductNativeTitleInput*t=d->story->title;
 if(!n->prepared||n->failed||!n->main||!n->main->entered||n->main->failed||!n->overlays||!n->overlays->prepared||n->overlays->failed||
    !n->router||n->router->app!=d->paris->app||n->router->outer!=d->paris->outer||d->story->postboot->app!=d->paris->app||
    !d->paris->app->handed_off||n->title_input!=t||!t->joined||!t->player)return false;
 MarvelProductNativeOverlayBoot*b=overlay(d);MarvelProductPostbootRegistrySnapshot x={0};
 if(!m||m!=menu(d)||!m->initialized||m->failed||m->button.active!=33||m->disable_input||
    m->state!=n->main->flow->main_state||(m->state!=MARVEL_MAIN_MENU&&m->state!=MARVEL_MAIN_STORY&&m->state!=MARVEL_MAIN_SLIDE)||
    m->controller!=t->controller.id||m->button.controller!=m->controller||b->button_controller!=m->controller||b->popup_queue_count||
    !marvel_product_native_title_input_owns_display_controller(t,m->controller)||
    !marvel_product_postboot_registry_read(&d->story->postboot->registry,&x)||!x.loaded||x.kind!=MARVEL_NY_NATIVE_MAIN_MENU||
    x.source.actual_source_object!=n->main||x.source.context!=n->main->context||x.source.ticket!=n->main->ticket||
    x.source.generation!=n->main->globals->generation||!x.source.handed_off||!x.source.postboot_bound||x.source.loading_state!=5||
    x.source.loading||x.source.worker||x.source.worker_alive||x.source.just_done||x.source.exiting)return false;
 return b->globals&&b->globals->data&&!b->globals->data->engine.menu_allow_mouse&&b->globals->frontend&&
 b->globals->frontend->raw_buttons.ready&&!b->globals->frontend->raw_buttons.failed&&m->button.font&&!strcmp(m->button.font,"PommeTilt")&&m->button.text_case==2;
}
static bool actual_action(MarvelProductMainButtonDisplay*d,MarvelCookedBytes id,uint64_t controller,MarvelOriginalEffectiveAction*out){
 MarvelProductMenuContext*m=menu(d);if(!out||!live(d,m)||controller!=m->controller)return false;
 MarvelProductNativeTitleInput*t=d->story->title;MarvelSourceControllerOwner*c=&t->controller;
 MarvelSourceInputRegistry*r=&overlay(d)->globals->data->input;const MarvelSourceMenuAction*a=NULL;
 for(unsigned i=0;i<2;i++)if(eq(id,str(action_keys[i])))a=marvel_source_menu_action(c->catalog,action_keys[i]);
 size_t custom=0;bool over=false,priority=false;int32_t type=0,family=0;bool dual=false;
 if(!a||!c->catalog||!marvel_source_input_owns_menu(r,c->catalog)||!marvel_source_input_menu_custom_count(r,controller,a,&custom)||custom||
    !marvel_source_input_menu_override_present(r,controller,a,&over)||over||!marvel_source_input_menu_priority_absent(r,controller,a,&priority)||!priority||
    !marvel_product_native_title_input_button_family(t,controller,&type,&family,&dual)||dual||family!=0||type<0||type>3||
    a->base.first_input>c->catalog->input_count||a->base.input_count>c->catalog->input_count-a->base.first_input)return false;
 *out=(MarvelOriginalEffectiveAction){.action_id=a->base.name,.inputs=c->catalog->inputs+a->base.first_input,.input_count=a->base.input_count,
 .controller=controller,.source_generation=r->generation,.controller_type=type,.button_family=family,.forced_button_family=10,.actual_is_controller=true,.actual_swap_accept_cancel=false};return true;
}
static bool effective(void*u,MarvelCookedBytes id,uint64_t controller,MarvelOriginalEffectiveAction*out){return actual_action(u,id,controller,out);}
static bool owns(void*u,const MarvelOriginalEffectiveAction*a){MarvelOriginalEffectiveAction x={0};
 return a&&actual_action(u,a->action_id,a->controller,&x)&&eq(x.action_id,a->action_id)&&x.inputs==a->inputs&&x.input_count==a->input_count&&
 x.source_generation==a->source_generation&&x.controller_type==a->controller_type&&x.button_family==a->button_family&&x.forced_button_family==a->forced_button_family&&
 x.actual_is_controller==a->actual_is_controller&&x.actual_swap_accept_cancel==a->actual_swap_accept_cancel;}
static bool flash(void*u,uint64_t c,int32_t b,float*t,bool*d,bool*f){
 MarvelProductMainButtonDisplay*p=u;
 return live(p,menu(p))&&c==menu(p)->controller&&p->ops->read_actual_flash(p->ops->ctx,c,b,t,d,f);
}
static bool keep(void*u,bool*k,float*w,float*h){
 MarvelProductMainButtonDisplay*p=u;
 return live(p,menu(p))&&p->ops->read_actual_keep_in_view(p->ops->ctx,k,w,h)&&*w==overlay(p)->ui.resolution[0]&&*h==overlay(p)->ui.resolution[1];
}
bool marvel_product_main_button_prepare(MarvelProductMainButtonDisplay*p,const MarvelProductMainButtonDisplayOps*o,MarvelProductMainStorySource*s,MarvelProductParisRuntimeOwner*r){
 if(!p||p->prepared||!o||!o->owns_occurrence||!o->read_actual_flash||!o->read_actual_keep_in_view||!s||!s->prepared||s->failed||!s->postboot||s->postboot->main_only||!r||!r->prepared||s->postboot->app!=r->app)return false;
 *p=(MarvelProductMainButtonDisplay){.ops=o,.story=s,.paris=r,.prepared=true,.markup={p,effective,owns,flash,keep}};return true;
}
bool marvel_product_main_button_layout(void*u,MarvelProductMenuContext*m){
 MarvelProductMainButtonDisplay*d=u;if(!live(d,m)||!d->ops->owns_occurrence(d->ops->ctx,d,MARVEL_MAIN_BUTTON_LAYOUT)||!marvel_product_main_story_source_owns_accepted_save(d->story))return false;
 MarvelProductNativeOverlayBoot*b=overlay(d);MarvelProductFrontendContentOwner*f=b->globals->frontend;
 MarvelProductPopupButtonPlan plan={0};
 MarvelNativePagedFont*font=marvel_product_frontend_read_font(f,str(m->button.font));
 if(!font||font->source.font_size<=0)return false;
 for(unsigned i=0;i<2;i++){
  unsigned k=indices[i];MarvelCookedBytes text={0};
  if(!m->button.loc[k]||strcmp(m->button.loc[k],loc_keys[i])||!marvel_product_frontend_read_loc(f,str(m->button.loc[k]),&text)||!text.data||!text.size||text.size>sizeof plan.text[i])return false;
  for(size_t j=0;j<text.size;j++){
   uint8_t c=text.data[j]; /* exact currently reached ordinary English source; fail closed for unrepresented case transforms */
   if(c>=128||c=='['||c=='\n'||c=='\r'||!c)return false;
   plan.text[i][j]=(c>='a'&&c<='z')?c-32:c;
  }
  plan.text_size[i]=text.size;
  MarvelNativeFontLineMeasure z;
  if(!marvel_native_font_measure_line(font,(MarvelCookedBytes){plan.text[i],text.size},false,false,&z)||
    !marvel_native_action_markup_measure(&d->markup,&f->controllers,&f->raw_buttons.content,font,str(action_keys[i]),m->button.controller,&plan.combo[i]))return false;
  plan.width[i]=z.width;plan.height[i]=(float)font->source.font_size;
 }
 if(!marvel_product_popup_button_geometry(&b->ui,m->button.origin,plan.width,plan.height,plan.combo,plan.start,plan.size))return false;
 d->plan=plan;d->font=font;d->controller=m->button.controller;d->laid_out=true;memcpy(m->button.start,plan.start,sizeof plan.start);memcpy(m->button.size,plan.size,sizeof plan.size);m->button.layout_dirty=false;
 return true;
}
bool marvel_product_main_button_tick(void*u,MarvelProductMenuContext*m,float dt){
 MarvelProductMainButtonDisplay*d=u;if(!live(d,m)||!d->ops->owns_occurrence(d->ops->ctx,d,MARVEL_MAIN_BUTTON_TICK)||!marvel_product_main_story_source_owns_accepted_save(d->story)||!isfinite(dt)||dt<0||!marvel_product_main_story_source_owns_section_fixed(d->story,d->paris->outer->fixed,m->state))return false;
 MarvelProductNativeTitleInput*t=d->story->title;MarvelSourceControllerOwner*c=&t->controller;
 if(!t->frame_live||!c->frame_active||!t->source_frame||t->source_frame<=d->last_tick)return false;
 /* #14632 source first loop over DEFAULT_MENU_BUTTONS_ORDER, active held
  * action IsTriggered, clamp at1. Actual MenuAllowMouse=false return #0xde
  * so no synthetic mouse hover/click/flash mutation. */
 for(unsigned i=0;i<10;i++){
  if(i!=order_indices[0]&&i!=order_indices[1])m->button.held_button_timer[i]=0;
  else {
   unsigned n=i==order_indices[0]?0:1;const MarvelSourceMenuAction*a=marvel_source_menu_action(c->catalog,action_keys[n]);float held=0;
   if(!a||!c->ops->held_value(c->ops->ctx,&c->input,a,false,&held)||!isfinite(held))return false;
   m->button.held_button_timer[i]=held!=0?fminf(m->button.held_button_timer[i]+dt,1.f):0.f;
  }
 }
 d->last_tick=t->source_frame;return true;
}
bool marvel_product_main_button_draw(void*u,MarvelProductMenuContext*m){
 MarvelProductMainButtonDisplay*d=u;if(!live(d,m)||!d->ops->owns_occurrence(d->ops->ctx,d,MARVEL_MAIN_BUTTON_DRAW)||!marvel_product_main_story_source_owns_accepted_save(d->story))return false;
 if(m->button.layout_dirty&&!marvel_product_main_button_layout(d,m))return false;
 if(!d->laid_out||!d->font||m->button.controller!=d->controller)return false;
 MarvelProductNativeOverlayBoot*b=overlay(d);MarvelProductFrontendContentOwner*f=b->globals->frontend;MarvelProductBootRenderer*r=&b->render->renderer;
 if(!r->in_frame||r->frame_context!=services(d)->main->context||!d->font->frame_open)return false;
 float z=0;bool found=false;for(size_t i=0;i<r->priority_count;i++)if(eq(r->priorities[i].name,B("Default"))){z=1.f-(float)i/r->priority_count;found=true;break;}if(!found)return false;
 float x=m->button.start[0],y=m->button.start[1];
 /* #14631 source button combo then shadow/text at text offset; actual
  * empty icon/secondary text, no mouse hover/flash and no HeldAction mask. */
 for(unsigned i=0;i<2;i++){
  const MarvelOriginalActionCombo*c=&d->plan.combo[i];
  float by=y+b->ui.button_offset[1]+(b->ui.vertical_center?(float)(int)(c->height*.25f):0);
  if(!marvel_native_action_combo_draw_direct(&d->markup,&f->controllers,&f->raw_buttons.content,d->font,c,x,by,z,0xffffffffu))return false;
  x+=c->width+b->ui.button_text_offset[0];
  MarvelNativeFontAlignedLine line={.style={.x=x,.y=y+b->ui.button_text_offset[1],.scale=1,.depth=z,.color=m->button.text,.outline=m->button.outline,.gradient=m->button.gradient,.source_original_alpha_blend=true},
   .alignment=0,.shadow_enabled=true,.shadow_outline_matches_main=true,.shadow_x=m->button.shadow_offset[0],.shadow_y=m->button.shadow_offset[1],.shadow_color=m->button.shadow};
  if(!marvel_native_font_draw_aligned_line(d->font,(MarvelCookedBytes){d->plan.text[i],d->plan.text_size[i]},false,&line))return false;
  x+=d->plan.width[i]+b->ui.button_offset[0];
 }
 return true;
}
