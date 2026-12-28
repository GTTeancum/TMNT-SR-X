#include "marvel_original_player_constructor_postbase.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
struct MarvelDamageStateActor {int dummy;};struct MarvelDamageStateTaker {int dummy;};struct MarvelDamageStateHealthStat {int dummy;};
static MarvelDamageStateActor actor;
static MarvelDamageStateTaker taker;
static MarvelDamageStateHealthStat health;
typedef struct T{char trace[64];unsigned n,fail,method;bool no_health,no_taker;int32_t hp,min,max,derived_arg;bool shake,grab;}T;
static bool step(T*t,char c){assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=c;return t->n!=t->fail;}
#define H(c) step(v,c)
static bool ownactor(void*v,MarvelDamageStateActor*a,unsigned m){assert(a==&actor&&(m==5317||m==4997||m==5170));return H(m==5317?'A':m==4997?'S':'G');}
static bool owntaker(void*v,MarvelDamageStateTaker*t,unsigned m){assert(t==&taker&&m==20134);return H('T');}
static bool ownhealth(void*v,const MarvelDamageStateHealthStat*h,unsigned m){assert(h==&health&&(m==20170||m==11228));return H(m==20170?'B':'P');}
static bool takerfield(void*v,MarvelDamageStateActor*a,MarvelDamageStateFieldOwner o,MarvelDamageStateTaker**out){T*t=v;assert(a==&actor&&o==MARVEL_DAMAGE_FIELD_CHARACTER);*out=t->no_taker?0:&taker;return H('t');}
static bool healthfield(void*v,MarvelDamageStateTaker*t,const MarvelDamageStateHealthStat**out){T*x=v;assert(t==&taker);*out=x->no_health?0:&health;return H('h');}
static bool resolve(void*v,const MarvelDamageStateHealthStat*h,unsigned*out){T*t=v;assert(h==&health);*out=t->method;return H('r');}
static bool storemax(void*v,const MarvelDamageStateHealthStat*h,int32_t n){T*t=v;assert(h==&health&&n>=0);t->max=n;return H('M');}
static bool hp(void*v,const MarvelDamageStateHealthStat*h,int32_t*out){T*t=v;assert(h==&health);*out=t->hp;return H('p');}
static bool min(void*v,const MarvelDamageStateHealthStat*h,int32_t*out){T*t=v;assert(h==&health);*out=t->min;return H('m');}
static bool max(void*v,const MarvelDamageStateHealthStat*h,int32_t*out){T*t=v;assert(h==&health);*out=t->max;return H('x');}
static bool storehp(void*v,const MarvelDamageStateHealthStat*h,int32_t n){T*t=v;assert(h==&health);t->hp=n;return H('H');}
static bool derived(void*v,const MarvelDamageStateHealthStat*h,int32_t n){T*t=v;assert(h==&health);t->derived_arg=n;return H('D');}
static bool shake(void*v,MarvelDamageStateActor*a,bool b){T*t=v;assert(a==&actor);t->shake=b;return H('s');}
static bool grab(void*v,MarvelDamageStateActor*a,bool b){T*t=v;assert(a==&actor);t->grab=b;return H('g');}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define P(c) (assert(a->object==10&&a->source_visit==11),H(c))
static bool own(A,unsigned m){assert(m==9581);return P('O');}
static bool unavailable_base(A){return P('C')&&false;}
static bool forbidden_map(A,MarvelDamageStateActor**out){*out=&actor;return P('!');}
static bool settings(A,MarvelOriginalAnimatorRef*out){*out=20;return P('!');}
static bool starting(A,MarvelOriginalAnimatorRef r,int32_t*out){assert(r==20);*out=12;return P('!');}
static bool run(T*t,unsigned op,int32_t value)
{
    MarvelDamageStateOps d={.damage_taker_field=takerfield,.health_stat=healthfield};
    MarvelOriginalCharacterCtorSetterOps o={t,&d,ownactor,owntaker,ownhealth,resolve,storemax,hp,min,max,storehp,derived,shake,grab};
    switch(op){
      case 0:return marvel_original_character_set_max_hp(&o,&actor,value);
      case 1:return marvel_original_health_stat_set_max_hp(&o,&health,value);
      case 2:return marvel_original_character_set_shake_on_hurt(&o,&actor,value!=0);
      case 3:return marvel_original_character_set_can_grab(&o,&actor,value!=0);
      case 4:{MarvelOriginalPlayerCtorPostbaseOps x={t,&o,own,unavailable_base,forbidden_map,settings,starting};
        return marvel_original_player_constructor_postbase(&x,&(MarvelOriginalAnimatedObjectCall){10,11});}
    }
    return false;
}
int main(void){
    unsigned cases=0;
    const char*expected="AtThrBMpmxH";
    T t={.method=20170,.hp=9,.min=1,.max=10};assert(run(&t,0,4)&&t.max==4&&t.hp==4&&!strcmp(t.trace,expected));++cases;
    for(unsigned i=1;i<=strlen(expected);++i){t=(T){.method=20170,.hp=9,.min=1,.max=10,.fail=i};assert(!run(&t,0,4)&&t.n==i&&!strncmp(t.trace,expected,i));++cases;}
    t=(T){.hp=5,.min=7};assert(run(&t,1,-9)&&t.max==0&&t.hp==7&&!strcmp(t.trace,"BMpmxH"));++cases;
    t=(T){.hp=INT32_MIN,.min=INT32_MIN};assert(run(&t,1,INT32_MAX)&&t.max==INT32_MAX&&t.hp==INT32_MIN);++cases;
    t=(T){.hp=2,.min=4};assert(run(&t,1,9)&&t.hp==4);++cases;
    t=(T){.method=11228,.hp=8,.max=9};assert(run(&t,0,-3)&&t.derived_arg==-3&&t.hp==8&&t.max==9&&!strcmp(t.trace,"AtThrPD"));++cases;
    t=(T){.method=999};assert(!run(&t,0,3)&&!strcmp(t.trace,"AtThr"));++cases;
    t=(T){.no_health=true};assert(!run(&t,0,3)&&!strcmp(t.trace,"AtTh"));++cases;
    t=(T){.no_taker=true};assert(!run(&t,0,3)&&!strcmp(t.trace,"At"));++cases;
    t=(T){.shake=true};assert(run(&t,2,0)&&!t.shake&&!strcmp(t.trace,"Ss"));++cases;
    t=(T){0};assert(run(&t,3,1)&&t.grab&&!strcmp(t.trace,"Gg"));++cases;
    t=(T){0};assert(!run(&t,4,0)&&!strcmp(t.trace,"OC"));++cases;
    printf("PASS %u original Character setter / Player post-base structural cases; no completed Character ctor fixture\n",cases);
}
