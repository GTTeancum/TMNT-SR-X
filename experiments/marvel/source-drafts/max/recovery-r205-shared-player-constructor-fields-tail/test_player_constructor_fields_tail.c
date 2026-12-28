#include "marvel_original_player_constructor_fields_tail.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T{char trace[256];unsigned n,fail,published,pulses;bool prior_missing,alias,bad_child,wrong_visit;}T;
static bool hit(T*t,char c){assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=c;return t->n!=t->fail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define Q void*v,const MarvelOriginalAnimatorCall*c
#define H(ch) (assert(a->object==90&&a->source_visit==91),hit(v,ch))
#define I(ch) (assert(c->animator==104&&c->source_visit==200),hit(v,ch))
#define R(ch) (assert(a->object==108&&a->source_visit==201),hit(v,ch))
static bool own(A,unsigned m){assert(m==9581);return H('O');}
static bool prior(A){T*t=v;return H('P')&&!t->prior_missing;}
static bool color(A,MarvelOriginalPlayerCtorColor c,MarvelOriginalPlayerFlashColor*r){assert(c<=MARVEL_CTOR_TRANSPARENT);r->packed=20+c;return H((char)('a'+c));}
static bool alpha(A,MarvelOriginalPlayerFlashColor c,float f,MarvelOriginalPlayerFlashColor*r){assert(c.packed>=20&&c.packed<=23&&f==(c.packed==20?.9f:.5f));r->packed=c.packed+10;return H('A');}
static bool lerp(A,int32_t mode,MarvelOriginalPlayerFlashColor c,MarvelOriginalPlayerFlashColor end,float d,float b,float h,MarvelOriginalAnimatorRef*r){assert(!mode&&c.packed==30&&end.packed==24&&d==0.f&&b==.2f&&h==0.f);*r=100;return H('L');}
static bool pulse(A,int32_t mode,MarvelOriginalPlayerFlashColor c,float in,float ih,float out,float oh,int32_t steps,MarvelOriginalAnimatorRef*r){T*t=v;unsigned i=t->pulses++;assert(i<3&&!mode&&c.packed==31+i&&in==(i==0?.03f:.016f)&&out==in&&ih==.016f&&oh==.016f&&steps==(i==0?5:3));*r=t->alias&&i==0?100:101+i;return H('P');}
static bool child(A,MarvelOriginalPlayerCtorTailField f,MarvelOriginalAnimatorRef r){T*t=v;assert(r==100+f);return H('Q')&&!t->bad_child;}
static bool store(A,MarvelOriginalPlayerCtorTailField f,MarvelOriginalAnimatorRef r){T*t=v;assert((unsigned)f==t->published&&r==100+f);++t->published;return H('S');}
static bool reserve_hud(A,MarvelOriginalAnimatorCall*q){*q=(MarvelOriginalAnimatorCall){104,200};return H('h');}
static bool interrupt(A,bool b){assert(b);return H('i');}
static bool sound(A,MarvelOriginalPlayerCtorTailField f,MarvelOriginalAnimatorRef*r){assert(f>=MARVEL_CTOR_PASSIVE_START_SOUND&&f<=MARVEL_CTOR_PASSIVE_EXPIRED_SOUND);*r=100+f;return H('N');}
static bool custom(A,MarvelOriginalPlayerFlashColor c){assert(c.packed==24);return H('C');}
static bool reserve_rep(A,MarvelOriginalAnimatedObjectCall*r){T*t=v;*r=(MarvelOriginalAnimatedObjectCall){108,t->wrong_visit?200:201};return H('r');}
static bool aown(Q,unsigned m){assert(m==16808);return I('o');}
static bool white(Q){return I('w');}
static bool empty(Q,MarvelOriginalAnimatorRef*r){*r=400;return I('e');}
static bool path(Q,MarvelOriginalAnimatorRef r){assert(r==400);return I('t');}
static bool btrue(Q,bool x){assert(x);return I('+');}
static bool bfalse(Q,bool x){assert(!x);return I('-');}
static bool objectctor(Q){return I('B');}
static bool one(Q,float f){assert(f==1.f);return I('1');}
static bool zero_f(Q,float f){assert(f==0.f);return I('z');}
static bool pos(Q){return I('Z');}
static bool nullref(Q,MarvelOriginalAnimatorRef r){assert(!r);return I('0');}
static bool repown(A,unsigned m){assert(m==9822||m==5580);return R(m==9822?'Y':'X');}
static bool repnew(A,int32_t n,MarvelOriginalAnimatorRef*r){assert(n==2);*r=500;return R('n');}
static bool repstore(A,MarvelOriginalAnimatorRef r){assert(r==500);return R('s');}
static bool repbase(A){return R('B');}
static bool run(T*t){
    MarvelOriginalAnimatorQueryOps q={.ctx=t,.interned_empty_string=empty};
    MarvelOriginalAnimatorPlayOps p={.ctx=t,.query=&q,.set_play_speed=one,.set_visible=btrue,.set_has_just_changed_frame=bfalse,.set_delay=zero_f,.set_finished=bfalse};
    MarvelOriginalAnimatorSetterOps s={.ctx=t,.play=&p};
    MarvelOriginalAnimatorDataLifecycleOps l={.ctx=t,.setter=&s,.set_horizontal_flipped=bfalse,.set_vertical_flipped=bfalse,.set_anim_color_white=white,.store_animation_data=nullref,.set_scale=one};
    MarvelOriginalAnimatorPathOps r={.ctx=t,.store_animation_set_path=path};
    MarvelOriginalAnimatorConstructorOps ac={t,&l,&r,aown,white,btrue,objectctor,pos,bfalse,btrue,btrue,bfalse,nullref};
    MarvelOriginalPlayerReplicationCtorOps rc={t,repown,repnew,repstore,repbase};
    MarvelOriginalPlayerCtorFieldsTailOps o={t,&ac,&rc,own,prior,color,alpha,lerp,pulse,store,reserve_hud,interrupt,sound,custom,reserve_rep,child};
    return marvel_original_player_constructor_fields_tail(&o,&(MarvelOriginalAnimatedObjectCall){90,91});
}
int main(void){
    unsigned cases=0;T t={0};assert(run(&t)&&t.published==9&&t.pulses==3);
    const char *expected="OPaAeLQSbAPQScAPQSdAPQShQowet+B1+Z---z--w++0-01SiNQSNQSNQSeCrQYXnsBS";assert(!strcmp(t.trace,expected));++cases;
    for(unsigned i=1;i<=strlen(expected);++i){t=(T){.fail=i};assert(!run(&t)&&t.n==i&&!strncmp(t.trace,expected,i));++cases;}
    t=(T){.prior_missing=true};assert(!run(&t)&&!strcmp(t.trace,"OP"));++cases;
    t=(T){.alias=true};assert(!run(&t)&&t.published==1&&t.pulses==1);++cases;
    t=(T){.bad_child=true};assert(!run(&t)&&t.published==0);++cases;
    t=(T){.wrong_visit=true};assert(!run(&t)&&t.published==8&&t.trace[t.n-1]=='r');++cases;
    printf("PASS %u original Player constructor pre-base fields tail cases\n",cases);
}
