#ifndef MARVEL_ORIGINAL_PRODUCT_MESSAGE_TAILS_H
#define MARVEL_ORIGINAL_PRODUCT_MESSAGE_TAILS_H
#include "marvel_original_product_message_system.h"
#include "marvel_product_boot_render_registration.h"
#include "marvel_product_source_singletons.h"
#include "marvel_product_process_ctor.h"
/* Concrete source tails for original pre-title and pre-stage frontend.
 * Early source ContextManager already constructed before initial Save9;
 * GameInfoBase.GetSingleton is nullable, not lazy. Achievement getter
 * and source tail belong to the actual MessageSystem owner itself. */
typedef struct {
 void*ctx;
 bool (*owns_actual_application)(void*,const MarvelProductGlobalServices*,uint64_t);
 /* Original MenuContext.ProcessMessage0 actual GameMenu.OnLanguageChanged
  * and ButtonDisplay.RefreshLayout. Must execute real same native owner. */
 bool (*process_current_language)(void*,const MarvelStage01NativeBootRuntime*,const MarvelNYNativeCurrentContext*);
 bool (*process_multidash_language)(void*,MarvelProductMultiDashOwner*);
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 /* Actual Stage #10673 source virtual, including real StageData/Challenge
    list and active Scene, followed by distinct actual MultiDash #1968. */
 bool (*process_actual_prologue_stage_cinematic)(void*,const MarvelNYNativeCurrentContext*,const MarvelOriginalGlobalMessage*);
 bool (*process_actual_multidash_cinematic)(void*,MarvelProductMultiDashOwner*,const MarvelOriginalGlobalMessage*);
#endif
} MarvelOriginalProductMessageTailOps;
typedef struct {
 MarvelProductGlobalServices *globals;
 MarvelStage01ProductApplicationOwner *app;
 MarvelStage01NativeBootRuntime *boot;
 MarvelProductBootRenderRegistration *render;
 MarvelProductProcessCtor *process;
 MarvelProductSourceSingletons *singletons;
 const MarvelOriginalProductMessageTailOps*ops;
 uint64_t generation,context_identity;
 size_t context_calls,current_context_calls,multidash_calls,gameinfo_calls,gameinfo_null;
 bool prepared,failed;
} MarvelOriginalProductMessageTails;
bool marvel_original_product_message_tails_prepare(MarvelOriginalProductMessageTails*,MarvelStage01ProductApplicationOwner*,MarvelProductProcessCtor*,MarvelProductBootRenderRegistration*,MarvelProductSourceSingletons*,const MarvelOriginalProductMessageTailOps*);
bool marvel_original_product_message_tails_bind_context_ctor(MarvelOriginalProductMessageTails*,uint64_t);
bool marvel_original_product_message_context_tail(void*,const MarvelOriginalGlobalMessage*,bool*);
bool marvel_original_product_message_gameinfo_tail(void*,const MarvelOriginalGlobalMessage*,bool*);
#endif
