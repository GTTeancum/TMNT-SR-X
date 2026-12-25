#include "marvel_product_menu_selection_owner.h"
#include <string.h>
#include <math.h>
enum{CURSOR,OFF,UP,DOWN};
static bool fail(MarvelProductMenuSelectionOwner*p){if(p)p->failed=true;return false;}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||!memcmp(a.data,b.data,a.size));}
static const MarvelFrontendField *field(const MarvelNativeMenuControl*n,const char*k,MarvelFrontendFieldKind kind){
 const MarvelFrontendField*f=marvel_cooked_frontend_field(n->typed,n->ordinal,k);return f&&f->kind==kind?f:NULL;
}
static bool live(const MarvelProductMenuSelectionOwner*p){
 return p&&!p->failed&&p->constructed&&p->ops&&p->content&&p->content->prepared&&!p->content->failed&&p->tree&&p->control&&p->control->ordinal<p->tree->count&&p->control==p->tree->node+p->control->ordinal&&p->control->live;
}
static void empty(MarvelProductSelectionAnimator*a){a->animator=(Animator){.playSpeed=1,.visible=true,.marvelLoopingSound=-1};}
static bool acquire(MarvelProductMenuSelectionOwner*p,MarvelProductSelectionAnimator*a,MarvelCookedBytes path){
 if(!path.size){a->path=path;return true;}
 if(!path.data||!marvel_product_frontend_anim_acquire(p->content,path,(MarvelCookedBytes){0},0,&a->lease)||!a->lease.view||
 !marvel_product_frontend_anim_owns(p->content,path,&a->lease))return false;
 a->path=path;animatorInit(&a->animator,a->lease.view);
 const AnimMarvelMessageOps*m=p->ops->animator_messages(p->ops->ctx,p->control,&a->lease,&a->animator);
 if(!m||!animatorBindMarvelMessages(&a->animator,m)||!animatorRequireMarvelClip(&a->animator,0))return false;
 /* Actual original AnimationSetPath setter suspends audio and performs
  * actual first-frame source messages. Preserve those messages and restore. */
 a->animator.audioOff=true;animatorSetData(&a->animator,a->lease.view);a->animator.audioOff=false;
 return !animatorMarvelMessageFault(&a->animator);
}
static bool replace(MarvelProductMenuSelectionOwner*p,MarvelProductSelectionAnimator*a,MarvelCookedBytes path){
 if(a->lease.view&&same(path,a->path)){
  a->animator.audioOff=true;animatorSetData(&a->animator,a->lease.view);a->animator.audioOff=false;
  return !animatorMarvelMessageFault(&a->animator);
 }
 /* Actual setter with empty path keeps old AnimationData; scoped source
  * assets here always provide a nonempty cursor replacement. Reject an
  * unsupported empty replacement rather than silently discard data. */
 if(a->lease.view&&!path.size)return false;
 if(a->lease.view){if(!marvel_product_frontend_anim_release(p->content,&a->lease))return false;memset(&a->lease,0,sizeof a->lease);}
 return acquire(p,a,path);
}
bool marvel_product_menu_selection_construct(MarvelProductMenuSelectionOwner*p,const MarvelProductMenuSelectionOps*o,MarvelProductGlobalServices*g,const MarvelNativeMenuTree*t,const MarvelNativeMenuControl*n){
 if(!p||p->constructed||p->failed||!o||!o->owns_constructor||!o->owns_control_visit||!o->animator_messages||!o->reset_actual_selection||!g||!g->frontend||!t||!t->constructing_source||t->live||!n||n->ordinal!=t->source_constructed||n!=t->node+n->ordinal||
 !marvel_cooked_string_equals(n->source->base.reader_name,"ParisSerializer.GameSelectionMenuControlReadWriter")||!o->owns_constructor(o->ctx,t,n))return false;
 const MarvelFrontendField*c=field(n,"CursorAnim",MARVEL_FRONTEND_STRING),*off=field(n,"OffCursorAnim",MARVEL_FRONTEND_STRING),*scroll=field(n,"ScrollArrowAnimationPath",MARVEL_FRONTEND_STRING),
 *ci=field(n,"CursorAnimID",MARVEL_FRONTEND_ANIMATION),*oi=field(n,"OffCursorAnimID",MARVEL_FRONTEND_ANIMATION),*ui=field(n,"ScrollUpAnimID",MARVEL_FRONTEND_ANIMATION),*di=field(n,"ScrollDownAnimID",MARVEL_FRONTEND_ANIMATION),
 *sp=field(n,"ScrollArrowPath",MARVEL_FRONTEND_STRING),*th=field(n,"ScrollThumbPath",MARVEL_FRONTEND_STRING);
 if(!c||!off||!scroll||!ci||!oi||!ui||!di||!sp||!th||sp->value.text.size||th->value.text.size)return false;
 *p=(MarvelProductMenuSelectionOwner){.ops=o,.content=g->frontend,.tree=t,.control=n};
 for(unsigned i=0;i<4;i++)empty(p->anim+i);
 MarvelCookedBytes default_key={0},raw={0};
 /* Base constructor source default GameCursor before typed CursorAnim
  * setter. Its temporary draw view is truly released at replacement,
  * content-manager master retained under original ownership. */
 if(!marvel_cooked_boot_engine_cursor(g->engine,&default_key,&raw)||!default_key.size||!acquire(p,p->anim+CURSOR,default_key))return fail(p);
 p->anim[CURSOR].align_screen=true;p->anim[CURSOR].animator.visible=false;p->anim[OFF].animator.visible=false;
 if(!replace(p,p->anim+CURSOR,c->value.text)||!acquire(p,p->anim+OFF,off->value.text)||
 !acquire(p,p->anim+UP,scroll->value.text)||!acquire(p,p->anim+DOWN,scroll->value.text))return fail(p);
 p->anim[CURSOR].animator.visible=c->value.text.size!=0;p->anim[OFF].animator.visible=off->value.text.size!=0;
 p->anim[CURSOR].id=ci->value.text;p->anim[OFF].id=oi->value.text;p->anim[UP].id=ui->value.text;p->anim[DOWN].id=di->value.text;
 p->constructed=true;return true;
}
static bool anim_live(const MarvelProductMenuSelectionOwner*p,const MarvelProductSelectionAnimator*a){
 return a->path.size?(a->lease.view&&a->animator.set==a->lease.view&&!animatorMarvelMessageFault(&a->animator)&&marvel_product_frontend_anim_owns(p->content,a->path,&a->lease)):
        (!a->lease.view&&!a->animator.set);
}
bool marvel_product_menu_selection_init(MarvelProductMenuSelectionOwner*p){
 if(!live(p)||p->initialized||!p->tree->live||!p->ops->owns_control_visit(p->ops->ctx,p->control,false))return fail(p);
 for(unsigned i=0;i<4;i++){
  MarvelProductSelectionAnimator*a=p->anim+i;if(!anim_live(p,a))return fail(p);
  /* Original Animator.Init on Cursor and both scroll arrows always,
   * off-cursor only when authored nonempty. Metadata names are already
   * fully verified by actual retained product ContentManager. */
  if(i==OFF&&!a->path.size)continue;
  a->animator.visible=true;a->animator.reversed=false;a->animator.audioOff=false;a->initialized=true;
  if(a->path.size&&!marvel_product_frontend_anim_require_paged_metadata(p->content,a->path))return fail(p);
 }
 const MarvelNativeMenuControl*n=p->control;
 for(size_t i=n->ordinal+1;i<p->tree->count;i++){
  const MarvelNativeMenuControl*q=p->tree->node+i;
  if(q->parent==n->id&&marvel_cooked_string_equals(q->source->base.name,"Cursor")){
   if(p->cursor_child)return fail(p);p->cursor_child=q;p->cursor_child_id=q->id;
  }
 }
 if(p->cursor_child){
  const MarvelNativeMenuControl*q=p->cursor_child;
  p->cursor_child_offset[0]=n->x-q->x;p->cursor_child_offset[1]=n->y-q->y;
  if(marvel_cooked_string_equals(q->source->base.reader_name,"ParisSerializer.NinePatchControlReadWriter")){
   const MarvelFrontendField*f=field(n,"CursorOffset",MARVEL_FRONTEND_F32);
   if(!f||f->count!=2)return fail(p);p->cursor_ninepatch=true;
   p->cursor_icon_to_ninepatch[0]=f->value.f[0]-(q->x-n->x);
   p->cursor_icon_to_ninepatch[1]=f->value.f[1]-(q->y-n->y);
  }
 }
 p->initialized=true;return marvel_product_menu_selection_owns(p,false)||fail(p);
}
static bool lookup(const MarvelProductSelectionAnimator*a,MarvelCookedBytes id,int*out){
 if(!id.size){*out=-1;return true;}
 if(!a->lease.view||!id.data||id.size>=256)return false;
 char name[256];memcpy(name,id.data,id.size);name[id.size]=0;*out=animFind(a->lease.view,name);
 return *out>=0&&animatorRequireMarvelClip(&a->animator,(unsigned)*out);
}
static bool reset_anim(MarvelProductSelectionAnimator*a){if(a->lease.view)animatorReset(&a->animator);return !animatorMarvelMessageFault(&a->animator);}
bool marvel_product_menu_selection_reset(MarvelProductMenuSelectionOwner*p){
 if(!marvel_product_menu_selection_owns(p,false)||!p->ops->owns_control_visit(p->ops->ctx,p->control,true))return fail(p);
 if(!reset_anim(p->anim+CURSOR))return fail(p);
 /* Original ScrollDownAnimID source assigned to UP animator in Init,
  * so validity must resolve against the actual UP data even though
  * Reset sets the result on DOWN. */
 int k=-1;if(!lookup(p->anim+UP,p->anim[DOWN].id,&k))return fail(p);
 if(k>=0){if(!p->anim[DOWN].lease.view||!animatorRequireMarvelClip(&p->anim[DOWN].animator,(unsigned)k))return fail(p);animatorSetAnim(&p->anim[DOWN].animator,k);}
 if(!lookup(p->anim+UP,p->anim[UP].id,&k))return fail(p);if(k>=0)animatorSetAnim(&p->anim[UP].animator,k);
 if(!lookup(p->anim+CURSOR,p->anim[CURSOR].id,&k))return fail(p);if(k>=0)animatorSetAnim(&p->anim[CURSOR].animator,k);
 if(!reset_anim(p->anim+OFF)||!lookup(p->anim+OFF,p->anim[OFF].id,&k))return fail(p);if(k>=0)animatorSetAnim(&p->anim[OFF].animator,k);
 /* Actual source ResetSelection writes base/selected0, calls actual
  * Selection setter + RefreshPositioning with original mutable items,
  * then HasChanged=false. No selection acceptance occurs here. */
 if(!p->ops->reset_actual_selection(p->ops->ctx,p->control,&p->selected,&p->base_position))return fail(p);
 p->changed=false;p->scroll_visible=true;p->reset=true;return marvel_product_menu_selection_owns(p,true)||fail(p);
}
bool marvel_product_menu_selection_owns(const MarvelProductMenuSelectionOwner*p,bool reset){
 if(!live(p)||!p->initialized||(reset&&!p->reset))return false;
 for(unsigned i=0;i<4;i++)if(!anim_live(p,p->anim+i)||(i!=OFF&&!p->anim[i].initialized))return false;
 return !p->cursor_child||(p->cursor_child->id==p->cursor_child_id&&p->cursor_child->parent==p->control->id&&p->cursor_child->live);
}
bool marvel_product_menu_selection_tick(MarvelProductMenuSelectionOwner*p,float dt){
 if(!marvel_product_menu_selection_owns(p,true)||!isfinite(dt)||dt<0)return fail(p);
 p->changed=false;
 /* Source Selection.Tick always ticks Cursor and OffCursor after base
  * visible-child visits. Actual empty animator has no animation data. */
 for(unsigned i=CURSOR;i<=OFF;i++)if(p->anim[i].lease.view){animatorTick(&p->anim[i].animator,dt);if(animatorMarvelMessageFault(&p->anim[i].animator))return fail(p);}
 return true;
}
