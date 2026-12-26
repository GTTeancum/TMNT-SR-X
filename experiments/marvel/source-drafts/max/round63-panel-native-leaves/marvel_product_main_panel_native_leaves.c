#include "marvel_product_main_panel_native_leaves.h"
#include <math.h>
static bool retained(const MarvelProductNativeMainServices*n,const MarvelProductMainStoryPanel*p){
 if(!n||!p||!p->prepared||!p->active||p->failed||!p->story||!p->story->prepared||p->story->failed||
    !p->story->title||p->story->title->main!=n||p->story->title!=n->title_input||
    !n->prepared||n->failed||!n->main||!n->main->entered||n->main->failed||!n->overlays||
    !n->overlays->prepared||n->overlays->failed||!n->router||!n->router->outer||
    !n->router->app||!p->story->postboot||p->story->postboot->app!=n->router->app||
    !p->story->postboot->bound||p->story->postboot->main_only)return false;
 MarvelProductNativeOverlayMenu*r=&n->overlays->registered_main;MarvelProductMainBootOwner*m=n->main;
 return r->main_owner==m&&r->tree==&m->tree&&r->controls.tree==&m->tree&&r->presenter.tree==&m->tree&&
   r->presenter.ready&&!r->presenter.failed&&m->menu.tree==&m->tree&&
   p->right==m->main.right_panel&&p->right&&p->right->ordinal<m->tree.count&&
   p->right==m->tree.node+p->right->ordinal&&m->menu.art&&m->menu.art->owns_control(m->menu.art->ctx,p->right);
}
bool marvel_product_main_panel_native_active_buttons(void*u,const MarvelProductMainStoryPanel*p,unsigned mask){
 MarvelProductNativeMainServices*n=u;
 /* Original #1877 Enter invokes #1846(true) only after source Focus clear.
  * #14611 direct setter writes mask then _layoutDirty=true, no Refresh.
  * Do not dispatch input or render. Actual ButtonDisplay.Render owns later
  * refresh when source reaches it. No arbitrary masks or state changes. */
 if(!retained(n,p)||!p->changing||p->entered||!p->change_visit||mask!=33||
    n->main->menu.focus||!marvel_product_main_story_source_owns_section_fixed(p->story,p->change_visit,MARVEL_MAIN_SLIDE))return false;
 n->main->menu.button.active=mask;n->main->menu.button.layout_dirty=true;return true;
}
bool marvel_product_main_panel_native_width(void*u,const MarvelProductMainStoryPanel*p,const MarvelFrontendPresentedControl*c,float*out){
 MarvelProductNativeMainServices*n=u;
 if(!out||!retained(n,p)||!c||!p->entered||p->exited||p->changing||p->next!=MARVEL_MAIN_MENU||
    !marvel_product_main_story_source_owns_section_fixed(p->story,n->router->outer->fixed,MARVEL_MAIN_SLIDE))return false;
 MarvelProductMenuPresenterOwner*r=&n->overlays->registered_main.presenter;
 if(c!=r->presenter.nodes+p->right->ordinal||c->node!=p->right||!r->reset_visits[p->right->ordinal]||
    !c->source_transform_reset||!c->ready||!c->animated||!c->animation.view||!c->animation.view->hdr||
    !c->animation.view->frames||c->animator.set!=c->animation.view||c->scale!=1.f||
    c->source_rotation!=0.f||c->source_vertical_flip||c->flip||
    !isfinite(p->right->x)||!isfinite(p->right->y)||
    !marvel_cooked_string_equals(c->source_anim,"Animations\\Menu\\Panel\\Panel")||
    c->animator.anim<0||animFind(c->animation.view,"Panelbgr")!=c->animator.anim||
    !marvel_product_frontend_anim_owns(n->main->globals->frontend,c->source_anim,&c->animation))return false;
 uint32_t f=animatorFrame(&c->animator);
 if(f>=c->animation.view->hdr->frameCount||c->animation.view->frames[f].rectW<=0)return false;
 /* #16915/#16916/#16938/#12488: scale=1 && rotation=0 bypasses
  * transformed-corners branch. Horizontal/vertical flip only rewrite
  * X/Y and Position2D translation only adds integer X/Y. Width remains
  * exact original source Frame.Rect.Width independent of texture padding.
  * This source bridge supports only current identity-transform Panelbgr. */
 *out=(float)c->animation.view->frames[f].rectW;return true;
}
