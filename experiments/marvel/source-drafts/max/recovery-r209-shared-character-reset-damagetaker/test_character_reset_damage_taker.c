#include "marvel_original_character_reset_damage_taker.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelDamageStateActor{int dummy;};
struct MarvelDamageStateTaker{int dummy;};
struct MarvelDamageStateHealthStat{int dummy;};
static MarvelDamageStateActor actor;
static MarvelDamageStateTaker taker;
static MarvelDamageStateHealthStat health;
typedef struct T {char trace[128];unsigned n,fail,method;bool prior_missing,derived,wrong_attack,wrong_common,no_taker;int32_t hp,min,max;bool can_hurt,invulnerable;float blink;} T;
static bool hit(T*t,char c){assert(t->n<sizeof t->trace-1);t->trace[t->n++]=c;return t->n!=t->fail;}
#define H(ch) hit(v,ch)
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define O(ch) (assert(a->object==10&&a->source_visit==11),H(ch))
static bool own(A,unsigned m){assert(m==5379);return O('O');}
static bool prior(A){T*t=v;return O('P')&&!t->prior_missing;}
static bool attackcall(A,MarvelOriginalCharacterStartCall*out){T*t=v;*out=(MarvelOriginalCharacterStartCall){10,t->wrong_attack?12:11};return O('A');}
static bool clearattack(void*v,const MarvelOriginalCharacterStartCall*a,MarvelOriginalCharacterStartRef r){assert(a->actor==10&&a->source_visit==11&&!r);return H('a');}
static bool cleardamage(void*v,const MarvelOriginalCharacterStartCall*a,MarvelOriginalCharacterStartRef r){assert(a->actor==10&&a->source_visit==11&&!r);return H('d');}
static bool body(A,MarvelOriginalAnimatorRef r){assert(!r);return O('b');}
static bool bodydamage(A,MarvelOriginalAnimatorRef r){assert(!r);return O('f');}
static bool grabdamage(A,MarvelOriginalAnimatorRef r){assert(!r);return O('g');}
static bool map(A,MarvelDamageStateActor**out){*out=&actor;return O('M');}
static bool taker_field(void*v,MarvelDamageStateActor*a,MarvelDamageStateFieldOwner o,MarvelDamageStateTaker**out){T*t=v;assert(a==&actor&&o==MARVEL_DAMAGE_FIELD_CHARACTER);*out=t->no_taker?0:&taker;return H('t');}
static bool resolve_reset(A,unsigned*m){T*t=v;*m=t->method;return O('r');}
static bool own_reset(A,unsigned m){T*t=v;assert(m==t->method);return O('q');}
static bool own_taker(void*v,MarvelDamageStateTaker*t,unsigned m){assert(t==&taker);switch(m){case 20147:return H('R');case 20132:return H('L');case 20133:return H('G');case 20130:return H('S');case 20138:return H('C');default:assert(0);return false;}}
static bool own_health(void*v,const MarvelDamageStateHealthStat*h,unsigned m){assert(h==&health);switch(m){case 20168:case 11226:return H('l');case 20169:case 11227:return H('x');case 20166:case 11224:return H('s');default:assert(0);return false;}}
static bool health_field(void*v,MarvelDamageStateTaker*t,const MarvelDamageStateHealthStat**out){assert(t==&taker);*out=&health;return H('h');}
static bool resolve_min(void*v,const MarvelDamageStateHealthStat*h,unsigned*m){T*t=v;assert(h==&health);*m=t->derived?11226:20168;return H('n');}
static bool resolve_max(void*v,const MarvelDamageStateHealthStat*h,unsigned*m){T*t=v;assert(h==&health);*m=t->derived?11227:20169;return H('u');}
static bool resolve_hp(void*v,const MarvelDamageStateHealthStat*h,unsigned*m){T*t=v;assert(h==&health);*m=t->derived?11224:20166;return H('w');}
static bool hp(void*v,const MarvelDamageStateHealthStat*h,int32_t*out){T*t=v;assert(h==&health);*out=t->hp;return H('p');}
static bool min(void*v,const MarvelDamageStateHealthStat*h,int32_t*out){T*t=v;assert(h==&health);*out=t->min;return H('m');}
static bool max(void*v,const MarvelDamageStateHealthStat*h,int32_t*out){T*t=v;assert(h==&health);*out=t->max;return H('X');}
static bool store_min(void*v,const MarvelDamageStateHealthStat*h,int32_t n){T*t=v;assert(h==&health);t->min=n;return H('i');}
static bool store_hp(void*v,const MarvelDamageStateHealthStat*h,int32_t n){T*t=v;assert(h==&health);t->hp=n;return H('H');}
static bool dmin(void*v,const MarvelDamageStateHealthStat*h,int32_t n){T*t=v;assert(h==&health&&n==0);t->min=n;return H('N');}
static bool dmax(void*v,const MarvelDamageStateHealthStat*h,int32_t*out){T*t=v;assert(h==&health);*out=t->max;return H('V');}
static bool dhp(void*v,const MarvelDamageStateHealthStat*h,int32_t n){T*t=v;assert(h==&health);t->hp=n;return H('J');}
static bool hurt(void*v,MarvelDamageStateTaker*t,bool b){T*x=v;assert(t==&taker&&b);x->can_hurt=b;return H('c');}
static bool invulnerable(void*v,MarvelDamageStateTaker*t,bool b){T*x=v;assert(t==&taker&&!b);x->invulnerable=b;return H('I');}
static bool blink(void*v,MarvelDamageStateTaker*t,float f){T*x=v;assert(t==&taker&&f==0.f);x->blink=f;return H('B');}
static bool run(T*t,unsigned op,bool reset_hp)
{
    MarvelOriginalCharacterStartAttackOps a={.ctx=t,.set_current_attack=clearattack,.set_current_attack_damage_info=cleardamage};
    MarvelDamageStateOps ds={.damage_taker_field=taker_field,.health_stat=health_field};
    MarvelOriginalCharacterCtorSetterOps s={.ctx=t,.damage_state=&ds,.owns_taker_method=own_taker,.owns_health_method=own_health,.health_hp_field=hp,.health_min_hp_field=min,.health_max_hp_field=max,.store_hp=store_hp};
    MarvelOriginalCharacterCtorSetterOps wrong=s;
    MarvelCharacterMinHPOps mn={t->wrong_common?&wrong:&s,resolve_min,store_min,dmin,0};
    MarvelOriginalDamageTakerResetOps d={&s,&mn,resolve_max,resolve_hp,dmax,dhp,hurt,invulnerable,blink};
    MarvelOriginalCharacterResetDamageOps o={t,&a,&d,own,prior,attackcall,body,bodydamage,grabdamage,map,resolve_reset,own_reset};
    if (op==0) return marvel_original_character_reset_damage_continuation(&o,&(MarvelOriginalAnimatedObjectCall){10,11});
    return marvel_original_damage_taker_reset(&d,&taker,reset_hp);
}
int main(void){
    unsigned cases=0;T t={.method=5007,.hp=5,.min=2,.max=10,.invulnerable=true,.blink=4.f};
    assert(run(&t,0,false)&&t.hp==10&&t.min==0&&t.can_hurt&&!t.invulnerable&&t.blink==0.f);
    const char *expected="OPAadbfgMtrqRLhnlipmXHGhuxXShwsmXHCcIB";assert(!strcmp(t.trace,expected));++cases;
    for(unsigned i=1;i<=strlen(expected);++i){t=(T){.method=5007,.hp=5,.min=2,.max=10,.fail=i};assert(!run(&t,0,false)&&t.n==i&&!strncmp(t.trace,expected,i));++cases;}
    t=(T){.method=9408,.hp=5,.min=2,.max=10};assert(run(&t,0,false)&&t.hp==5&&t.min==0&&!strchr(t.trace,'G')&&!strchr(t.trace,'S'));++cases;
    t=(T){.derived=true,.method=5007,.hp=5,.min=2,.max=10};assert(run(&t,0,false)&&t.hp==10&&t.min==0&&strchr(t.trace,'N')&&strchr(t.trace,'V')&&strchr(t.trace,'J'));++cases;
    t=(T){.method=999};assert(!run(&t,0,false)&&!strcmp(t.trace,"OPAadbfgMtr"));++cases;
    t=(T){.method=5007,.no_taker=true};assert(!run(&t,0,false)&&!strcmp(t.trace,"OPAadbfgMtrq"));++cases;
    t=(T){.prior_missing=true};assert(!run(&t,0,false)&&!strcmp(t.trace,"OP"));++cases;
    t=(T){.wrong_attack=true};assert(!run(&t,0,false)&&!strcmp(t.trace,"OPA"));++cases;
    t=(T){.wrong_common=true};assert(!run(&t,1,false)&&!strcmp(t.trace,"R"));++cases;
    printf("PASS %u original Character.Reset damage-taker continuation cases\n",cases);
}
