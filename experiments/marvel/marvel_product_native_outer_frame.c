#include "marvel_product_native_outer_frame.h"
#include <SDL.h>
#include <math.h>
#include <float.h>
volatile unsigned marvel_native_outer_diagnostic_phase;
static bool fail(MarvelProductNativeOuterFrame*f){if(f)SDL_AtomicSet(&f->failed,1);return false;}
static bool live(const MarvelProductNativeOuterFrame*f){return f&&f->prepared&&!SDL_AtomicGet((SDL_atomic_t*)&f->failed)&&f->source&&f->app&&f->app->prepared&&f->app->constructor_complete&&f->app->boot_prepared&&!f->app->failed&&
 f->paris&&f->paris->prepared&&!f->paris->failed&&f->render&&f->render->prepared&&!f->render->failed&&f->render->globals==f->app->globals&&f->render->boot==f->app->boot&&
 f->workers&&f->workers->prepared&&!f->workers->failed&&f->workers->globals==f->app->globals&&f->source->owns_running_application(f->source->ctx,f->app);}
bool marvel_product_native_outer_prepare(MarvelProductNativeOuterFrame*f,const MarvelProductNativeOuterFrameOps*o,MarvelStage01ProductApplicationOwner*a,MarvelProductParisTick*p,MarvelProductBootRenderRegistration*r,MarvelProductBootWorkerOwner*w){
 if(!f||f->prepared||!o||!o->owns_running_application||!o->draw_actual_postboot_context||!a||!p||!r||!w||p->last_outer)return false;
 Uint64 freq=SDL_GetPerformanceFrequency(),now=SDL_GetPerformanceCounter();SDL_threadID tid=SDL_ThreadID();if(!freq||!now||!tid)return false;
 *f=(MarvelProductNativeOuterFrame){.source=o,.app=a,.paris=p,.render=r,.workers=w,.thread=tid,.frequency=freq,.last_counter=now,.prepared=true};return live(f)||fail(f);
}
bool marvel_product_native_outer_owns_frame(void*u,uint64_t v,float dt){MarvelProductNativeOuterFrame*f=u;return live(f)&&f->outer_live&&f->thread==SDL_ThreadID()&&v&&v==f->outer&&dt==f->elapsed;}
bool marvel_product_native_outer_owns_fixed(void*u,uint64_t v,float dt){MarvelProductNativeOuterFrame*f=u;return live(f)&&f->outer_live&&f->fixed_live&&f->thread==SDL_ThreadID()&&
 f->paris->last_outer==f->outer&&v&&v==f->fixed&&f->paris->next_fixed==v&&dt==f->fixed_dt&&dt==0.01666666753590107f;
}
bool marvel_product_native_outer_context_visit(MarvelProductNativeOuterFrame*f,uint64_t outer,uint64_t fixed,float dt){
 if(!live(f)||!f->outer_live||f->fixed_live||outer!=f->outer||f->paris->last_outer!=outer||fixed!=f->paris->next_fixed||fixed<=f->fixed||dt!=0.01666666753590107f||f->thread!=SDL_ThreadID()||!f->render->renderer.outer_live)return fail(f);
 f->fixed=fixed;f->fixed_dt=dt;f->fixed_live=true;bool ok=marvel_stage01_product_application_context_tick(f->app,fixed,dt);f->fixed_live=false;return ok||fail(f);
}
static bool begin_draw_owner(MarvelProductNativeOuterFrame*f){MarvelProductBootRenderer*r=&f->render->renderer;
 if(!r->tail_ready||!r->original_context_targets)return true;
 return r->outer_live||marvel_product_boot_renderer_begin_outer(r,f->outer,f->elapsed);
}
bool marvel_product_native_outer_step(MarvelProductNativeOuterFrame*f){
 marvel_native_outer_diagnostic_phase=1;
 if(!live(f)||f->outer_live||f->fixed_live||f->thread!=SDL_ThreadID())return fail(f);
 marvel_native_outer_diagnostic_phase=2;
 Uint64 now=SDL_GetPerformanceCounter();if(!now||now<f->last_counter||SDL_GetPerformanceFrequency()!=f->frequency)return fail(f);
 double dt=(double)(now-f->last_counter)/(double)f->frequency;if(!isfinite(dt)||dt<0||dt>FLT_MAX)return fail(f);
 f->last_counter=now;f->elapsed=(float)dt;
 marvel_native_outer_diagnostic_phase=3;
 MarvelProductGlobalServices*g=f->app->globals;if(!marvel_product_global_services_identity_begin(g))return fail(f);
 bool have=*g->serial<UINT64_MAX;if(have)f->outer=++*g->serial;if(!marvel_product_global_services_identity_end(g)||!have)return fail(f);
 f->outer_live=true;++f->outer_visits;MarvelProductBootRenderer*r=&f->render->renderer;
 marvel_native_outer_diagnostic_phase=4;
 bool ok=begin_draw_owner(f)&&(marvel_native_outer_diagnostic_phase=5,marvel_product_paris_tick(f->paris,f->outer,f->elapsed));
 /* First real source StartInit may create targets during this Paris.Tick.
  * Enter native draw ownership only after that actual source completion. */
 if(ok){marvel_native_outer_diagnostic_phase=6;ok=begin_draw_owner(f);}
 if(ok&&r->outer_live){
  if(!r->outer_lock){++f->worker_blocked_draws;}
  else if(f->app->boot->queued){bool current=false;
   marvel_native_outer_diagnostic_phase=7;ok=marvel_product_boot_renderer_begin_context(r,&current);
   if(ok&&current){marvel_native_outer_diagnostic_phase=8;ok=f->app->handed_off?f->source->draw_actual_postboot_context(f->source->ctx,f->app,r->frame_context):marvel_stage01_native_boot_runtime_draw_context(f->app->boot);}
   if(ok){marvel_native_outer_diagnostic_phase=9;ok=marvel_product_boot_renderer_end_context(r)&&(marvel_native_outer_diagnostic_phase=10,marvel_product_boot_renderer_present(r));}
   if(ok)++f->actual_draws;
  }
 }
 /* Never report actual completed frame if source draw failed. Native frame
  * owner ends only real reached source render lease; sticky failure. */
 if(r->outer_live){if(r->in_frame){if(ok)marvel_native_outer_diagnostic_phase=11;C3D_FrameEnd(0);r->in_frame=false;ok=false;}if(!marvel_product_boot_renderer_end_outer(r)){if(ok)marvel_native_outer_diagnostic_phase=12;ok=false;}}
 f->outer_live=false;if(ok)marvel_native_outer_diagnostic_phase=100;return ok||fail(f);
}
bool marvel_product_native_outer_loader_suspend(void*u,bool value){MarvelProductNativeOuterFrame*f=u;
 if(!live(f)||f->thread==SDL_ThreadID())return false;
 MarvelStage01NativeBootLoadWorker*w=&f->app->boot->worker;
 if(!marvel_stage01_native_boot_load_on_worker(w,w->worker,&w->request))return false;
 MarvelProductBootRenderer*r=&f->render->renderer;
 if(value){if(f->worker_render||!marvel_product_boot_worker_owner_suspend(f->workers,true))return false;
  if(!marvel_product_boot_renderer_begin_worker(r)){(void)marvel_product_boot_worker_owner_suspend(f->workers,false);return false;}f->worker_render=true;return true;}
 if(!f->worker_render)return false;bool ok=marvel_product_boot_renderer_end_worker(r);f->worker_render=false;
 return marvel_product_boot_worker_owner_suspend(f->workers,false)&&ok;
}
