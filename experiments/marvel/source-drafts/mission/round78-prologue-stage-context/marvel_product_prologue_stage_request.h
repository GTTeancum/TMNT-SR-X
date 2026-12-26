#ifndef MARVEL_PRODUCT_PROLOGUE_STAGE_REQUEST_H
#define MARVEL_PRODUCT_PROLOGUE_STAGE_REQUEST_H
#include "marvel_product_prologue_switch_owner.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelProductPrologueStageRequest MarvelProductPrologueStageRequest;
typedef struct MarvelProductPrologueStageRequestOps {
 void*ctx;
 /* Genuine reached CutsceneContext.End source request with actual
    distinct Prologue Stage renderer/scene/content/Save providers ready.
    No unsupported root may bind by returning true for a pathname alone. */
 bool(*owns_actual_end)(void*,const MarvelProductPrologueStageRequest*,uint64_t visit,MarvelCookedBytes,bool fade_music);
 /* Independent source exact #20091 GameInfo getter occurrence, before
    actual ResetReady/worker begins. Retained same source StageData. */
 bool(*owns_actual_stage_data_get)(void*,const MarvelProductPrologueStageRequest*,uint64_t ticket);
} MarvelProductPrologueStageRequestOps;
struct MarvelProductPrologueStageRequest {
 const MarvelProductPrologueStageRequestOps*ops;
 const MarvelProductPrologueSwitchOwner*entry;
 const MarvelProductPrologueCutsceneSource*cutscene;
 MarvelProductPostbootRootBinding*binding;
 MarvelNYNativeFrontendSwitch request;
 MarvelCookedBytes path;
 uint64_t ticket,cutscene_context,cutscene_ticket,visit;
 bool prepared,requesting,requested,failed,getter_live;
};
bool marvel_product_prologue_stage_request_prepare(MarvelProductPrologueStageRequest*,const MarvelProductPrologueSwitchOwner*,const MarvelProductPrologueCutsceneSource*,const MarvelProductPrologueStageRequestOps*);
bool marvel_product_prologue_stage_request_next(void*,MarvelCookedBytes,float,const uint8_t[4],bool,bool);
bool marvel_product_prologue_stage_request_owns_switch(void*,const MarvelNYNativeCurrentContext*,const MarvelNYNativeFrontendSwitch*,uint64_t);
bool marvel_product_prologue_stage_request_read_path(void*,MarvelNYNativeContextKind,uint64_t,uint64_t,MarvelCookedBytes*);
bool marvel_product_prologue_stage_request_owns_request(void*,uint64_t,uint64_t,MarvelCookedBytes);
bool marvel_product_prologue_stage_request_owns_gameinfo_getter(const MarvelProductPrologueStageRequest*);
bool marvel_product_prologue_stage_request_read_stage_data(void*,const MarvelNYNativeCurrentContext*,uint64_t,const MarvelStageDataObject**);
#endif
#endif
