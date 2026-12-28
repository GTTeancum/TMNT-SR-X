#include "marvel_original_character_reset_child_fields.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T{char trace[64];unsigned n,fail;bool prior_missing,wrong_visit,duplicate_visit,alias,no_owner,no_stop;}T;
static bool hit(T*t,char c){assert(t->n<sizeof t->trace-1);t->trace[t->n++]=c;return t->n!=t->fail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define P(c) (assert(a->object==10&&a->source_visit==11),hit(v,c))
#define F(c) (assert(a->object==20&&a->source_visit==21),hit(v,c))
#define B(c) (assert(a->object==30&&a->source_visit==31),hit(v,c))
#define S(c) (assert(a->object==40&&a->source_visit==41),hit(v,c))
static bool ownphase(A,unsigned m){assert(m==5379);return P('O');}
static bool prior(A){T*t=v;return P('P')&&!t->prior_missing;}
static bool freezable(A,MarvelOriginalAnimatorRef*r){*r=20;return P('f');}
static bool attack(A,MarvelOriginalCharacterStartCall*q){*q=(MarvelOriginalCharacterStartCall){10,11};return P('a');}
static bool pushback(void*v,const MarvelOriginalCharacterStartCall*q,MarvelOriginalCharacterStartRef*r){T*t=v;assert(q->actor==10&&q->source_visit==11);*r=t->alias?20:30;return hit(v,'p');}
static bool shake(A,MarvelOriginalAnimatorRef*r){*r=40;return P('s');}
static bool visit(A,MarvelOriginalCharacterResetChild k,MarvelOriginalAnimatorRef r,unsigned m,MarvelOriginalAnimatedObjectCall*q){T*t=v;const unsigned ms[]={20158,20220,20229};assert(k<=MARVEL_RESET_SHAKABLE&&r==20+10*k&&m==ms[k]);*q=(MarvelOriginalAnimatedObjectCall){t->wrong_visit?r+1:r,t->duplicate_visit?21:r+1};return P('V');}
static bool childown(A,unsigned m){switch(m){case 20158:return F('F');case 20220:return B('B');case 20229:return S('S');case 20232:return S('T');default:assert(0);return false;}}
static bool stopfreeze(A){T*t=v;return F('X')&&!t->no_stop;}
static bool ignore(A,float f){assert(f==0.f);return F('i');}
static bool just(A,bool b){assert(!b);return F('j');}
static bool vector(A,MarvelOriginalPushbackZeroField f){assert(f<=MARVEL_PUSHBACK_LAST_POSITION);return B((char)('0'+f));}
static bool impulse(A){return B('I');}
static bool instigator(A,MarvelOriginalAnimatorRef r){assert(!r);return B('N');}
static bool pbool(A,MarvelOriginalPushbackBoolField f,bool b){assert(!b&&f<=MARVEL_PUSHBACK_WAIT_FRAME_FOR_MIRROR);return B((char)('x'+f));}
static bool decel(A,float f){assert(f==0.f);return B('d');}
static bool timer(A,float f){assert(f==0.f);return S('t');}
static bool shakeowner(A,MarvelOriginalAnimatorRef*r){T*t=v;*r=t->no_owner?0:10;return S('o');}
static bool offset(A,MarvelOriginalAnimatorRef r){assert(r==10);return S('Z');}
static bool direction(A,float d){assert(d==0.f);return S('D');}
static bool run(T*t){
    MarvelOriginalCharacterResetChildOps c={t,childown,stopfreeze,ignore,just,vector,impulse,instigator,pbool,decel,timer,shakeowner,offset,direction};
    MarvelOriginalCharacterStartAttackOps a={.ctx=t,.pushback=pushback};
    MarvelOriginalCharacterResetChildPhaseOps o={t,&c,&a,ownphase,prior,freezable,attack,shake,visit};
    return marvel_original_character_reset_child_fields(&o,&(MarvelOriginalAnimatedObjectCall){10,11});
}
int main(void){
    unsigned cases=0;T t={0};const char *expected="OPfVFXijapVB01IN2xyzdsVSTtoZD";
    assert(run(&t)&&!strcmp(t.trace,expected));++cases;
    for(unsigned i=1;i<=strlen(expected);++i){t=(T){.fail=i};assert(!run(&t)&&t.n==i&&!strncmp(t.trace,expected,i));++cases;}
    t=(T){.prior_missing=true};assert(!run(&t)&&!strcmp(t.trace,"OP"));++cases;
    t=(T){.wrong_visit=true};assert(!run(&t)&&!strcmp(t.trace,"OPfV"));++cases;
    t=(T){.duplicate_visit=true};assert(!run(&t)&&!strcmp(t.trace,"OPfVFXijapV"));++cases;
    t=(T){.alias=true};assert(!run(&t)&&!strcmp(t.trace,"OPfVFXijap"));++cases;
    t=(T){.no_owner=true};assert(!run(&t)&&!strcmp(t.trace,"OPfVFXijapVB01IN2xyzdsVSTto"));++cases;
    t=(T){.no_stop=true};assert(!run(&t)&&!strcmp(t.trace,"OPfVFX"));++cases;
    printf("PASS %u original Character.Reset child retained-field cases\n",cases);
}
