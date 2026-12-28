#include "marvel_original_fsm_tick_phases.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    char trace[40];unsigned n,fail,reads,invokes;
    uint8_t current,second;
    int32_t phase;
    float dt;
    bool changed,can_change,mutate,alter_can_change,null_delegate;
} T;
#define SIG void*v,const MarvelOriginalFSMCall*c
static bool hit(T*t,const MarvelOriginalFSMCall*c,char ch)
{assert(c->fsm==11&&c->source_visit==12);assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
static bool own(SIG,unsigned m)
{
    assert(m>=9749&&m<=9752);return hit(v,c,(char)('A'+m-9749));
}
static bool current(SIG,uint8_t*out)
{
    T*t=v;*out=t->mutate&&t->reads?t->second:t->current;t->reads++;return hit(t,c,'c');
}
static bool states(SIG,MarvelOriginalAnimatorRef*out){*out=20;return hit(v,c,'l');}
static bool at(SIG,MarvelOriginalAnimatorRef r,uint8_t i,MarvelOriginalAnimatorRef*out)
{
    T*t=v;assert(r==20&&i==(t->mutate?t->second:t->current));*out=t->null_delegate?0:100+i;return hit(t,c,'a');
}
static bool invoke(SIG,MarvelOriginalAnimatorRef r,int32_t phase,float dt)
{
    T*t=v;assert(r==100+(unsigned)(t->mutate?t->second:t->current));
    assert(phase>=1&&phase<=3);t->phase=phase;t->dt=dt;t->invokes++;
    if(t->alter_can_change)t->can_change=true;
    return hit(t,c,'I');
}
static bool changed(SIG,bool x){T*t=v;assert(!x);if(!hit(t,c,'h'))return false;t->changed=x;return true;}
static bool canchange(SIG,bool*out){T*t=v;*out=t->can_change;return hit(t,c,'g');}
static bool setcanchange(SIG,bool x){T*t=v;assert(!x);if(!hit(t,c,'G'))return false;t->can_change=x;return true;}
static bool run(T*t,int phase,float dt)
{
    const MarvelOriginalFSMCall c={11,12};
    MarvelOriginalFSMConstructorOps f={.ctx=t,.store_has_changed=changed,.state_collection=states};
    MarvelOriginalFSMStateOps s={.ctx=t,.fields=&f,.owns_body=own,.current_state=current,.state_delegate_at=at,.invoke_state_delegate=invoke};
    MarvelOriginalFSMTickOps o={.ctx=t,.state=&s,.can_change_between_ticks=canchange,.set_can_change_between_ticks=setcanchange};
    switch(phase){
        case 0:return marvel_original_fsm_pre_tick(&o,&c);
        case 1:return marvel_original_fsm_tick(&o,&c,dt);
        case 2:return marvel_original_fsm_post_tick(&o,&c,dt);
        case 3:return marvel_original_fsm_render_phase(&o,&c);
    }
    return false;
}
int main(void)
{
    unsigned cases=0;T t={.changed=true};
    assert(run(&t,0,0)&&!t.changed&&!strcmp(t.trace,"Agh"));cases++;
    t=(T){.changed=true,.can_change=true};assert(run(&t,0,0)&&t.changed&&t.can_change&&!strcmp(t.trace,"Ag"));cases++;
    t=(T){.current=255};assert(run(&t,1,1.f)&&!t.invokes&&!strcmp(t.trace,"Bc"));cases++;
    t=(T){.current=17};assert(run(&t,1,.025f)&&t.invokes==1&&t.phase==1&&t.dt==.025f&&!strcmp(t.trace,"BclcaI"));cases++;
    t=(T){.current=17,.mutate=true,.second=255};assert(run(&t,1,NAN)&&isnan(t.dt)&&t.invokes==1&&!strcmp(t.trace,"BclcaI"));cases++;
    t=(T){.current=1,.null_delegate=true};assert(!run(&t,1,0)&&!t.invokes&&!strcmp(t.trace,"Bclca"));cases++;
    t=(T){.current=255,.can_change=true};assert(run(&t,2,0)&&!t.can_change&&!t.invokes&&!strcmp(t.trace,"CcgG"));cases++;
    t=(T){.current=255};assert(run(&t,2,0)&&!t.invokes&&!strcmp(t.trace,"Ccg"));cases++;
    t=(T){.current=1,.changed=true};assert(run(&t,2,-.25f)&&t.phase==2&&t.dt==-.25f&&t.changed&&!strcmp(t.trace,"CclcaIg"));cases++;
    const char*trace="CclcaIgG";
    t=(T){.current=1,.alter_can_change=true};assert(run(&t,2,.2f)&&!t.can_change&&!strcmp(t.trace,trace));cases++;
    for(unsigned n=1;n<=strlen(trace);n++){t=(T){.current=1,.alter_can_change=true,.fail=n};assert(!run(&t,2,.2f)&&t.n==n&&!strncmp(t.trace,trace,n));cases++;}
    t=(T){.current=2,.can_change=true};assert(run(&t,3,7.f)&&t.phase==3&&t.dt==0.f&&t.can_change&&!strcmp(t.trace,"DclcaI"));cases++;
    t=(T){.current=255,.can_change=true};assert(run(&t,3,7.f)&&!t.invokes&&t.can_change&&!strcmp(t.trace,"Dc"));cases++;
    printf("PASS %u original shared FSM logical tick phase host cases\n",cases);
}
