#include "marvel_product_main_selection_render.h"
#include <string.h>
#include <math.h>
#define B(s) (MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1}
typedef struct SelectionView {
 MarvelProductNativeMainServices *native;
 MarvelProductMainBootOwner *m;
 MarvelProductNativeOverlayMenu *r;
 MarvelProductMenuSelectionOwner *selection;
 MarvelNativeMenuControl *cursor;
 MarvelProductMenuControlRuntimeRow *cursor_row;
 MarvelProductMainMenuItem *item[MARVEL_MAIN_DYNAMIC_ITEMS];
 MarvelNativePagedFont *font;
 size_t count;
 unsigned align;
 int32_t shown;
 bool focus,all_hidden_disabled,over,show_selection;
 uint32_t cursor_color;
 float cursor_y;
} SelectionView;
static MarvelCookedBytes str(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,s?strlen(s):0};}
static const MarvelFrontendField*field(const MarvelNativeMenuControl*n,const char*k,MarvelFrontendFieldKind t,unsigned c){
 const MarvelFrontendField*f=marvel_cooked_frontend_field(n->typed,n->ordinal,k);
 return f&&f->kind==t&&f->count==c?f:NULL;
}
static bool flag(const MarvelNativeMenuControl*n,const char*k,bool value){const MarvelFrontendField*f=field(n,k,MARVEL_FRONTEND_FLAG,1);return f&&f->value.flag==value;}
static bool empty(const MarvelNativeMenuControl*n,const char*k,MarvelFrontendFieldKind t){const MarvelFrontendField*f=field(n,k,t,1);return f&&!f->value.text.size;}
static bool text(SelectionView*v,const MarvelProductMainMenuItem*i,uint8_t b[256],MarvelCookedBytes*out,MarvelNativeFontLineMeasure*measure){
 MarvelCookedBytes raw={0};
 if(!i||!i->loc||!marvel_product_frontend_read_loc(v->m->globals->frontend,str(i->loc),&raw)||!raw.data||!raw.size||raw.size>256)return false;
 /* Actual source ordinary current English selection labels. Original
  * #15073 Case=UpperPreserveSpecialCode. No unsupported markup or
  * non-ASCII case substitution. Source exact English proof only. */
 for(size_t j=0;j<raw.size;j++){uint8_t c=raw.data[j];if(c<32||c>=127||c=='['||c==']')return false;b[j]=c>='a'&&c<='z'?c-32:c;}
 *out=(MarvelCookedBytes){b,raw.size};
 return marvel_native_font_measure_line(v->font,*out,false,false,measure)&&isfinite(measure->width)&&isfinite(measure->height)&&measure->width>0&&measure->width<4096&&measure->height>0&&measure->height<4096;
}
static bool retained(MarvelProductMainSelectionRender*p,const MarvelNativeMenuControl*n,SelectionView*out){
 if(!p||!p->prepared||!p->ops||!p->story||!p->story->prepared||p->story->failed||!p->story->postboot||
    !p->story->postboot->bound||p->story->postboot->main_only||!p->story->title||!p->story->title->main||!out)return false;
 MarvelProductNativeMainServices*v=p->story->title->main;MarvelProductMainBootOwner*m=v->main;
 if(!v->prepared||v->failed||!m||!m->entered||m->failed||!v->overlays||!v->overlays->prepared||v->overlays->failed||
   !v->router||v->router->app!=p->story->postboot->app||!v->router->app->handed_off||
   (m->menu.state!=MARVEL_MAIN_FADE_TO_SECTION&&m->menu.state!=MARVEL_MAIN_MENU&&m->menu.state!=MARVEL_MAIN_STORY&&m->menu.state!=MARVEL_MAIN_SLIDE)||
   m->flow->main_state!=m->menu.state||!n||(n!=m->main.main_selection&&n!=m->main.story_selection)||
   !n->live||!n->visible||n->ordinal>=m->tree.count||n!=m->tree.node+n->ordinal||!m->menu.art->owns_control(m->menu.art->ctx,n))return false;
 MarvelProductNativeOverlayMenu*r=&v->overlays->registered_main;MarvelProductBootRenderer*b=&v->overlays->render->renderer;
 MarvelProductPostbootRegistrySnapshot x={0};
 if(r->main_owner!=m||r->tree!=&m->tree||r->controls.tree!=&m->tree||r->presenter.tree!=&m->tree||
   !r->presenter.ready||r->presenter.failed||r->controls.failed||n->ordinal>=r->controls.capacity||
   !b->in_frame||!b->render_current||b->frame_context!=m->context||!b->outer_visit||
   !marvel_product_postboot_registry_read(&p->story->postboot->registry,&x)||!x.loaded||
   x.kind!=MARVEL_NY_NATIVE_MAIN_MENU||x.source.context!=m->context||x.source.ticket!=m->ticket||
   x.source.actual_source_object!=m||!x.source.handed_off||!x.source.postboot_bound||x.source.worker_alive||x.source.worker||
   x.source.loading||x.source.loading_state!=5||x.source.just_done||x.source.exiting)return false;
 MarvelProductMenuControlRuntimeRow*q=r->controls.row+n->ordinal;MarvelProductMenuSelectionOwner*s=q->selection;
 const MarvelProductMenuControlState*f=m->menu.controls+n->ordinal;
 if(q->node!=n||!s||s->control!=n||s->tree!=&m->tree||!marvel_product_menu_selection_owns(s,true)||
    !s->source_ready||!s->source_cursor_offset_valid||!f->initialized||f->control!=n||f->has_focus!=q->has_focus||
    !s->cursor_ninepatch||!s->cursor_child||s->cursor_child->parent!=n->id||s->cursor_child->ordinal>=r->controls.capacity)return false;
 MarvelNativeMenuControl*c=m->tree.node+s->cursor_child->ordinal;MarvelProductMenuControlRuntimeRow*cr=r->controls.row+c->ordinal;
 if(c!=s->cursor_child||!cr->nine||cr->node!=c||!m->menu.art->owns_control(m->menu.art->ctx,c)||
    !marvel_cooked_string_equals(c->source->base.reader_name,"ParisSerializer.NinePatchControlReadWriter")||
    !flag(n,"DropdownMode",false)||!flag(n,"UseIndividualItemAlignement",false)||!flag(n,"CursorIsConfirmButton",false)||
    !flag(n,"RenderAsActiveWhenNotInFocus",false)||!flag(n,"AllowSelectingDisabled",false)||!flag(n,"CursorDrawnOver",false)||
    !flag(n,"ShowSelection",true)||!empty(n,"ScrollArrowPath",MARVEL_FRONTEND_STRING)||!empty(n,"ScrollArrowAnimationPath",MARVEL_FRONTEND_STRING)||
    !empty(n,"ScrollThumbPath",MARVEL_FRONTEND_STRING)||!empty(n,"OffCursorAnimID",MARVEL_FRONTEND_ANIMATION))return false;
 const MarvelFrontendField*a=field(n,"Alignment",MARVEL_FRONTEND_I32,1),*limit=field(n,"MaxShownItems",MARVEL_FRONTEND_I32,1),
 *offset=field(n,"CursorOffset",MARVEL_FRONTEND_F32,2),*color=field(n,"CursorColor",MARVEL_FRONTEND_RGBA,1);
 if(!a||a->value.i[0]!=(n==m->main.main_selection?1:2)||!limit||limit->value.i[0]<=0||!offset||!color||
   !isfinite(s->source_cursor_offset_x)||!isfinite(offset->value.f[1]))return false;
 SelectionView g={.native=v,.m=m,.r=r,.selection=s,.cursor=c,.cursor_row=cr,.align=(unsigned)a->value.i[0],.shown=limit->value.i[0],
 .focus=f->has_focus,.all_hidden_disabled=true,.show_selection=true,.cursor_y=offset->value.f[1]};
 for(unsigned j=0;j<4;j++)g.cursor_color|=(uint32_t)color->value.color.rgba[j]<<(j*8);
 if(!v->state.style_set||!m->main.style.font||strcmp(m->main.style.font,"Groundhog")||
    m->main.style.selected!=v->state.style.selected||m->main.style.unselected!=v->state.style.unselected||
    m->main.style.disabled!=v->state.style.disabled||m->main.style.outline!=v->state.style.outline||
    m->main.style.shadow_x!=0||m->main.style.shadow_y!=1||m->main.style.source_case!=2||
    (g.font=marvel_product_frontend_read_font(m->globals->frontend,str(m->main.style.font)))==NULL||!g.font->frame_open)return false;
 for(size_t j=0;j<m->main.count;j++){
  MarvelProductMainMenuItem*i=m->main.items+j;if(i->control!=n->id)continue;
  if(!i->id||g.count==MARVEL_MAIN_DYNAMIC_ITEMS||i->source_index!=g.count||
    (i->type!=MARVEL_MAIN_TEXT_ITEM&&i->type!=MARVEL_MAIN_NOTIFICATION_ITEM)||!isfinite(i->position[0])||!isfinite(i->position[1]))return false;
  g.item[g.count++]=i;if(!i->hidden&&i->enabled)g.all_hidden_disabled=false;
 }
 if(g.count!=(n==m->main.main_selection?m->main.main_count:m->main.story_count)||!g.count||s->selected<0||(size_t)s->selected>=g.count||
    s->base_position<0||(size_t)s->base_position>=g.count)return false;
 *out=g;return true;
}
bool marvel_product_main_selection_render_prepare(MarvelProductMainSelectionRender*p,const MarvelProductMainSelectionRenderOps*o,MarvelProductMainStorySource*s){
 if(!p||p->prepared||!o||!o->owns_occurrence||!o->owns_notification_flags||!o->draw_actual_animator||!s||!s->prepared||s->failed||!s->postboot||s->postboot->main_only)return false;
 *p=(MarvelProductMainSelectionRender){.ops=o,.story=s,.prepared=true};return true;
}
bool marvel_product_main_selection_pre_children(void*u,const MarvelNativeMenuControl*n,float x,float y,float z){
 MarvelProductMainSelectionRender*p=u;SelectionView v={0};
 if(!retained(p,n,&v)||p->pending||x!=n->x||y!=n->y||!isfinite(z)||
   !p->ops->owns_occurrence(p->ops->ctx,p,n,true)||!marvel_product_main_story_source_owns_accepted_save(p->story))return false;
 MarvelProductMenuSelectionOwner*s=v.selection;MarvelNativeMenuControl*c=v.cursor;
 /* Original #15437 sets actual child visibility and position before
  * base MenuObject.Render. Parent actual focus only (authored
  * RenderAsActiveWhenNotInFocus=false); SelectedItem null if all hidden/disabled. */
 bool selected_item=!v.all_hidden_disabled;
 if(!marvel_product_menu_context_set_visible(&v.m->menu,c,v.focus&&selected_item))return false;
 if(selected_item){
  MarvelProductMainMenuItem*i=v.item[s->selected];uint8_t bytes[256];MarvelCookedBytes label={0};MarvelNativeFontLineMeasure size={0};
  if(!text(&v,i,bytes,&label,&size))return false;
  float lx=n->x+i->position[0],ly=n->y+i->position[1];
  if(!isfinite(lx)||!isfinite(ly)||fabsf(lx)>65536||fabsf(ly)>65536)return false;
  int32_t w=(int32_t)size.width,h=(int32_t)size.height,zx=(int32_t)lx,zy=(int32_t)(ly-size.height);
  if(v.align==1)zx-=w;else if(v.align==2)zx-=w/2;
  if(!v.m->menu.art->set_control_position(v.m->menu.art->ctx,c,(float)zx-s->cursor_child_offset[0],(float)(zy+h)-s->cursor_child_offset[1]))return false;
  if(c->visible){
   /* Actual virtual GameSelectionMenuControl #2198 after base position,
    * then actual selected item's ordinary unselected-font rectangle and
    * authored four paddings resize same original Cursor NinePatch. */
   const char*const names[]={"NinePatchPaddingLeft","NinePatchPaddingRight","NinePatchPaddingTop","NinePatchPaddingBottom"};
   int32_t pad[4];for(unsigned j=0;j<4;j++){const MarvelFrontendField*f=field(n,names[j],MARVEL_FRONTEND_I32,1);if(!f||f->value.i[0]<0||f->value.i[0]>4096)return false;pad[j]=f->value.i[0];}
   if(!v.m->menu.art->set_control_position(v.m->menu.art->ctx,c,(float)(zx-pad[0]),(float)(zy-pad[2])))return false;
   MarvelNinePatchSource*t=&v.cursor_row->nine_source;
   t->size[0]=0;t->size[1]=0;t->size[2]=w+pad[0]+pad[1];t->size[3]=h+pad[2]+pad[3];
   /* Source #2198 updates actual mutable CursorOffset.X, not the
    * authored initial typed property. It persists through later frames. */
   float off=(c->x-n->x)-i->position[0];
   if(!isfinite(off)||fabsf(off)>65536||!isfinite(s->cursor_icon_to_ninepatch[0]))return false;
   s->source_cursor_offset_x=(float)(int32_t)off-s->cursor_icon_to_ninepatch[0];
  }
 }
 p->pending=n;p->frame=v.native->overlays->render->renderer.outer_visit;return true;
}
static bool draw_cursor(MarvelProductMainSelectionRender*p,SelectionView*v){
 MarvelProductMenuSelectionOwner*s=v->selection;MarvelProductSelectionAnimator*a=s->anim;
 if(!v->focus||v->all_hidden_disabled)return true;
 if(!a->initialized||!a->lease.view||!a->id.size||!a->animator.visible||a->animator.anim<0||
   !marvel_product_frontend_anim_owns(v->m->globals->frontend,a->path,&a->lease))return false;
 return p->ops->draw_actual_animator(p->ops->ctx,p,&a->animator,&a->lease,s->cursor_position[0],s->cursor_position[1],v->cursor_color,0.f);
}
static bool draw_item(MarvelProductMainSelectionRender*p,SelectionView*v,const MarvelNativeMenuControl*n,unsigned index,float z){
 MarvelProductMainMenuItem*i=v->item[index];MarvelProductMainMenuStyle*s=&v->m->main.style;
 uint8_t data[256];MarvelCookedBytes label={0};MarvelNativeFontLineMeasure size={0};if(!text(v,i,data,&label,&size))return false;
 bool selected=index==(unsigned)v->selection->selected&&v->selection->source_ready&&i->enabled&&v->focus&&v->show_selection;
 float x=n->x+i->position[0],y=n->y+i->position[1];
 MarvelNativeFontAlignedLine line={.style={.x=x,.y=y,.scale=1,.depth=z,.color=!i->enabled?s->disabled:selected?s->selected:s->unselected,
 .outline=s->outline,.source_original_alpha_blend=true},.alignment=v->align,.shadow_enabled=true,.shadow_outline_matches_main=true,
 .shadow_x=s->shadow_x,.shadow_y=s->shadow_y,.shadow_color=0xff000000u};
 /* #15081 ordinary TextSelectionItem.Render draws shadow then text,
  * same actual source Groundhog FontID in all three style branches.
  * #15111 TextSelectionStyle ctor defaults all source shadows black. */
 if(!marvel_native_font_draw_aligned_line(v->font,label,false,&line))return false;
 if(i->type!=MARVEL_MAIN_NOTIFICATION_ITEM)return true;
 if(!v->m->main.ops->owns_notification||!v->m->main.ops->owns_notification(v->m->main.ops->ctx,&v->m->main,i,i->notification_receipt)||
   !p->ops->owns_notification_flags(p->ops->ctx,&v->m->main))return false;
 /* #2265 actual NotificationSelectionItem.Render only active if original
  * source !Disabled && HasNotification, after text. Same independent
  * actual source native Animator lease from original constructor. */
 if(!i->enabled||!i->has_notification)return true;
 MarvelNativeMainNotification*a=v->native->notifications;
 if(i->source_index!=2||i->control!=v->m->main.main_selection->id||a->item!=i||!a->initialized||
    a->lease.lease!=i->notification_receipt||!a->lease.view||a->animator.set!=a->lease.view||!a->animator.visible)return false;
 float w=size.width;if(v->align==1)w=0;else if(v->align==2)w=(float)(int32_t)(w*.5f);
 return p->ops->draw_actual_animator(p->ops->ctx,p,&a->animator,&a->lease,x+w+5.f,y-10.f,0xffffffffu,0.f);
}
bool marvel_product_main_selection_post_children(void*u,const MarvelNativeMenuControl*n,float x,float y,float z){
 MarvelProductMainSelectionRender*p=u;SelectionView v={0};
 if(!retained(p,n,&v)||p->pending!=n||p->frame!=v.native->overlays->render->renderer.outer_visit||x!=n->x||y!=n->y||!isfinite(z)||
   !p->ops->owns_occurrence(p->ops->ctx,p,n,false))return false;
 MarvelProductMenuSelectionOwner*s=v.selection;MarvelProductMainMenuItem*i=v.item[s->selected];
 /* #15439 source cursor pose after genuine base children; non-dropdown,
  * no source scroll arrows/thumb or off-cursor assets. CursorDrawnOver
  * authored false; source RenderCursor before actual ordered item draws. */
 s->cursor_position[0]=(s->source_cursor_offset_x+n->x)+i->position[0];
 s->cursor_position[1]=(v.cursor_y+n->y)+i->position[1];s->cursor_position_set=true;
 if(!draw_cursor(p,&v))return false;
 int32_t shown=0;
 for(size_t j=(size_t)s->base_position;j<v.count&&shown<v.shown;j++){
  if(v.item[j]->hidden)continue;
  if(!draw_item(p,&v,n,(unsigned)j,z))return false;
  ++shown;
 }
 p->pending=NULL;p->frame=0;return true;
}
