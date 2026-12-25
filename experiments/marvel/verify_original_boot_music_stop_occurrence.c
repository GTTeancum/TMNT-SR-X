/* HOST unit fixture only. Links exact existing native contextFade functions
 * (extract ContextFade gContextFade through contextFadeIntensity from
 * source/scene.c for dependency-isolated host test). Mocked worker/current
 * registry proves sequencing, not actual native context/input/consent. */
#include "marvel_stage01_source_boot_context_manager.h"
#include "scene.h"
#include "marvel_product_context_state.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct Fixture {
    MarvelBootContextManager m;
    MarvelSourceBootFrontendFields fields;
    uint64_t serial,worker,registered,ticket;
    MarvelSourceBootKind target;
    unsigned ticks,starts,fadeins,messages,hides,music,debug,overlays,dlc;
    bool ready,transition;
} Fixture;
static MarvelCookedBytes key(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool globals(void*u,const MarvelSourceBootFrontendFields*f){Fixture*x=u;return f==&x->fields&&f->ready;}
static bool occurrence(void*u,const MarvelBootContextRequest*q){
    Fixture*x=u;
    if(q->initial)return q->target==MARVEL_BOOT_LOGO&&q->source_context==0&&q->duration==0;
    return x->transition&&q->source_context==x->registered&&((q->from==MARVEL_BOOT_LOGO&&q->target==MARVEL_BOOT_VIDEO&&q->duration==.5f)||(q->from==MARVEL_BOOT_VIDEO&&q->target==MARVEL_BOOT_MAIN&&q->duration==0));
}
static bool music(void*u,float d){
    Fixture*x=u;MarvelBootContextRequest q={0};bool switching=false;
    assert(marvel_boot_context_manager_owns_music_visit(&x->m,d,&q,&switching));
    assert(!marvel_boot_context_manager_owns_music_visit(&x->m,d+.25f,&q,&switching));
    if(x->music==0)assert(switching&&q.initial&&q.target==MARVEL_BOOT_LOGO&&d==0);
    else if(x->music==1)assert(!switching&&q.from==MARVEL_BOOT_LOGO&&q.source_context==x->registered&&d==.5f);
    else if(x->music==2)assert(switching&&!q.initial&&q.from==MARVEL_BOOT_LOGO&&q.target==MARVEL_BOOT_VIDEO&&d==.5f);
    else assert(switching&&!q.initial&&q.from==MARVEL_BOOT_VIDEO&&q.target==MARVEL_BOOT_MAIN&&d==0);
    x->music++;return true;
}
/* The optional product state mirror is deliberately not provided by this
 * HOST-only fixture. Any accidental invocation is a hard failure. */
bool marvel_product_context_state_request(MarvelProductContextState*s,uint64_t a,uint64_t b,MarvelSourceBootKind k){(void)s;(void)a;(void)b;(void)k;assert(0);return false;}
bool marvel_product_context_state_done(MarvelProductContextState*s,uint64_t a,uint64_t b,uint64_t c){(void)s;(void)a;(void)b;(void)c;assert(0);return false;}
bool marvel_product_context_state_clear_done(MarvelProductContextState*s){(void)s;assert(0);return false;}
bool marvel_product_context_state_faded(MarvelProductContextState*s){(void)s;assert(0);return false;}

static bool start(void*u,const MarvelBootContextRequest*q,uint64_t*w){
    Fixture*x=u;assert(!x->ready&&w);x->worker=100+x->starts;x->target=q->target;x->ticket=q->ticket;
    *w=x->worker;x->starts++;return true;
}
static bool observe(void*u,uint64_t w,MarvelBootContextLoadObservation*out){
    Fixture*x=u;assert(w==x->worker);*out=(MarvelBootContextLoadObservation){.worker=w,.alive=!x->ready,
        .stopped=x->ready,.source_tick_cutscene_finished=x->ready,.actual_context=x->ready?x->registered:0};return true;
}
static bool registered(void*u,MarvelSourceBootKind k,uint64_t id,uint64_t t){Fixture*x=u;return x->registered==id&&x->target==k&&x->ticket==t;}
static bool fin(void*u,uint64_t id){Fixture*x=u;assert(id==x->registered);x->fadeins++;return true;}
static bool vis(void*u,bool b){Fixture*x=u;assert(!b);x->hides++;return true;}
static bool msg(void*u){Fixture*x=u;x->messages++;return true;}
static bool frame(void*u,uint64_t v,float dt){(void)u;return v&&dt>=0;}
static bool debug(void*u,float dt){Fixture*x=u;(void)dt;x->debug++;return true;}
static bool overlays(void*u,float dt){Fixture*x=u;(void)dt;x->overlays++;return true;}
static bool popup(void*u,float dt,MarvelBootContextTickGates*g){(void)u;(void)dt;*g=(MarvelBootContextTickGates){.game_active=true};return true;}
static bool tick(void*u,MarvelSourceBootKind k,uint64_t id,uint64_t v,float dt){
    Fixture*x=u;(void)v;(void)dt;assert(id==x->registered&&k==x->target);x->ticks++;
    if(!x->transition&&k==MARVEL_BOOT_LOGO&&x->ticks==1){
        const uint8_t black[4]={0,0,0,255};
        assert(marvel_boot_context_manager_fade_out(&x->m,id,.5f,black,true));
        assert(marvel_boot_context_manager_fade_in(&x->m,id,0.f));
    }
    if(x->transition&&k==MARVEL_BOOT_LOGO&&!x->m.request_pending){
        uint8_t black[4]={0,0,0,255};assert(marvel_boot_context_manager_switch_video(&x->m,id,x->fields.opening_video,x->fields.main_menu,.5f,black,false,true));
    }
    if(x->transition&&k==MARVEL_BOOT_VIDEO&&!x->m.request_pending){
        uint8_t black[4]={0,0,0,255};assert(marvel_boot_context_manager_switch_main(&x->m,id,x->fields.main_menu,0,black,false,true));
    }
    return true;
}
static bool pause_(void*u){(void)u;assert(0);return false;}
static bool dlc(void*u,float dt){Fixture*x=u;(void)dt;x->dlc++;return true;}
int main(void){
    Fixture x={0};
    x.fields=(MarvelSourceBootFrontendFields){.entry=key("original fixture Logo"),.logo=key("original fixture Logo"),
        .main_menu=key("original fixture Main"),.opening_video=key("fixture actual video"),.ready=true};
    MarvelBootContextManagerOps o={.ctx=&x,.owns_global_boot=globals,.owns_switch_occurrence=occurrence,.fade_original_music=music,
        .begin_actual_load=start,.observe_actual_load=observe,.owns_actual_registered=registered,.source_virtual_context_fade_in=fin,
        .source_loading_animation_visible=vis,.source_send_message14=msg,.owns_frame_visit=frame,.tick_debug_prefix=debug,
        .tick_loading_overlays=overlays,.tick_popup_and_read_gates=popup,.tick_registered_context=tick,.source_pause_current_context=pause_,.tick_dlc_tail=dlc};
    contextFadeReset();
    assert(marvel_boot_context_manager_prepare(&x.m,&o,&x.fields,&x.serial));
    MarvelBootContextRequest out={0};bool switching=false;
    assert(!marvel_boot_context_manager_owns_music_visit(&x.m,0,&out,&switching));
    assert(x.music==1&&x.m.loading_state==0&&x.m.request_pending&&!x.m.current);
    assert(marvel_boot_context_manager_tick(&x.m,1,.1f)&&x.starts==1&&x.ticks==0);
    assert(marvel_boot_context_manager_tick(&x.m,2,1000.f)&&x.ticks==0&&x.messages==0);
    x.registered=1;x.ready=true;
    assert(marvel_boot_context_manager_owns_entry(&x.m,MARVEL_BOOT_LOGO,1,x.ticket));
    assert(marvel_boot_context_manager_tick(&x.m,3,0.f)&&x.messages==1&&x.fadeins==1&&x.hides==1&&x.ticks==0&&x.m.loading_state==4);
    assert(marvel_boot_context_manager_tick(&x.m,4,.5f)&&x.m.loading_state==4&&x.ticks==0); /* justDoneLoading */
    assert(marvel_boot_context_manager_tick(&x.m,5,.3f)&&x.m.loading_state==4&&x.ticks==0); /* source FadeFX.Tick reaches clear */
    assert(marvel_boot_context_manager_tick(&x.m,6,.1f)&&x.m.loading_state==5&&x.ticks==0); /* clear edge returns */
    assert(marvel_boot_context_manager_tick(&x.m,7,.1f)&&x.ticks==1);
    x.transition=true;x.ready=false;
    assert(marvel_boot_context_manager_tick(&x.m,8,.1f)&&x.m.request_pending&&x.starts==1&&x.music==3);
    assert(marvel_boot_context_manager_tick(&x.m,9,.5f)&&x.starts==1);
    assert(marvel_boot_context_manager_tick(&x.m,10,0.f)&&x.starts==2&&x.m.worker);
    x.registered=2;x.ready=true;
    assert(marvel_boot_context_manager_tick(&x.m,11,0.f)&&x.messages==2&&x.m.current==2&&x.m.current_kind==MARVEL_BOOT_VIDEO);
    assert(!marvel_boot_context_manager_owns_entry(&x.m,MARVEL_BOOT_LOGO,1,1));
    assert(!marvel_boot_context_manager_switch_main(&x.m,2,x.fields.main_menu,0,(const uint8_t[]){0,0,0,255},false,true));
    assert(marvel_boot_context_manager_tick(&x.m,12,.1f)&&x.m.loading_state==4);
    assert(marvel_boot_context_manager_tick(&x.m,13,.3f)&&x.m.loading_state==4);
    assert(marvel_boot_context_manager_tick(&x.m,14,.1f)&&x.m.loading_state==5);
    x.ready=false;
    assert(marvel_boot_context_manager_tick(&x.m,15,.1f)&&x.music==4&&x.m.request_pending&&x.m.next.target==MARVEL_BOOT_MAIN);
    assert(!marvel_boot_context_manager_owns_music_visit(&x.m,.5f,&out,&switching));
    puts("PASS source synchronous StopMusic occurrence: initial Logo, intra Logo, Logo to Video, Video to Main; stale or wrong duration rejected (HOST fixture only)");
}
