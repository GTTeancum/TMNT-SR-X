#include "marvel_original_animator_direction.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    char trace[160];unsigned n,fail;
    int32_t id,frame,count;
    float time,delay;
    bool reverse,visible,paused,finished,null_data;
} T;
#define SIG void*v,const MarvelOriginalAnimatorCall*c
static bool hit(T*t,const MarvelOriginalAnimatorCall*c,char ch)
{assert(c->animator==11&&c->source_visit==12);assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
static bool own(SIG,unsigned m)
{
    const unsigned ms[]={16917,16918,16912,16913,16897,16871,16872,16873,16855};
    for(unsigned i=0;i<sizeof(ms)/sizeof(*ms);i++)if(ms[i]==m)return hit(v,c,(char)('A'+i));
    assert(0);return false;
}
#define GET(name,type,ch,field) static bool name(SIG,type*out){T*t=v;*out=t->field;return hit(t,c,ch);}
#define SET(name,type,ch,field) static bool name(SIG,type x){T*t=v;if(!hit(t,c,ch))return false;t->field=x;return true;}
GET(id,int32_t,'i',id) GET(frame,int32_t,'f',frame) GET(time,float,'t',time)
GET(reverse,bool,'r',reverse) SET(setreverse,bool,'R',reverse)
SET(setframe,int32_t,'J',frame) SET(settime,float,'T',time) SET(setdelay,float,'L',delay)
SET(visible,bool,'v',visible) SET(paused,bool,'p',paused)
static bool data(SIG,MarvelOriginalAnimatorRef*out){T*t=v;*out=t->null_data?0:20;return hit(t,c,'d');}
static bool anims(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){assert(r==20);*out=21;return hit(v,c,'l');}
static bool at(SIG,MarvelOriginalAnimatorRef r,int32_t i,MarvelOriginalAnimatorRef*out){T*t=v;assert(r==21&&i==t->id);*out=100+i;return hit(t,c,'a');}
static bool frames(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){assert(r>=100);*out=r+100;return hit(v,c,'b');}
static bool count(SIG,MarvelOriginalAnimatorRef r,int32_t*out){T*t=v;assert(r>=200);*out=t->count;return hit(t,c,'c');}
static bool fat(SIG,MarvelOriginalAnimatorRef r,int32_t i,MarvelOriginalAnimatorRef*out)
{T*t=v;assert(r>=200);if(!hit(t,c,'q'))return false;if(i<0||i>=t->count)return false;*out=300+i;return true;}
static bool duration(SIG,MarvelOriginalAnimatorRef r,float*out){assert(r>=300&&r<304);*out=.25f*(float)(r-299);return hit(v,c,'z');}
static bool run(T*t,int op,bool*out)
{
    const MarvelOriginalAnimatorCall c={11,12};
    MarvelOriginalAnimatorQueryOps q={.ctx=t,.owns_body=own,.animation_data=data,.animations=anims,.current_animation_id=id,
        .animation_at=at,.frames=frames,.frame_count=count,.frame_at=fat,.frame_duration=duration};
    MarvelOriginalAnimatorPlayOps p={.ctx=t,.query=&q,.current_frame_id=frame,.store_current_frame=setframe,.set_time_to_current_frame=settime,
        .set_delay=setdelay,.play_reversed=reverse,.store_play_reversed=setreverse,.set_visible=visible,.set_paused=paused};
    MarvelOriginalAnimatorSetterOps s={.ctx=t,.play=&p,.owns_body=own,.time_to_current_frame=time};
    switch(op){
        case 0:return marvel_original_animator_play_reversed_request(&s,&c);
        case 1:return marvel_original_animator_play_forward_request(&s,&c);
        case 2:return marvel_original_animator_stop_request(&s,&c);
        case 3:return marvel_original_animator_resume_request(&s,&c);
        case 4:return marvel_original_animator_get_is_playing_reversed(&s,&c,out);
    }
    return false;
}
int main(void)
{
    unsigned cases=0;bool yes;
    const T base={.id=1,.frame=1,.count=4,.time=9.f,.delay=8.f,.visible=true,.finished=true};
    T t=base;
    const char *trace="ARdliabcfFGdIddliabcJTftdliabqzTftdliabqzTfHIddliaffIddliabcIddliabfqzL";
    assert(run(&t,0,&yes));
    if(strcmp(t.trace,trace)){fprintf(stderr,"actual %s\nexpect %s\n",t.trace,trace);return 1;}
    assert(t.reverse&&t.frame==2&&t.time==.75f&&t.delay==.75f&&t.visible&&!t.paused&&t.finished);cases++;
    for(unsigned n=1;n<=strlen(trace);n++){
        t=base;t.fail=n;assert(!run(&t,0,&yes));assert(t.n==n&&!strncmp(t.trace,trace,n));cases++;
    }
    t=base;assert(run(&t,1,&yes)&&!t.reverse&&t.frame==2&&!strcmp(t.trace+1,trace+1));cases++;
    t=base;t.reverse=true;assert(run(&t,0,&yes)&&t.reverse&&t.frame==2);cases++;
    t=base;t.reverse=true;t.frame=2;assert(run(&t,1,&yes)&&!t.reverse&&t.frame==1&&t.time==.25f&&t.delay==.5f);cases++;
    t=base;t.frame=INT32_MIN;assert(run(&t,0,&yes)&&t.frame==0&&t.time==0.f&&t.delay==.25f);cases++;
    t=base;t.null_data=true;assert(!run(&t,0,&yes)&&t.reverse&&!strcmp(t.trace,"ARd"));cases++;
    t=base;t.count=0;assert(!run(&t,0,&yes)&&t.reverse&&t.frame==0&&t.delay==8.f);cases++;
    t=base;assert(run(&t,2,&yes)&&!t.visible&&t.paused&&t.finished&&!strcmp(t.trace,"Cvp"));cases++;
    t=base;t.visible=false;t.paused=true;assert(run(&t,3,&yes)&&t.visible&&!t.paused&&t.finished&&!strcmp(t.trace,"Dvp"));cases++;
    t=base;t.reverse=true;assert(run(&t,4,&yes)&&yes&&!strcmp(t.trace,"Er"));cases++;
    printf("PASS %u original shared Animator direction host cases\n",cases);
}
