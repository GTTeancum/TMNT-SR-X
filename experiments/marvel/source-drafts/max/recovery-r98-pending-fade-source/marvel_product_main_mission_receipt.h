#ifndef MARVEL_PRODUCT_MAIN_MISSION_RECEIPT_H
#define MARVEL_PRODUCT_MAIN_MISSION_RECEIPT_H
#include "marvel_product_main_story_switch.h"
#include "marvel_product_process_player_root.h"
/* Capture the first actual Main -> Mission request AFTER the real
 * source action returns, before any ContextInfo retirement. The
 * completed-choice proof is independent of the StorySwitch fields.
 * No consent, user input, Save writes or context mutation here. */
typedef struct MarvelProductMainMissionReceipt {
 const MarvelProductPostbootRootBinding*binding;
 const MarvelProductParisRuntimeOwner*runtime;
 const MarvelProductNativeTitleInput*title;
 const MarvelSourcePlayerManager*manager;
 const MarvelSourcePlayer*player;
 uint64_t old_context,ticket,visit,scan,player_id,controller_id,save_id,join_token;
 bool from_popup,prepared;
} MarvelProductMainMissionReceipt;
typedef struct MarvelProductMainMissionReceiptOps {
 void*ctx;
 bool(*owns_actual_completed_choice)(void*,const MarvelProductMainStorySwitch*);
 /* Actual independent persisted accepted Save proof BEFORE capture.
  * Current unaccepted-only native writer cannot satisfy this. */
 bool(*owns_actual_completed_choice_save)(void*,const MarvelProductNativeTitleInput*,const MarvelSourcePlayer*);
} MarvelProductMainMissionReceiptOps;
bool marvel_product_main_mission_receipt_capture(MarvelProductMainMissionReceipt*,const MarvelProductMainMissionReceiptOps*,const MarvelProductMainStorySwitch*,const MarvelProductParisRuntimeOwner*);
bool marvel_product_main_mission_receipt_owns(const MarvelProductMainMissionReceipt*,const MarvelProductProcessPlayerRoot*,uint64_t old_context,uint64_t ticket,uint64_t visit);
#endif
