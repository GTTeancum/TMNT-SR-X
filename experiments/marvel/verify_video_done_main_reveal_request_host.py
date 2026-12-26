#!/usr/bin/env python3
"""Host-only exact source helper and ContextState request fixture. Does not
synthesize a native worker, real movie playback, Story or user acceptance."""
from pathlib import Path
import subprocess,sys,tempfile
s=Path(sys.argv[1]).read_text()
a=s.index('static bool owns_video_done_reveal_request(')
b=s.index('bool marvel_product_context_state_worker_begin(',a)
code=s[a:b]
header=r'''
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <assert.h>
#include <string.h>
typedef enum { MARVEL_BOOT_LOGO,MARVEL_BOOT_VIDEO,MARVEL_BOOT_MAIN } MarvelSourceBootKind;
typedef enum { MARVEL_VIDEO_IDLE,MARVEL_VIDEO_PLAYING,MARVEL_VIDEO_SKIPPING,MARVEL_VIDEO_DONE } MarvelSourceOpeningVideoPhase;
typedef struct { const uint8_t *data; size_t size; } Span;
typedef struct { Span main_menu; } Fields;
typedef struct MarvelProductContextState MarvelProductContextState;
typedef struct { MarvelProductContextState *source_context_state; } Ops;
typedef struct {
 uint64_t ticket,source_context;
 MarvelSourceBootKind from,target;
 bool initial,fade_music;
 float duration;
 Span type;
 uint8_t rgba[4];
} MarvelBootContextRequest;
typedef struct {
 bool prepared,failed,ticking,request_pending;
 uint64_t last_visit,current,entered_ticket,worker;
 MarvelSourceBootKind current_kind;
 unsigned loading_state;
 const Ops*ops; const Fields*fields; MarvelBootContextRequest next;
} MarvelBootContextManager;
typedef struct {
 bool live,failed,transition_requested;
 uint64_t context;
 MarvelSourceOpeningVideoPhase phase;
} Opening;
typedef struct { bool stopped,claimed; } Audio;
typedef struct {
 bool prepared,failed,stopped,playing;
 unsigned source_stop_visits;
 uint64_t context;
 Audio audio;
} Video;
typedef struct {
 bool prepared,failed,video_retired;
 uint64_t context,video_context,last_visit;
 MarvelSourceBootKind kind;
 Opening opening; Video video;
} MarvelStage01NativeBootSession;
typedef struct {
 bool registered,loaded,retired;
 MarvelSourceBootKind kind;
 uint64_t id,ticket;
 unsigned base_init,base_reset,base_uninit,source_load,regain_focus;
 const void*actual_source_object;
} MarvelStage01NativeBootContextInfo;
typedef struct {
 bool prepared,failed;
 size_t count;
 const MarvelBootContextManager*manager;
 const MarvelStage01NativeBootSession*session;
 MarvelStage01NativeBootContextInfo records[3];
 const MarvelStage01NativeBootContextInfo*current;
} MarvelStage01NativeBootRegistry;
typedef struct {
 bool prepared,handed_off;
 MarvelProductContextState*source_context_state;
 MarvelBootContextManager manager;
 MarvelStage01NativeBootSession session;
 MarvelStage01NativeBootRegistry registry;
} MarvelStage01NativeBootRuntime;
struct MarvelProductContextState{
 bool handed_off,context_initialized,worker_alive,just_done,failed;
 unsigned loading_state;
 MarvelSourceBootKind kind,pending_kind;
 uint64_t pending_ticket,source_context,worker,context,ticket;
 const void*actual_source_object;
 const MarvelStage01NativeBootRuntime*boot;
};
static bool begin(MarvelProductContextState*s){return s&&!s->failed;}
static bool end(MarvelProductContextState*s,bool ok){if(!ok)s->failed=true;return ok;}
'''
test=r'''
static MarvelStage01NativeBootRuntime boot;
static MarvelProductContextState state;
static Ops ops;
static Fields fields;
static const uint8_t type[]="actual main typed span fixture";
static void setup(void){
 memset(&boot,0,sizeof boot);memset(&state,0,sizeof state);
 ops=(Ops){.source_context_state=&state};
 fields=(Fields){.main_menu={type,sizeof type-1}};
 state=(MarvelProductContextState){.context_initialized=true,.loading_state=4,.kind=MARVEL_BOOT_VIDEO,
   .context=2737,.ticket=2736,.actual_source_object=&boot.session.opening,.boot=&boot};
 boot.prepared=true;boot.source_context_state=&state;
 boot.manager=(MarvelBootContextManager){.prepared=true,.ticking=true,.request_pending=true,.last_visit=915,.current=2737,
   .entered_ticket=2736,.current_kind=MARVEL_BOOT_VIDEO,.ops=&ops,.fields=&fields,
   .next={.ticket=2749,.source_context=2737,.from=MARVEL_BOOT_VIDEO,.target=MARVEL_BOOT_MAIN,.fade_music=true,.type={type,sizeof type-1},.rgba={0,0,0,255}}};
 boot.session=(MarvelStage01NativeBootSession){.prepared=true,.context=2737,.video_context=2737,.last_visit=915,.kind=MARVEL_BOOT_VIDEO,
  .opening={.live=true,.context=2737,.phase=MARVEL_VIDEO_DONE},
  .video={.prepared=true,.stopped=true,.source_stop_visits=1,.context=2737,.audio={.stopped=true}}};
 boot.registry=(MarvelStage01NativeBootRegistry){.prepared=true,.count=2,.manager=&boot.manager,.session=&boot.session,.current=&boot.registry.records[1]};
 boot.registry.records[1]=(MarvelStage01NativeBootContextInfo){.registered=true,.loaded=true,.kind=MARVEL_BOOT_VIDEO,.id=2737,.ticket=2736,
  .base_init=1,.base_reset=1,.source_load=1,.regain_focus=1,.actual_source_object=&boot.session.opening};
}
int main(void){
 setup();
 assert(marvel_product_context_state_request(&state,2749,2737,MARVEL_BOOT_MAIN)&&!state.failed);
 assert(state.loading_state==0&&state.pending_ticket==2749&&state.source_context==2737&&state.pending_kind==MARVEL_BOOT_MAIN);
 /* A duplicate ticket cannot be accepted or overwrite pending state. */
 assert(!marvel_product_context_state_request(&state,2750,2737,MARVEL_BOOT_MAIN)&&state.failed&&state.pending_ticket==2749);
 #define REJECT(change) do{setup();change;assert(!marvel_product_context_state_request(&state,2749,2737,MARVEL_BOOT_MAIN)&&state.failed);assert(state.loading_state==4);}while(0)
 REJECT(state.actual_source_object=NULL);
 REJECT(state.source_context=2737);
 REJECT(state.pending_ticket=999);
 REJECT(state.worker=8);
 REJECT(state.worker_alive=true);
 REJECT(state.just_done=true);
 REJECT(boot.manager.current=4);
 REJECT(boot.manager.entered_ticket=1);
 REJECT(boot.manager.next.ticket=1);
 REJECT(boot.manager.next.source_context=1);
 REJECT(boot.manager.next.target=MARVEL_BOOT_LOGO);
 REJECT(boot.manager.next.type.size=1);
 REJECT(boot.manager.next.rgba[3]=0);
 REJECT(boot.manager.next.duration=.5f);
 REJECT(boot.manager.ticking=false);
 REJECT(boot.manager.last_visit=916);
 REJECT(boot.manager.worker=10);
 REJECT(boot.registry.records[1].loaded=false);
 REJECT(boot.registry.records[1].regain_focus=0);
 REJECT(boot.registry.current=&boot.registry.records[0]);
 REJECT(boot.registry.records[1].actual_source_object=&boot.session.video);
 REJECT(boot.session.opening.phase=MARVEL_VIDEO_PLAYING);
 REJECT(boot.session.opening.transition_requested=true);
 REJECT(boot.session.video.stopped=false);
 REJECT(boot.session.video.audio.claimed=true);
 REJECT(boot.session.video.source_stop_visits=0);
 REJECT(boot.handed_off=true);
 setup();assert(!marvel_product_context_state_request(&state,2736,2737,MARVEL_BOOT_MAIN));
 setup();assert(!marvel_product_context_state_request(&state,2748,2737,MARVEL_BOOT_MAIN));
 setup();assert(!marvel_product_context_state_request(&state,2749,1,MARVEL_BOOT_MAIN));
 setup();assert(!marvel_product_context_state_request(&state,2749,2737,MARVEL_BOOT_VIDEO));
 /* Ordinary state5 and initial state0 old cases preserved without the
    new state4-only source Video proof requirement. */
 setup();state.loading_state=5;boot.manager.ticking=false;
 assert(marvel_product_context_state_request(&state,2749,2737,MARVEL_BOOT_MAIN)&&state.pending_ticket==2749);
 setup();state.loading_state=0;state.context=0;state.kind=MARVEL_BOOT_LOGO;state.ticket=0;
 assert(marvel_product_context_state_request(&state,2,0,MARVEL_BOOT_LOGO)&&state.pending_ticket==2);
}
'''
with tempfile.TemporaryDirectory() as tmp:
 d=Path(tmp);c=d/'fixture.c';exe=d/'fixture'
 c.write_text(header+code+test)
 subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-fsanitize=undefined','-fno-sanitize-recover=all',str(c),'-o',str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
print('PASS extracted source Video.StateDone state4 exact request, wrong owner/ticket/pending/worker/visit/lifecycle/Stop negatives, unchanged state5/initial0; host fixture only')
