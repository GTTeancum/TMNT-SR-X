#ifndef MARVEL_PRODUCT_PROCESS_PLAYER_ROOT_H
#define MARVEL_PRODUCT_PROCESS_PLAYER_ROOT_H
#include "marvel_product_process_player_rows_scope.h"
#include "marvel_product_port_save_owner.h"
/* Direct future root adapter. Actual accepted source request and native
 * persisted accepted-read proof are mandatory independent callbacks.
 * Current unaccepted-only native port writer cannot qualify. */
typedef struct MarvelProductProcessPlayerRoot MarvelProductProcessPlayerRoot;
typedef struct MarvelProductProcessPlayerRootOps {
 void *ctx;
 bool(*owns_actual_root)(void*,const MarvelProductProcessPlayerRoot*);
 bool(*owns_actual_accepted_request)(void*,const MarvelProductProcessPlayerRoot*,uint64_t old_context,uint64_t ticket,uint64_t visit);
 bool(*owns_actual_persisted_accepted_save)(void*,const MarvelProductPortSaveOwner*,const MarvelSourceSaveGame*,uint64_t receipt);
} MarvelProductProcessPlayerRootOps;
struct MarvelProductProcessPlayerRoot {
 const MarvelProductProcessPlayerRootOps *source;
 MarvelProductProcessPlayerRowsScope rows;
 MarvelProductProcessPlayerRowsScopeOps row_ops;
 MarvelProductPortSaveOwner *port;
 MarvelSourceSaveOwner *save;
 MarvelProductBootContextTailOwner *tail;
 bool prepared;
};
bool marvel_product_process_player_root_prepare(MarvelProductProcessPlayerRoot*,const MarvelProductProcessPlayerRootOps*,
 MarvelProductNativeTitleInput*,MarvelProductParisRuntimeOwner*,MarvelProductPostbootRootBinding*,MarvelProductPortSaveOwner*,
 uint64_t old_context,uint64_t ticket,uint64_t accepted_visit);
/* Revalidate the actual accepted request and persisted source Save;
 * no writes and no accepted-state inference. */
bool marvel_product_process_player_root_owns_accepted_persisted(const MarvelProductProcessPlayerRoot*);
bool marvel_product_process_player_root_tick(MarvelProductProcessPlayerRoot*,MarvelSourcePlayerManager*,uint64_t outer,uint64_t fixed,float dt);
bool marvel_product_process_player_root_owns_player(const MarvelProductProcessPlayerRoot*,const MarvelSourcePlayerManager*,const MarvelSourcePlayer*);
bool marvel_product_process_player_root_owns_tail(void*,const MarvelSourcePlayerManager*,uint64_t outer,uint64_t fixed,float dt);
bool marvel_product_process_player_root_read_tail(void*,const MarvelSourcePlayerManager*,uint64_t outer,uint64_t fixed,float dt,bool*);
bool marvel_product_process_player_root_finish_tail(void*,const MarvelSourcePlayerManager*,uint64_t outer,uint64_t fixed,float dt);
bool marvel_product_process_player_root_set_ready(void*,MarvelSourcePlayer*,uint64_t context,MarvelCookedBytes name);
#endif
