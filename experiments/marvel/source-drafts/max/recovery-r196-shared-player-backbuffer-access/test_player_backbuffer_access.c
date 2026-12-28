#include "marvel_original_player_backbuffer_access.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor {unsigned marker;};
struct MOActionBuffer {float cells[10];int32_t count;};
typedef struct T {
    char trace[40];unsigned n,fail,array_reads;
    bool switch_second,invalid_clear;
    unsigned count_method;
    MOClearMethod clear_method;
    MOActionBuffer first,second;
    MOJumpActor actor;
} T;
static bool hit(T*t,char ch){assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
static bool owns(void*v,MOJumpActor*a,unsigned m)
{
    T*t=v;assert(a==&t->actor);
    const unsigned ms[]={9409,9830,9648,9650,9651,9652,9632};
    for(unsigned i=0;i<sizeof(ms)/sizeof(*ms);i++)if(ms[i]==m)return hit(t,(char)('A'+i));
    assert(0);return false;
}
static bool owns_clear(void*v,MOJumpActor*a,MOClearMethod m)
{T*t=v;assert(a==&t->actor&&(m==MO_CLEAR_PLAYER_BASE||m==MO_CLEAR_WEB_OVERRIDE));return hit(t,m==MO_CLEAR_PLAYER_BASE?'b':'w');}
static bool array(void*v,MOJumpActor*a,MOActionBuffer**out)
{
    T*t=v;assert(a==&t->actor);
    if(!hit(t,'a'))return false;
    *out=t->switch_second&&t->array_reads?&t->second:&t->first;t->array_reads++;return true;
}
static bool read(void*v,MOActionBuffer*b,int32_t index,float*out)
{
    T*t=v;assert(b==&t->first||b==&t->second);
    if(!hit(t,'r')||index<0||index>=b->count)return false;
    *out=b->cells[index];return true;
}
static bool write(void*v,MOActionBuffer*b,int32_t index,float x)
{
    T*t=v;assert(b==&t->first||b==&t->second);
    if(!hit(t,'W')||index<0||index>=b->count)return false;
    b->cells[index]=x;return true;
}
static bool countmethod(void*v,MOJumpActor*a,unsigned*out)
{T*t=v;assert(a==&t->actor);*out=t->count_method;return hit(t,'c');}
static bool clearmethod(void*v,MOJumpActor*a,MOClearMethod*out)
{T*t=v;assert(a==&t->actor);*out=t->invalid_clear?(MOClearMethod)99:t->clear_method;return hit(t,'m');}
static bool run(T*t,int op,int32_t index,float value,bool consume,bool*yes,float*out,int32_t*count)
{
    MOOriginalClearOps clear={.ctx=t,.owns_clear_method=owns_clear,.action_back_buffers=array,.write_float_cell=write};
    MarvelOriginalPlayerBackBufferOps o={.ctx=t,.clear=&clear,.owns_method=owns,.read_float_cell=read,
        .resolve_count_method=countmethod,.resolve_clear_method=clearmethod};
    switch(op){
        case 0:return marvel_original_player_resolved_action_back_buffer_count(&o,&t->actor,count);
        case 1:return marvel_original_player_is_back_buffer_active(&o,&t->actor,index,consume,yes);
        case 2:return marvel_original_player_get_back_buffer(&o,&t->actor,index,out);
        case 3:return marvel_original_player_set_back_buffer(&o,&t->actor,index,value);
        case 4:return marvel_original_player_increment_back_buffer(&o,&t->actor,index,value);
        case 5:return marvel_original_player_clear_menu_pause_back_buffer(&o,&t->actor);
        case 6:return marvel_original_web_clear_back_buffer(&clear,&t->actor,index);
        case 7:return marvel_original_player_clear_back_buffer(&clear,&t->actor,index);
    }
    return false;
}
int main(void)
{
    unsigned cases=0;bool yes;float out;int32_t count;
    const T base={.first={.cells={1,2,3,4,5,6,7,8,9,10},.count=10},.second={.cells={10,20,30,40,50,60,70,80,90,100},.count=10},
        .count_method=9409,.clear_method=MO_CLEAR_PLAYER_BASE};
    T t=base;assert(run(&t,0,0,0,false,&yes,&out,&count)&&count==8&&!strcmp(t.trace,"cA"));cases++;
    t=base;t.count_method=9830;assert(run(&t,0,0,0,false,&yes,&out,&count)&&count==10&&!strcmp(t.trace,"cB"));cases++;
    t=base;t.count_method=99;assert(!run(&t,0,0,0,false,&yes,&out,&count)&&count==0&&!strcmp(t.trace,"c"));cases++;
    t=base;assert(run(&t,1,3,0,false,&yes,&out,&count)&&yes&&t.first.cells[3]==4&&!strcmp(t.trace,"Car"));cases++;
    t=base;assert(run(&t,1,3,0,true,&yes,&out,&count)&&yes&&t.first.cells[3]==0&&t.first.cells[9]==10&&!strcmp(t.trace,"CaraW"));cases++;
    t=base;t.switch_second=true;assert(!run(&t,1,3,0,true,&yes,&out,&count)&&!yes&&t.first.cells[3]==4&&t.second.cells[3]==40&&!strcmp(t.trace,"Cara"));cases++;
    for(unsigned i=0;i<3;i++){t=base;t.first.cells[3]=i==0?0.f:i==1?-1.f:NAN;assert(run(&t,1,3,0,true,&yes,&out,&count)&&!yes&&!strcmp(t.trace,"Car"));cases++;}
    const char*trace="CaraW";
    for(unsigned n=1;n<=strlen(trace);n++){t=base;t.fail=n;assert(!run(&t,1,3,0,true,&yes,&out,&count)&&!yes&&t.n==n&&!strncmp(t.trace,trace,n));cases++;}
    t=base;assert(run(&t,2,3,0,false,&yes,&out,&count)&&out==4&&!strcmp(t.trace,"Dar"));cases++;
    t=base;assert(!run(&t,2,-1,0,false,&yes,&out,&count)&&!strcmp(t.trace,"Dar"));cases++;
    t=base;assert(run(&t,3,3,-10.f,false,&yes,&out,&count)&&t.first.cells[3]==-10.f&&!strcmp(t.trace,"EaW"));cases++;
    t=base;assert(run(&t,4,3,-6.f,false,&yes,&out,&count)&&t.first.cells[3]==-2.f&&!strcmp(t.trace,"FarW")&&t.array_reads==1);cases++;
    t=base;t.switch_second=true;assert(run(&t,4,3,2.f,false,&yes,&out,&count)&&t.first.cells[3]==6&&t.second.cells[3]==40&&t.array_reads==1);cases++;
    t=base;t.first.cells[3]=NAN;assert(run(&t,4,3,2.f,false,&yes,&out,&count)&&isnan(t.first.cells[3]));cases++;
    t=base;assert(run(&t,5,0,0,false,&yes,&out,&count)&&t.first.cells[6]==0&&!strcmp(t.trace,"GmbaW"));cases++;
    t=base;t.clear_method=MO_CLEAR_WEB_OVERRIDE;assert(run(&t,5,0,0,false,&yes,&out,&count)&&t.first.cells[6]==0&&t.first.cells[9]==10&&!strcmp(t.trace,"GmwbaW"));cases++;
    t=base;t.invalid_clear=true;assert(!run(&t,5,0,0,false,&yes,&out,&count)&&!strcmp(t.trace,"Gm"));cases++;
    t=base;assert(run(&t,6,3,0,false,&yes,&out,&count)&&t.first.cells[3]==0&&t.first.cells[9]==0&&!strcmp(t.trace,"wbaWaW"));cases++;
    t=base;assert(run(&t,7,3,0,false,&yes,&out,&count)&&t.first.cells[3]==0&&t.first.cells[9]==10&&!strcmp(t.trace,"baW"));cases++;
    printf("PASS %u original shared Player action backbuffer host cases\n",cases);
}
