#ifndef MARVEL_ORIGINAL_LOGO_SOURCE_RETIREMENT_H
#define MARVEL_ORIGINAL_LOGO_SOURCE_RETIREMENT_H
#include "marvel_source_fna_retirement.h"
#if defined(TMNX_MARVEL_FNA_RETIRE_SOURCE) && defined(TMNX_MARVEL_TRIBUTE_LOGO_SESSION_SOURCE)
#include "marvel_stage01_native_boot_runtime.h"
#include "marvel_stage01_product_boot_renderer.h"
#include "marvel_product_frontend_disc_provider.h"
typedef struct MarvelOriginalLogoSourceRetirement MarvelOriginalLogoSourceRetirement;
typedef enum MarvelOriginalLogoRetirePhase { MLSR_PRE=1,MLSR_UNINIT,MLSR_WITHDRAW,MLSR_DISPOSE,MLSR_CONTENT,MLSR_FINISH } MarvelOriginalLogoRetirePhase;
typedef struct MarvelOriginalLogoSourceRetireOps {
 void*ctx;
 /* Complete actual source histories and real source transition, exact
    retained old Context and prior renderer frame; before mutation. */
 bool(*owns_actual_phase)(void*,const MarvelOriginalLogoSourceRetirement*,MarvelOriginalLogoRetirePhase);
 /* ONLY actual derivative native view withdrawal (not source FNA
    Texture.Dispose), after source Uninit with old Context still visible.
    Must verify exact same old consumer and actual prior frame. */
 bool(*withdraw_actual_views)(void*,MarvelOriginalLogoSourceRetirement*);
 /* After actual Context.Dispose and Context=null, release genuine
    detached native derivative master/source-view metadata. No source
    plain FNA resource disposal here; R112 owns that exact occurrence. */
 bool(*retire_actual_native_metadata)(void*,MarvelOriginalLogoSourceRetirement*);
 bool(*owns_actual_detached)(void*,const MarvelOriginalLogoSourceRetirement*);
} MarvelOriginalLogoSourceRetireOps;
struct MarvelOriginalLogoSourceRetirement {
 const MarvelOriginalLogoSourceRetireOps*ops;
 const MarvelSourceFnaRetireOps*fna_ops;
 MarvelStage01NativeBootRuntime*boot;
 MarvelProductFrontendDiscProvider*disc;
 MarvelProductBootRenderer*renderer;
 const MarvelBootContextRequest*request;
 const MarvelStage01NativeBootContextInfo*old;
 const void*object;
 MarvelSourceFnaManager*manager;
 MarvelProductContentContext consumer;
 MarvelSourceFnaRetirement content;
 MarvelFrontendAnimLease final_view;
 uint64_t context,ticket,worker,frame,last_current_frame;
 SDL_threadID thread;
 unsigned phase;
 bool entered,uninitialized,views_detached,context_cleared,metadata_retired,complete,failed;
};
bool marvel_original_logo_source_retirement_run(MarvelOriginalLogoSourceRetirement*,const MarvelOriginalLogoSourceRetireOps*,const MarvelSourceFnaRetireOps*,MarvelStage01NativeBootRuntime*,MarvelProductFrontendDiscProvider*,MarvelProductBootRenderer*,const MarvelBootContextRequest*,uint64_t,uint64_t);
#endif
#endif
