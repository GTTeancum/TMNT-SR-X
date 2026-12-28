#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "marvel_original_menucontext_add_states.h"
typedef struct F {char trace[160];unsigned n,fail,reads,ctors,adds,occ;unsigned expected;const unsigned*methods;bool deny_base,wrong_fsm,dup_delegate,dup_visit; } F;
static bool hit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define H(c) (assert(a->object==20&&a->source_visit==21),hit(v,c))
#define Q void*v,const MarvelOriginalFSMCall*q
#define B(c) (assert(q->fsm==40&&q->source_visit>=70),hit(v,c))
static bool own(A,unsigned m){F*f=v;assert(m==f->expected||m==13926);return H(m==13926?'B':'O')&&!(m==13926&&f->deny_base);}
static bool field(A,MarvelOriginalAnimatorRef*out){F*f=v;++f->reads;*out=40;return H('f');}
static bool delegate(A,unsigned m,MarvelOriginalAnimatedObjectCall*out){F*f=v;assert(m==f->methods[f->ctors]);unsigned i=f->ctors++;*out=(MarvelOriginalAnimatedObjectCall){f->dup_delegate&&i?50:50+i,100+i};return H('d');}
static bool visit(A,MarvelOriginalAnimatorRef r,const MarvelOriginalAnimatedObjectCall*c,MarvelOriginalFSMCall*out){F*f=v;assert(r==40&&c->object==49+f->ctors);unsigned i=f->occ++;*out=(MarvelOriginalFSMCall){f->wrong_fsm?99:r,f->dup_visit&&i?70:70+i};return H('v');}
static bool fsmown(Q,unsigned m){assert(m==9753);return B('q');}
static bool collection(Q,MarvelOriginalAnimatorRef*out){*out=41;return B('l');}
static bool append(Q,MarvelOriginalAnimatorRef list,MarvelOriginalAnimatorRef d){F*f=v;assert(list==41&&d==50+f->adds);if(!B('A'))return false;++f->adds;return true;}
static bool run(F*f,MarvelOriginalMenuAddStatesMethod method,bool base){
    MarvelOriginalFSMConstructorOps fields={.ctx=f,.state_collection=collection};
    MarvelOriginalFSMStateOps fsm={.ctx=f,.fields=&fields,.owns_body=fsmown,.add_state_delegate=append};
    MarvelOriginalMenuAddStatesOps o={f,&fsm,own,field,delegate,visit};
    const MarvelOriginalAnimatedObjectCall a={20,21};
    return base?marvel_original_menu_context_add_states_base(&o,&a):marvel_original_menu_context_add_states_override(&o,&a,method);
}
int main(void){
    const unsigned main[]={1868,1869,1875,1870,1871,1872,1873,1874,1876,1877};
    const unsigned mission[]={1906,1907,1908};
    const unsigned character[]={1655,1656,1657,1658,1659};
    const unsigned dash[]={2004,2005,2006,2007,2009,2010,2011,2012,2013,2014,2016,2015,2008};
    const unsigned lab[]={1816,1817},hud[]={2065};
    const struct {MarvelOriginalMenuAddStatesMethod method;const unsigned*methods;unsigned n;} all[]={
        {MARVEL_MENU_ADD_STATES_MAIN_MENU,main,10},{MARVEL_MENU_ADD_STATES_MISSION_SELECT,mission,3},
        {MARVEL_MENU_ADD_STATES_CHARACTER_SELECT,character,5},{MARVEL_MENU_ADD_STATES_MULTIPLAYER_DASH,dash,13},
        {MARVEL_MENU_ADD_STATES_HERO_LAB,lab,2},{MARVEL_MENU_ADD_STATES_PLAYER_HUD,hud,1}};
    unsigned cases=0;
    for(unsigned k=0;k<sizeof all/sizeof *all;++k){
        F f={.expected=all[k].method,.methods=all[k].methods};
        assert(run(&f,all[k].method,false)&&f.n==2+6*all[k].n&&f.reads==all[k].n&&f.ctors==all[k].n&&f.adds==all[k].n&&!strncmp(f.trace,"OB",2));++cases;
        for(unsigned i=0;i<all[k].n;++i)assert(!strncmp(f.trace+2+6*i,"fdvqlA",6));
        for(unsigned i=1;i<=f.n;++i){F t={.expected=all[k].method,.methods=all[k].methods,.fail=i};assert(!run(&t,all[k].method,false)&&t.n==i);++cases;}
    }
    F f={0};assert(run(&f,0,true)&&!strcmp(f.trace,"B")&&!f.reads&&!f.adds);++cases;
    f=(F){.expected=1840,.methods=main,.deny_base=true};assert(!run(&f,1840,false)&&!strcmp(f.trace,"OB")&&!f.reads);++cases;
    f=(F){.expected=1840,.methods=main,.wrong_fsm=true};assert(!run(&f,1840,false)&&!strcmp(f.trace,"OBfdv")&&!f.adds);++cases;
    f=(F){.expected=1840,.methods=main,.dup_delegate=true};assert(!run(&f,1840,false)&&f.adds==1&&f.ctors==2);++cases;
    f=(F){.expected=1840,.methods=main,.dup_visit=true};assert(!run(&f,1840,false)&&f.adds==1&&f.occ==2);++cases;
    f=(F){0};assert(!run(&f,99,false)&&!f.n);++cases;
    printf("PASS %u original MenuContext logical AddStates registration cases\n",cases);
}
