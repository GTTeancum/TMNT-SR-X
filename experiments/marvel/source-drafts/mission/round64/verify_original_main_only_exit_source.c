/* HOST-ONLY source admission and exact rejected unsupported routes.
 * Test owner callbacks are not native frontend, user events, or consent. */
#include "marvel_ny_native_context_owner.h"
#include "marvel_product_context_state.h"
#include "scene.h"
#include "marvel_context_exit_fade_guard.h"
#include <SDL.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct Fixture {MarvelNYNativeCurrentContext current;MarvelNYNativeAsyncState state;MarvelNYNativeAsyncFader fade;unsigned ticks,clears,unexpected;} Fixture;
static bool active(void*u,MarvelNYNativeCurrentContext*out){*out=((Fixture*)u)->current;return true;}
static bool state(void*u,MarvelNYNativeAsyncState*out){*out=((Fixture*)u)->state;return true;}
static bool fade(void*u,MarvelNYNativeAsyncFader*out){*out=((Fixture*)u)->fade;return true;}
static bool tick(void*u,float dt){Fixture*f=u;assert(dt==.125f);++f->ticks;return true;}
static bool clear(void*u){Fixture*f=u;++f->clears;f->fade.request_fade_out=false;return true;}
static bool bad_worker(void*u,const MarvelNYNativeCurrentContext*c,MarvelNYNativeContextKind k,uint64_t t,uint64_t w){(void)c;(void)k;(void)t;(void)w;++((Fixture*)u)->unexpected;return false;}
/* Legacy synchronous callbacks linked but must never run in actual
 * Main-only test source requests. */
ContextFade gContextFade;
void contextFadeOut(float d,const uint8_t c[4]){(void)d;(void)c;assert(!"unsupported switch reached native FadeOut");}
void contextFadeTick(float d){(void)d;assert(!"unsupported synchronous tick");}
int main(void){
 Fixture f={.current={MARVEL_NY_NATIVE_MAIN_MENU,41},.state={.loading_state=5},.fade={FADER_FADED_IN,false,false}};uint64_t serial=100;
 MarvelNYNativeAsyncOps a={.ctx=&f,.read_actual_state=state,.clear_actual_fade_out_request=clear,.read_actual_fader=fade,.tick_actual_fader=tick};
 MarvelNYNativeContextOps h={.ctx=&f,.read_active=active,.actual_async=&a};
 MarvelNYNativeContextOwner n={0};
 a.begin_actual_loader=bad_worker;assert(!marvel_ny_native_context_attach_retained_main(&n,&h,&serial));a.begin_actual_loader=NULL;
 f.current.kind=MARVEL_NY_NATIVE_MISSION_SELECT;assert(!marvel_ny_native_context_attach_retained_main(&n,&h,&serial));f.current.kind=MARVEL_NY_NATIVE_MAIN_MENU;
 assert(marvel_ny_native_context_attach_retained_main(&n,&h,&serial)&&n.main_only&&!n.story&&n.current.actual_context==41);
 MarvelNYNativeFrontendSwitch r={.target=MARVEL_NY_NATIVE_MISSION_SELECT,.source_context=41,.source_visit=1,.duration=1,.rgba={0,0,0,255},.fade_out_music=true};
 MarvelNYStorySwitch story={0};uint64_t ticket=0;
 assert(!marvel_ny_native_context_request_frontend(&n,&r,&ticket)&&!marvel_ny_native_context_request(&n,&story,&ticket));
 assert(!ticket&&!n.pending&&serial==100&&!n.loader_worker&&!n.failed);
 MarvelNYNativeAsyncTickResult receipt={0};assert(marvel_ny_native_context_async_tick(&n,.125f,&receipt)&&f.ticks==1&&!receipt.worker_started);
 f.fade=(MarvelNYNativeAsyncFader){FADER_FADING_OUT,true,true};assert(marvel_ny_native_context_async_tick(&n,.125f,&receipt)&&f.ticks==2);
 f.fade=(MarvelNYNativeAsyncFader){FADER_FADED_OUT,true,true};assert(marvel_ny_native_context_async_tick(&n,.125f,&receipt)&&f.ticks==3&&!receipt.worker_started);
 f.state.ticket=99;assert(!marvel_ny_native_context_async_tick(&n,.125f,&receipt)&&n.failed&&f.ticks==3&&!f.unexpected);
 /* Real shared-state API, host-only identity fixture and SDL mutex. */
 int b=0,g=0,obj=0,wrong=0;
 MarvelProductContextState s={.boot=(const void*)&b,.globals=(const void*)&g,.mutex=SDL_CreateMutex(),.ready=true,.manager=7,.generation=9,
    .context=41,.ticket=12,.actual_source_object=&obj,.loading_state=5,.kind=MARVEL_BOOT_MAIN};
 assert(s.mutex);
 assert(!marvel_product_context_state_mark_exiting(&s,42,12,&obj)&&!s.exiting);
 assert(!marvel_product_context_state_mark_exiting(&s,41,13,&obj)&&!s.exiting);
 assert(!marvel_product_context_state_mark_exiting(&s,41,12,&wrong)&&!s.exiting);
 s.worker=4;assert(!marvel_product_context_state_mark_exiting(&s,41,12,&obj)&&!s.exiting);s.worker=0;
 s.pending_ticket=4;assert(!marvel_product_context_state_mark_exiting(&s,41,12,&obj)&&!s.exiting);s.pending_ticket=0;
 s.loading_state=4;assert(!marvel_product_context_state_mark_exiting(&s,41,12,&obj)&&!s.exiting);s.loading_state=5;
 s.kind=MARVEL_BOOT_VIDEO;assert(!marvel_product_context_state_mark_exiting(&s,41,12,&obj)&&!s.exiting);s.kind=MARVEL_BOOT_MAIN;
 assert(marvel_product_context_state_mark_exiting(&s,41,12,&obj)&&s.exiting);
 assert(!marvel_product_context_state_mark_exiting(&s,41,12,&obj)&&s.exiting);
 s.exiting=false;s.handed_off=true;
 assert(!marvel_product_context_state_mark_exiting(&s,41,12,&obj)&&!s.exiting);
 s.postboot_bound=true;s.postboot_kind=MARVEL_NY_NATIVE_MISSION_SELECT;
 assert(!marvel_product_context_state_mark_exiting(&s,41,12,&obj)&&!s.exiting);
 s.postboot_kind=MARVEL_NY_NATIVE_MAIN_MENU;assert(marvel_product_context_state_mark_exiting(&s,41,12,&obj)&&s.exiting);
 bool exit=true;
 for(unsigned j=0;j<4;j++){
    assert(marvel_context_original_should_exit(false,j,&exit)&&!exit);
    assert(marvel_context_original_should_exit(true,j,&exit)&&exit==(j==FADER_FADED_OUT));
 }
 assert(marvel_context_original_should_exit(false,999,&exit)&&!exit);
 assert(!marvel_context_original_should_exit(true,999,&exit));
 SDL_DestroyMutex(s.mutex);
 puts("HOST only: Main-only attach retained identity and Fader ticks; unsupported switch/loader refused; exact exit field 10 negatives, pre/postboot stores and actual native source fade mapping passed. No native guest/user/legal action.");
 return 0;
}
