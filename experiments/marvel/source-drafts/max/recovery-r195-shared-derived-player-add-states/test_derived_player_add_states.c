#include "marvel_original_derived_player_add_states.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct Method {unsigned row;bool virt;} Method;
typedef struct Plan {
    bool (*call)(const MarvelOriginalPlayerAddStatesOps *,const MarvelOriginalGameObjectCall *);
    unsigned owners[4],owner_count;
    Method appended[5];unsigned appended_count;
} Plan;
static const Method base_source[]={
    {9774,false},{9775,false},{9818,false},{9776,false},{9777,false},
    {9778,true},{9779,false},{9780,false},{9781,true},{9782,true},
    {9784,true},{9794,true},{9795,false},{9796,true},{9797,false},
    {9798,true},{9799,true},{9800,true},{9802,true},{9803,true},
    {9785,true},{9786,true},{9787,true},{9788,true},{9789,true},
    {9790,true},{9791,true},{9792,true},{9804,true},{9805,true},
    {9806,false},{9807,false},{9809,false},{9810,false},{9811,true},
    {9812,true},{9813,false},{9814,true},{9815,false},{9817,false},{9816,false}
};
#define WEB {9997,false},{9993,false},{9995,false},{9996,true}
static const Plan plans[]={
    {marvel_original_web_using_player_add_states,{9970,9582,9052},3,{WEB},4},
    {marvel_original_venom_add_states,{10003,9970,9582,9052},4,{WEB,{10012,false}},5},
    {marvel_original_spiderman_add_states,{10024,9970,9582,9052},4,{WEB,{10029,false}},5},
    {marvel_original_black_panther_add_states,{9131,9582,9052},3,{{9138,false}},1},
    {marvel_original_cosmic_ghost_rider_add_states,{9183,9582,9052},3,{{9206,false},{9207,false},{9208,false},{9201,false},{9203,false}},5},
    {marvel_original_phoenix_add_states,{9221,9582,9052},3,{{9235,false}},1},
    {marvel_original_silver_surfer_add_states,{9273,9582,9052},3,{{9280,false},{9283,false}},2},
    {marvel_original_phyla_vell_add_states,{9316,9582,9052},3,{{9326,true},{9327,true}},2},
    {marvel_original_rocket_racoon_add_states,{9345,9582,9052},3,{{0,false}},0},
    {marvel_original_captain_america_add_states,{9373,9582,9052},3,{{9394,false}},1},
    {marvel_original_wolverine_add_states,{10050,9582,9052},3,{{10061,true},{10059,true},{10063,false}},3}
};
#undef WEB
typedef struct T {
    const Plan *plan;
    char trace[400];unsigned n,fail,owner_index,ordinal,virtuals;
    bool unresolved_web,wrong_fsm;
} T;
static Method expected_method(const T*t)
{assert(t->ordinal<41+t->plan->appended_count);return t->ordinal<41?base_source[t->ordinal]:t->plan->appended[t->ordinal-41];}
static bool hit(T*t,char ch){assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
#define OSIG void*v,const MarvelOriginalGameObjectCall*c
#define OH(ch) (assert(c->object==90&&c->source_visit==91),hit(v,ch))
static bool own(OSIG,unsigned m)
{
    T*t=v;assert(t->owner_index<t->plan->owner_count&&m==t->plan->owners[t->owner_index]);
    if(!OH('O'))return false;
    t->owner_index++;return true;
}
static bool fsm(OSIG,MarvelOriginalAnimatorRef*out){*out=10;return OH('f');}
static unsigned resolved(const T*t,unsigned original)
{
    /* Abstract test of actual known original Spiderman virtual override;
     * not a live actor or a complete concrete class resolution table. */
    return t->plan->owners[0]==10024&&original==9996?10030:original;
}
static bool resolve(OSIG,unsigned row,unsigned*out)
{
    T*t=v;Method m=expected_method(t);assert(row==m.row&&m.virt);
    if(!OH('r'))return false;
    t->virtuals++;*out=t->unresolved_web&&row==9996?0:resolved(t,row);return true;
}
static bool newdelegate(OSIG,MarvelOriginalAnimatorRef target,unsigned row,unsigned actual,MarvelOriginalAnimatorRef*out)
{
    T*t=v;Method m=expected_method(t);assert(target==90&&row==m.row&&actual==resolved(t,row));
    *out=100+t->ordinal;return OH('d');
}
static bool visit(OSIG,MarvelOriginalAnimatorRef f,unsigned m,MarvelOriginalFSMCall*out)
{T*t=v;assert(f==10&&m==9753);*out=(MarvelOriginalFSMCall){t->wrong_fsm&&t->ordinal>=41?11:10,12};return OH('v');}
#define FSIG void*v,const MarvelOriginalFSMCall*c
#define FH(ch) (assert(c->fsm==10&&c->source_visit==12),hit(v,ch))
static bool fown(FSIG,unsigned m){assert(m==9753);return FH('F');}
static bool states(FSIG,MarvelOriginalAnimatorRef*out){*out=20;return FH('l');}
static bool add(FSIG,MarvelOriginalAnimatorRef list,MarvelOriginalAnimatorRef d)
{T*t=v;assert(list==20&&d==100+t->ordinal);if(!FH('a'))return false;t->ordinal++;return true;}
static bool run(T*t)
{
    const MarvelOriginalGameObjectCall c={90,91};
    MarvelOriginalFSMConstructorOps fc={.ctx=t,.state_collection=states};
    MarvelOriginalFSMStateOps fs={.ctx=t,.fields=&fc,.owns_body=fown,.add_state_delegate=add};
    MarvelOriginalPlayerAddStatesOps o={.ctx=t,.fsm=&fs,.owns_body=own,.fsm_field=fsm,.fsm_visit=visit,
        .resolve_virtual_state_method=resolve,.new_state_delegate=newdelegate};
    return t->plan->call(&o,&c);
}
static unsigned expected_trace(const Plan*p,char*out)
{
    out[0]=0;
    for(unsigned i=0;i<p->owner_count;i++)strcat(out,"O");
    unsigned virtuals=0;
    for(unsigned i=0;i<41+p->appended_count;i++){
        Method m=i<41?base_source[i]:p->appended[i-41];
        strcat(out,m.virt?"frdvFla":"fdvFla");
        virtuals+=m.virt;
    }
    return virtuals;
}
int main(void)
{
    unsigned cases=0;char expected[400];
    for(unsigned i=0;i<sizeof(plans)/sizeof(*plans);i++){
        const Plan*p=&plans[i];unsigned v=expected_trace(p,expected);
        T t={.plan=p};assert(run(&t)&&!strcmp(t.trace,expected)&&t.ordinal==41+p->appended_count&&t.virtuals==v&&t.owner_index==p->owner_count);cases++;
    }
    const Plan*p=&plans[2];expected_trace(p,expected);
    for(unsigned n=1;n<=strlen(expected);n++){
        T t={.plan=p,.fail=n};assert(!run(&t)&&t.n==n&&!strncmp(t.trace,expected,n));cases++;
    }
    T t={.plan=p,.unresolved_web=true};assert(!run(&t)&&t.ordinal==44&&t.trace[t.n-1]=='r');cases++;
    t=(T){.plan=p,.wrong_fsm=true};assert(!run(&t)&&t.ordinal==41&&t.trace[t.n-1]=='v');cases++;
    printf("PASS %u original shared derived Player.AddStates host cases\n",cases);
}
