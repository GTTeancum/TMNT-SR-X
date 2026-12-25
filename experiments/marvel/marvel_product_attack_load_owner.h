#ifndef MARVEL_PRODUCT_ATTACK_LOAD_OWNER_H
#define MARVEL_PRODUCT_ATTACK_LOAD_OWNER_H
#include "marvel_stage01_product_global_services.h"
#include "marvel_attack_fx_runtime.h"
/* Source noneditor actual global AttackList.Load(false). Native canonical
 * rows and original singleton published before virtual Init; concurrent
 * custom worker calls Setup(false), not a second Init. */
typedef struct MarvelProductAttackLoadOps {
 void *ctx;
 bool (*read_actual_source)(void*,const char*,MarvelCookedBytes*,uint64_t*);
 bool (*owns_actual_source)(void*,const char*,MarvelCookedBytes,uint64_t);
 bool (*prepare_actual_native_init_resources)(void*,MarvelAttackFXRuntime*);
 bool (*bind_actual_init_ops)(void*,MarvelAttackFXRuntime*);
 bool (*publish_actual_singleton)(void*,const MarvelNativeAttackOwner*,uint64_t*);
 bool (*owns_actual_singleton)(void*,const MarvelNativeAttackOwner*,uint64_t);
 bool (*owns_actual_native_source_allocation)(void*,const MarvelAttackFXRuntime*);
 bool (*read_actual_noneditor)(void*,bool*);
} MarvelProductAttackLoadOps;
typedef struct MarvelProductAttackLoadOwner {
 const MarvelProductAttackLoadOps *ops;
 MarvelProductGlobalServices *globals;
 MarvelAttackFXRuntime *runtime;
 MarvelCookedBytes source;
 uint64_t content,singleton;
 SDL_atomic_t published;
 bool prepared,failed,init_complete;
} MarvelProductAttackLoadOwner;
bool marvel_product_attack_load_prepare(MarvelProductAttackLoadOwner*,const MarvelProductAttackLoadOps*,MarvelProductGlobalServices*,MarvelAttackFXRuntime*);
bool marvel_product_attack_load_visit(MarvelProductAttackLoadOwner*,uint64_t*);
bool marvel_product_attack_load_owns(const MarvelProductAttackLoadOwner*,uint64_t);
bool marvel_product_attack_load_read_published(const MarvelProductAttackLoadOwner*,bool*);
#endif
