#include "marvel_product_postboot_frontend_lifecycle.h"
#include "marvel_original_product_message_system.h"
#include "marvel_source_identity_time.h"
#include <string.h>
#include <stdlib.h>
#define T(x) "ParisSerializer." #x "ReadWriter"
static bool fail(MarvelProductPostbootFrontendLifecycle*o){if(o)o->failed=true;return false;}
static bool same(MarvelProductContentContext a,MarvelProductContentContext b){return a.manager==b.manager&&a.context==b.context&&a.global==b.global;}
static bool root(const MarvelProductPostbootFrontendLifecycle*o){
 return o&&o->prepared&&!o->failed&&o->source&&o->front&&o->front->prepared&&!o->front->failed&&o->front->binding&&o->front->binding->bound&&
   !o->front->binding->failed&&o->front->binding->app&&o->disc&&o->disc->postboot==&o->front->binding->registry&&
   o->front->binding->app->source&&o->front->binding->app->source->actual_message_system&&
   o->source->owns_actual_application(o->source->ctx,o->front->binding->app);
}
static bool phase(const MarvelProductPostbootFrontendLifecycle*o,unsigned p,const MarvelProductPostbootInfo*i){
 if(!root(o)||!i||i!=o->old||i!=o->front->info||i->kind!=o->front->kind||!i->loaded||!i->constructed||i->retired||
   !marvel_product_postboot_registry_owns_info(&o->front->binding->registry,i,p))return false;
 return p<5?i->object==o->front:!i->object;
}
bool marvel_product_postboot_frontend_lifecycle_prepare(MarvelProductPostbootFrontendLifecycle*o,MarvelProductPostbootFrontend*f,MarvelProductPostbootCharacterPanels*p,
 MarvelProductFrontendDiscProvider*d,MarvelProductMenuContextBinding*b,MarvelProductMenuTextureContent*textures,MarvelProductMenuPresenterOwner *const*presenter,MarvelProductMenuControlRuntime *const*controls,size_t count,
 const MarvelProductPostbootFrontendLifecycleSource*s){
 if(!o||o->prepared||!f||!f->prepared||f->failed||!f->binding||!f->binding->bound||!d||d->postboot!=&f->binding->registry||!b||!textures||!presenter||!controls||
   !s||!s->ctx||!s->owns_actual_application||!s->read_actual_old_frame||!s->owns_actual_old_frame||!s->uninit_actual_subtype_tail||
   !s->owns_actual_subtype_uninit||!s->owns_actual_local_native_set||!s->retire_actual_other_local_native||
   (f->kind==MARVEL_NY_NATIVE_MISSION_SELECT?(p||count!=1):
    (f->kind!=MARVEL_NY_NATIVE_CHARACTER_SELECT||!p||!p->prepared||p->owner!=f||p->disc!=d||count!=5)))return false;
 memset(o,0,sizeof *o);o->source=s;o->front=f;o->panels=p;o->disc=d;o->binding=b;
 o->local_textures=textures;o->tree_count=count;o->prepared=true;
 for(size_t j=0;j<count;j++){
  if(!presenter[j]||!controls[j])return fail(o);
  for(size_t k=0;k<j;k++)if(presenter[k]==presenter[j]||controls[k]==controls[j])return fail(o);
  MarvelNativeMenuTree*t=j?&p->panel[j-1].tree:&f->tree;
  o->trees[j].tree=t;o->trees[j].presenter=presenter[j];o->trees[j].controls=controls[j];
 }
 return root(o)||fail(o);
}
static bool supported(const MarvelNativeMenuControl*n){
 if(!n||!n->source)return false;
 const char*types[]={T(GroupControl),T(AnimatedObjectControl),T(ColoredBoxControl),T(MenuTextControl),T(FloatTextControl),T(ButtonControl),T(DialogControl),
  T(GameSelectionMenuControl),T(NinePatchControl),T(RenderStepControl),T(MultiDirectionSelectionMenuControl),T(SubMenuControl)};
 for(size_t j=0;j<sizeof types/sizeof types[0];j++)if(marvel_cooked_string_equals(n->source->base.reader_name,types[j]))return true;
 return false;
}
static bool loaded_tree(MarvelProductPostbootFrontendLifecycle*o,size_t j){
 MarvelProductPostbootTreeRetirement*t=&o->trees[j];MarvelNativeMenuTree*n=t->tree;
 MarvelProductMenuPresenterOwner*p=t->presenter;MarvelProductMenuControlRuntime*c=t->controls;
 const MarvelNativeMenuArtOps*a=j?o->panels->panel[j-1].art:o->front->menu.art;
 size_t expected=j?18:(o->front->kind==MARVEL_NY_NATIVE_MISSION_SELECT?92:39);
 const MarvelFrontendMenu*typed=j?&o->panels->panel[j-1].typed:&o->front->typed;
 const MarvelFrontendNode*nodes=j?o->panels->panel[j-1].nodes:o->front->nodes;
 const MarvelFrontendField*fields=j?o->panels->panel[j-1].fields:o->front->fields;
 if(!nodes||!fields||typed->nodes!=nodes||typed->fields!=fields||n->typed!=typed)return false;
 if(!n||n->count!=expected||!n->live||n->failed||!n->source_initialized||!n->typed||
   !p->prepared||p->failed||!p->ready||p->tree!=n||p->content!=o->disc->frontend||a!=&p->art||
   !p->presenter.ready||p->presenter.failed||p->presenter.tree!=n||
   !c->prepared||c->failed||c->tree!=n||c->presenter!=p||c->globals!=o->front->binding->app->globals||!c->row||c->capacity<n->count||
   c->textures!=o->local_textures||!marvel_product_frontend_disc_owns_postboot_menu(o->disc,o->old,n->content_owner,n->typed))return false;
 for(size_t i=0;i<n->count;i++){
  MarvelNativeMenuControl*q=n->node+i;MarvelProductMenuControlRuntimeRow*r=c->row+i;
  if(!q->live||q->ordinal!=i||q->typed!=n->typed||q->source!=n->typed->nodes+i||q->menu!=n->id||!supported(q)||
     r->node!=q||!r->constructed||!r->initialized||!r->derived||!p->constructed[i]||!p->base[i]||!p->derived[i]||
     p->presenter.nodes[i].node!=q||!p->presenter.nodes[i].ready||
     (r->dialog&&r->dialog->node!=q)||(r->selection&&(r->selection->control!=q||r->selection->tree!=n)))return false;
  if(j==0&&(o->front->menu.controls[i].control!=q||!o->front->menu.controls[i].initialized))return false;
 }
 return true;
}
static bool empty_local_texture(const MarvelProductMenuTextureContent*t){
 return t&&!t->prepared&&!t->failed&&!t->global_lifetime&&!t->global&&!t->context.context&&!t->context.manager&&!t->context.global&&
  !t->textures.prepared&&!t->textures.generation&&!t->textures.loaded_count&&!t->raw.ready&&!t->raw.rows&&!t->raw.key_index&&!t->raw.capacity&&!t->raw.count&&!t->raw.loaded&&!t->raw.source_bytes&&!t->raw.generation;
}
static bool content_join(MarvelProductPostbootFrontendLifecycle*o,const MarvelProductPostbootInfo*i){
 if(!root(o)||!i||!i->content_object||o->old||i!=o->front->info||i->object!=o->front||
   !marvel_product_postboot_registry_owns_info(&o->front->binding->registry,i,3)||!marvel_product_frontend_disc_owns_postboot_content(o->disc,i))return false;
 o->old=i;
 const MarvelProductFrontendDiscContext*r=i->content_object;
 o->content=r->source;
 if(r->postboot_record!=i||o->content.global||o->content.context!=i->context||o->content.manager!=i->content||
   !o->front->menu.initialized||o->front->menu.tree!=&o->front->tree||!o->front->menu.state_count||
   o->binding->menu!=&o->front->menu||o->binding->presenter!=o->trees[0].presenter||o->binding->controls!=o->trees[0].controls||
   o->binding->globals!=o->front->binding->app->globals||!o->binding->prepared||o->binding->failed||
   (!empty_local_texture(o->local_textures)&&(!o->local_textures->prepared||o->local_textures->failed||o->local_textures->global_lifetime||
     o->local_textures->global!=o->disc->frontend||!same(o->local_textures->context,o->content))))return false;
 if(o->panels&&!marvel_product_postboot_character_panels_owns(o->panels,true,true))return false;
 for(size_t j=0;j<o->tree_count;j++)if(!loaded_tree(o,j))return false;
 /* Exact typed owner set. No unregistered source-loaded GameMenu
  * objects may be detached by a guessed tree census. */
 size_t matching=0;
 for(size_t j=0;j<o->disc->postboot_contexts_used;j++){
  const MarvelProductPostbootDiscContext*z=&o->disc->postboot_contexts[j];
  if(&z->cache!=r)continue;
  if(z->menu_count!=o->tree_count||z->menu_index.count!=z->menu_count)return false;
  for(size_t k=0;k<z->menu_count;k++){
   const MarvelProductPostbootMenuRead*m=z->menus+k;size_t count=0;
   if(m->owner.global)return false;
   for(size_t h=0;h<o->tree_count;h++)if(o->trees[h].tree->content_owner==m->identity&&o->trees[h].tree->typed==m->typed)count++;
   if(count!=1)return false;
  }
  ++matching;
 }
 return matching==1;
}
bool marvel_product_postboot_frontend_lifecycle_owns_base_visit(void*u,uint64_t id,MarvelNYNativeContextKind kind,unsigned v){
 MarvelProductPostbootFrontendLifecycle*o=u;
 return o&&o->base_live&&phase(o,3,o->old)&&id==o->old->context&&kind==o->front->kind&&v==3&&!o->old->base_uninit;
}
bool marvel_product_postboot_frontend_lifecycle_owns_channel255(const MarvelProductPostbootFrontendLifecycle*o,uint64_t manager,unsigned v){
 return o&&v==255&&o->base_live&&phase(o,3,o->old)&&!o->old->base_uninit&&o->front->binding->app->globals->local&&
   o->front->binding->app->globals->local->network&&manager==o->front->binding->app->globals->local->network->manager;
}
bool marvel_product_postboot_frontend_lifecycle_set_channel255(void*u,uint64_t id,MarvelNYNativeContextKind kind){
 MarvelProductPostbootFrontendLifecycle*o=u;
 if(!marvel_product_postboot_frontend_lifecycle_owns_base_visit(o,id,kind,3)||!o->front->binding->app->globals->local)return false;
 MarvelProductLocalNetwork*n=o->front->binding->app->globals->local->network;
 return n&&marvel_product_postboot_frontend_lifecycle_owns_channel255(o,n->manager,255)&&marvel_product_local_network_set_channel(n,255);
}
static bool unlink_subject(void*u,const void*object,uint64_t id){
 MarvelProductPostbootFrontendLifecycle*o=u;const MarvelNativeMenuControl*n=object;
 return o&&o->active_control==n&&o->active_row&&o->active_row->control==n&&o->active_row->allocation==id&&
   n&&n->id==id&&o->unlink_phase>=1&&o->unlink_phase<=2&&o->active_row->unlink_visits+1==o->unlink_phase&&phase(o,3,o->old)&&o->old->base_uninit==1;
}
static bool uninit_tree(MarvelProductPostbootFrontendLifecycle*,size_t);
static bool uninit_node(MarvelProductPostbootFrontendLifecycle*o,size_t j,size_t i){
 MarvelProductPostbootTreeRetirement*t=&o->trees[j];MarvelNativeMenuControl*n=t->tree->node+i;
 MarvelProductMenuControlRuntimeRow*r=t->controls->row+i;MarvelProductPostbootControlRetirement*x=t->rows+i;
 if(!phase(o,3,o->old)||i>=t->tree->count||o->active_control||!supported(n)||!n->live||r->node!=n||!r->initialized||!r->derived||x->control)return false;
 x->control=n;x->allocation=n->id;o->active_control=n;o->active_row=x;o->unlink_phase=1;
 MarvelOriginalProductMessageSystem*bus=o->front->binding->app->source->actual_message_system;
 /* #14082 -> #9480 -> ParisObject.Uninit, source two UnlinkAll calls,
  * real nonpool disposed transition, original local time, Map=null.
  * Source native controls have no Scene/Creator membership. */
 if(!marvel_original_product_messages_unlink_all(bus,n,n->id,true,o,unlink_subject))return false;
 ++x->unlink_visits;r->initialized=false;if(!j)o->front->menu.controls[i].initialized=false;x->uninitialized=true;
 x->disposed=true;o->unlink_phase=2;
 if(!marvel_original_product_messages_unlink_all(bus,n,n->id,true,o,unlink_subject))return false;
 ++x->unlink_visits;
 if(!marvel_source_local_datetime_ticks(NULL,&x->disposed_time)||x->disposed_time<=0)return false;
 o->active_control=NULL;o->active_row=NULL;o->unlink_phase=0;++t->done;
 for(size_t k=i+1;k<t->tree->count;k++)if(t->tree->node[k].parent==n->id&&!uninit_node(o,j,k))return false;
 /* #14412 inherited MenuObject.Uninit, then retained GameMenu.Uninit.
  * Source dictionary ForceReload did not dispose these prior child
  * instances. Each exact physical panel parent owns its old tree. */
 if(marvel_cooked_string_equals(n->source->base.reader_name,T(SubMenuControl))){
  if(j||!o->panels)return false;
  for(size_t k=0;k<4;k++)if(o->panels->panel[k].parent==n){
   MarvelProductCharacterPanelMenu*m=&o->panels->panel[k];
   return m->initialized&&o->panels->ops->owns_actual_submenu(o->panels->ops->ctx,n,&m->tree)&&uninit_tree(o,k+1);
  }
  return false;
 }
 return true;
}
static bool uninit_tree(MarvelProductPostbootFrontendLifecycle*o,size_t j){
 MarvelProductPostbootTreeRetirement*t=&o->trees[j];if(t->done)return false;
 for(size_t i=0;i<t->tree->count;i++)if(!t->tree->node[i].parent&&!uninit_node(o,j,i))return false;
 return t->done==t->tree->count;
}
static bool census(MarvelProductPostbootFrontendLifecycle*,bool);
bool marvel_product_postboot_frontend_lifecycle_uninit(void*u,const MarvelProductPostbootInfo*i){
 MarvelProductPostbootFrontendLifecycle*o=u;
 if(!o||o->uninit_complete||o->base_live||!content_join(o,i)||!phase(o,3,i)||i->base_uninit||
   !o->source->read_actual_old_frame(o->source->ctx,i,&o->frame)||!o->frame||!o->source->owns_actual_old_frame(o->source->ctx,i,o->frame)||!census(o,false))return fail(o);
 o->base_live=true;bool ok=marvel_product_postboot_registry_base_visit(&o->front->binding->registry,i->context,i->kind,3);o->base_live=false;
 if(!ok||i->base_uninit!=1)return fail(o);
 MarvelProductMenuContext*m=&o->front->menu;
 m->state=255;m->state_count=0;memset(m->states,0,sizeof m->states);
 memset(o->binding->delegates,0,sizeof o->binding->delegates);memset(o->binding->delegate_name,0,sizeof o->binding->delegate_name);
 if(!uninit_tree(o,0))return fail(o);
 for(size_t j=0;j<o->tree_count;j++)if(o->trees[j].done!=o->trees[j].tree->count)return fail(o);
 m->tree=NULL; /* exact source MenuContext.Uninit clears GameMenu after recursive Uninit */
 o->tail_live=true;
 ok=o->source->uninit_actual_subtype_tail(o->source->ctx,o)&&o->source->owns_actual_subtype_uninit(o->source->ctx,o);
 o->tail_live=false;
 if(!ok)return fail(o);
 o->uninit_complete=true;return true;
}
static bool add_lease(MarvelProductPostbootFrontendLifecycle*o,const MarvelFrontendAnimLease*l,size_t*at,bool repeat){
 if(!l->lease)return !l->view;
 MarvelProductFrontendContentOwner*f=o->disc->frontend;size_t n=0;
 if(!l->view||*at>=sizeof o->leases/sizeof o->leases[0])return false;
 for(size_t j=0;j<*at;j++)if(o->leases[j]==l->lease)return false;
 for(size_t j=0;j<f->lease_count;j++){
  const MarvelProductFrontendLeaseRecord*r=f->leases+j;
  if(r->live&&same(r->consumer,o->content)&&r->lease.lease==l->lease&&r->lease.view==l->view&&r->lease.resource==l->resource&&
    r->lease.source_generation==l->source_generation&&r->lease.texture_variant==l->texture_variant&&r->lease.palette==l->palette)++n;
 }
 if(n!=1)return false;
 if(repeat){if(*at>=o->lease_count||o->leases[*at]!=l->lease)return false;}
 else o->leases[*at]=l->lease;
 ++*at;return true;
}
static bool census(MarvelProductPostbootFrontendLifecycle*o,bool repeat){
 MarvelProductFrontendContentOwner*f=o->disc->frontend;
 if(!marvel_product_frontend_disc_lock(o->disc))return false;bool ok=false;size_t at=0;
 for(size_t j=0;j<o->tree_count;j++){
  MarvelProductPostbootTreeRetirement*t=&o->trees[j];
  for(size_t i=0;i<t->tree->count;i++){
   MarvelProductMenuControlRuntimeRow*q=t->controls->row+i;MarvelFrontendPresentedControl*p=t->presenter->presenter.nodes+i;
   if(repeat?(!t->rows[i].disposed||!t->rows[i].uninitialized||q->initialized):!q->initialized)goto out;
   if(!add_lease(o,&p->animation,&at,repeat))goto out;
   if(q->selection)for(size_t k=0;k<4;k++)if(!add_lease(o,&q->selection->anim[k].lease,&at,repeat))goto out;
  }
 }
 size_t actual=0;for(size_t j=0;j<f->lease_count;j++)if(f->leases[j].live&&same(f->leases[j].consumer,o->content))++actual;
 /* Preflight all actual native leases before first virtual Uninit.
  * Unknown dynamic preview/control consumers require a direct owner;
  * never destroy original source current context to see a later mismatch. */
 if(actual!=at||(repeat&&at!=o->lease_count))goto out;
 if(!repeat)o->lease_count=at;
 ok=true;
out:return marvel_product_frontend_disc_unlock(o->disc)&&ok;
}
static bool collect_and_detach(MarvelProductPostbootFrontendLifecycle*o){
 if(!census(o,true)||!marvel_product_frontend_disc_lock(o->disc))return false;
 for(size_t j=0;j<o->tree_count;j++){
  MarvelProductPostbootTreeRetirement*t=&o->trees[j];
  for(size_t i=0;i<t->tree->count;i++){
   MarvelProductMenuControlRuntimeRow*q=t->controls->row+i;MarvelFrontendPresentedControl*p=t->presenter->presenter.nodes+i;
   memset(&p->animator,0,sizeof p->animator);p->animation=(MarvelFrontendAnimLease){0};p->source_anim=(MarvelCookedBytes){0};p->animated=p->ready=false;
   if(q->selection){for(size_t k=0;k<4;k++){memset(&q->selection->anim[k].animator,0,sizeof q->selection->anim[k].animator);q->selection->anim[k].lease=(MarvelFrontendAnimLease){0};q->selection->anim[k].path=(MarvelCookedBytes){0};q->selection->anim[k].id=(MarvelCookedBytes){0};q->selection->anim[k].initialized=false;}q->selection->initialized=false;}
   q->nine=NULL;q->nine_owner=NULL;
   if(q->dialog){marvel_native_dialog_ordinary_release(&q->dialog->plan);free(q->dialog->text);q->dialog->text=NULL;q->dialog->text_size=0;q->dialog->initialized=false;}
   q->derived=false;t->tree->node[i].live=false;
  }
  t->presenter->presenter.ready=false;t->presenter->ready=false;t->tree->live=false;t->tree->source_initialized=false;
  if(j){o->panels->panel[j-1].initialized=false;}
 }
 o->front->menu.initialized=false;
 return marvel_product_frontend_disc_unlock(o->disc);
}
bool marvel_product_postboot_frontend_lifecycle_dispose(void*u,const MarvelProductPostbootInfo*i){
 MarvelProductPostbootFrontendLifecycle*o=u;
 if(!phase(o,4,i)||!o->uninit_complete||o->disposed||i->base_uninit!=1||!o->source->owns_actual_subtype_uninit(o->source->ctx,o)||
   !o->source->owns_actual_old_frame(o->source->ctx,i,o->frame))return fail(o);
 /* Context.Dispose #19968 invokes virtual Dispose(true) #19969 literal
  * return. Native borrowed references detached only afterward. */
 o->disposed=true;if(!collect_and_detach(o))return fail(o);o->consumers_detached=true;return true;
}
bool marvel_product_postboot_frontend_lifecycle_owns_detached(void*u,const MarvelProductPostbootInfo*i,uint64_t frame){
 MarvelProductPostbootFrontendLifecycle*o=u;
 return phase(o,5,i)&&o->uninit_complete&&o->disposed&&o->consumers_detached&&!o->content_unloaded&&frame==o->frame&&frame&&
   o->source->owns_actual_subtype_uninit(o->source->ctx,o)&&o->source->owns_actual_old_frame(o->source->ctx,i,frame);
}
bool marvel_product_postboot_frontend_lifecycle_owns_content_retirement(void*u,const MarvelProductContentContext*c,const MarvelRetainedAnimAsset*a){
 MarvelProductPostbootFrontendLifecycle*o=u;
 if(!root(o)||!c||!same(*c,o->content)||!marvel_product_postboot_frontend_lifecycle_owns_detached(o,o->old,o->frame))return false;
 MarvelProductFrontendContentOwner*f=o->disc->frontend;
 for(size_t j=0;j<f->lease_count;j++)if(f->leases[j].live&&same(f->leases[j].consumer,o->content))return false;
 return !a||(!a->active_views&&(a->paged?marvel_retained_anim_owns_paged(f->master,a):marvel_retained_anim_owns(f->master,a)));
}
static bool local_native(void*u,const MarvelProductPostbootInfo*i,uint64_t frame){
 MarvelProductPostbootFrontendLifecycle*o=u;
 if(!marvel_product_postboot_frontend_lifecycle_owns_detached(o,i,frame)||!o->source->owns_actual_local_native_set(o->source->ctx,o))return false;
 MarvelProductMenuTextureContent*t=o->local_textures;
 bool ok=empty_local_texture(t)||(t->prepared&&same(t->context,o->content)&&marvel_product_menu_texture_retire(t,frame));
 return ok&&o->source->retire_actual_other_local_native(o->source->ctx,o,frame);
}
bool marvel_product_postboot_frontend_lifecycle_unload(void*u,const MarvelProductPostbootInfo*i){
 MarvelProductPostbootFrontendLifecycle*o=u;
 if(!phase(o,5,i)||o->unloads||!marvel_product_frontend_disc_retire_postboot_content(o->disc,i,o->frame,o,marvel_product_postboot_frontend_lifecycle_owns_detached,local_native))return fail(o);
 o->content_unloaded=true;o->unloads=1;return true;
}
bool marvel_product_postboot_frontend_lifecycle_content_dispose(void*u,const MarvelProductPostbootInfo*i){
 MarvelProductPostbootFrontendLifecycle*o=u;
 if(!phase(o,6,i)||!o->content_unloaded||o->content_disposed||o->unloads!=1||!marvel_product_frontend_disc_dispose_postboot_content(o->disc,i))return fail(o);
 /* Actual known controls allocated these rows, dialog/selection leaf
  * sidecars and root typed arrays in their source ctor adapters. Source
  * Context is disposed and cache now empty. Retain only historical
  * physical identity receipts, not dangling borrowed source strings. */
 for(size_t j=0;j<o->tree_count;j++){
  MarvelProductPostbootTreeRetirement*t=&o->trees[j];
  for(size_t k=0;k<t->tree->count;k++){
   MarvelProductMenuControlRuntimeRow*r=t->controls->row+k;
   free(r->dialog);free(r->selection);r->dialog=NULL;r->selection=NULL;
   t->tree->node[k].source=NULL;t->tree->node[k].typed=NULL;t->presenter->presenter.nodes[k].node=NULL;
  }
  free(t->controls->row);t->controls->row=NULL;t->controls->capacity=0;t->controls->prepared=false;t->tree->typed=NULL;
  if(j){MarvelProductCharacterPanelMenu*m=&o->panels->panel[j-1];
   memset(&m->typed,0,sizeof m->typed);memset(m->nodes,0,sizeof m->nodes);memset(m->fields,0,sizeof m->fields);}
 }
 free(o->front->nodes);free(o->front->fields);o->front->nodes=NULL;o->front->fields=NULL;memset(&o->front->typed,0,sizeof o->front->typed);
 o->content_disposed=true;++o->unloads;return true;
}
