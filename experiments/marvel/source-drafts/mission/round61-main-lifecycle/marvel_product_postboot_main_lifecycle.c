#include "marvel_product_postboot_main_lifecycle.h"
#include "marvel_source_identity_time.h"
#include <string.h>
#include <stdlib.h>
#define T(x) "ParisSerializer." #x "ReadWriter"
static bool fail(MarvelProductPostbootMainLifecycle*o){if(o)o->failed=true;return false;}
static bool same(MarvelProductContentContext a,MarvelProductContentContext b){return a.manager==b.manager&&a.context==b.context&&a.global==b.global;}
static bool root(const MarvelProductPostbootMainLifecycle*o){
 return o&&o->prepared&&!o->failed&&o->source&&o->binding&&o->binding->bound&&!o->binding->failed&&o->services&&o->overlays&&o->disc&&
    o->binding->app&&o->services->main==o->binding->main&&o->services->overlays==o->overlays&&o->overlays->disc==o->disc&&
    o->source->owns_actual_application(o->source->ctx,o->binding->app);
}
static bool phase(const MarvelProductPostbootMainLifecycle*o,unsigned p,const MarvelStage01NativeBootContextInfo*c){
 if(!root(o)||!c||c!=o->old)return false;
 MarvelProductPostbootRegistry*r=&o->binding->registry;MarvelProductPostbootLoader*l=&o->binding->loader;
 MarvelStage01ProductApplicationOwner*a=o->binding->app;MarvelProductContextSnapshot s={0};
 return a->handed_off&&r->inflight==p&&r->inflight_context==c->id&&l->old.kind==MARVEL_NY_NATIVE_MAIN_MENU&&l->old.actual_context==c->id&&
    l->ticket&&l->worker&&marvel_product_postboot_loader_owns_worker(l,l->ticket,l->worker)&&
    marvel_product_context_state_read(r->state,&s)&&s.handed_off&&s.worker_alive&&s.worker==l->worker&&s.context==c->id&&s.ticket==c->ticket&&
    s.postboot_kind==MARVEL_NY_NATIVE_MAIN_MENU&&s.loading_state==0&&
    (p>=5?!s.actual_source_object:s.actual_source_object==o->binding->main)&&
    c==a->boot->registry.records+MARVEL_BOOT_MAIN&&a->boot->registry.current==c&&c->registered&&c->loaded&&!c->retired&&
    c->actual_source_object==o->binding->main&&c->id==o->binding->main->context&&c->ticket==o->binding->main->ticket;
}
bool marvel_product_postboot_main_lifecycle_prepare(MarvelProductPostbootMainLifecycle*o,MarvelProductPostbootRootBinding*b,
 MarvelProductNativeMainServices*n,const MarvelProductPostbootMainLifecycleSource*s)
{
 if(!o||o->prepared||!b||!b->bound||!n||!n->prepared||n->main!=b->main||!n->overlays||!n->overlays->disc||!s||!s->ctx||
    !s->owns_actual_application||!s->read_actual_old_frame||!s->owns_actual_old_frame||!b->app||b->app->handed_off||
    !s->owns_actual_application(s->ctx,b->app)||!marvel_product_main_boot_ready(b->main,b->main->context,b->main))return false;
 MarvelProductFrontendDiscProvider*d=n->overlays->disc;
 const MarvelStage01NativeBootContextInfo*c=b->main->registry->current;
 if(!c||c->kind!=MARVEL_BOOT_MAIN||c->actual_source_object!=b->main||d->main_menu.consumer.global||d->main_menu.consumer.context!=c->id||!d->main_menu.consumer.manager)return false;
 *o=(MarvelProductPostbootMainLifecycle){.source=s,.binding=b,.services=n,.overlays=n->overlays,.disc=d,.content=d->main_menu.consumer,.old=c,.prepared=true};
 return root(o);
}
bool marvel_product_postboot_main_lifecycle_owns_base_visit(void*u,uint64_t id,MarvelNYNativeContextKind k,unsigned v){
 MarvelProductPostbootMainLifecycle*o=u;return o&&o->base_live&&phase(o,3,o->old)&&id==o->old->id&&k==MARVEL_NY_NATIVE_MAIN_MENU&&v==3&&!o->old->base_uninit;
}
bool marvel_product_postboot_main_lifecycle_owns_channel255(const MarvelProductPostbootMainLifecycle*o,uint64_t manager,unsigned v){
 return o&&v==255&&o->base_live&&phase(o,3,o->old)&&!o->old->base_uninit&&
   o->binding->app->boot->registry.source_uninit_channel_live&&o->binding->app->globals->local->network->manager==manager;
}
bool marvel_product_postboot_main_lifecycle_set_channel255(void*u,uint64_t id,MarvelNYNativeContextKind k){
 MarvelProductPostbootMainLifecycle*o=u;
 return root(o)&&o->old&&id==o->old->id&&k==MARVEL_NY_NATIVE_MAIN_MENU&&marvel_product_postboot_main_lifecycle_owns_channel255(o,o->binding->app->globals->local->network->manager,255)&&
   marvel_product_local_network_set_channel(o->binding->app->globals->local->network,255);
}
static bool supported(const MarvelNativeMenuControl*n){
 if(!n||!n->source)return false;const char*types[]={T(GroupControl),T(AnimatedObjectControl),T(ColoredBoxControl),T(MenuTextControl),T(FloatTextControl),T(ButtonControl),T(TextEditControl),T(DialogControl),T(GameSelectionMenuControl),T(NinePatchControl)};
 for(size_t i=0;i<sizeof types/sizeof types[0];i++)if(marvel_cooked_string_equals(n->source->base.reader_name,types[i]))return true;return false;
}
static bool unlink_subject(void*u,const void*object,uint64_t id){
 MarvelProductPostbootMainLifecycle*o=u;const MarvelNativeMenuControl*n=object;
 return o&&o->uninit_control==n&&o->unlink_phase>=1&&o->unlink_phase<=2&&phase(o,3,o->old)&&o->old->base_uninit==1&&
  n&&n->ordinal<o->binding->main->tree.count&&n==o->binding->main->tree.node+n->ordinal&&n->id==id&&o->controls[n->ordinal].control==n&&
  o->controls[n->ordinal].allocation==id&&o->controls[n->ordinal].unlink_visits+1==o->unlink_phase;
}
static bool uninit_node(MarvelProductPostbootMainLifecycle*o,size_t i){
 MarvelProductMainBootOwner*m=o->binding->main;MarvelProductNativeOverlayMenu*r=&o->overlays->registered_main;
 MarvelNativeMenuControl*n=m->tree.node+i;MarvelProductMenuControlRuntimeRow*q=r->controls.row+i;
 MarvelProductPostbootMainControlRetirement*x=o->controls+i;
 if(!phase(o,3,o->old)||o->uninit_control||i>=m->tree.count||!supported(n)||!n->live||q->node!=n||!q->initialized||!q->derived||
    m->menu.controls[i].control!=n||!m->menu.controls[i].initialized||x->control)return false;
 x->control=n;x->allocation=n->id;o->uninit_control=n;o->unlink_phase=1;
 MarvelOriginalProductMessageSystem*bus=o->overlays->messages;
 /* Original MenuObject/GameObject2d.Uninit invokes ParisObject.Uninit
    (UnlinkAll, Initialized=false), then Creator=null, Disposed=true
    (UnlinkAll again, Scene=null/Creator=null/DateTime.Now), then Map=null.
    These actual native MenuObjects are nonpool and never registered in
    a Scene; actual source nonpool Init proves no link18 registration. */
 if(!marvel_original_product_messages_unlink_all(bus,n,n->id,true,o,unlink_subject))return false;
 ++x->unlink_visits;q->initialized=false;m->menu.controls[i].initialized=false;x->uninitialized=true;
 x->disposed=true;o->unlink_phase=2;
 if(!marvel_original_product_messages_unlink_all(bus,n,n->id,true,o,unlink_subject))return false;
 ++x->unlink_visits;
 if(!marvel_source_local_datetime_ticks(NULL,&x->disposed_time)||x->disposed_time<=0)return false;
 o->uninit_control=NULL;o->unlink_phase=0;++o->controls_done;
 for(size_t k=i+1;k<m->tree.count;k++)if(m->tree.node[k].parent==n->id&&!uninit_node(o,k))return false;
 return true;
}
bool marvel_product_postboot_main_lifecycle_uninit(void*u,const MarvelStage01NativeBootContextInfo*c){
 MarvelProductPostbootMainLifecycle*o=u;
 if(!phase(o,3,c)||o->uninit_complete||o->base_live||c->base_uninit||!o->source->read_actual_old_frame(o->source->ctx,o->binding->main,&o->frame)||!o->frame||
    !o->source->owns_actual_old_frame(o->source->ctx,o->binding->main,o->frame))return fail(o);
 MarvelProductMainBootOwner*m=o->binding->main;MarvelProductNativeOverlayMenu*r=&o->overlays->registered_main;
 if(r->main_owner!=m||r->tree!=&m->tree||r->controls.tree!=&m->tree||r->controls.capacity<m->tree.count||!r->controls.row||
    m->tree.count!=38||!m->menu.tree||m->menu.tree!=&m->tree||!m->menu.initialized||r->binding.menu!=&m->menu||!m->menu.state_count)return fail(o);
 o->base_live=true;bool ok=marvel_product_postboot_registry_base_visit(&o->binding->registry,c->id,MARVEL_NY_NATIVE_MAIN_MENU,3);o->base_live=false;
 if(!ok||c->base_uninit!=1)return fail(o);
 /* MenuContext.Uninit #13927 -> FSM.Uninit #9755, original state255
    and states.Clear, then actual GameMenu.Uninit forward roots. */
 m->menu.state=255;m->menu.state_count=0;memset(m->menu.states,0,sizeof m->menu.states);
 memset(r->binding.delegates,0,sizeof r->binding.delegates);memset(r->binding.delegate_name,0,sizeof r->binding.delegate_name);
 for(size_t i=0;i<m->tree.count;i++)if(!m->tree.node[i].parent&&!uninit_node(o,i))return fail(o);
 if(o->controls_done!=m->tree.count)return fail(o);
 m->menu.tree=NULL; /* original GameMenu=null following virtual Uninit */
 /* MainMenu.Uninit #1839 exact MultiDash actual singleton backing
    writes Visible=false then DisableGameCreation=false. */
 MarvelProductMultiDashOwner*d=o->overlays->dash;
 if(!d||d!=o->binding->app->source->actual_multidash||!marvel_product_multidash_owns(d))return fail(o);
 d->visible=false;if(!marvel_product_multidash_disable_game_creation(d,false))return fail(o);
 o->uninit_complete=true;return true;
}
static bool add_lease(MarvelProductPostbootMainLifecycle*o,const MarvelFrontendAnimLease*l){
 if(!l->lease)return !l->view;
 MarvelProductFrontendContentOwner*f=o->disc->frontend;size_t n=0;
 if(o->lease_count>=sizeof o->leases/sizeof o->leases[0]||!l->view)return false;
 for(size_t i=0;i<o->lease_count;i++)if(o->leases[i]==l->lease)return false;
 for(size_t i=0;i<f->lease_count;i++){const MarvelProductFrontendLeaseRecord*r=f->leases+i;
    if(r->live&&r->lease.lease==l->lease&&same(r->consumer,o->content)&&r->lease.view==l->view&&r->lease.resource==l->resource&&r->lease.source_generation==l->source_generation&&r->lease.texture_variant==l->texture_variant&&r->lease.palette==l->palette)++n;}
 if(n!=1)return false;o->leases[o->lease_count++]=l->lease;return true;
}
static bool collect_and_detach(MarvelProductPostbootMainLifecycle*o){
 MarvelProductMainBootOwner*m=o->binding->main;MarvelProductNativeOverlayMenu*r=&o->overlays->registered_main;
 MarvelProductFrontendContentOwner*f=o->disc->frontend;
 if(!marvel_product_frontend_disc_lock(o->disc))return false;bool ok=false;
 for(size_t i=0;i<m->tree.count;i++){MarvelProductMenuControlRuntimeRow*q=r->controls.row+i;
    if(!o->controls[i].disposed||!o->controls[i].uninitialized||q->initialized||!add_lease(o,&r->presenter.presenter.nodes[i].animation))goto out;
    if(q->selection)for(unsigned j=0;j<4;j++)if(!add_lease(o,&q->selection->anim[j].lease))goto out;}
 for(unsigned j=0;j<3;j++)if(!o->services->notifications[j].initialized||!add_lease(o,&o->services->notifications[j].lease))goto out;
 size_t actual=0;for(size_t i=0;i<f->lease_count;i++)if(f->leases[i].live&&same(f->leases[i].consumer,o->content))++actual;
 if(actual!=o->lease_count)goto out;
 /* Native consumer withdrawal after original virtual Uninit+Dispose.
    Retained master/lease records stay in actual cache until stage5. */
 for(size_t i=0;i<m->tree.count;i++){
    MarvelProductMenuControlRuntimeRow*q=r->controls.row+i;MarvelFrontendPresentedControl*p=r->presenter.presenter.nodes+i;
    memset(&p->animator,0,sizeof p->animator);p->animation=(MarvelFrontendAnimLease){0};p->animated=p->ready=false;
    if(q->selection){for(unsigned j=0;j<4;j++){memset(&q->selection->anim[j].animator,0,sizeof q->selection->anim[j].animator);q->selection->anim[j].lease=(MarvelFrontendAnimLease){0};q->selection->anim[j].initialized=false;}q->selection->initialized=false;}
    q->nine=NULL;q->nine_owner=NULL;
    if(q->dialog){marvel_native_dialog_ordinary_release(&q->dialog->plan);free(q->dialog->text);q->dialog->text=NULL;q->dialog->text_size=0;q->dialog->initialized=false;}
    q->derived=false;m->tree.node[i].live=false;
 }
 for(unsigned j=0;j<3;j++){MarvelNativeMainNotification*n=o->services->notifications+j;memset(&n->animator,0,sizeof n->animator);n->lease=(MarvelFrontendAnimLease){0};n->metadata=NULL;n->initialized=false;}
 r->presenter.presenter.ready=false;r->presenter.ready=false;m->tree.live=false;m->tree.source_initialized=false;
 m->menu.initialized=false;m->flow->tree=NULL;m->flow->original_main=NULL;
 ok=true;
out:return marvel_product_frontend_disc_unlock(o->disc)&&ok;
}
bool marvel_product_postboot_main_lifecycle_dispose(void*u,const MarvelStage01NativeBootContextInfo*c){
 MarvelProductPostbootMainLifecycle*o=u;
 if(!phase(o,4,c)||!o->uninit_complete||o->disposed||c->base_uninit!=1||!o->source->owns_actual_old_frame(o->source->ctx,o->binding->main,o->frame))return fail(o);
 /* Original Context.Dispose() #19968 invokes virtual Dispose(true)
    #19969 literal return; native owner detach follows this source call. */
 o->disposed=true;if(!collect_and_detach(o))return fail(o);o->consumers_detached=true;return true;
}
bool marvel_product_postboot_main_lifecycle_owns_detached(void*u,const MarvelProductMainBootOwner*m,uint64_t frame){
 MarvelProductPostbootMainLifecycle*o=u;return root(o)&&m==o->binding->main&&phase(o,5,o->old)&&o->uninit_complete&&o->disposed&&o->consumers_detached&&
   !o->content_unloaded&&frame&&frame==o->frame&&o->source->owns_actual_old_frame(o->source->ctx,m,frame);
}
bool marvel_product_postboot_main_lifecycle_owns_content_retirement(void*u,const MarvelProductContentContext*c,const MarvelRetainedAnimAsset*a){
 MarvelProductPostbootMainLifecycle*o=u;
 if(!root(o)||!c||!same(*c,o->content)||!marvel_product_postboot_main_lifecycle_owns_detached(o,o->binding->main,o->frame))return false;
 MarvelProductFrontendContentOwner*f=o->disc->frontend;
 for(size_t i=0;i<f->lease_count;i++)if(f->leases[i].live&&same(f->leases[i].consumer,o->content))return false;
 return !a||(!a->active_views&&(a->paged?marvel_retained_anim_owns_paged(f->master,a):marvel_retained_anim_owns(f->master,a)));
}
static bool arrow_fence(void*u,const MarvelNativeBootTextureOwner*n,MarvelBootTextureId id,uint64_t frame){
 MarvelProductPostbootMainLifecycle*o=u;unsigned j=id==MARVEL_BOOT_ARROW_LEFT?0:id==MARVEL_BOOT_ARROW_RIGHT?1:2;
 if(j>=2||!marvel_product_postboot_main_lifecycle_owns_detached(o,o->binding->main,frame))return false;
 MarvelNativeMainArrow*a=o->services->arrows+j;
 return n==&o->overlays->render->textures&&a->ready&&a->opened&&same(a->actual_manager,o->content)&&n->entries[id].source==&a->raw.content&&n->entries[id].resource==a->resource;
}
static bool raw_fence(void*u,const MarvelBootRawTextureContent*n){
 MarvelProductPostbootMainLifecycle*o=u;if(!marvel_product_postboot_main_lifecycle_owns_detached(o,o->binding->main,o->frame))return false;
 for(unsigned j=0;j<2;j++){MarvelNativeMainArrow*a=o->services->arrows+j;
    if(n==&a->raw&&a->opened&&same(a->actual_manager,o->content)&&!o->overlays->render->textures.entries[a->id].live)return true;}
 return false;
}
static bool local_native(void*u,const MarvelProductMainBootOwner*m,uint64_t frame){
 MarvelProductPostbootMainLifecycle*o=u;
 if(!marvel_product_postboot_main_lifecycle_owns_detached(o,m,frame))return false;
 MarvelProductMenuTextureContent*t=&o->overlays->registered_main.local_textures;
 if(t->prepared&&(!same(t->context,o->content)||!marvel_product_menu_texture_retire(t,frame)))return false;
 for(unsigned j=0;j<2;j++){MarvelNativeMainArrow*a=o->services->arrows+j;
    if(!a->opened||!a->ready)return false;if(a->actual_manager.global)continue;
    if(!same(a->actual_manager,o->content)||!marvel_native_boot_texture_retire(&o->overlays->render->textures,a->id,o,frame,arrow_fence)||
       !marvel_boot_raw_texture_release(&a->raw,o,raw_fence))return false;
    a->ready=a->opened=false;a->resource=0;}
 return true;
}
bool marvel_product_postboot_main_lifecycle_unload(void*u,const MarvelStage01NativeBootContextInfo*c){
 MarvelProductPostbootMainLifecycle*o=u;
 if(!phase(o,5,c)||!marvel_product_postboot_main_lifecycle_owns_detached(o,o->binding->main,o->frame)||o->unloads)return fail(o);
 if(!marvel_product_frontend_disc_retire_registered_main_content(o->disc,o->binding->main,o->frame,o,marvel_product_postboot_main_lifecycle_owns_detached,local_native))return fail(o);
 o->content_unloaded=true;o->unloads=1;return true;
}
bool marvel_product_postboot_main_lifecycle_content_dispose(void*u,const MarvelStage01NativeBootContextInfo*c){
 MarvelProductPostbootMainLifecycle*o=u;
 if(!phase(o,6,c)||!o->content_unloaded||o->content_disposed||o->unloads!=1)return fail(o);
 /* FNA ContentManager.Dispose(true) #4254 invokes virtual Unload AGAIN.
    Original ParisContentManager.Unload #9786 now sees same empty caches;
    prove actual retired record and zero live source views before the
    second empty source visit/Disposed=true backing receipt. */
 if(!marvel_product_frontend_disc_lock(o->disc))return fail(o);
 size_t n=0;for(size_t i=0;i<o->disc->contexts_used;i++){const MarvelProductFrontendDiscContext*r=o->disc->contexts+i;
    if(same(r->source,o->content)&&r->retired&&r->record==c&&!r->files&&!r->count&&!r->capacity)++n;}
 bool empty=n==1;MarvelProductFrontendContentOwner*f=o->disc->frontend;
 for(size_t i=0;i<f->lease_count;i++)if(f->leases[i].live&&same(f->leases[i].consumer,o->content))empty=false;
 for(size_t i=0;i<f->asset_count;i++)if(f->assets[i].live&&same(f->assets[i].source.owner,o->content))empty=false;
 bool unlocked=marvel_product_frontend_disc_unlock(o->disc);
 if(!unlocked||!empty)return fail(o);
 ++o->unloads;o->content_disposed=true;return true;
}
