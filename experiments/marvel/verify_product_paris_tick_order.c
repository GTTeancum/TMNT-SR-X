/* Host contract test only. No source game context, input or actual audio. */
#include "marvel_stage01_product_paris_tick.h"
#include <assert.h>
#include <string.h>
#include <stdint.h>
typedef struct T{unsigned n;int v[80];bool initialized,initializing,changed,debug,exit;float elapsed;uint64_t fixed;MarvelProductParisTick*actual;} T;
static void mark(T*t,int v){t->v[t->n++]=v;}
static bool outer(void*p,uint64_t id,float dt){T*t=p;assert(id&&dt>=0);t->elapsed=dt;return true;}
static bool init(void*p,bool*a,bool*b){T*t=p;*a=t->initialized;*b=t->initializing;return true;}
static bool start(void*p){T*t=p;t->initializing=true;mark(t,90);return true;}
static bool finish(void*p){T*t=p;t->initialized=true;mark(t,91);return true;}
static bool step(void*p,float*s){(void)p;*s=0.01666666753590107f;return true;}
static bool active(void*p,bool*b){(void)p;*b=true;return true;}
static bool overlay(void*p,bool*b){(void)p;*b=true;return true;}
static bool input(void*p,bool b){assert(!b);mark(p,100);return true;}
static bool setchanged(void*p,bool b){((T*)p)->changed=b;mark(p,b?102:101);return true;}
static bool getchanged(void*p,bool*b){*b=((T*)p)->changed;return true;}
static bool visit(void*p,MarvelParisTickVisit v,uint64_t o,uint64_t fixed,float dt){
    T*t=p;assert(o);
    if(v==MARVEL_PARIS_SAVE_TICK||v==MARVEL_PARIS_ACHIEVEMENT_TICK)assert(dt==t->elapsed);
    if(v>=MARVEL_PARIS_INPUT_TICK&&v<=MARVEL_PARIS_PLAYER_TICK){
        assert(dt==0.01666666753590107f&&fixed);
        if(v==MARVEL_PARIS_INPUT_TICK){assert(fixed>t->fixed);t->fixed=fixed;}else assert(fixed==t->fixed);
    }else assert(!fixed);
    mark(t,v);return true;
}
static bool audio(void*p,uint64_t o,float dt,bool a,bool c){T*t=p;assert(o&&dt<=.05f&&a&&c==t->changed);assert(marvel_product_paris_tick_owns_audio_visit(t->actual,o,dt,a,c));assert(!marvel_product_paris_tick_owns_audio_visit(t->actual,o+1,dt,a,c)&&!marvel_product_paris_tick_owns_audio_visit(t->actual,o,dt,!a,c));mark(t,103);return true;}
static bool debug(void*p,bool*b){*b=((T*)p)->debug;return true;}
static bool pressed(void*p,unsigned c,unsigned b,bool*v){assert(!c&&b==11);*v=true;mark(p,104);return true;}
static bool clear(void*p){mark(p,105);return true;}
static bool exiting(void*p,bool*b){*b=((T*)p)->exit;return true;}
static bool uninit(void*p){mark(p,106);return true;}
static bool quit(void*p){mark(p,107);return true;}
int main(void){
    T t={0};MarvelProductParisTick p={0};t.actual=&p;
    MarvelProductParisTickOps o={&t,outer,init,start,finish,step,active,overlay,input,setchanged,getchanged,
        visit,audio,debug,pressed,clear,exiting,uninit,quit};
    assert(marvel_product_paris_tick_prepare(&p,&o));
    assert(marvel_product_paris_tick(&p,1,.1f)&&t.n==1&&t.v[0]==90);
    assert(marvel_product_paris_tick(&p,2,.1f)&&t.n==2&&t.v[1]==91);
    t.n=0;assert(marvel_product_paris_tick(&p,3,.001f));
    int zero[]={0,1,2,100,101,9,103,10,11};
    assert(t.n==sizeof(zero)/sizeof(*zero)&&!memcmp(t.v,zero,sizeof(zero)));assert(!marvel_product_paris_tick_owns_audio_visit(&p,3,.001f,true,false));
    t.n=0; t.exit=true;t.debug=true;
    assert(marvel_product_paris_tick(&p,4,.1f)&&p.next_fixed==3&&p.exited);
    int three[]={0,1,2,100,101,102,3,4,5,6,7,8,102,3,4,5,6,7,8,102,3,4,5,6,7,8,9,103,104,105,10,11,106,107};
    assert(t.n==sizeof(three)/sizeof(*three)&&!memcmp(t.v,three,sizeof(three)));assert(!marvel_product_paris_tick_owns_audio_visit(&p,4,.05f,true,true));
    assert(!marvel_product_paris_tick(&p,4,.1f)&&p.failed);
    return 0;
}
