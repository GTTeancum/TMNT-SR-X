#include "marvel_original_player_add_states.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    char trace[450];unsigned n,fail,ordinal,virtual_reads,delegate_count;
    bool missing_virtual,wrong_visit,derived_land;
} T;
static bool hit(T*t,char ch){assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
/* Independently recovered exact original source MethodDef order and
 * virtual positions for #9582; no selected class or authored actor. */
static const unsigned original[]={9774,9775,9818,9776,9777,9778,9779,9780,9781,9782,9784,9794,9795,9796,9797,9798,9799,9800,9802,9803,9785,9786,9787,9788,9789,9790,9791,9792,9804,9805,9806,9807,9809,9810,9811,9812,9813,9814,9815,9817,9816};
static bool isvirt(unsigned i)
{
    return i==5||(i>=8&&i<=11)||i==13||(i>=15&&i<=29)||i==34||i==35||i==37;
}
#define OSIG void*v,const MarvelOriginalGameObjectCall*c
#define OH(ch) (assert(c->object==90&&c->source_visit==91),hit(v,ch))
static bool own(OSIG,unsigned m){assert(m==9582||m==9052);return OH(m==9582?'P':'B');}
static bool fsm(OSIG,MarvelOriginalAnimatorRef*out){*out=10;return OH('f');}
static bool resolve(OSIG,unsigned m,unsigned*out)
{
    T*t=v;assert(t->ordinal<41&&isvirt(t->ordinal)&&m==original[t->ordinal]);
    if(!OH('r'))return false;
    t->virtual_reads++;
    *out=t->missing_virtual?0:(t->derived_land&&m==9784?9991:m);
    return true;
}
static bool newdelegate(OSIG,MarvelOriginalAnimatorRef target,unsigned m,unsigned resolved,MarvelOriginalAnimatorRef*out)
{
    T*t=v;assert(t->ordinal<41&&target==90&&m==original[t->ordinal]);
    assert(resolved==(t->derived_land&&m==9784?9991:m));
    if(!OH('d'))return false;
    t->delegate_count++;*out=100+t->ordinal;return true;
}
static bool visit(OSIG,MarvelOriginalAnimatorRef f,unsigned m,MarvelOriginalFSMCall*out)
{T*t=v;assert(f==10&&m==9753);*out=(MarvelOriginalFSMCall){t->wrong_visit?11:10,12};return OH('v');}
#define FSIG void*v,const MarvelOriginalFSMCall*c
#define FH(ch) (assert(c->fsm==10&&c->source_visit==12),hit(v,ch))
static bool fown(FSIG,unsigned m){assert(m==9753);return FH('F');}
static bool states(FSIG,MarvelOriginalAnimatorRef*out){*out=20;return FH('l');}
static bool add(FSIG,MarvelOriginalAnimatorRef list,MarvelOriginalAnimatorRef d)
{T*t=v;assert(list==20&&d==100+t->ordinal);if(!FH('a'))return false;t->ordinal++;return true;}
static bool run(T*t,bool base_only)
{
    const MarvelOriginalGameObjectCall c={90,91};
    MarvelOriginalFSMConstructorOps fc={.ctx=t,.state_collection=states};
    MarvelOriginalFSMStateOps fs={.ctx=t,.fields=&fc,.owns_body=fown,.add_state_delegate=add};
    MarvelOriginalPlayerAddStatesOps o={.ctx=t,.fsm=&fs,.owns_body=own,.fsm_field=fsm,.fsm_visit=visit,
        .resolve_virtual_state_method=resolve,.new_state_delegate=newdelegate};
    return base_only?marvel_original_actor2d_add_states(&o,&c):marvel_original_player_add_states(&o,&c);
}
int main(void)
{
    unsigned cases=0;char expected[450]="PB";
    for(unsigned i=0;i<41;i++)strcat(expected,isvirt(i)?"frdvFla":"fdvFla");
    T t={0};assert(run(&t,false));assert(!strcmp(t.trace,expected)&&t.ordinal==41&&t.delegate_count==41&&t.virtual_reads==24);cases++;
    for(unsigned n=1;n<=strlen(expected);n++){t=(T){.fail=n};assert(!run(&t,false)&&t.n==n&&!strncmp(t.trace,expected,n));cases++;}
    t=(T){.derived_land=true};assert(run(&t,false)&&!strcmp(t.trace,expected)&&t.ordinal==41);cases++;
    t=(T){.missing_virtual=true};assert(!run(&t,false)&&t.ordinal==5&&t.virtual_reads==1&&t.trace[t.n-1]=='r');cases++;
    t=(T){.wrong_visit=true};assert(!run(&t,false)&&t.ordinal==0&&t.delegate_count==1&&!strcmp(t.trace,"PBfdv"));cases++;
    t=(T){0};assert(run(&t,true)&&!strcmp(t.trace,"B")&&!t.ordinal&&!t.delegate_count);cases++;
    printf("PASS %u original shared Player.AddStates host cases\n",cases);
}
