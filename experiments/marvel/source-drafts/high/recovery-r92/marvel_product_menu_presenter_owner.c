#include "marvel_product_menu_presenter_owner.h"
static bool live(const MarvelProductMenuPresenterOwner*p){return p&&p->prepared&&!p->failed&&p->ops&&p->content&&p->content->prepared&&!p->content->failed&&p->tree;}
static bool fail(MarvelProductMenuPresenterOwner*p){if(p)p->failed=true;return false;}
static bool member(const MarvelProductMenuPresenterOwner*p,const MarvelNativeMenuControl*n){return live(p)&&p->tree->live&&!p->tree->failed&&n&&n->live&&n->ordinal<p->tree->count&&n==p->tree->node+n->ordinal;}
static bool loaded(void*u,uint64_t id,const MarvelFrontendMenu*m){MarvelProductMenuPresenterOwner*p=u;return live(p)&&p->ops->owns_actual_loaded_menu(p->ops->ctx,id,m);}
static bool acquire(void*u,MarvelCookedBytes k,MarvelCookedBytes t,int32_t c,MarvelFrontendAnimLease*l){MarvelProductMenuPresenterOwner*p=u;return live(p)&&(p->saving_route?p->saving_route->acquire(p->saving_route->ctx,k,t,c,l):marvel_product_frontend_anim_acquire(p->content,k,t,c,l));}
static bool owns(void*u,MarvelCookedBytes k,const MarvelFrontendAnimLease*l){MarvelProductMenuPresenterOwner*p=u;return live(p)&&(p->saving_route?p->saving_route->owns(p->saving_route->ctx,k,l):marvel_product_frontend_anim_owns(p->content,k,l));}
static bool release(void*u,const MarvelFrontendAnimLease*l){MarvelProductMenuPresenterOwner*p=u;return live(p)&&(p->saving_route?p->saving_route->release(p->saving_route->ctx,l):marvel_product_frontend_anim_release(p->content,l));}
static bool clip(void*u,const MarvelFrontendAnimLease*l,unsigned i){MarvelProductMenuPresenterOwner*p=u;return live(p)&&(p->saving_route?p->saving_route->clip(p->saving_route->ctx,l,i):marvel_product_frontend_anim_prepare_clip(p->content,l,i));}
static bool bind(void*u,const MarvelFrontendAnimLease*l,Animator*a){MarvelProductMenuPresenterOwner*p=u;if(!live(p))return false;const AnimMarvelMessageOps*m=p->ops->actual_animator_messages(p->ops->ctx,l,a);return m&&animatorBindMarvelMessages(a,m);}
static bool depth(void*u,MarvelCookedBytes k,float*out){MarvelProductMenuPresenterOwner*p=u;return live(p)&&p->ops->draw->resolve_depth(p->ops->draw->ctx,k,out);}
static bool draw_text(void*u,const MarvelNativeMenuControl*n,float x,float y,float z){MarvelProductMenuPresenterOwner*p=u;return member(p,n)&&marvel_native_frontend_text_draw((void*)p->ops->text,n,x,y,z);}
#define DRAW(name,method) static bool name(void*u,const MarvelNativeMenuControl*n,float x,float y,float z){MarvelProductMenuPresenterOwner*p=u;return member(p,n)&&p->ops->draw->method(p->ops->draw->ctx,n,x,y,z);}
DRAW(nine,draw_ninepatch)
DRAW(selection,draw_selection)
DRAW(submenu,draw_submenu)
DRAW(renderstep,draw_render_step)
static bool ticksource(void*u,const MarvelNativeMenuControl*n,float dt){MarvelProductMenuPresenterOwner*p=u;return member(p,n)&&p->ops->tick_actual_subtype(p->ops->ctx,n,dt);}
static bool ticksub(void*u,const MarvelNativeMenuControl*n,float dt){MarvelProductMenuPresenterOwner*p=u;return member(p,n)&&p->ops->draw->tick_submenu(p->ops->draw->ctx,n,dt);}
static bool box(void*u,const MarvelNativeMenuControl*n,uint32_t*a,uint32_t*b){MarvelProductMenuPresenterOwner*p=u;return member(p,n)&&p->ops->draw->read_box_rgba(p->ops->draw->ctx,n,a,b);}
static bool children(void*u,const MarvelNativeMenuControl*n,bool enter){MarvelProductMenuPresenterOwner*p=u;return member(p,n)&&p->ops->draw->render_children_scope(p->ops->draw->ctx,n,enter);}
static bool construct_control(void*u,MarvelNativeMenuTree*t,const MarvelNativeMenuControl*n){
 MarvelProductMenuPresenterOwner*p=u;
 if(!live(p)||t!=p->tree||!t->constructing_source||t->live||t->failed||!n||n->ordinal>=t->count||n!=t->node+n->ordinal||n->ordinal!=t->source_constructed||p->constructed[n->ordinal]||
 (!p->presenter.ordered_source&&!marvel_frontend_presenter_ordered_begin(&p->presenter,t,&p->presenter_ops))||
 !(p->ops->begin_actual_source_control?p->ops->begin_actual_source_control(p->ops->ctx,n,true):true))return fail(p);
 bool ok=p->ops->construct_actual_control(p->ops->ctx,t,n)&&marvel_frontend_presenter_ordered_construct_control(&p->presenter,n);
 if(p->ops->end_actual_source_control&&!p->ops->end_actual_source_control(p->ops->ctx,n,true))ok=false;
 if(!ok)return fail(p);
 p->constructed[n->ordinal]=true;return true;
}
static bool base(void*u,const MarvelNativeMenuControl*n){MarvelProductMenuPresenterOwner*p=u;if(!member(p,n)||!p->constructed[n->ordinal]||p->base[n->ordinal]||
 !p->presenter.ordered_source||
 !p->ops->init_actual_base(p->ops->ctx,n)||!p->ops->owns_actual_base(p->ops->ctx,n))return fail(p);p->base[n->ordinal]=true;return true;}
