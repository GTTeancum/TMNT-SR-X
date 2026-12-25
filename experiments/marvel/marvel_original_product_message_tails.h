#ifndef MARVEL_ORIGINAL_PRODUCT_MESSAGE_TAILS_H
#define MARVEL_ORIGINAL_PRODUCT_MESSAGE_TAILS_H
#include "marvel_original_product_message_system.h"
#include "marvel_product_boot_render_registration.h"
#include "marvel_product_source_singletons.h"
/* Concrete source tails for original pre-title and pre-stage frontend.
 * Early source ContextManager already constructed before initial Save9;
 * GameInfoBase.GetSingleton is nullable, not lazy. Achievement getter
 * and source tail belong to the actual MessageSystem owner itself. */
typedef struct {
 void*ctx;
 bool (*owns_actual_application)(void*,const MarvelProductGlobalServices*,uint64_t);
 bool (*owns_actual_context_ctor)(void*,const MarvelProductGlobalServices*,const MarvelStage01NativeBootRuntime*,uint64_t);
 bool (*read_actual_gameinfo_static)(void*,const MarvelProductGlobalServices*,uint64_t*); /* zero is actual null, not unavailable */
} MarvelOriginalProductMessageTailOps;
typedef struct {
 MarvelProductGlobalServices *globals;
 MarvelStage01ProductApplicationOwner *app;
 MarvelStage01NativeBootRuntime *boot;
 MarvelProductBootRenderRegistration *render;
 MarvelProductSourceSingletons *singletons;
 const MarvelOriginalProductMessageTailOps*ops;
 uint64_t generation,context_identity;
 size_t context_calls,current_context_calls,multidash_calls,gameinfo_calls,gameinfo_null;
 bool prepared,failed;
} MarvelOriginalProductMessageTails;
bool marvel_original_product_message_tails_prepare(MarvelOriginalProductMessageTails*,MarvelStage01ProductApplicationOwner*,MarvelProductBootRenderRegistration*,MarvelProductSourceSingletons*,const MarvelOriginalProductMessageTailOps*);
bool marvel_original_product_message_tails_bind_context_ctor(MarvelOriginalProductMessageTails*,uint64_t);
bool marvel_original_product_message_context_tail(void*,const MarvelOriginalGlobalMessage*,bool*);
bool marvel_original_product_message_gameinfo_tail(void*,const MarvelOriginalGlobalMessage*,bool*);
#endif
