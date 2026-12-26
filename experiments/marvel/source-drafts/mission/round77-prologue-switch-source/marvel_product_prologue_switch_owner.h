#ifndef MARVEL_PRODUCT_PROLOGUE_SWITCH_OWNER_H
#define MARVEL_PRODUCT_PROLOGUE_SWITCH_OWNER_H
#include "marvel_product_main_prologue_stage_lookup.h"
#include "marvel_stage01_source_save_owner.h"
#include "marvel_product_prologue_cutscene_source.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelProductPrologueSwitchOwner MarvelProductPrologueSwitchOwner;
typedef enum MarvelPrologueSwitchPhase {
 MARVEL_PROLOGUE_SWITCH_UNIQUE_SAVES=1,MARVEL_PROLOGUE_SWITCH_LAST_STAGE,
 MARVEL_PROLOGUE_SWITCH_ENABLE_SAVE,MARVEL_PROLOGUE_SWITCH_REQUEST_SAVE,
 MARVEL_PROLOGUE_SWITCH_STORE_STAGE,MARVEL_PROLOGUE_SWITCH_INTRO_CHECK,
 MARVEL_PROLOGUE_SWITCH_CUTSCENE_LIST,
 MARVEL_PROLOGUE_SWITCH_NEXT_TYPE,MARVEL_PROLOGUE_SWITCH_REQUEST,
 MARVEL_PROLOGUE_SWITCH_IS_PROLOGUE,MARVEL_PROLOGUE_SWITCH_REMOVE_GUESTS,MARVEL_PROLOGUE_SWITCH_DISCONNECT
} MarvelPrologueSwitchPhase;
typedef struct MarvelProductPrologueSwitchOps {
 void*ctx;
 /* Independent actual accepted/persisted Save and native source writer,
    complete distinct Prologue Cutscene AND subsequent Stage provider proof.
    Read-only, BEFORE any #10763 source mutation, cannot fake capability. */
 bool(*preflight)(void*,const MarvelProductPrologueSwitchOwner*,const MarvelSourcePlayer*,const MarvelStageDataObject*,const MarvelSourceSaveGame**);
 /* Actual #10763 GetSingleton -> #10306 GetUniquePlayerSaves<PlayerSave>,
    distinct real getter/list iteration on actual manager in source order.
    Exactly one current genuine local player in this supported scope. */
 bool(*unique_player_save)(void*,const MarvelProductPrologueSwitchOwner*,const MarvelSourcePlayerManager*,const MarvelSourceSaveGame**);
 /* Actual same native Save lock/backing setters, not save completion.
    Root must perform #13362/#13352/#13385 as reached; no EULA mutation. */
 bool(*set_last_stage)(void*,const MarvelProductPrologueSwitchOwner*,const MarvelSourceSaveGame*,const MarvelStageDataObject*);
 bool(*set_save_disabled)(void*,const MarvelProductPrologueSwitchOwner*,const MarvelSourceSaveGame*,bool);
 bool(*set_request_save)(void*,const MarvelProductPrologueSwitchOwner*,const MarvelSourceSaveGame*,bool);
 /* Genuine process CutsceneContext static owner, new one-element actual
    array and actual typeof(Stage). No Stage01 substitution. */
 bool(*read_intro)(void*,const MarvelProductPrologueSwitchOwner*,const MarvelStageDataObject*,MarvelCookedBytes*);
 bool(*set_cutscene_list)(void*,const MarvelProductPrologueSwitchOwner*,MarvelCookedBytes);
 bool(*set_next_type)(void*,const MarvelProductPrologueSwitchOwner*,MarvelCookedBytes);
 bool(*read_actual_statics)(void*,const MarvelProductPrologueSwitchOwner*,MarvelPrologueCutsceneStatics*);
 /* Actual reached source RemoveLocalGuests via new Singleton, reverse
    PlayerInfo iteration; then actual NetworkManager.Disconnect(false). */
 bool(*read_is_prologue)(void*,const MarvelProductPrologueSwitchOwner*,const MarvelStageDataObject*,bool*);
 bool(*remove_local_guests)(void*,const MarvelProductPrologueSwitchOwner*);
 bool(*disconnect)(void*,const MarvelProductPrologueSwitchOwner*,bool);
} MarvelProductPrologueSwitchOps;
struct MarvelProductPrologueSwitchOwner {
 const MarvelProductPrologueSwitchOps*ops;
 MarvelProductMainStorySwitch*story;
 const MarvelProductMainPrologueStageLookup*lookup;
 const MarvelStageDataObject*stage;
 const MarvelSourceSaveGame*save;
 const void*static_owner;
 const MarvelCookedBytes*list;
 MarvelCookedBytes path;
 uint64_t context,visit,ticket;
 MarvelPrologueSwitchPhase phase;
 bool prepared,failed,requested,complete;
};
bool marvel_product_prologue_switch_prepare(MarvelProductPrologueSwitchOwner*,MarvelProductMainStorySwitch*,const MarvelProductMainPrologueStageLookup*,const MarvelProductPrologueSwitchOps*);
bool marvel_product_prologue_switch_visit(void*,const MarvelProductMainStorySwitch*,const MarvelStageDataObject*,bool,bool);
bool marvel_product_prologue_switch_owns_phase(const MarvelProductPrologueSwitchOwner*,MarvelPrologueSwitchPhase);
bool marvel_product_prologue_switch_owns_stage_store(const MarvelProductPrologueSwitchOwner*,MarvelProductStageStoreKind,const MarvelStageDataObject*,uint64_t);
bool marvel_product_prologue_switch_owns_switch(void*,const MarvelNYNativeCurrentContext*,const MarvelNYNativeFrontendSwitch*,uint64_t);
bool marvel_product_prologue_switch_read_path(void*,MarvelNYNativeContextKind,uint64_t,uint64_t,MarvelCookedBytes*);
bool marvel_product_prologue_switch_owns_request(void*,uint64_t,uint64_t,MarvelCookedBytes);
#endif
#endif
