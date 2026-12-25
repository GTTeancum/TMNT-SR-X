#ifndef MARVEL_PRODUCT_NATIVE_OUTER_FRAME_H
#define MARVEL_PRODUCT_NATIVE_OUTER_FRAME_H
#include "marvel_stage01_product_application_owner.h"
#include "marvel_product_boot_render_registration.h"
#include "marvel_stage01_product_paris_tick.h"
/* Actual native host clock/outer lease for the same original Paris.Tick
 * and boot renderer. The source fixed Context visit and outer render visit
 * are different original identities; never substitute one for the other. */
typedef struct MarvelProductNativeOuterFrameOps {
 void *ctx;
 bool (*owns_running_application)(void*,const MarvelStage01ProductApplicationOwner*);
 bool (*draw_actual_postboot_context)(void*,const MarvelStage01ProductApplicationOwner*,uint64_t);
} MarvelProductNativeOuterFrameOps;
typedef struct MarvelProductNativeOuterFrame {
 const MarvelProductNativeOuterFrameOps *source;
 MarvelStage01ProductApplicationOwner *app;
 MarvelProductParisTick *paris;
 MarvelProductBootRenderRegistration *render;
 MarvelProductBootWorkerOwner *workers;
 SDL_threadID thread;
 uint64_t frequency,last_counter,outer,fixed;
 float elapsed,fixed_dt;
 size_t outer_visits,actual_draws,worker_blocked_draws;
 SDL_atomic_t failed;
 bool prepared,outer_live,fixed_live,worker_render;
} MarvelProductNativeOuterFrame;
bool marvel_product_native_outer_prepare(MarvelProductNativeOuterFrame*,const MarvelProductNativeOuterFrameOps*,MarvelStage01ProductApplicationOwner*,MarvelProductParisTick*,MarvelProductBootRenderRegistration*,MarvelProductBootWorkerOwner*);
bool marvel_product_native_outer_step(MarvelProductNativeOuterFrame*);
bool marvel_product_native_outer_owns_frame(void*,uint64_t,float);
/* Called only from the actual original ParisTick CONTEXT_TICK callback. */
bool marvel_product_native_outer_context_visit(MarvelProductNativeOuterFrame*,uint64_t,uint64_t,float);
bool marvel_product_native_outer_owns_fixed(void*,uint64_t,float);
/* Actual source LoadContext worker suspend true after original bit4 barrier;
 * finally false after real native resource lifecycle, same worker. */
bool marvel_product_native_outer_loader_suspend(void*,bool);
#endif
