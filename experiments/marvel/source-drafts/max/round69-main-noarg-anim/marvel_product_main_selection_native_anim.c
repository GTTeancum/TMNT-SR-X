#include "marvel_product_main_selection_native_anim.h"
#include "anim.h"
#include <math.h>
#define B(s) (MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1}
bool marvel_product_main_selection_native_anim(void*u,const MarvelProductMainSelectionRender*p,const Animator*a,const MarvelFrontendAnimLease*l,float x,float y,uint32_t color,float source_priority){
 MarvelProductNativeMainServices*n=u;
 if(!n||!p||!p->prepared||!p->ops||!p->pending||!p->frame||!a||!l||!p->story||!p->story->prepared||p->story->failed||
    !p->story->title||p->story->title->main!=n||n->title_input!=p->story->title||
    !p->story->postboot||!p->story->postboot->bound||p->story->postboot->main_only||
    !n->prepared||n->failed||!n->main||!n->main->entered||n->main->failed||!n->overlays||!n->overlays->prepared||n->overlays->failed||
    !n->router||n->router->app!=p->story->postboot->app||!n->router->app->handed_off||
    !isfinite(x)||!isfinite(y)||color!=0xffffffffu||source_priority!=0.f||
    !l->view||!l->view->hdr||l->view->hdr->version!=4||l->texture_variant!=0||a->set!=l->view||
    a->anim<0||!a->visible||animatorMarvelMessageFault(a))return false;
 MarvelProductMainBootOwner*m=n->main;MarvelProductNativeOverlayBoot*b=n->overlays;MarvelProductNativeOverlayMenu*r=&b->registered_main;
 MarvelProductBootRenderer*v=&b->render->renderer;const MarvelNativeMenuControl*c=p->pending;
 MarvelProductPostbootRegistrySnapshot snap={0};
 if((c!=m->main.main_selection&&c!=m->main.story_selection)||!c->visible||!c->live||c->ordinal>=m->tree.count||
    c!=m->tree.node+c->ordinal||r->main_owner!=m||r->controls.tree!=&m->tree||c->ordinal>=r->controls.capacity||
    !v->in_frame||!v->render_current||v->frame_context!=m->context||v->outer_visit!=p->frame||
    !v->original_context_targets||v->original_custom_pass||!v->context_target||
    (v->context_target!=v->post&&v->context_target!=v->display)||
    v->settings.logical_resolution[0]!=480.f||v->settings.logical_resolution[1]!=270.f||
    !marvel_product_boot_renderer_owns_current_draw(v,m->context)||
    !marvel_product_postboot_registry_read(&p->story->postboot->registry,&snap)||!snap.loaded||
    snap.kind!=MARVEL_NY_NATIVE_MAIN_MENU||snap.source.actual_source_object!=m||snap.source.context!=m->context||
    snap.source.ticket!=m->ticket||snap.source.generation!=m->globals->generation||snap.source.worker||snap.source.worker_alive||
    snap.source.loading||snap.source.loading_state!=5||snap.source.exiting||!snap.source.handed_off||
    !p->ops->owns_occurrence(p->ops->ctx,p,c,false))return false;
 MarvelCookedBytes key={0};const char*clip=NULL;MarvelNativeMainNotification*notification=NULL;
 const MarvelProductMenuSelectionOwner*s=r->controls.row[c->ordinal].selection;
 if(!s||s->control!=c||s->tree!=&m->tree||!marvel_product_menu_selection_owns(s,true))return false;
 if(a==&s->anim[0].animator&&l==&s->anim[0].lease){
  if(!s->source_ready||!s->cursor_position_set||x!=s->cursor_position[0]||y!=s->cursor_position[1]||
     !s->anim[0].initialized||!s->anim[0].id.size||!marvel_cooked_string_equals(s->anim[0].id,"Cursorarrow")||
     !marvel_cooked_string_equals(s->anim[0].path,"Animations\\Menu\\Common\\Cursor\\Cursor"))return false;
  key=s->anim[0].path;clip="Cursorarrow";
 }else{
  MarvelNativeMainNotification*q=n->notifications;const MarvelProductMainMenuItem*i=q->item;
  /* Original #2265 Main Extras notification, actual source alignment1:
   * right alignment width contribution zero, then (+5,-10). Other two
   * original independent notification owners belong to hidden Extras
   * section, not promoted into active Main/Story route. */
  if(c!=m->main.main_selection||a!=&q->animator||l!=&q->lease||!q->initialized||!q->metadata||
    !i||i->source_index!=2||i->control!=c->id||!i->id||i->type!=MARVEL_MAIN_NOTIFICATION_ITEM||
    !i->enabled||i->hidden||!i->has_notification||l->lease!=i->notification_receipt||
    x!=c->x+i->position[0]+5.f||y!=c->y+i->position[1]-10.f||
    !m->main.ops->owns_notification||!m->main.ops->owns_notification(m->main.ops->ctx,&m->main,i,i->notification_receipt)||
    !p->ops->owns_notification_flags(p->ops->ctx,&m->main))return false;
  key=B("Animations\\Menu\\Common\\Notification\\Notification");clip="Notification";notification=q;
 }
 MarvelProductFrontendContentOwner*f=m->globals->frontend;
 uint32_t frame=animatorFrame(a);
 if(!marvel_product_frontend_anim_owns(f,key,l)||animFind(l->view,clip)!=a->anim||
   frame>=l->view->hdr->frameCount||!marvel_product_frontend_anim_prepare_clip(f,l,(unsigned)a->anim))return false;
 /* Source notification Animator2d.SetPosition backing; same retained
  * original per-item native instance, not a shared frame cursor. */
 if(notification){notification->source_position[0]=x;notification->source_position[1]=y;notification->source_position_set=true;}
 return animDrawMarvelOriginalMenuFrame(l->view,(unsigned)a->anim,frame,x,y,source_priority);
}
