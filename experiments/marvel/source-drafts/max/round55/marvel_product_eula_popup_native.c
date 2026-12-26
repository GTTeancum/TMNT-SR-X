#include "marvel_product_eula_popup_native.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "render.h"
#define B(s) (MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1}
static bool fail(MarvelProductEulaPopupNative*p){if(p)p->failed=true;return false;}
static bool live(const MarvelProductEulaPopupNative*p){return p&&p->prepared&&!p->failed&&p->ops&&p->request&&p->root&&p->root->prepared&&!p->root->failed&&
 p->request->title==p->root->title_input&&p->request->popup==p->root->row+MARVEL_BOOT_OVERLAY_POPUP&&p->request->menu==&p->request->popup->menu;}
static const MarvelFrontendField*field(const MarvelNativeMenuControl*n,const char*k,MarvelFrontendFieldKind kind,unsigned count){
 const MarvelFrontendField*f=n?marvel_cooked_frontend_field(n->typed,n->ordinal,k):NULL;return f&&f->kind==kind&&f->count==count?f:NULL;}
static MarvelNativeMenuControl*node(MarvelNativeMenuTree*t,unsigned i,const char*name,const char*type){
 if(!t||i>=t->count)return NULL;MarvelNativeMenuControl*n=t->node+i;
 return n->live&&n->ordinal==i&&marvel_cooked_string_equals(n->source->base.name,name)&&marvel_cooked_string_equals(n->source->base.reader_name,type)?n:NULL;}
