#include "marvel_original_character_reset_body_fields.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
typedef struct T{char trace[64];unsigned n,fail,body_reads,displacements,ctor_calls;bool prior_missing,null_body,wrong_body,wrong_disp,wrong_visit;float accel,max;MarvelOriginalCharacterStartVec3 speed_out,accel_out,max_out;}T;
static bool step(T*t,char c){assert(t->n<sizeof t->trace-1);t->trace[t->n++]=c;return t->n!=t->fail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define Q void*v,const MarvelOriginalCharacterStartCall*q
#define H(c) (assert(a->object==10&&a->source_visit==11),step(v,c))
#define X(c) (assert(q->actor==10&&q->source_visit==11),step(v,c))
static bool own(A,unsigned m){assert(m==5379);return H('O');}
static bool prior(A){T*t=v;return H('P')&&!t->prior_missing;}
static bool call(A,MarvelOriginalCharacterStartCall*q){T*t=v;*q=(MarvelOriginalCharacterStartCall){10,t->wrong_visit?12:11};return H('Q');}
static bool body(Q,MarvelOriginalCharacterStartRef*out){T*t=v;++t->body_reads;*out=t->null_body?0:t->wrong_body&&t->body_reads>1?22:20;return X('B');}
static bool disp(Q,MarvelOriginalCharacterStartRef b,MarvelOriginalCharacterStartRef*out){T*t=v;assert(b==20);++t->displacements;*out=t->wrong_disp&&t->displacements>1?31:30;return X('D');}
static bool vzero(Q,MarvelOriginalCharacterStartVec3*out){*out=(MarvelOriginalCharacterStartVec3){0,0,0};return X('Z');}
static bool vctor(Q,float x,float y,float z,MarvelOriginalCharacterStartVec3*out){T*t=v;assert(x==0&&y==0);++t->ctor_calls;*out=(MarvelOriginalCharacterStartVec3){x,y,z};return X('V');}
static bool speed(Q,MarvelOriginalCharacterStartRef d,MarvelOriginalCharacterStartVec3 x){T*t=v;assert(d==30);t->speed_out=x;return X('S');}
static bool accel(Q,MarvelOriginalCharacterStartRef d,MarvelOriginalCharacterStartVec3 x){T*t=v;assert(d==30);t->accel_out=x;return X('A');}
static bool max(Q,MarvelOriginalCharacterStartRef d,MarvelOriginalCharacterStartVec3 x){T*t=v;assert(d==30);t->max_out=x;return X('M');}
static bool gravitya(Q,float*out){T*t=v;*out=t->accel;return X('g');}
static bool gravitym(Q,float*out){T*t=v;*out=t->max;return X('m');}
static bool run(T*t){
    MarvelOriginalCharacterStartAttackOps s={.ctx=t,.body_component=body,.displacement=disp,.set_speed=speed,.set_max_speed=max};
    MarvelOriginalCharacterUpdateAttackOps u={.shared=&s};
    MarvelOriginalAttackVerticalMovementOps v={.ctx=t,.update=&u,.set_acceleration=accel};
    MarvelOriginalCharacterResetBodyOps o={t,&v,own,prior,call,vzero,vctor,gravitya,gravitym};
    return marvel_original_character_reset_body_fields(&o,&(MarvelOriginalAnimatedObjectCall){10,11});
}
int main(void){
    unsigned cases=0;T t={.accel=3.5f,.max=7.5f};
    const char *expected="OPQBBDZSBDgVABDmVM";
    assert(run(&t)&&!strcmp(t.trace,expected)&&t.body_reads==4&&t.displacements==3&&t.ctor_calls==2&&t.speed_out.x==0.f&&t.speed_out.y==0.f&&t.speed_out.z==0.f&&t.accel_out.x==0.f&&t.accel_out.y==0.f&&t.accel_out.z==3.5f&&t.max_out.z==7.5f);++cases;
    for(unsigned i=1;i<=strlen(expected);++i){t=(T){.fail=i};assert(!run(&t)&&t.n==i&&!strncmp(t.trace,expected,i));++cases;}
    t=(T){.null_body=true};assert(run(&t)&&!strcmp(t.trace,"OPQB")&&t.body_reads==1&&!t.displacements);++cases;
    t=(T){.wrong_body=true};assert(!run(&t)&&!strcmp(t.trace,"OPQBB"));++cases;
    t=(T){.wrong_disp=true};assert(!run(&t)&&!strcmp(t.trace,"OPQBBDZSBD"));++cases;
    t=(T){.wrong_visit=true};assert(!run(&t)&&!strcmp(t.trace,"OPQ"));++cases;
    t=(T){.prior_missing=true};assert(!run(&t)&&!strcmp(t.trace,"OP"));++cases;
    /* Source wrapper passes actual virtual getter result unchanged to
     * real required setter. This fixture observes arguments only; does
     * not model real assertion handling, field writes or movement. */
    t=(T){.accel=NAN,.max=-3.f};assert(run(&t)&&isnan(t.accel_out.z)&&t.max_out.z==-3.f);++cases;
    printf("PASS %u original Character.Reset retained body-source callback cases\n",cases);
}
