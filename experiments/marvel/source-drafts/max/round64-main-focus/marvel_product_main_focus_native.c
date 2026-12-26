#include "marvel_product_main_focus_native.h"
#include "marvel_original_main_focus_position.h"
#include <math.h>
static const MarvelFrontendField*field(const MarvelNativeMenuControl*n,const char*k,MarvelFrontendFieldKind t,unsigned count){
 const MarvelFrontendField*f=marvel_cooked_frontend_field(n->typed,n->ordinal,k);
 return f&&f->kind==t&&f->count==count?f:NULL;
}
static bool no_scroll(const MarvelProductMenuSelectionOwner*s,const MarvelNativeMenuControl*n){
 const MarvelFrontendField*raw=field(n,"ScrollArrowPath",MARVEL_FRONTEND_STRING,1),*anim=field(n,"ScrollArrowAnimationPath",MARVEL_FRONTEND_STRING,1);
 return raw&&!raw->value.text.size&&anim&&!anim->value.text.size&&!s->anim[2].lease.view&&!s->anim[3].lease.view;
}
static bool refresh(MarvelProductMainBootOwner*m,MarvelProductMenuSelectionOwner*s,MarvelNativeMenuControl*n){
 const MarvelFrontendField*offset=field(n,"Offset",MARVEL_FRONTEND_F32,2),*arrow=field(n,"ArrowOffset",MARVEL_FRONTEND_F32,2),
 *cursor=field(n,"CursorOffset",MARVEL_FRONTEND_F32,2),*max=field(n,"MaxShownItems",MARVEL_FRONTEND_I32,1),*dropdown=field(n,"DropdownMode",MARVEL_FRONTEND_FLAG,1);
 if(!offset||!arrow||!cursor||!max||!dropdown||dropdown->value.flag||!no_scroll(s,n)||!s->anim[0].lease.view||!s->anim[0].initialized)return false;
 MarvelProductMainMenuItem*item[MARVEL_MAIN_DYNAMIC_ITEMS];bool hidden[MARVEL_MAIN_DYNAMIC_ITEMS];size_t count=0;
 for(size_t i=0;i<m->main.count;i++){
  MarvelProductMainMenuItem*q=m->main.items+i;if(q->control!=n->id)continue;
  if(!q->id||count==MARVEL_MAIN_DYNAMIC_ITEMS||q->source_index!=count)return false;
  for(size_t j=0;j<count;j++)if(item[j]->id==q->id)return false;
  item[count]=q;hidden[count++]=q->hidden;
 }
 if(!count||count!=(n==m->main.main_selection?m->main.main_count:m->main.story_count))return false;
 MarvelOriginalMainFocusPosition pos={0};float position[2]={n->x,n->y};
 if(!marvel_original_main_focus_position(hidden,count,s->base_position,s->selected,max->value.i[0],offset->value.f,arrow->value.f,cursor->value.f,position,&pos))return false;
 /* #15442 actual SelectionItem.Position2D setter each original item,
  * actual scroll arrow positions and actual retained cursor local pose. */
 for(size_t i=0;i<count;i++){item[i]->position[0]=pos.items[i][0];item[i]->position[1]=pos.items[i][1];}
 for(unsigned k=0;k<2;k++){s->arrow_up[k]=pos.arrow_up[k];s->arrow_down[k]=pos.arrow_down[k];s->cursor_position[k]=pos.cursor[k];}
 s->cursor_position_set=true;return true;
}
bool marvel_product_main_focus_native_clear(void*u,const MarvelProductMainStoryPanel*p){
 MarvelProductNativeMainServices*n=u;
 if(!n||!p||!p->prepared||!p->active||!p->changing||p->entered||p->failed||!p->change_visit||
    !p->story||!p->story->title||p->story->title->main!=n||p->story->title!=n->title_input||
    !n->prepared||n->failed||!n->main||!n->overlays||!n->overlays->prepared||n->overlays->failed||
    !n->router||!n->router->outer||!p->ops||!p->ops->owns_actual_fsm_event||
    !marvel_product_main_story_source_owns_section_fixed(p->story,p->change_visit,MARVEL_MAIN_SLIDE)||
    !p->ops->owns_actual_fsm_event(p->ops->ctx,p,MARVEL_MAIN_PANEL_ENTER,p->change_visit,n->router->outer->fixed_dt))return false;
 MarvelProductMainBootOwner*m=n->main;MarvelProductMenuContext*g=&m->menu;
 MarvelProductNativeOverlayMenu*r=&n->overlays->registered_main;
 if(r->main_owner!=m||r->tree!=&m->tree||r->controls.tree!=&m->tree||g->tree!=&m->tree||
    !r->controls.prepared||r->controls.failed||!g->initialized||g->failed)return false;
 /* #14006 when old object equals new NULL, exact no-op (no Action reset). */
 if(!g->focus)return true;
 MarvelNativeMenuControl*c=p->previous==MARVEL_MAIN_MENU?m->main.main_selection:
    p->previous==MARVEL_MAIN_STORY?m->main.story_selection:NULL;
 if(!c||c->id!=g->focus||c->ordinal>=m->tree.count||c->ordinal>=r->controls.capacity||c!=m->tree.node+c->ordinal||
    !marvel_cooked_string_equals(c->source->base.reader_name,"ParisSerializer.GameSelectionMenuControlReadWriter")||
    !g->art||!g->art->owns_control(g->art->ctx,c))return false;
 MarvelProductMenuControlRuntimeRow*q=r->controls.row+c->ordinal;MarvelProductMenuControlState*f=g->controls+c->ordinal;
 MarvelProductMenuSelectionOwner*s=q->selection;
 if(q->node!=c||!q->has_focus||f->control!=c||!f->has_focus||!s||s->tree!=&m->tree||s->control!=c||
    !marvel_product_menu_selection_owns(s,true)||s->focus_refresh_visits==UINT32_MAX)return false;
 /* Original #15337 virtual SelectionMenuControl.set_IsMenuFocus(false):
  * original base backing false, then PreviousSelection=current, then
  * actual RefreshPositioning; #14006 stores new Focus only afterward. */
 q->has_focus=f->has_focus=false;s->previous_selection=s->selected;
 if(!refresh(m,s,c))return false;
 ++s->focus_refresh_visits;
 g->focus=0;g->just_switched_focus=true;
 /* Original actual Menu ActionSet.Reset, not all global actions or
  * held input; no extra poll and no action acceptance. */
 return marvel_source_input_registry_menu_set_reset(&m->globals->data->input);
}
