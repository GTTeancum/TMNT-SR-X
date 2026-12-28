#include "marvel_original_character_reset_retained_reaction.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T{char trace[128];unsigned n,fail,method;bool prior_missing,boss_flag,no_replication,last_flag;int32_t armor,max,role;MarvelOriginalAnimatorRef attacker;}T;
static bool hit(T*t,char c){assert(t->n<sizeof t->trace-1);t->trace[t->n++]=c;return t->n!=t->fail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define Q void*v,const MarvelOriginalCharacterStartCall*q
#define H(c) (assert(a->object==10&&a->source_visit==11),hit(v,c))
#define X(c) (assert(q->actor==10&&q->source_visit==11),hit(v,c))
static bool own(A,unsigned m){switch(m){case 5379:return H('O');case 5011:return H('A');case 7604:return H('B');case 5272:return H('L');case 9376:return H('R');default:assert(0);return false;}}
static bool prior(A){T*t=v;return H('P')&&!t->prior_missing;}
static bool attack(A,MarvelOriginalCharacterStartCall*q){*q=(MarvelOriginalCharacterStartCall){10,11};return H('q');}
static bool phase(Q,int32_t n){assert(n==0);return X('p');}
static bool result(A,MarvelOriginalCharacterResetHitField f,MarvelOriginalAnimatorRef r){assert(f<=MARVEL_RESET_INSTANTANEOUS_HIT_RESULT&&!r);return H((char)('0'+f));}
static bool hitreaction(A,bool b){assert(!b);return H('h');}
static bool pause(A,bool b){assert(!b);return H('k');}
static bool impulse(A,MarvelOriginalCharacterKnockdownImpulseField f){assert(f<=MARVEL_RESET_CUSTOM_KNOCKDOWN_VERTICAL);return H((char)('i'+f));}
static bool ignore(A,float f){assert(f==0.f);return H('t');}
static bool bounce(A,bool b){assert(!b);return H('b');}
static bool cando(A,bool b){assert(b);return H('d');}
static bool hasarmor(A,bool b){assert(!b);return H('a');}
static bool setmax(A,int32_t n){T*t=v;assert(n==0);t->max=n;return H('M');}
static bool getmax(A,int32_t*out){T*t=v;*out=t->max;return H('m');}
static bool setarmor(A,int32_t n){T*t=v;t->armor=n;return H('s');}
static bool getarmor(A,int32_t*out){T*t=v;*out=t->armor;return H('g');}
static bool bossflag(A,bool b){T*t=v;assert(b);t->boss_flag=b;return H('F');}
static bool resolve(A,unsigned*out){T*t=v;*out=t->method;return H('r');}
static bool threshold(A,int32_t n){assert(n==0);return H('T');}
static bool counter(A,int32_t n){assert(n==0);return H('c');}
static bool limit(A,float f){assert(f==0.f);return H('x');}
static bool timer(A,float f){assert(f==0.f);return H('y');}
static bool active(Q,bool b){assert(b);return X('v');}
static bool turning(A,bool b){assert(!b);return H('u');}
static bool alternate(Q,int32_t n){assert(n==0);return X('n');}
static bool storeattacker(A,MarvelOriginalAnimatorRef r){T*t=v;t->attacker=r;return H('l');}
static bool replication(Q,MarvelOriginalCharacterStartRef*out){T*t=v;*out=t->no_replication?0:20;return X('e');}
static bool role(A,int32_t*out){T*t=v;*out=t->role;return H('o');}
static bool storeflag(A,MarvelOriginalAnimatorRef r,bool b){T*t=v;assert(r==20);t->last_flag=b;return H('f');}
static bool run(T*t,unsigned op,int32_t value)
{
    MarvelOriginalCharacterStartAttackOps a={.ctx=t,.set_current_attack_phase=phase,.set_attack_armor_active=active,.set_alternate_counter=alternate,.replication=replication};
    MarvelOriginalCharacterReactionSetterOps s={t,&a,own,getmax,setarmor,getarmor,bossflag,resolve,storeattacker,attack,role,storeflag};
    MarvelOriginalCharacterResetReactionOps o={t,&s,own,prior,result,hitreaction,pause,impulse,ignore,bounce,cando,hasarmor,setmax,threshold,counter,limit,timer,turning};
    MarvelOriginalAnimatedObjectCall call={10,11};
    if(op==0)return marvel_original_character_reset_retained_reaction(&o,&call);
    if(op==1)return marvel_original_character_virtual_set_reinforced_armor_hp(&s,&call,value);
    return marvel_original_character_set_last_attacker(&s,&call,55);
}
int main(void){
    unsigned cases=0;T t={.method=5011,.armor=5,.max=8,.role=1};
    assert(run(&t,0,0)&&t.armor==0&&t.max==0&&t.last_flag&&!t.boss_flag&&!t.attacker);
    const char *expected="OPqp012hkijtbdaMrAmsTcxyvunLlqeRof";assert(!strcmp(t.trace,expected));++cases;
    for(unsigned i=1;i<=strlen(expected);++i){t=(T){.method=5011,.armor=5,.max=8,.role=1,.fail=i};assert(!run(&t,0,0)&&t.n==i&&!strncmp(t.trace,expected,i));++cases;}
    t=(T){.method=7604,.armor=5,.max=8,.role=0};assert(run(&t,0,0)&&t.boss_flag&&!t.last_flag&&t.armor==0);++cases;
    t=(T){.method=7604,.armor=0,.max=0};assert(run(&t,1,1)&&t.boss_flag&&t.armor==0&&!strcmp(t.trace,"rBgFAms"));++cases;
    t=(T){.method=7604,.armor=0,.max=5};assert(run(&t,1,0)&&!t.boss_flag&&!strcmp(t.trace,"rBgAms"));++cases;
    t=(T){.method=5011,.max=-3};assert(run(&t,1,4)&&t.armor==0&&!strcmp(t.trace,"rAms"));++cases;
    t=(T){.method=999};assert(!run(&t,1,0)&&!strcmp(t.trace,"r"));++cases;
    t=(T){.role=1};assert(run(&t,2,0)&&t.attacker==55&&t.last_flag&&!strcmp(t.trace,"LlqeRof"));++cases;
    t=(T){.role=1,.no_replication=true};assert(!run(&t,2,0)&&t.attacker==55&&!strcmp(t.trace,"LlqeRo"));++cases;
    t=(T){.prior_missing=true};assert(!run(&t,0,0)&&!strcmp(t.trace,"OP"));++cases;
    printf("PASS %u original Character.Reset retained reaction/armor setter cases\n",cases);
}