static bool derived(void*u,const MarvelNativeMenuControl*n){
 MarvelProductMenuPresenterOwner*p=u;if(!member(p,n)||!p->base[n->ordinal]||p->derived[n->ordinal]||
 !(p->ops->begin_actual_source_control?p->ops->begin_actual_source_control(p->ops->ctx,n,false):true))return fail(p);
 bool ok=marvel_frontend_presenter_ordered_init_control(&p->presenter,n)&&p->ops->init_actual_subtype(p->ops->ctx,n)&&p->ops->owns_actual_subtype(p->ops->ctx,n);
 if(p->ops->end_actual_source_control&&!p->ops->end_actual_source_control(p->ops->ctx,n,false))ok=false;
 if(!ok)return fail(p);
 p->derived[n->ordinal]=true;return true;
}
static bool owns_control(void*u,const MarvelNativeMenuControl*n){MarvelProductMenuPresenterOwner*p=u;return member(p,n)&&p->base[n->ordinal]&&p->derived[n->ordinal]&&p->presenter.nodes[n->ordinal].ready&&p->presenter.nodes[n->ordinal].node==n&&p->ops->owns_actual_base(p->ops->ctx,n)&&p->ops->owns_actual_subtype(p->ops->ctx,n);}
static bool position(void*u,const MarvelNativeMenuControl*n,float x,float y){MarvelProductMenuPresenterOwner*p=u;return member(p,n)&&p->ops->set_actual_position(p->ops->ctx,n,x,y);}
static bool source_identity(void*u,uint64_t*out){MarvelProductMenuPresenterOwner*p=u;return live(p)&&p->ops->allocate_source_identity&&p->ops->allocate_source_identity(p->ops->ctx,out);}
bool marvel_product_menu_presenter_prepare(MarvelProductMenuPresenterOwner*p,const MarvelProductMenuPresenterOps*o,MarvelProductFrontendContentOwner*c,MarvelNativeMenuTree*t){
 if(!p||p->prepared||!o||!c||!c->prepared||!t||t->live||!o->owns_actual_loaded_menu||(!!o->begin_actual_source_control!=!!o->end_actual_source_control)||!o->construct_actual_control||!o->init_actual_base||!o->owns_actual_base||!o->init_actual_subtype||!o->owns_actual_subtype||!o->reset_actual_subtype||!o->tick_actual_subtype||!o->set_actual_position||!o->actual_animator_messages||!o->draw||!o->text||!o->draw->resolve_depth||!o->draw->draw_ninepatch||!o->draw->draw_selection||!o->draw->draw_submenu||!o->draw->tick_submenu||!o->draw->read_box_rgba||!o->draw->draw_render_step||!o->draw->render_children_scope)return false;
 *p=(MarvelProductMenuPresenterOwner){.ops=o,.content=c,.tree=t,.prepared=true};
 p->art=(MarvelNativeMenuArtOps){.ctx=p,.owns_loaded_menu=loaded,.init_control_base=base,.init_control_derived=derived,.owns_control=owns_control,.set_control_position=position,.construct_source_control=construct_control,.allocate_source_identity=o->allocate_source_identity?source_identity:NULL};
 p->presenter_ops=(MarvelFrontendPresenterOps){.ctx=p,.acquire_animation=acquire,.owns_animation=owns,.release_animation=release,.prepare_clip=clip,.bind_animator=bind,.resolve_depth=depth,.draw_text=draw_text,.draw_ninepatch=nine,.draw_selection=selection,.draw_submenu=submenu,.tick_source_control=ticksource,.tick_submenu=ticksub,.read_box_rgba=box,.draw_render_step=renderstep,.render_children_scope=children};return true;
}
bool marvel_product_menu_presenter_finish(MarvelProductMenuPresenterOwner*p){if(!live(p)||p->ready||!marvel_frontend_presenter_ordered_finish(&p->presenter))return fail(p);p->ready=true;return true;}
bool marvel_product_menu_presenter_reset_control(MarvelProductMenuPresenterOwner*p,const MarvelNativeMenuControl*n){
 if(!p)return false;p->reset_trace=1;p->reset_ordinal=n?(unsigned)n->ordinal:UINT32_MAX;
 if(!live(p)||!p->ready||!n)return fail(p);
 p->reset_trace=2;if(!owns_control(p,n)||p->reset_visits[n->ordinal]==UINT32_MAX)return fail(p);
 p->reset_trace=3;if(!marvel_frontend_presenter_ordered_reset_control(&p->presenter,n))return fail(p);
 p->reset_trace=4;if(!p->ops->reset_actual_subtype(p->ops->ctx,n))return fail(p);
 ++p->reset_visits[n->ordinal];p->reset_trace=5;return true;
}
bool marvel_product_menu_presenter_draw(MarvelProductMenuPresenterOwner*p,float x,float y){return live(p)&&p->ready&&marvel_frontend_presenter_draw(&p->presenter,x,y);}
bool marvel_product_menu_presenter_tick(MarvelProductMenuPresenterOwner*p,float dt){return live(p)&&p->ready&&marvel_frontend_presenter_tick(&p->presenter,dt);}

bool marvel_product_menu_presenter_bind_saving_route(MarvelProductMenuPresenterOwner*p,const MarvelProductSavingAnimRoute*r){
 if(!live(p)||p->saving_route||p->ready||!r||!r->ctx||!r->acquire||!r->owns||!r->release||!r->clip||
    !p->tree->constructing_source||!p->tree->typed||p->tree->count!=1||p->tree->typed->count!=1||
    !(marvel_cooked_string_equals(p->tree->typed->key,"Menu/Project/SavingHUD")||marvel_cooked_string_equals(p->tree->typed->key,"Menu\\Project\\SavingHUD"))||
    !marvel_cooked_string_equals(p->tree->typed->nodes[0].base.name,"SaveIcon")||
    !marvel_cooked_string_equals(p->tree->typed->nodes[0].base.reader_name,"ParisSerializer.AnimatedObjectControlReadWriter"))return false;
 p->saving_route=r;return true;
}
