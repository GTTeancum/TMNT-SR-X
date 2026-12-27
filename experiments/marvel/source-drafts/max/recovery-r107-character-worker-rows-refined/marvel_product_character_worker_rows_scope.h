#ifndef MARVEL_PRODUCT_CHARACTER_WORKER_ROWS_SCOPE_H
#define MARVEL_PRODUCT_CHARACTER_WORKER_ROWS_SCOPE_H
#include "marvel_product_native_title_input.h"
#include "marvel_product_paris_runtime_owner.h"
#include "marvel_product_mission_character_receipt.h"
/* Later genuine Mission-to-CharacterSelect source PlayerManager visit.
 * No prior Main/Mission UI reuse, legal action, Save write or selection. */
typedef struct MarvelProductCharacterWorkerRowsScope MarvelProductCharacterWorkerRowsScope;
typedef struct MarvelProductCharacterWorkerRowsScopeOps {
 void *ctx;
 /* Independent durable accepted record proof even while genuine new
    Character.Reset has issued a later stage Save request. Never infer
    acceptance from a mutable bit or require false pending flags. */
 bool(*owns_actual_retained_accepted_save)(void*,const MarvelProductCharacterWorkerRowsScope*);
 bool(*owns_actual_tail_complete)(void*,const MarvelProductCharacterWorkerRowsScope*);
} MarvelProductCharacterWorkerRowsScopeOps;
struct MarvelProductCharacterWorkerRowsScope {
 const MarvelProductCharacterWorkerRowsScopeOps*ops;
 const MarvelProductMissionCharacterReceipt*receipt;
 MarvelProductNativeTitleInput*title;
 const MarvelProductParisRuntimeOwner*runtime;
 const MarvelProductPostbootRootBinding*binding;
 MarvelSourcePlayerManager*manager;
 const MarvelSourcePlayer*player;
 uint64_t old_context,ticket,accepted_visit,last_visit,last_scan,outer,visit,scan;
 float dt;
 TmnxOriginalPadSample raw;
 MarvelProductPostbootWorkerPlayerObservation observation;
 bool prepared,rows_live,rows_done,failed,finished;
};
bool marvel_product_character_worker_rows_prepare(MarvelProductCharacterWorkerRowsScope*,const MarvelProductCharacterWorkerRowsScopeOps*,
 MarvelProductNativeTitleInput*,const MarvelProductMissionCharacterReceipt*,const MarvelProductMissionControllerScope*,float);
bool marvel_product_character_worker_rows_begin(MarvelProductCharacterWorkerRowsScope*,uint64_t outer,uint64_t visit,float dt);
bool marvel_product_character_worker_rows_owns(const MarvelProductCharacterWorkerRowsScope*,uint64_t manager,uint64_t controller,uint64_t visit);
bool marvel_product_character_worker_rows_finish(MarvelProductCharacterWorkerRowsScope*);
bool marvel_product_character_worker_rows_owns_tail(const MarvelProductCharacterWorkerRowsScope*,uint64_t outer,uint64_t visit,float dt);
bool marvel_product_character_worker_rows_set_ready(const MarvelProductCharacterWorkerRowsScope*,const MarvelProductBootContextTailOwner*,MarvelSourcePlayer*,uint64_t context,MarvelCookedBytes name);
bool marvel_product_character_worker_rows_tail_complete(const MarvelProductCharacterWorkerRowsScope*,const MarvelProductBootContextTailOwner*);
bool marvel_product_character_worker_rows_consume_tail(MarvelProductCharacterWorkerRowsScope*);
#endif
