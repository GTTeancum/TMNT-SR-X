#ifndef MARVEL_PRODUCT_MISSION_CHARACTER_RECEIPT_H
#define MARVEL_PRODUCT_MISSION_CHARACTER_RECEIPT_H
#include "marvel_product_mission_late_tail.h"
typedef struct MarvelProductMissionCharacterReceipt MarvelProductMissionCharacterReceipt;
typedef struct MarvelProductMissionCharacterReceiptOps {
 void*ctx;
 bool(*owns_actual_completed_source)(void*,const MarvelProductMissionLateTail*);
 bool(*owns_actual_persisted_player)(void*,const MarvelProductNativeTitleInput*,const MarvelSourcePlayer*);
} MarvelProductMissionCharacterReceiptOps;
struct MarvelProductMissionCharacterReceipt {
 const MarvelProductMissionCharacterReceiptOps*ops;
 const MarvelProductPostbootRootBinding*binding;
 const MarvelProductParisRuntimeOwner*runtime;
 const MarvelProductNativeTitleInput*title;
 MarvelSourcePlayerManager*manager;
 MarvelSourcePlayer*player;
 const MarvelStageDataObject*stage;
 /* Prior object is only a preworker identity token; cleared before
    actual worker starts. Worker path never dereferences prior Mission. */
 const void*preworker_object;
 uint64_t old_context,old_ticket,ticket,visit,scan,player_id,controller,save,join,worker,reset_visit;
 unsigned reset_phase;
 char path[128];
 size_t path_size;
 bool prepared,reset_complete,failed;
};
bool marvel_product_mission_character_receipt_capture(MarvelProductMissionCharacterReceipt*,const MarvelProductMissionCharacterReceiptOps*,const MarvelProductMissionLateTail*);
bool marvel_product_mission_character_receipt_owns(const MarvelProductMissionCharacterReceipt*);
bool marvel_product_mission_character_reset_ready(MarvelProductMissionCharacterReceipt*,const MarvelNYNativeCurrentContext*,MarvelNYNativeContextKind,uint64_t ticket);
bool marvel_product_mission_character_owns_reset_getter(const MarvelProductMissionCharacterReceipt*);
bool marvel_product_mission_character_owns_reset_packet(const MarvelProductMissionCharacterReceipt*,uint64_t,uint64_t,unsigned,const void*,bool,const void*);
bool marvel_product_mission_character_read_request_path(void*,MarvelNYNativeContextKind,uint64_t,uint64_t,MarvelCookedBytes*);
#endif
