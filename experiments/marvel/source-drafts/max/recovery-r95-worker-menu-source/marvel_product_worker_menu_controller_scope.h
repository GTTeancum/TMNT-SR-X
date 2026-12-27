#ifndef MARVEL_PRODUCT_WORKER_MENU_CONTROLLER_SCOPE_H
#define MARVEL_PRODUCT_WORKER_MENU_CONTROLLER_SCOPE_H
#include "marvel_product_postboot_frontend.h"
#include <stdatomic.h>
/* Worker-only source MenuContext.ResetController #13931. One stable
 * process local PlayerInfo and same controller, no Main context object,
 * no physical sample, no source action or legal state write. */
typedef struct MarvelProductWorkerMenuControllerScope MarvelProductWorkerMenuControllerScope;
typedef struct MarvelProductWorkerMenuControllerScopeOps {
 void *ctx;
 /* Main: genuine retained process binding and actual pending request.
    Worker: same binding and exact source loader TLS; no old Main reads. */
 bool (*owns_actual_process_binding)(void*,const MarvelProductWorkerMenuControllerScope*,bool worker);
} MarvelProductWorkerMenuControllerScopeOps;
struct MarvelProductWorkerMenuControllerScope {
 const MarvelProductWorkerMenuControllerScopeOps *ops;
 MarvelProductPostbootRootBinding *binding;
 MarvelProductPostbootFrontend *frontend;
 MarvelProductGlobalServices *globals;
 MarvelSourcePlayerManager *manager;
 const MarvelSourcePlayer *player;
 const MarvelSourceControllerOwner *controller;
 const MarvelSourceGameplayController *gameplay;
 _Atomic(const char*) *active_set;
 uint64_t generation,manager_id,player_id,controller_id,save_id,join_id,attachment,request_ticket;
 unsigned seat;
 bool prepared;
};
bool marvel_product_worker_menu_controller_prepare(MarvelProductWorkerMenuControllerScope*,const MarvelProductWorkerMenuControllerScopeOps*,
 MarvelProductPostbootRootBinding*,MarvelProductPostbootFrontend*,uint64_t request_ticket,const MarvelSourcePlayer*,const MarvelSourceControllerOwner*,
 const MarvelSourceGameplayController*,_Atomic(const char*)*);
bool marvel_product_worker_menu_controller_owns_getter(const MarvelProductWorkerMenuControllerScope*);
bool marvel_product_worker_menu_controller_set_active(void*,const MarvelSourcePlayer*);
#endif
