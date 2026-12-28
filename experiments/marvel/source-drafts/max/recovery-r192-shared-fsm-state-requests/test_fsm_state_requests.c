#include "marvel_original_fsm_state_requests.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    char trace[120];unsigned n,fail,invokes;
    uint8_t current,next,previous;
    int32_t count;
    bool changed,mutate_exit,no_delegate;
    MarvelOriginalAnimatorRef added;
} T;
#define SIG void*v,const MarvelOriginalFSMCall*c
static bool hit(T*t,const MarvelOriginalFSMCall*c,char ch)
{assert(c->fsm==11&&c->source_visit==12);assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
static bool own(SIG,unsigned m)
{
    const unsigned ms[]={9753,9754,9743,9741,9756,9744,9745,9746,9757,9758};
    for(unsigned i=0;i<sizeof(ms)/sizeof(*ms);i++)if(ms[i]==m)return hit(v,c,(char)('A'+i));
    assert(0);return false;
}
#define GET(name,ch,f) static bool name(SIG,uint8_t*out){T*t=v;*out=t->f;return hit(t,c,ch);}
#define SET(name,ch,f) static bool name(SIG,uint8_t x){T*t=v;if(!hit(t,c,ch))return false;t->f=x;return true;}
GET(current,'c',current) GET(next,'n',next) GET(previous,'p',previous)
SET(setcurrent,'C',current) SET(setnext,'N',next) SET(setprevious,'P',previous)
static bool changed(SIG,bool x){T*t=v;assert(x);if(!hit(t,c,'H'))return false;t->changed=x;return true;}
static bool states(SIG,MarvelOriginalAnimatorRef*out){*out=20;return hit(v,c,'l');}
static bool count(SIG,MarvelOriginalAnimatorRef r,int32_t*out){T*t=v;assert(r==20);*out=t->count;return hit(t,c,'k');}
static bool add(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef d){T*t=v;assert(r==20);if(!hit(t,c,'a'))return false;t->added=d;return true;}
static bool at(SIG,MarvelOriginalAnimatorRef r,uint8_t state,MarvelOriginalAnimatorRef*out)
{T*t=v;assert(r==20&&(int32_t)state<t->count);*out=t->no_delegate?0:100+state;return hit(v,c,'g');}
static bool method(SIG,MarvelOriginalAnimatorRef d,MarvelOriginalAnimatorRef*out){assert(d>=100);*out=d+1000;return hit(v,c,'m');}
static bool name(SIG,MarvelOriginalAnimatorRef m,MarvelOriginalAnimatorRef*out){assert(m>=1100);*out=m+1000;return hit(v,c,'s');}
static bool none(SIG,MarvelOriginalAnimatorRef*out){*out=50;return hit(v,c,'0');}
static bool invalid(SIG,MarvelOriginalAnimatorRef*out){*out=51;return hit(v,c,'1');}
static bool invoke(SIG,MarvelOriginalAnimatorRef d,int32_t step,float dt)
{
    T*t=v;assert(d==100+(unsigned)t->current&&dt==0.f&&(step==0||step==4));
    if(!hit(t,c,step==4?'x':'b'))return false;
    t->invokes++;
    /* Local callback trace only: source may be changed during Exit. */
    if(step==4&&t->mutate_exit)t->current=3;
    return true;
}
static bool run(T*t,int op,uint8_t state,MarvelOriginalAnimatorRef delegate,MarvelOriginalAnimatorRef*out,bool*yes)
{
    const MarvelOriginalFSMCall c={11,12};
    MarvelOriginalFSMConstructorOps f={.ctx=t,.store_current_state=setcurrent,.store_next_state=setnext,
        .store_previous_state=setprevious,.store_has_changed=changed,.state_collection=states};
    MarvelOriginalFSMStateOps o={.ctx=t,.fields=&f,.owns_body=own,.current_state=current,.next_state=next,
        .previous_state=previous,.state_count=count,.add_state_delegate=add,.state_delegate_at=at,.delegate_method=method,
        .member_name=name,.none_name_literal=none,.invalid_name_literal=invalid,.invoke_state_delegate=invoke};
    switch(op){
        case 0:return marvel_original_fsm_add_state(&o,&c,delegate);
        case 1:return marvel_original_fsm_is_in_state(&o,&c,state,yes);
        case 2:return marvel_original_fsm_has_state(&o,&c,yes);
        case 3:return marvel_original_fsm_is_changing(&o,&c,yes);
        case 4:return marvel_original_fsm_get_state_name(&o,&c,state,out);
        case 5:return marvel_original_fsm_get_current_state_name(&o,&c,out);
        case 6:return marvel_original_fsm_get_next_state_name(&o,&c,out);
        case 7:return marvel_original_fsm_get_previous_state_name(&o,&c,out);
        case 8:return marvel_original_fsm_set_state(&o,&c,state);
        case 9:return marvel_original_fsm_change_state(&o,&c,state);
    }
    return false;
}
int main(void)
{
    unsigned cases=0;bool yes;MarvelOriginalAnimatorRef out;
    const T base={.current=1,.next=255,.previous=0,.count=4};
    T t=base;assert(run(&t,0,0,101,&out,&yes)&&t.added==101&&!strcmp(t.trace,"Ala"));cases++;
    t=base;t.added=101;assert(run(&t,0,0,0,&out,&yes)&&!t.added&&!strcmp(t.trace,"Ala"));cases++;
    t=base;assert(run(&t,1,1,0,&out,&yes)&&yes&&!strcmp(t.trace,"Bc"));cases++;
    t=base;t.current=255;assert(run(&t,2,0,0,&out,&yes)&&!yes&&!strcmp(t.trace,"Cc"));cases++;
    t=base;t.next=2;assert(run(&t,3,0,0,&out,&yes)&&yes&&!strcmp(t.trace,"Dn"));cases++;
    t=base;assert(run(&t,4,255,0,&out,&yes)&&out==50&&!strcmp(t.trace,"E0"));cases++;
    t=base;assert(run(&t,4,5,0,&out,&yes)&&out==51&&!strcmp(t.trace,"Elk1"));cases++;
    t=base;assert(run(&t,4,2,0,&out,&yes)&&out==2102&&!strcmp(t.trace,"Elklgms"));cases++;
    t=base;assert(run(&t,5,0,0,&out,&yes)&&out==2101&&!strcmp(t.trace,"FcElklgms"));cases++;
    t=base;assert(run(&t,6,0,0,&out,&yes)&&out==50&&!strcmp(t.trace,"GnE0"));cases++;
    t=base;assert(run(&t,7,0,0,&out,&yes)&&out==2100&&!strcmp(t.trace,"HpElklgms"));cases++;
    t=base;t.no_delegate=true;assert(!run(&t,4,1,0,&out,&yes)&&!out&&!strcmp(t.trace,"Elklg"));cases++;
    t=base;assert(run(&t,8,2,0,&out,&yes)&&t.previous==255&&t.current==2&&t.changed&&t.invokes==1&&!strcmp(t.trace,"IPClklcgbH"));cases++;
    t=base;assert(run(&t,8,9,0,&out,&yes)&&t.current==9&&t.previous==255&&t.changed&&!t.invokes&&!strcmp(t.trace,"IPClkH"));cases++;
    t=base;assert(run(&t,9,9,0,&out,&yes)&&t.current==1&&!t.changed&&!t.invokes&&!strcmp(t.trace,"Jlk"));cases++;
    const char*trace="JlkNcclklcgxcPClcgbHN";
    t=base;assert(run(&t,9,2,0,&out,&yes)&&!strcmp(t.trace,trace)&&t.current==2&&t.previous==1&&t.next==255&&t.changed&&t.invokes==2);cases++;
    for(unsigned n=1;n<=strlen(trace);n++){t=base;t.fail=n;assert(!run(&t,9,2,0,&out,&yes)&&t.n==n&&!strncmp(t.trace,trace,n));cases++;}
    t=base;t.mutate_exit=true;assert(run(&t,9,2,0,&out,&yes)&&t.previous==3&&t.current==2&&!strcmp(t.trace,trace));cases++;
    t=base;assert(run(&t,9,1,0,&out,&yes)&&t.current==1&&t.previous==1&&t.invokes==2);cases++;
    t=base;t.current=255;assert(run(&t,9,2,0,&out,&yes)&&t.previous==255&&t.invokes==1&&!strcmp(t.trace,"JlkNcclkcPClcgbHN"));cases++;
    t=base;t.count=256;assert(run(&t,9,255,0,&out,&yes)&&t.current==255&&t.invokes==2&&t.changed);cases++;
    printf("PASS %u original shared FSM state request host cases\n",cases);
}
