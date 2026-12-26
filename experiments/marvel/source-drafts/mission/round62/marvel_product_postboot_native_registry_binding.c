#include "marvel_product_postboot_native_registry_binding.h"
static bool current(const MarvelProductPostbootNativeRegistryBinding*b){
 return b&&b->configured&&b->app&&b->binding&&b->disc&&b->remaining&&
   b->remaining->owns_actual_application(b->remaining->ctx,b->app);
}
static MarvelProductPostbootFrontend*front(MarvelProductPostbootNativeRegistryBinding*b,MarvelNYNativeContextKind k){
 return k==MARVEL_NY_NATIVE_MISSION_SELECT?b->mission:k==MARVEL_NY_NATIVE_CHARACTER_SELECT?b->character:NULL;
}
#define B MarvelProductPostbootNativeRegistryBinding*b=u
#define R b->remaining
static bool app(void*u,const MarvelStage01ProductApplicationOwner*a){B;return current(b)&&b->app==a;}
static bool path(void*u,MarvelNYNativeContextKind k,uint64_t t,uint64_t w,MarvelCookedBytes*out){B;return current(b)&&R->read_actual_request_path(R->ctx,k,t,w,out);}
static bool content_create(void*u,const MarvelProductPostbootInfo*i,uint64_t*id,const void**obj){B;return current(b)&&b->content_bound&&marvel_product_frontend_disc_create_postboot_content(b->disc,i,id,obj);}
static bool content_owns(void*u,const MarvelProductPostbootInfo*i){B;return current(b)&&b->content_bound&&marvel_product_frontend_disc_owns_postboot_content(b->disc,i);}
static bool construct(void*u,const MarvelProductPostbootInfo*i,const void**out){
 B;if(!current(b)||!i)return false;MarvelProductPostbootFrontend*f=front(b,i->kind);
 return f?marvel_product_postboot_frontend_construct(f,i,out):R->construct_actual_context(R->ctx,i,out);
}
static bool owns_object(void*u,const MarvelProductPostbootInfo*i){
 B;if(!current(b)||!i)return false;MarvelProductPostbootFrontend*f=front(b,i->kind);
 return f?marvel_product_postboot_frontend_owns_object(f,i):R->owns_actual_context_object(R->ctx,i);
}
static bool main_uninit(void*u,const MarvelStage01NativeBootContextInfo*i){B;return current(b)&&marvel_product_postboot_main_lifecycle_uninit(b->old_main,i);}
static bool main_dispose(void*u,const MarvelStage01NativeBootContextInfo*i){B;return current(b)&&marvel_product_postboot_main_lifecycle_dispose(b->old_main,i);}
static bool main_unload(void*u,const MarvelStage01NativeBootContextInfo*i){B;return current(b)&&marvel_product_postboot_main_lifecycle_unload(b->old_main,i);}
static bool main_content_dispose(void*u,const MarvelStage01NativeBootContextInfo*i){B;return current(b)&&marvel_product_postboot_main_lifecycle_content_dispose(b->old_main,i);}
static bool uninit(void*u,const MarvelProductPostbootInfo*i){B;return current(b)&&R->uninit_actual_context(R->ctx,i);}
static bool dispose(void*u,const MarvelProductPostbootInfo*i){B;return current(b)&&R->dispose_actual_context(R->ctx,i);}
static bool unload(void*u,const MarvelProductPostbootInfo*i){B;return current(b)&&R->unload_actual_content(R->ctx,i);}
static bool dispose_content(void*u,const MarvelProductPostbootInfo*i){B;return current(b)&&R->dispose_actual_content(R->ctx,i);}
static bool owns_base(void*u,uint64_t id,MarvelNYNativeContextKind k,unsigned v){
 B;if(!current(b))return false;
 if(k==MARVEL_NY_NATIVE_MAIN_MENU)return marvel_product_postboot_main_lifecycle_owns_base_visit(b->old_main,id,k,v);
 MarvelProductPostbootFrontend*f=front(b,k);
 return f&&v!=3?marvel_product_postboot_frontend_owns_base_visit(f,id,k,v):R->owns_actual_base_visit(R->ctx,id,k,v);
}
static bool channel(void*u,uint64_t id,MarvelNYNativeContextKind k){
 B;return current(b)&&(k==MARVEL_NY_NATIVE_MAIN_MENU?marvel_product_postboot_main_lifecycle_set_channel255(b->old_main,id,k):R->set_actual_channel255(R->ctx,id,k));
}
static bool owns_init_reset(void*u,const MarvelProductPostbootInfo*i){
 B;if(!current(b)||!i)return false;MarvelProductPostbootFrontend*f=front(b,i->kind);
 return f?marvel_product_postboot_frontend_owns_init_reset(f,i):R->owns_actual_init_reset(R->ctx,i);
}
static bool load(void*u,const MarvelProductPostbootInfo*i){
 B;if(!current(b)||!i)return false;MarvelProductPostbootFrontend*f=front(b,i->kind);
 return f?marvel_product_postboot_frontend_load(f,i):R->load_actual_context(R->ctx,i);
}
static bool focus(void*u,const MarvelProductPostbootInfo*i){
 B;if(!current(b)||!i)return false;MarvelProductPostbootFrontend*f=front(b,i->kind);
 return f?marvel_product_postboot_frontend_regain_focus(f,i):R->regain_actual_context_focus(R->ctx,i);
}
static bool tail(void*u,const MarvelProductPostbootInfo*i){B;return current(b)&&R->finish_actual_load_tail(R->ctx,i);}
#undef B
#undef R
bool marvel_product_postboot_native_registry_configure(MarvelProductPostbootNativeRegistryBinding*b,MarvelStage01ProductApplicationOwner*a,MarvelProductPostbootRootBinding*x,MarvelProductPostbootMainLifecycle*m,MarvelProductPostbootFrontend*s,MarvelProductPostbootFrontend*c,MarvelProductFrontendDiscProvider*d,const MarvelProductPostbootRegistryOps*r){
 if(!b||b->configured||!a||a->postboot_bound||a->handed_off||!x||x->prepared||!m||m->prepared||!s||s->prepared||!c||c->prepared||s==c||!d||
    !r||!r->ctx||!r->owns_actual_application||!r->owns_actual_application(r->ctx,a)||!r->read_actual_request_path||
    r->create_actual_content_manager||r->owns_actual_content_manager||!r->construct_actual_context||!r->owns_actual_context_object||
    r->uninit_actual_main||r->dispose_actual_main||r->unload_actual_main_content||r->dispose_actual_main_content||
    !r->uninit_actual_context||!r->dispose_actual_context||!r->unload_actual_content||!r->dispose_actual_content||
    !r->owns_actual_base_visit||!r->set_actual_channel255||!r->owns_actual_init_reset||!r->load_actual_context||
    !r->regain_actual_context_focus||!r->finish_actual_load_tail)return false;
 *b=(MarvelProductPostbootNativeRegistryBinding){.binding=x,.app=a,.old_main=m,.disc=d,.mission=s,.character=c,.remaining=r,.configured=true};
 b->ops=(MarvelProductPostbootRegistryOps){.ctx=b,.owns_actual_application=app,.read_actual_request_path=path,
 .create_actual_content_manager=content_create,.owns_actual_content_manager=content_owns,.construct_actual_context=construct,.owns_actual_context_object=owns_object,
 .uninit_actual_main=main_uninit,.dispose_actual_main=main_dispose,.unload_actual_main_content=main_unload,.dispose_actual_main_content=main_content_dispose,
 .uninit_actual_context=uninit,.dispose_actual_context=dispose,.unload_actual_content=unload,.dispose_actual_content=dispose_content,
 .owns_actual_base_visit=owns_base,.set_actual_channel255=channel,.owns_actual_init_reset=owns_init_reset,.load_actual_context=load,
 .regain_actual_context_focus=focus,.finish_actual_load_tail=tail};
 return current(b);
}
static bool menu_visit(void*u,const MarvelProductPostbootInfo*i,MarvelCookedBytes k){
 MarvelProductPostbootNativeRegistryBinding*b=u;if(!current(b)||!i)return false;
 MarvelProductPostbootFrontend*f=front(b,i->kind);return f&&marvel_product_postboot_frontend_owns_menu_visit(f,i,k);
}
bool marvel_product_postboot_native_registry_bind_content(MarvelProductPostbootNativeRegistryBinding*b){
 if(!current(b)||b->content_bound||!b->binding->bound||b->binding->app!=b->app||b->app->handed_off||
    b->binding->registry.source->ctx!=b||b->old_main->binding!=b->binding||
    b->old_main->disc!=b->disc||!b->old_main->prepared)return false;
 if(!marvel_product_frontend_disc_bind_postboot(b->disc,&b->binding->registry,b,menu_visit))return false;
 b->content_bound=true;return true;
}
bool marvel_product_postboot_native_registry_read_menu(void*u,const MarvelProductPostbootInfo*i,const char*k,uint64_t*out,MarvelCookedBytes*bytes){
 MarvelProductPostbootNativeRegistryBinding*b=u;return current(b)&&b->content_bound&&
   marvel_product_frontend_disc_read_postboot_menu(b->disc,i,k,out,bytes);
}
bool marvel_product_postboot_native_registry_bind_typed(void*u,const MarvelProductPostbootInfo*i,uint64_t id,const MarvelFrontendMenu*m){
 MarvelProductPostbootNativeRegistryBinding*b=u;return current(b)&&b->content_bound&&
   marvel_product_frontend_disc_bind_postboot_typed(b->disc,i,id,m);
}
bool marvel_product_postboot_native_registry_enter_frontend(void*u,MarvelNYNativeContextKind k,uint64_t t,uint64_t id){
 MarvelProductPostbootNativeRegistryBinding*b=u;if(!current(b))return false;
 MarvelProductPostbootFrontend*f=front(b,k);return f&&marvel_product_postboot_frontend_enter(f,k,t,id);
}
