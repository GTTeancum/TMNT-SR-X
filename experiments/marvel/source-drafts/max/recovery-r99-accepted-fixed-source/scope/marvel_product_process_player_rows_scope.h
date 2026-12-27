#ifndef MARVEL_PRODUCT_PROCESS_PLAYER_ROWS_SCOPE_H
#define MARVEL_PRODUCT_PROCESS_PLAYER_ROWS_SCOPE_H
#include "marvel_product_native_title_input.h"
#include "marvel_product_paris_runtime_owner.h"
#include "marvel_product_postboot_root_binding.h"
/* First actual Main-to-Mission process-only PlayerManager source visit.
 * This owner grants no context input, Save writes, legal action or roster. */
typedef struct MarvelProductProcessPlayerRowsScope MarvelProductProcessPlayerRowsScope;
typedef struct MarvelProductProcessPlayerRowsScopeOps {
 void *ctx;
 bool(*owns_actual_accepted_request)(void*,const MarvelProductProcessPlayerRowsScope*);
 bool(*owns_actual_persisted_player)(void*,const MarvelProductProcessPlayerRowsScope*);
 bool(*owns_actual_tail_complete)(void*,const MarvelProductProcessPlayerRowsScope*);
} MarvelProductProcessPlayerRowsScopeOps;
struct MarvelProductProcessPlayerRowsScope {
 const MarvelProductProcessPlayerRowsScopeOps*ops;
 MarvelProductNativeTitleInput*title;
 const MarvelProductParisRuntimeOwner*runtime;
 const MarvelProductPostbootRootBinding*binding;
 MarvelSourcePlayerManager*manager;
 const MarvelSourcePlayer*player;
 uint64_t old_context,ticket,accepted_visit,last_visit,last_scan,outer,visit,scan;
 float dt;
 TmnxOriginalPadSample raw,accepted_raw;
 MarvelProductPostbootWorkerPlayerObservation observation;
 bool prepared,rows_live,rows_done,failed,accepted_from_popup;
};
bool marvel_product_process_player_rows_prepare(MarvelProductProcessPlayerRowsScope*,const MarvelProductProcessPlayerRowsScopeOps*,
 MarvelProductNativeTitleInput*,const MarvelProductParisRuntimeOwner*,const MarvelProductPostbootRootBinding*,uint64_t old_context,uint64_t ticket,uint64_t accepted_visit);
bool marvel_product_process_player_rows_begin(MarvelProductProcessPlayerRowsScope*,uint64_t outer,uint64_t visit,float dt);
bool marvel_product_process_player_rows_owns(const MarvelProductProcessPlayerRowsScope*,uint64_t manager,uint64_t controller,uint64_t visit);
bool marvel_product_process_player_rows_finish(MarvelProductProcessPlayerRowsScope*);
bool marvel_product_process_player_rows_owns_tail(const MarvelProductProcessPlayerRowsScope*,uint64_t outer,uint64_t visit,float dt);
bool marvel_product_process_player_rows_set_ready(const MarvelProductProcessPlayerRowsScope*,const MarvelProductBootContextTailOwner*,MarvelSourcePlayer*,uint64_t context,MarvelCookedBytes name);
bool marvel_product_process_player_rows_tail_complete(const MarvelProductProcessPlayerRowsScope*,const MarvelProductBootContextTailOwner*);
bool marvel_product_process_player_rows_consume_tail(MarvelProductProcessPlayerRowsScope*);
#endif