static MarvelProductMenuControlRuntimeRow*row(MarvelProductEulaPopupNative*p,MarvelNativeMenuControl*n){return &p->request->popup->controls.row[n->ordinal];}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static bool ids(MarvelProductEulaPopupNative*p,unsigned count,uint64_t*out){
 MarvelProductGlobalServices*g=p->root->globals;if(!out||!count||!marvel_product_global_services_identity_begin(g))return false;
 bool ok=*g->serial<=UINT64_MAX-count;if(ok){*out=*g->serial;*g->serial+=count;}return marvel_product_global_services_identity_end(g)&&ok;
}
static bool loc(MarvelProductEulaPopupNative*p,const char*k,MarvelCookedBytes*out){return k&&marvel_product_frontend_read_loc(p->root->globals->frontend,(MarvelCookedBytes){(const uint8_t*)k,strlen(k)},out)&&out->data&&out->size;}
static bool upper(MarvelCookedBytes s,uint8_t*b,MarvelCookedBytes*out){if(!s.data||!s.size||s.size>256)return false;for(size_t i=0;i<s.size;i++){uint8_t c=s.data[i];if(c>=128||c=='['||c=='\n')return false;b[i]=(c>='a'&&c<='z')?c-32:c;}*out=(MarvelCookedBytes){b,s.size};return true;}
static bool size_dialog(MarvelProductMenuDialogOwner*d,const MarvelNativeMenuControl*n,int32_t*out){
 const MarvelFrontendField*step=field(n,"LineOffset",MARVEL_FRONTEND_F32,2),*pad=field(n,"AutoPadButtonLinesEnable",MARVEL_FRONTEND_FLAG,1);float h=0;
 if(!d||!d->popup_runtime||!d->plan.ready||!step||!pad||!marvel_native_dialog_ordinary_selection_height(&d->plan,step->value.f[1],pad->value.flag,&h)||h<0||h>10000)return false;*out=(int32_t)h;return true;
}
bool marvel_product_eula_popup_native_prepare(MarvelProductEulaPopupNative*p,const MarvelProductEulaPopupNativeOps*o,MarvelProductEulaPopupOwner*q){
 if(!p||p->prepared||!o||!q||!q->prepared||!q->title||!q->title->main||!o->owns_actual_popup_tick||!o->owns_actual_popup_draw||
    !o->button_layout||!o->button_tick||!o->button_draw||!o->source_menu_sound)return false;
 *p=(MarvelProductEulaPopupNative){.ops=o,.request=q,.root=q->title->main->overlays,.prepared=true};return live(p);
}
bool marvel_product_eula_popup_native_geometry(float rx,float ry,float initialw,float w,float bx,float dx,float dy,float ty,int32_t bh,int32_t hh,float textoff,int32_t childh,MarvelProductEulaGeometry*out){
 if(!out||!isfinite(rx)||!isfinite(ry)||!isfinite(initialw)||!isfinite(w)||!isfinite(bx)||!isfinite(dx)||!isfinite(dy)||!isfinite(ty)||!isfinite(textoff)||
    rx<=0||ry<=0||initialw<=0||w<=0||w>10000||bh<0||bh>10000||hh<0||hh>10000||fabsf(ty)>10000||fabsf(textoff)>10000||childh<0||childh>10000)return false;
 int32_t width=(int32_t)w,sh=childh>16?childh:16,title_term=(int32_t)ty+hh,total=bh+2*(int32_t)textoff+sh+16+title_term;
 if(width<=0||total<=0||total-title_term<=0)return false;
 float wx=nearbyintf((rx-width)*.5f),wy=nearbyintf((ry-total)*.5f);
 *out=(MarvelProductEulaGeometry){.wx=wx,.wy=wy,.bx=wx+dx,.by=wy+dy+title_term,.ty=wy+ty,.sx=bx+initialw*.25f,.sy=wy+total-16,.spacing=initialw*.5f,.width=width,.height=total,.body_height=total-title_term};return true;
}
bool marvel_product_eula_popup_native_layout(void*u,MarvelProductEulaPopupOwner*q,uint64_t*out){
 MarvelProductEulaPopupNative*p=u;
 if(!live(p)||q!=p->request||p->ready||p->receipt||!q->queued||q->visible||!q->id||!out||*out||p->root->popup_queue_count!=1)return false;
 MarvelNativeMenuTree*t=q->popup->tree;if(!t||!t->source_initialized||t->count!=7)return fail(p);
 p->shade=node(t,0,"ColoredBoxControl","ParisSerializer.ColoredBoxControlReadWriter");
 p->warn=node(t,1,"Warning","ParisSerializer.NinePatchControlReadWriter");p->info=node(t,2,"Info","ParisSerializer.NinePatchControlReadWriter");
 p->title=node(t,3,"TitleText","ParisSerializer.DialogControlReadWriter");p->body=node(t,4,"DialogControl","ParisSerializer.DialogControlReadWriter");
 p->selection=node(t,5,"SelectionMenuControl","ParisSerializer.GameSelectionMenuControlReadWriter");p->cursor=node(t,6,"Cursor","ParisSerializer.NinePatchControlReadWriter");
 if(!p->shade||!p->warn||!p->info||!p->title||!p->body||!p->selection||!p->cursor||p->cursor->parent!=p->selection->id)return fail(p);
 for(unsigned i=0;i<7;i++)if(!q->menu->art->owns_control(q->menu->art->ctx,t->node+i))return fail(p);
 p->selection_owner=row(p,p->selection)->selection;
 MarvelProductMenuDialogOwner*d=row(p,p->body)->dialog,*h=row(p,p->title)->dialog;
 const MarvelFrontendField*initial=field(p->body,"BoxSize",MARVEL_FRONTEND_F32,2),*head_center=field(p->title,"CenterText",MARVEL_FRONTEND_FLAG,1),
  *textoff=field(p->body,"TextOffset",MARVEL_FRONTEND_F32,2),*align=field(p->selection,"Alignment",MARVEL_FRONTEND_I32,1);
 if(!initial||!head_center||!textoff||!align||align->value.i[0]!=2||!d||!h||
    !marvel_product_menu_selection_owns(p->selection_owner,true)||!row(p,p->info)->nine||!row(p,p->cursor)->nine)return fail(p);
 float w=initial->value.f[0],height=initial->value.f[1],dx=p->body->source->base.x-p->warn->source->base.x,dy=p->body->source->base.y-p->warn->source->base.y,ty=p->title->source->base.y-p->warn->source->base.y;
 /* #9828 exact actual source ordering: initial BoxSize/ResetText,
  * body direct Play(null) then disclosed, centered property, title Play,
  * actual line-count>=5 re-set width264 and re-Play body. */
 if(!marvel_product_native_overlay_boot_popup_dialog(p->root,q,p->body,false,(MarvelCookedBytes){0},w,height,false)||
    !marvel_product_native_overlay_boot_popup_dialog(p->root,q,p->body,true,q->localized_message,0,0,q->centered_text)||
    !marvel_product_native_overlay_boot_popup_dialog(p->root,q,p->title,true,q->localized_title,0,0,head_center->value.flag))return fail(p);
 if(d->plan.count>=5){w=264;if(!marvel_product_native_overlay_boot_popup_dialog(p->root,q,p->body,false,(MarvelCookedBytes){0},w,height,false)||
    !marvel_product_native_overlay_boot_popup_dialog(p->root,q,p->body,true,q->localized_message,0,0,q->centered_text))return fail(p);}
 int32_t bh=0,hh=0;if(!size_dialog(d,p->body,&bh)||!size_dialog(h,p->title,&hh))return fail(p);
 /* Actual two TextSelectionItem instances and default source style.
  * Original width for two-option spacing remains initial BoxSize X. */
 uint64_t base=0;if(!ids(p,3,&base))return fail(p);p->spacing=initial->value.f[0]*.5f;
 MarvelNativePagedFont*f=marvel_product_frontend_read_font(p->root->globals->frontend,B("Groundhog"));
 for(unsigned i=0;i<2;i++){
  MarvelProductPopupItem*item=p->items+i;*item=(MarvelProductPopupItem){.id=base+i+1,.loc_id=q->option_loc[i],.x=i*p->spacing};
  uint8_t tmp[256];MarvelCookedBytes text;MarvelNativeFontLineMeasure m;
  if(!f||!loc(p,item->loc_id,&item->localized)||!upper(item->localized,tmp,&text)||!marvel_native_font_measure_line(f,text,false,false,&m)||m.width<=0||m.height<=0)return fail(p);
  item->width=(int32_t)m.width;item->height=(int32_t)m.height;
 }
 MarvelProductEulaGeometry g;
 float rx=p->root->globals->data->engine.logical_resolution[0],ry=p->root->globals->data->engine.logical_resolution[1];
 if(!marvel_product_eula_popup_native_geometry(rx,ry,initial->value.f[0],w,p->body->source->base.x,dx,dy,ty,bh,hh,textoff->value.f[1],row(p,p->cursor)->nine_source.size[3],&g))return fail(p);
 p->warn->visible=false;p->info->visible=p->title->visible=p->body->visible=p->selection->visible=true;
 p->info->x=g.wx;p->info->y=g.wy;
 row(p,p->info)->nine_source.size[2]=g.width;row(p,p->info)->nine_source.size[3]=g.height;
 p->title->y=g.ty;p->body->x=g.bx;p->body->y=g.by;
 if(!marvel_product_native_overlay_boot_popup_dialog(p->root,q,p->body,false,(MarvelCookedBytes){0},w,(float)g.body_height,false))return fail(p);
 p->selection->x=g.sx;p->selection->y=g.sy;
 p->selected=0;p->selection_owner->selected=0;p->selection_owner->base_position=0;p->selection_owner->changed=false;p->selection_owner->scroll_visible=false;
 if(!marvel_product_menu_context_set_focus(q->menu,p->selection->id)||!marvel_product_menu_context_set_controller(q->menu,q->controller)||
    !marvel_product_native_title_input_owns_display_controller(q->title,q->controller))return fail(p);
 p->root->button_controller=q->controller;q->menu->game_menu_controller=q->controller;
 if(!marvel_product_menu_context_set_button_controller(q->menu,q->controller))return fail(p);
 q->menu->button.active=33; /* source OkBack, actual constructor mnuConfirm/mnuBack */
 /* Source PauseCurrentContext is only PopupInputType2, not actual EULA1. */
 if(q->input_type!=1||!p->ops->button_layout(p->ops->ctx,q->menu)||q->menu->button.layout_dirty)return fail(p);
 p->receipt=base+3;p->ready=true;*out=p->receipt;return true;
}
bool marvel_product_eula_popup_native_owns(void*u,const MarvelProductEulaPopupOwner*q,uint64_t receipt){
 MarvelProductEulaPopupNative*p=u;
 if(!live(p)||!p->ready||q!=p->request||!receipt||receipt!=p->receipt||p->selected>1||!p->items[0].id||!p->items[1].id||p->items[0].id==p->items[1].id||
    q->menu->focus!=p->selection->id||q->menu->controller!=q->controller||q->menu->button.active!=33||p->selection_owner->selected!=(int32_t)p->selected||
    !marvel_product_menu_selection_owns(p->selection_owner,true)||!p->info->visible||p->warn->visible)return false;
 for(size_t i=0;i<7;i++)if(!q->menu->art->owns_control(q->menu->art->ctx,q->popup->tree->node+i))return false;
 const MarvelProductMenuDialogOwner*d=row(p,p->body)->dialog,*h=row(p,p->title)->dialog;
 return d&&h&&d->plan.ready&&h->plan.ready&&d->done&&h->done&&
    same((MarvelCookedBytes){(const uint8_t*)d->text,d->text_size},q->localized_message)&&
    same((MarvelCookedBytes){(const uint8_t*)h->text,h->text_size},q->localized_title);
}
static bool depth(MarvelProductEulaPopupNative*p,const MarvelNativeMenuControl*n,float*out){
 MarvelProductBootRenderer*r=&p->root->render->renderer;MarvelCookedBytes k=n->source->base.render_priority;if(!k.size)k=B("Default");
 for(size_t i=0;i<r->priority_count;i++)if(same(k,r->priorities[i].name)){*out=1.f-(float)i/(float)r->priority_count;return true;}return false;
}
static bool draw_label(MarvelProductEulaPopupNative*p,unsigned i,float z){
 MarvelNativePagedFont*f=marvel_product_frontend_read_font(p->root->globals->frontend,B("Groundhog"));uint8_t tmp[256];MarvelCookedBytes text;
 if(!f||!upper(p->items[i].localized,tmp,&text))return false;
 MarvelNativeFontAlignedLine a={.style={.x=p->selection->x+p->items[i].x,.y=p->selection->y+p->items[i].y,.scale=1,.depth=z,.color=0xff07d3f7u,.outline=0xff000000u,.source_original_alpha_blend=true},.alignment=2,.shadow_enabled=true,.shadow_outline_matches_main=true,.shadow_y=1,.shadow_color=0xff000000u};
 return marvel_native_font_draw_aligned_line(f,text,false,&a);
}
bool marvel_product_eula_popup_native_draw(MarvelProductEulaPopupNative*p,uint64_t context){
 if(!live(p)||!marvel_product_eula_popup_owns(p->request)||!context||!p->ops->owns_actual_popup_draw(p->ops->ctx,p,context))return false;
 MarvelProductBootRenderer*r=&p->root->render->renderer;MarvelProductNativeOverlayMenu*o=p->request->popup;
 if(!r->in_frame||r->frame_context!=context||context!=p->request->main_context)return false;
 float z;uint32_t fill,edge;const MarvelFrontendField*dim=field(p->shade,"Dimensions",MARVEL_FRONTEND_I32,4);
 if(!dim||!depth(p,p->shade,&z)||!marvel_product_menu_controls_box(&o->controls,p->shade,&fill,&edge)||edge)return fail(p);
 C2D_DrawRectSolid(p->shade->x+dim->value.i[0],p->shade->y+dim->value.i[1],z,dim->value.i[2],dim->value.i[3],fill);
 if(!depth(p,p->info,&z)||!marvel_product_menu_controls_ninepatch(&o->controls,p->info,p->info->x,p->info->y,z)||
    !depth(p,p->title,&z)||!marvel_native_frontend_text_draw(&o->text_ops,p->title,p->title->x,p->title->y,z)||
    !depth(p,p->body,&z)||!marvel_native_frontend_text_draw(&o->text_ops,p->body,p->body->x,p->body->y,z))return fail(p);
 /* Original GameSelection.UpdateCursorPosition #2198 before base child
  * render: actual selected item GetSelectionZone #15074, four typed
  * paddings resize actual existing cursor NinePatch. */
 const char*const keys[]={"NinePatchPaddingLeft","NinePatchPaddingRight","NinePatchPaddingTop","NinePatchPaddingBottom"};
 int32_t pad[4];for(unsigned i=0;i<4;i++){const MarvelFrontendField*f=field(p->selection,keys[i],MARVEL_FRONTEND_I32,1);if(!f)return fail(p);pad[i]=f->value.i[0];}
 MarvelProductPopupItem*i=p->items+p->selected;int32_t zx=(int32_t)(p->selection->x+i->x)-i->width/2,zy=(int32_t)(p->selection->y+i->y-i->height);
 p->cursor->visible=true;p->cursor->x=(float)(zx-pad[0]);p->cursor->y=(float)(zy-pad[2]);
 MarvelNinePatchSource*cs=&row(p,p->cursor)->nine_source;cs->size[0]=cs->size[1]=0;cs->size[2]=i->width+pad[0]+pad[1];cs->size[3]=i->height+pad[2]+pad[3];
 if(!depth(p,p->cursor,&z)||!marvel_product_menu_controls_ninepatch(&o->controls,p->cursor,p->cursor->x,p->cursor->y,z))return fail(p);
 if(!depth(p,p->selection,&z)||!draw_label(p,0,z)||!draw_label(p,1,z))return fail(p);
 MarvelProductSelectionAnimator*a=p->selection_owner->anim;const MarvelFrontendField*co=field(p->selection,"CursorColor",MARVEL_FRONTEND_RGBA,1),*off=field(p->selection,"CursorOffset",MARVEL_FRONTEND_F32,2);
 if(!co||!off||!a->lease.view||a->animator.anim<0||!marvel_product_frontend_anim_owns(p->root->globals->frontend,a->path,&a->lease)||
    !marvel_product_frontend_anim_prepare_clip(p->root->globals->frontend,&a->lease,(unsigned)a->animator.anim))return fail(p);
 uint32_t color=0;for(unsigned k=0;k<4;k++)color|=(uint32_t)co->value.color.rgba[k]<<(8*k);
 float ax=p->cursor->x-p->selection_owner->cursor_icon_to_ninepatch[0],ay=p->selection->y+i->y+off->value.f[1];
 animDrawFrameColored(a->lease.view,a->lease.texture_variant,animatorFrame(&a->animator),ax,ay,z,false,-1,color);
 if(!p->ops->button_draw(p->ops->ctx,p->request->menu))return fail(p);
 ++p->last_draw;p->last_draw_visit=p->request->title->main->router->outer->fixed;return true;
}
static bool action(MarvelProductEulaPopupNative*p,uint64_t visit,const char*name,bool*out,MarvelSourceMenuButtonSample*sample){
 MarvelSourceControllerOwner*c=&p->request->title->controller;const MarvelSourceMenuAction*a=marvel_source_menu_action(c->catalog,name);MarvelSourceControllerAction*r=NULL;
 for(size_t i=0;i<c->catalog->action_count;i++)if(c->actions[i].source==a)r=c->actions+i;
 bool just=false;return a&&r&&marvel_source_menu_just_triggered(c->catalog,&c->input.menu,c->id,name,sample,&just)&&sample->visit==visit&&marvel_source_menu_repeat_trigger(a,&r->repeat,just,out);
}
bool marvel_product_eula_popup_native_tick(MarvelProductEulaPopupNative*p,uint64_t v,float dt){
 if(!live(p)||!marvel_product_eula_popup_owns(p->request)||!v||v<=p->last_tick||p->result_pending||!isfinite(dt)||dt<0||
    !p->ops->owns_actual_popup_tick(p->ops->ctx,p,v,dt))return false;
 MarvelProductNativeTitleInput*t=p->request->title;
 if(t->frame_live?t->source_frame!=v:!marvel_product_native_title_input_begin_context(t,v,dt))return fail(p);
 if(!p->ops->button_tick(p->ops->ctx,p->request->menu,dt)||!marvel_product_menu_presenter_tick(&p->request->popup->presenter,dt))return fail(p);
 /* Actual visible focused GameMenu source direction (two horizontal items,
  * loop=true), page actions no scroll when max shown0. */
 float x=0,y=0;bool lb=false,rb=false,accept=false,cancel=false;MarvelSourceMenuButtonSample sm={0},as={0},cs={0};
 if(!marvel_product_native_title_input_menu_direction(t,t->controller.id,v,&x,&y)||
    !action(p,v,"MenuActionLB",&lb,&sm)||(!lb&&!action(p,v,"MenuActionRB",&rb,&sm)))return fail(p);
 if(!lb&&!rb&&x!=0){p->selected^=1;p->selection_owner->selected=(int32_t)p->selected;p->selection_owner->changed=true;if(!p->ops->source_menu_sound(p->ops->ctx,p,"MenuMoveCursorSound"))return fail(p);}
 /* Original GameMenu.Accept first reaches SelectionControl.Accept, then
  * MenuContext.Accept reaches Popup.Accept and callback; the actual
  * original MenuConfirmSound is first. No action before visible frame
  * provenance qualifies the result: do not infer consent from title edge. */
 if(!lb&&!rb&&x==0&&y==0){
  if(!action(p,v,"MenuAccept",&accept,&as))return fail(p);
  if(accept&&!p->ops->source_menu_sound(p->ops->ctx,p,"MenuConfirmSound"))return fail(p);
 }
 /* Source outer MenuContext queries actual accept and cancel again.
  * This partial owner only qualifies actual result, never executes
  * ConfirmEULA(32) or writes acceptance. */
 if(!action(p,v,"MenuAccept",&accept,&as)||!action(p,v,"MenuCancel",&cancel,&cs))return fail(p);
 p->last_tick=v;
 if(accept||cancel){
  MarvelSourceMenuButtonSample*a=accept?&as:&cs;
  TmnxOriginalPadSample physical={0};
  if(!p->last_draw||p->last_draw_visit>=v||!a->connected||!a->scan_epoch||a->attachment_generation!=t->controller.attachment_generation||
     !tmnxOriginalPadRead(t->controller.native_seat,&physical)||!physical.attached||physical.scan_epoch!=a->scan_epoch||
     physical.attachment_generation!=a->attachment_generation||
     !(physical.current.buttons&~(physical.previous_attached?physical.previous.buttons:0)&3u))return false;
  p->result=accept?(p->selected?1:32):8;p->result_visit=v;p->result_scan=a->scan_epoch;p->result_attachment=a->attachment_generation;p->result_pending=true;
 }
 return true;
}
bool marvel_product_eula_popup_native_result(const MarvelProductEulaPopupNative*p,uint64_t visit,unsigned*out,uint64_t*scan,uint64_t*attachment){
 if(!live(p)||!out||!scan||!attachment||!p->result_pending||visit!=p->result_visit||!marvel_product_eula_popup_owns(p->request)||!p->result_scan||!p->result_attachment)return false;
 *out=p->result;*scan=p->result_scan;*attachment=p->result_attachment;return true;
}
