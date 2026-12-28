#include "marvel_original_animator_message_index.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    char trace[160];unsigned n,fail,dispose,opened,cursor,which;
    bool no_data,no_match,empty_frames;
} T;
#define SIG void*v,const MarvelOriginalAnimatorCall*c
static bool hit(T*t,const MarvelOriginalAnimatorCall*c,char ch)
{assert(c->animator==11&&c->source_visit==12);assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
static bool own(SIG,unsigned m)
{
    const unsigned ms[]={16942,16943,16944,16945,16946,16947,16959,16858};
    for(unsigned i=0;i<sizeof(ms)/sizeof(*ms);i++)if(m==ms[i])return hit(v,c,(char)('A'+i));
    assert(0);return false;
}
static bool data(SIG,MarvelOriginalAnimatorRef*out){T*t=v;*out=t->no_data?0:20;return hit(t,c,'d');}
static bool anims(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){assert(r==20);*out=21;return hit(v,c,'l');}
static bool count(SIG,MarvelOriginalAnimatorRef r,int32_t*out){assert(r==21);*out=3;return hit(v,c,'n');}
static bool at(SIG,MarvelOriginalAnimatorRef r,int32_t i,MarvelOriginalAnimatorRef*out)
{assert(r==21&&i>=0&&i<3);*out=100+i;return hit(v,c,'a');}
static bool frames(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out)
{assert(r>=100&&r<103);*out=r+100;return hit(v,c,'b');}
static bool fcount(SIG,MarvelOriginalAnimatorRef r,int32_t*out)
{T*t=v;assert(r>=200&&r<203);*out=t->empty_frames?0:3;return hit(t,c,'c');}
static bool fat(SIG,MarvelOriginalAnimatorRef r,int32_t i,MarvelOriginalAnimatorRef*out)
{assert(r>=200&&r<203);if(!hit(v,c,'q'))return false;if(i<0||i>=3)return false;*out=300+i;return true;}
static bool duration(SIG,MarvelOriginalAnimatorRef r,float*out){assert(r>=300&&r<303);*out=.25f*(float)(r-299);return hit(v,c,'z');}
static bool messages(SIG,MarvelOriginalAnimatorRef f,MarvelOriginalAnimatorRef*out)
{assert(f>=300&&f<303);*out=f+100;return hit(v,c,'s');}
static bool enumerator(SIG,MarvelOriginalAnimatorRef l,MarvelOriginalAnimatorRef*out)
{
    T*t=v;assert(l>=400&&l<403);
    if(!hit(t,c,'E'))return false;
    t->opened++;t->which=(unsigned)(l-400);t->cursor=0;*out=l+100;return true;
}
static bool move(SIG,MarvelOriginalAnimatorRef e,bool*out)
{
    T*t=v;assert(e==500+t->which);
    if(!hit(t,c,'M'))return false;
    *out=++t->cursor<=2;return true;
}
static bool current(SIG,MarvelOriginalAnimatorRef e,MarvelOriginalAnimatorRef*out)
{T*t=v;assert(e==500+t->which&&t->cursor>=1&&t->cursor<=2);*out=600+t->which*2+t->cursor-1;return hit(t,c,'C');}
static bool dispose(SIG,MarvelOriginalAnimatorRef e)
{T*t=v;assert(e==500+t->which);t->dispose++;return hit(t,c,'D');}
static bool is_string(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out)
{assert(r>=600&&r<606);*out=((r-600)%2)?r:0;return hit(v,c,'i');}
static bool is_custom(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out)
{assert(r>=600&&r<606);*out=((r-600)%2)?0:r;return hit(v,c,'u');}
static bool string_data(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out)
{T*t=v;assert(r>=600&&r<606);*out=t->no_match||r==601?0:701;return hit(t,c,'S');}
static bool equality(SIG,MarvelOriginalAnimatorRef a,MarvelOriginalAnimatorRef b,bool*out)
{*out=(a==b);return hit(v,c,'x');}
static bool custom(SIG,MarvelOriginalAnimatorRef r,int32_t*out)
{T*t=v;assert(r>=600&&r<606);*out=t->no_match||r==600?9:8;return hit(t,c,'T');}
static bool run(T*t,int op,int32_t index,int32_t start,MarvelOriginalAnimatorRef name,int32_t type,int32_t*out,float*time)
{
    const MarvelOriginalAnimatorCall c={11,12};
    MarvelOriginalAnimatorQueryOps q={.ctx=t,.owns_body=own,.animation_data=data,.animations=anims,.animation_count=count,
        .animation_at=at,.frames=frames,.frame_count=fcount,.frame_at=fat,.frame_duration=duration};
    MarvelOriginalAnimatorMessageIndexOps o={.ctx=t,.query=&q,.owns_body=own,.messages=messages,.get_enumerator=enumerator,
        .move_next=move,.current_message=current,.dispose_enumerator=dispose,.as_string_message=is_string,.as_custom_message=is_custom,
        .string_data=string_data,.string_equality=equality,.custom_type=custom};
    switch(op){
      case 0:return marvel_original_animator_index_of_string_message(&o,&c,index,name,start,out);
      case 1:return marvel_original_animator_last_index_of_string_message(&o,&c,index,name,start,out);
      case 2:return marvel_original_animator_time_until_string_message(&o,&c,index,name,start,time);
      case 3:return marvel_original_animator_index_of_custom_message(&o,&c,index,type,start,out);
      case 4:return marvel_original_animator_last_index_of_custom_message(&o,&c,index,type,start,out);
      case 5:return marvel_original_animator_time_until_custom_message(&o,&c,index,type,start,time);
    }
    return false;
}
int main(void)
{
    unsigned cases=0; T t={0};int32_t out;float time;
    const char *trace="AddlndlabcbqsEMCiMCiSxMDbcbqsEMCiMCiSxD";
    assert(run(&t,0,1,0,701,8,&out,&time)&&out==1);
    if(strcmp(t.trace,trace)){fprintf(stderr,"actual %s\nexpect %s\n",t.trace,trace);return 1;}
    assert(t.opened==2&&t.dispose==2);cases++;
    for(unsigned n=1;n<=strlen(trace);n++){
        t=(T){.fail=n};assert(!run(&t,0,1,0,701,8,&out,&time));assert(t.opened==t.dispose&&out==-1);
        assert(t.n>=n&&!strncmp(t.trace,trace,n));
        if(t.n>n)assert(t.n==n+1&&t.trace[n]=='D');
        cases++;
    }
    t=(T){0};assert(run(&t,1,1,99,701,8,&out,&time)&&out==2&&!strcmp(t.trace,"BddlndlabcbcbqsEMCiMCiSxD"));cases++;
    t=(T){0};assert(run(&t,1,1,-1,701,8,&out,&time)&&out==-1&&!strcmp(t.trace,"Bddlndlabc"));cases++;
    t=(T){0};assert(!run(&t,0,1,-1,701,8,&out,&time)&&out==-1&&!strcmp(t.trace,"Addlndlabcbq"));cases++;
    t=(T){.no_data=true};assert(run(&t,0,1,0,701,8,&out,&time)&&out==-1&&!strcmp(t.trace,"Ad"));cases++;
    t=(T){0};assert(run(&t,0,-1,0,701,8,&out,&time)&&out==-1&&!strcmp(t.trace,"Ad"));cases++;
    t=(T){0};assert(run(&t,0,3,0,701,8,&out,&time)&&out==-1&&!strcmp(t.trace,"Addln"));cases++;
    t=(T){.empty_frames=true};assert(run(&t,0,1,0,701,8,&out,&time)&&out==-1&&!t.opened);cases++;
    t=(T){.no_match=true};assert(run(&t,0,1,0,701,8,&out,&time)&&out==-1&&t.opened==3&&t.dispose==3);cases++;
    t=(T){0};assert(run(&t,0,1,0,0,8,&out,&time)&&out==0);cases++;
    t=(T){0};assert(run(&t,3,1,0,701,8,&out,&time)&&out==1&&!strcmp(t.trace,"DddlndlabcbqsEMCuTMCuMDbcbqsEMCuTD"));cases++;
    t=(T){0};assert(run(&t,4,1,99,701,8,&out,&time)&&out==2&&!strcmp(t.trace,"EddlndlabcbcbqsEMCuTD"));cases++;
    t=(T){0};assert(run(&t,2,1,0,701,8,&out,&time)&&time==.25f);assert(strstr(t.trace,"GdHddlndlabcdlabqz"));cases++;
    t=(T){0};assert(run(&t,5,1,0,701,8,&out,&time)&&time==.25f);cases++;
    t=(T){.no_match=true};assert(run(&t,5,1,0,701,8,&out,&time)&&time==-1.f&&!strchr(t.trace,'G'));cases++;
    printf("PASS %u original shared Animator message index host cases\n",cases);
}
