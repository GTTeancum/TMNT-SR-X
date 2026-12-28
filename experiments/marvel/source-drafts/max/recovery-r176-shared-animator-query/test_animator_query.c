#include "marvel_original_animator_query.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    char trace[128];unsigned n,fail,frame_count_reads;
    bool null_data,empty_name,finished,found,dynamic_count;
    int32_t anim_count,current,index,frames_count;
    float durations[4];
} T;
#define SIG void*v,const MarvelOriginalAnimatorCall*c
static bool hit(T*t,const MarvelOriginalAnimatorCall*c,char ch)
{assert(c->animator==20&&c->source_visit==21);assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
static bool own(SIG,unsigned m)
{
    const unsigned ms[]={16846,16855,16856,16858,16932,16958,16959};
    for(unsigned i=0;i<sizeof(ms)/sizeof(*ms);i++)if(m==ms[i])return hit(v,c,(char)('A'+i));
    assert(0);return false;
}
static bool data(SIG,MarvelOriginalAnimatorRef*out){T*t=v;*out=t->null_data?0:30;return hit(t,c,'d');}
static bool anims(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){assert(r==30);*out=31;return hit(v,c,'l');}
static bool count(SIG,MarvelOriginalAnimatorRef r,int32_t*out){T*t=v;assert(r==31);*out=t->anim_count;return hit(t,c,'n');}
static bool current(SIG,int32_t*out){T*t=v;*out=t->current;return hit(t,c,'i');}
static bool at(SIG,MarvelOriginalAnimatorRef r,int32_t i,MarvelOriginalAnimatorRef*out)
{T*t=v;assert(r==31&&i>=0&&i<t->anim_count);*out=100+(unsigned)i;return hit(t,c,'a');}
static bool name(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out)
{T*t=v;assert(r==100+(unsigned)t->current);*out=t->empty_name?0:32;return hit(t,c,'s');}
static bool empty(SIG,MarvelOriginalAnimatorRef*out){*out=33;return hit(v,c,'e');}
static bool finished(SIG,bool*out){T*t=v;*out=t->finished;return hit(t,c,'f');}
static bool dict(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){assert(r==30);*out=34;return hit(v,c,'k');}
static bool lookup(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef key,int32_t*out,bool*yes)
{T*t=v;assert(r==34&&key==35);*out=t->index;*yes=t->found;return hit(t,c,'t');}
static bool frames(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){assert(r>=100&&r<110);*out=r+100;return hit(v,c,'b');}
static bool framecount(SIG,MarvelOriginalAnimatorRef r,int32_t*out){
    T*t=v;assert(r>=200&&r<210);t->frame_count_reads++;
    *out=t->dynamic_count&&t->frame_count_reads>1?1:t->frames_count;
    return hit(t,c,'c');
}
static bool frameat(SIG,MarvelOriginalAnimatorRef r,int32_t i,MarvelOriginalAnimatorRef*out)
{T*t=v;assert(r>=200&&r<210&&i>=0&&i<t->frames_count);*out=300+i;return hit(t,c,'q');}
static bool duration(SIG,MarvelOriginalAnimatorRef r,float*out){T*t=v;assert(r>=300&&r<304);*out=t->durations[r-300];return hit(t,c,'z');}
static MarvelOriginalAnimatorQueryOps ops(T*t)
{
    return (MarvelOriginalAnimatorQueryOps){.ctx=t,.owns_body=own,.animation_data=data,.animations=anims,
        .animation_count=count,.current_animation_id=current,.animation_at=at,.animation_name=name,
        .interned_empty_string=empty,.finished_field=finished,.animation_indexes_by_name=dict,
        .try_get_index=lookup,.frames=frames,.frame_count=framecount,.frame_at=frameat,.frame_duration=duration};
}
int main(void)
{
    unsigned cases=0; const MarvelOriginalAnimatorCall c={20,21};
    const T base={.anim_count=3,.current=1,.frames_count=2,.durations={.25f,.5f,1.f},.finished=true};
    T t=base;MarvelOriginalAnimatorQueryOps o=ops(&t);MarvelOriginalAnimatorRef ref;float out;bool yes;int32_t i;
    assert(marvel_original_animator_get_animation_count(&o,&c,&i)&&i==3&&!strcmp(t.trace,"Dddln"));cases++;
    t=base;t.null_data=true;o=ops(&t);assert(marvel_original_animator_get_animation_count(&o,&c,&i)&&i==0&&!strcmp(t.trace,"Dd"));cases++;
    t=base;o=ops(&t);assert(marvel_original_animator_get_current_animation_name(&o,&c,&ref)&&ref==32&&!strcmp(t.trace,"CdBddlias"));cases++;
    t=base;t.empty_name=true;o=ops(&t);assert(marvel_original_animator_get_current_animation_name(&o,&c,&ref)&&!ref&&!strcmp(t.trace,"CdBddlias"));cases++;
    t=base;t.null_data=true;o=ops(&t);assert(marvel_original_animator_get_current_animation_name(&o,&c,&ref)&&ref==33&&!strcmp(t.trace,"Cde"));cases++;
    t=base;t.null_data=true;o=ops(&t);assert(marvel_original_animator_get_current_animation(&o,&c,&ref)&&!ref&&!strcmp(t.trace,"Bd"));cases++;
    t=base;o=ops(&t);assert(marvel_original_animator_get_finished(&o,&c,&yes)&&yes&&!strcmp(t.trace,"Af"));cases++;
    t=base;t.found=true;t.index=2;o=ops(&t);assert(marvel_original_animator_try_get_animation_by_name(&o,&c,35,&i,&yes)&&yes&&i==2&&!strcmp(t.trace,"Eddkt"));cases++;
    t=base;t.index=0;o=ops(&t);assert(marvel_original_animator_try_get_animation_by_name(&o,&c,35,&i,&yes)&&!yes&&i==-1&&!strcmp(t.trace,"Eddkt"));cases++;
    t=base;t.null_data=true;o=ops(&t);assert(marvel_original_animator_try_get_animation_by_name(&o,&c,35,&i,&yes)&&!yes&&i==-1&&!strcmp(t.trace,"Ed"));cases++;
    t=base;o=ops(&t);assert(marvel_original_animator_get_animation_duration(&o,&c,-1,&out)&&out==0.f&&!strcmp(t.trace,"Fd"));cases++;
    t=base;o=ops(&t);assert(marvel_original_animator_get_animation_duration(&o,&c,3,&out)&&out==0.f&&!strcmp(t.trace,"FdDddln"));cases++;
    t=base;t.null_data=true;o=ops(&t);assert(marvel_original_animator_get_animation_duration_prefix(&o,&c,1,2,&out)&&out==0.f&&!strcmp(t.trace,"Gd"));cases++;
    const char*all="FdDddlndlabcdlabqzdlabcdlabqzdlabc";
    t=base;o=ops(&t);assert(marvel_original_animator_get_animation_duration(&o,&c,1,&out)&&out==.75f&&!strcmp(t.trace,all));cases++;
    for(unsigned n=1;n<=strlen(all);n++){t=base;t.fail=n;o=ops(&t);assert(!marvel_original_animator_get_animation_duration(&o,&c,1,&out));assert(t.n==n&&!strncmp(t.trace,all,n));cases++;}
    t=base;t.dynamic_count=true;o=ops(&t);assert(marvel_original_animator_get_animation_duration(&o,&c,1,&out)&&out==.25f&&!strcmp(t.trace,"FdDddlndlabcdlabqzdlabc"));cases++;
    t=base;t.frames_count=0;o=ops(&t);assert(marvel_original_animator_get_animation_duration(&o,&c,1,&out)&&out==0.f&&!strcmp(t.trace,"FdDddlndlabc"));cases++;
    t=base;t.durations[0]=NAN;o=ops(&t);assert(marvel_original_animator_get_animation_duration(&o,&c,1,&out)&&isnan(out));cases++;
    t=base;o=ops(&t);assert(marvel_original_animator_get_animation_duration_prefix(&o,&c,1,-1,&out)&&out==0.f&&!strcmp(t.trace,"GdDddlndlabc"));cases++;
    t=base;o=ops(&t);assert(marvel_original_animator_get_animation_duration_prefix(&o,&c,1,1,&out)&&out==.25f&&!strcmp(t.trace,"GdDddlndlabcdlabqz"));cases++;
    t=base;o=ops(&t);assert(marvel_original_animator_get_animation_duration_prefix(&o,&c,1,2,&out)&&out==.75f&&!strcmp(t.trace,"GdDddlndlabcdlabcdlabqzdlabqz"));cases++;
    t=base;t.dynamic_count=true;o=ops(&t);assert(marvel_original_animator_get_animation_duration_prefix(&o,&c,1,3,&out)&&out==.25f&&!strcmp(t.trace,"GdDddlndlabcdlabcdlabqz"));cases++;
    printf("PASS %u original shared Animator query host cases\n",cases);
}
