#include "marvel_product_attack_load_owner.h"
static bool live(const MarvelProductAttackLoadOwner*a){return a&&a->prepared&&!a->failed&&a->globals&&!a->globals->failed&&
 a->runtime&&a->runtime->prepared&&!a->runtime->failed&&a->runtime->source_generation==a->globals->generation&&a->ops;}
static bool fail(MarvelProductAttackLoadOwner*a){if(a)a->failed=true;return false;}
bool marvel_product_attack_load_prepare(MarvelProductAttackLoadOwner*a,const MarvelProductAttackLoadOps*o,MarvelProductGlobalServices*g,MarvelAttackFXRuntime*r){
 if(!a||a->prepared||a->failed||!o||!g||!r||!r->prepared||!r->global_pools||r->attack_catalog_attached||
 !o->read_actual_source||!o->owns_actual_source||!o->prepare_actual_native_init_resources||!o->bind_actual_init_ops||
 !o->publish_actual_singleton||!o->owns_actual_singleton||!o->owns_actual_native_source_allocation||!o->read_actual_noneditor)return false;
 *a=(MarvelProductAttackLoadOwner){.ops=o,.globals=g,.runtime=r,.prepared=true};return live(a);
}
bool marvel_product_attack_load_read_published(const MarvelProductAttackLoadOwner*a,bool*out){
 if(!live(a)||!out)return false;*out=SDL_AtomicGet((SDL_atomic_t*)&a->published)!=0;
 return !*out||(a->runtime->attack_catalog_attached&&a->singleton&&a->content&&
 a->ops->owns_actual_source(a->ops->ctx,"Attacks\\Attacks",a->source,a->content)&&
 a->ops->owns_actual_singleton(a->ops->ctx,&a->runtime->attack,a->singleton));
}
bool marvel_product_attack_load_visit(MarvelProductAttackLoadOwner*a,uint64_t*out){
 bool allowed=false;
 if(!live(a)||!out||a->singleton||SDL_AtomicGet(&a->published)||a->init_complete||
 !marvel_product_global_services_step_current(a->globals,MARVEL_GLOBAL_ATTACK_LIST)||
 !a->ops->read_actual_noneditor(a->ops->ctx,&allowed)||!allowed||
 !a->ops->read_actual_source(a->ops->ctx,"Attacks\\Attacks",&a->source,&a->content)||!a->content||!a->source.data||!a->source.size||
 !a->ops->owns_actual_source(a->ops->ctx,"Attacks\\Attacks",a->source,a->content)||
 !marvel_attack_fx_runtime_attach_attack_catalog(a->runtime,a->source,a->globals->game)||
 /* Native backing qualification only: no source AddPool or source Init
  * here. Bind immutable native source row ops before actual singleton. */
 !a->ops->prepare_actual_native_init_resources(a->ops->ctx,a->runtime)||
 !a->ops->bind_actual_init_ops(a->ops->ctx,a->runtime)||
 !a->ops->publish_actual_singleton(a->ops->ctx,&a->runtime->attack,&a->singleton)||!a->singleton||
 !a->ops->owns_actual_singleton(a->ops->ctx,&a->runtime->attack,a->singleton))return fail(a);
 /* Original singleton published, _loaded=false. Setup source worker can
  * observe it now; no wait on global Init inserted. */
 SDL_AtomicSet(&a->published,1);
 if(!a->ops->owns_actual_native_source_allocation(a->ops->ctx,a->runtime)||!marvel_attack_fx_runtime_init(a->runtime))return fail(a);
 a->init_complete=true;*out=a->singleton;return marvel_product_attack_load_owns(a,*out)||fail(a);
}
bool marvel_product_attack_load_owns(const MarvelProductAttackLoadOwner*a,uint64_t id){
 bool published=false;
 return id&&a&&id==a->singleton&&a->init_complete&&marvel_product_attack_load_read_published(a,&published)&&published&&
 a->ops->owns_actual_native_source_allocation(a->ops->ctx,a->runtime)&&marvel_attack_fx_runtime_still_live(a->runtime);
}
