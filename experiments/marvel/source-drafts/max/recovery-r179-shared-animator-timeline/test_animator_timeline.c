#include "marvel_original_animator_timeline.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    char trace[256];unsigned n,fail;
    int32_t id,frame,count,frames,lookup;
    float time,delay,durations[4];
    bool null_data,finished,found;
} T;
#define SIG void*v,const MarvelOriginalAnimatorCall*c
static bool hit(T*t,const MarvelOriginalAnimatorCall*c,char ch)
{assert(c->animator==11&&c->source_visit==12);assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
static bool own(SIG,unsigned m)
{
    const unsigned ms[]={16869,16908,16909,16960,16961,16857,16854,16871,16872,16873,16855,16858,16958,16931,16932};
    const char ids[]="ABCDEFGHIJKLMNO";
    for(unsigned i=0;i<sizeof(ms)/sizeof(*ms);i++)if(m==ms[i])return hit(v,c,ids[i]);
    assert(0);return false;
}
static bool data(SIG,MarvelOriginalAnimatorRef*out){T*t=v;*out=t->null_data?0:21;return hit(t,c,'d');}
static bool anims(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){assert(r==21);*out=22;return hit(v,c,'l');}
#define GET(name,type,ch,field) static bool name(SIG,type*out){T*t=v;*out=t->field;return hit(t,c,ch);}
#define SET(name,type,ch,field) static bool name(SIG,type x){T*t=v;if(!hit(t,c,ch))return false;t->field=x;return true;}
GET(id,int32_t,'i',id) GET(frame,int32_t,'f',frame) GET(time,float,'t',time) GET(delay,float,'a',delay)
SET(setid,int32_t,'I',id) SET(setframe,int32_t,'J',frame) SET(settime,float,'T',time)
SET(setdelay,float,'A',delay) SET(finished,bool,'j',finished)
static bool count(SIG,MarvelOriginalAnimatorRef r,int32_t*out){T*t=v;assert(r==22);*out=t->count;return hit(t,c,'n');}
static bool at(SIG,MarvelOriginalAnimatorRef r,int32_t i,MarvelOriginalAnimatorRef*out)
{T*t=v;assert(r==22);if(!hit(t,c,'g'))return false;if(i<0||i>=t->count)return false;*out=100+i;return true;}
static bool empty(SIG,MarvelOriginalAnimatorRef*out){*out=23;return hit(v,c,'e');}
static bool frames(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){assert(r>=100);*out=r+100;return hit(v,c,'b');}
static bool fcount(SIG,MarvelOriginalAnimatorRef r,int32_t*out){T*t=v;assert(r>=200);*out=t->frames;return hit(t,c,'c');}
static bool fat(SIG,MarvelOriginalAnimatorRef r,int32_t i,MarvelOriginalAnimatorRef*out)
{T*t=v;assert(r>=200);if(!hit(t,c,'q'))return false;if(i<0||i>=t->frames)return false;*out=400+i;return true;}
static bool duration(SIG,MarvelOriginalAnimatorRef r,float*out){T*t=v;assert(r>=400&&r<404);*out=t->durations[r-400];return hit(t,c,'z');}
static bool dict(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){assert(r==21);*out=24;return hit(v,c,'k');}
static bool lookup(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef key,int32_t*out,bool*yes)
{T*t=v;assert(r==24&&key==25);*out=t->lookup;*yes=t->found;return hit(t,c,'x');}
static bool format(SIG,MarvelOriginalAnimatorRef key,MarvelOriginalAnimatorRef hint,MarvelOriginalAnimatorRef*out)
{assert(key==25&&hint==23);*out=26;return hit(v,c,'m');}
static bool manager(SIG,MarvelOriginalAnimatorRef*out){*out=27;return hit(v,c,'Q');}
static bool editor(SIG,MarvelOriginalAnimatorRef r,bool*out){assert(r==27);*out=true;return hit(v,c,'U');}
static bool warn(SIG,MarvelOriginalAnimatorRef r){assert(r==26);return hit(v,c,'w');}
static bool run(T*t,int op,float time_value,int32_t frame_value,float*result,int32_t*out,float*delay_out)
{
    const MarvelOriginalAnimatorCall c={11,12};
    MarvelOriginalAnimatorQueryOps q={.ctx=t,.owns_body=own,.animation_data=data,.animations=anims,.animation_count=count,
        .current_animation_id=id,.animation_at=at,.interned_empty_string=empty,.frames=frames,.frame_count=fcount,
        .frame_at=fat,.frame_duration=duration,.animation_indexes_by_name=dict,.try_get_index=lookup};
    MarvelOriginalAnimatorPlayOps p={.ctx=t,.query=&q,.owns_body=own,.current_frame_id=frame,.store_current_frame=setframe,.delay=delay,
        .set_delay=setdelay,.set_time_to_current_frame=settime,.set_finished=finished,.context_manager=manager,.editor_mode=editor,
        .format_missing_animation=format,.warn_missing_animation=warn};
    MarvelOriginalAnimatorSetterOps o={.ctx=t,.play=&p,.owns_body=own,.store_current_animation_id=setid,.time_to_current_frame=time};
    switch(op){
        case 0:return marvel_original_animator_get_current_animation_duration(&o,&c,result);
        case 1:return marvel_original_animator_get_current_anim_time_ratio(&o,&c,result);
        case 2:return marvel_original_animator_get_frame_id_at_time(&o,&c,time_value,frame_value,out);
        case 3:return marvel_original_animator_get_exact_time(&o,&c,result,out,delay_out);
        case 4:return marvel_original_animator_set_exact_time(&o,&c,time_value,frame_value,*delay_out);
        case 5:return marvel_original_animator_set_current_animation_name(&o,&c,25);
    }
    return false;
}
int main(void)
{
    unsigned cases=0;
    const T base={.id=1,.frame=1,.count=3,.frames=3,.time=17.f,.delay=.25f,.durations={.25f,.5f,1.f}};
    T t=base;float result,delay_out;int32_t out;
    assert(run(&t,0,0,0,&result,&out,&delay_out)&&result==1.75f);
    const char*duration_trace="AiMdLddlndlgbcdlgbqzdlgbcdlgbqzdlgbcdlgbqzdlgbc";
    if(strcmp(t.trace,duration_trace)){fprintf(stderr,"actual %s\nexpect %s\n",t.trace,duration_trace);return 1;}cases++;
    t=base;assert(run(&t,1,0,0,&result,&out,&delay_out));assert(fabsf(result-(.5f/1.75f))<1e-6f);
    const char*ratio_trace="BiMdLddlndlgbcdlgbqzdlgbcdlgbqzdlgbcdlgbqzdlgbcJKddligffKddligbcKddligbfqzaf dligbqzf";
    char expected[180];unsigned j=0;for(unsigned i=0;i<strlen(ratio_trace);i++)if(ratio_trace[i]!=' ')expected[j++]=ratio_trace[i];expected[j]=0;
    if(strcmp(t.trace,expected)){fprintf(stderr,"actual %s\nexpect %s\n",t.trace,expected);return 1;}cases++;
    for(unsigned n=1;n<=strlen(expected);n++){t=base;t.fail=n;assert(!run(&t,1,0,0,&result,&out,&delay_out));assert(t.n==n&&!strncmp(t.trace,expected,n));cases++;}
    t=base;t.durations[0]=t.durations[1]=t.durations[2]=0;assert(run(&t,1,0,0,&result,&out,&delay_out)&&isinf(result)&&signbit(result));cases++;
    t=base;assert(run(&t,2,.25f,2,&result,&out,&delay_out)&&out==1&&!strcmp(t.trace,"Cdlgbcbqzbcbqz"));cases++;
    t=base;assert(run(&t,2,-1.f,-1,&result,&out,&delay_out)&&out==0&&!strcmp(t.trace,"CKddligbcbqz"));cases++;
    t=base;assert(run(&t,2,9.f,2,&result,&out,&delay_out)&&out==2&&!strcmp(t.trace,"Cdlgbcbqzbcbqzbcbqzbcbc"));cases++;
    t=base;assert(run(&t,2,NAN,2,&result,&out,&delay_out)&&out==2);cases++;
    t=base;t.frames=0;assert(run(&t,2,0,2,&result,&out,&delay_out)&&out==-1&&!strcmp(t.trace,"Cdlgbcbc"));cases++;
    t=base;assert(run(&t,3,0,0,&result,&out,&delay_out)&&result==17.f&&out==1&&delay_out==.25f&&!strcmp(t.trace,"Dtfa"));cases++;
    t=base;delay_out=.75f;assert(run(&t,4,99.f,2,&result,&out,&delay_out));assert(t.frame==2&&t.time==.75f&&t.delay==.75f&&!t.finished);
    assert(!strcmp(t.trace,"ETHIdKddligbcJTftdligbqzTftdligbqzTfAKddligbc"));cases++;
    t=base;delay_out=.75f;assert(run(&t,4,99.f,3,&result,&out,&delay_out));assert(t.frame==2&&t.finished&&t.time==.75f);cases++;
    t=base;t.finished=true;delay_out=-.25f;assert(run(&t,4,0,0,&result,&out,&delay_out));assert(t.finished&&t.frame==0&&t.delay==-.25f);cases++;
    t=base;t.null_data=true;t.found=true;t.lookup=2;
    /* Null data means true missing name, negative setter still writes zero
       and editor mode suppresses invalid-ID diagnostic. */
    assert(run(&t,5,0,0,&result,&out,&delay_out)&&t.id==0&&!strcmp(t.trace,"FeNOdmQUwGIQU"));cases++;
    printf("PASS %u original shared Animator timeline host cases\n",cases);
}
