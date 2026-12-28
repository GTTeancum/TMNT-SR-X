#include "marvel_original_animator_play_request.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    char trace[180];unsigned n,fail;
    int32_t frame,id,lookup,frames;
    float delay,speed;
    bool found,reverse,no_frame,reenable,enabled,bad_visit;
} T;
static bool hit(T*t,char ch){assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
#define SIG void*v,const MarvelOriginalAnimatorCall*c
#define H(ch) (assert(c->animator==10&&c->source_visit==11),hit(v,ch))
static bool own(SIG,unsigned m)
{switch(m){case 16910:return H('P');case 16911:return H('R');case 16931:return H('G');case 16932:return H('T');default:assert(0);return false;}}
static bool data(SIG,MarvelOriginalAnimatorRef*out){*out=20;return H('d');}
static bool dict(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){assert(r==20);*out=21;return H('k');}
static bool lookup(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef key,int32_t*out,bool*yes)
{T*t=v;assert(r==21&&key==22);*out=t->lookup;*yes=t->found;return H('l');}
static bool format(SIG,MarvelOriginalAnimatorRef name,MarvelOriginalAnimatorRef hint,MarvelOriginalAnimatorRef*out)
{assert(name==22&&(hint==23||hint==24));*out=25;return H('m');}
static bool manager(SIG,MarvelOriginalAnimatorRef*out){*out=26;return H('c');}
static bool editor(SIG,MarvelOriginalAnimatorRef r,bool*out){assert(r==26);*out=true;return H('e');}
static bool warn(SIG,MarvelOriginalAnimatorRef r){assert(r==25);return H('w');}
#define GET(name,type,ch,field) static bool name(SIG,type*out){T*t=v;*out=t->field;return H(ch);}
#define SET(name,type,ch,field) static bool name(SIG,type x){T*t=v;if(!H(ch))return false;t->field=x;return true;}
GET(frame_id,int32_t,'f',frame) GET(current_id,int32_t,'i',id) GET(delay,float,'a',delay)
SET(set_id,int32_t,'I',id) SET(set_frame,int32_t,'F',frame) SET(set_delay,float,'A',delay) SET(speed,float,'S',speed)
static bool frame(SIG,MarvelOriginalAnimatorRef*out){T*t=v;*out=t->no_frame?0:27;return H('b');}
SET(store_rev,bool,'V',reverse) GET(rev,bool,'v',reverse) GET(count,int32_t,'n',frames) SET(store_frame,int32_t,'x',frame)
static bool changed(SIG,bool x){assert(x);return H('h');}
static bool time(SIG,float x){assert(x==0.f);return H('t');}
static bool visible(SIG,bool x){assert(x);return H('u');}
static bool paused(SIG,bool x){assert(!x);return H('p');}
static bool finished(SIG,bool x){assert(!x);return H('j');}
static bool duration(SIG,MarvelOriginalAnimatorRef r,float*out){assert(r==27);*out=.25f;return H('z');}
static MarvelOriginalAnimatorQueryOps query(T*t){return (MarvelOriginalAnimatorQueryOps){.ctx=t,.owns_body=own,.animation_data=data,
    .animation_indexes_by_name=dict,.try_get_index=lookup,.current_animation_id=current_id,.frame_duration=duration};}
static MarvelOriginalAnimatorPlayOps play(T*t,const MarvelOriginalAnimatorQueryOps*q)
{return (MarvelOriginalAnimatorPlayOps){.ctx=t,.query=q,.owns_body=own,.format_missing_animation=format,.context_manager=manager,
    .editor_mode=editor,.warn_missing_animation=warn,.current_frame_id=frame_id,.delay=delay,.set_current_animation_id=set_id,
    .set_current_frame_id=set_frame,.set_delay=set_delay,.set_play_speed=speed,.current_frame=frame,.store_play_reversed=store_rev,
    .play_reversed=rev,.current_animation_frame_count=count,.store_current_frame=store_frame,.set_has_just_changed_frame=changed,
    .set_time_to_current_frame=time,.set_visible=visible,.set_paused=paused,.set_finished=finished};}
#define OSIG void*v,const MarvelOriginalAnimatedObjectCall*c
#define OH(ch) (assert(c->object==99&&c->source_visit==98),hit(v,ch))
static bool objectown(OSIG,unsigned m){assert(m==17793||m==17872);return OH(m==17793?'O':'B');}
static bool animator(OSIG,MarvelOriginalAnimatorRef*out){*out=10;return OH('o');}
static bool reenable(OSIG,bool*out){T*t=v;*out=t->reenable;return OH('r');}
static bool enabled(OSIG,MarvelOriginalAnimatorRef a,bool*out){T*t=v;assert(a==10);*out=t->enabled;return OH('g');}
static bool set_enabled(OSIG,MarvelOriginalAnimatorRef a,bool x){T*t=v;assert(a==10&&x);t->enabled=x;return OH('E');}
static bool name(OSIG,MarvelOriginalAnimatorRef*out){*out=23;return OH('N');}
static bool empty(OSIG,MarvelOriginalAnimatorRef*out){*out=24;return OH('Q');}
static bool visit(OSIG,MarvelOriginalAnimatorRef a,MarvelOriginalAnimatorCall*out){T*t=v;assert(a==10);*out=(MarvelOriginalAnimatorCall){t->bad_visit?12:10,11};return OH('W');}
static bool run(T*t,bool preserve,int object_type)
{
    MarvelOriginalAnimatorQueryOps q=query(t);MarvelOriginalAnimatorPlayOps p=play(t,&q);
    const MarvelOriginalAnimatorCall c={10,11};
    if (!object_type)return marvel_original_animator_play_request(&p,&c,22,preserve,1.5f,23);
    const MarvelOriginalAnimatedObjectCall b={99,98};
    MarvelOriginalAnimatedObjectPlayOps o={.ctx=t,.play=&p,.owns_body=objectown,.animator=animator,.reenable_animation_messages=reenable,
        .enable_animation_messages=enabled,.set_enable_animation_messages=set_enabled,.name=name,.interned_empty_string=empty,.animator_play_visit=visit};
    return object_type==1?marvel_original_animated_object_play_request(&o,&b,22,preserve,1.5f):
        marvel_original_basic_animated_object_play_request(&o,&b,22,preserve,1.5f);
}
int main(void)
{
    unsigned cases=0;
    const T base={.id=2,.frame=3,.delay=.1f,.found=true,.lookup=4,.frames=6};
    T t=base;assert(run(&t,false,0));assert(!strcmp(t.trace,"PfaiGTddklIiS")&&t.id==4&&t.speed==1.5f);cases++;
    t=base;assert(run(&t,true,0));assert(!strcmp(t.trace,"PfaiGTddklIiFAS")&&t.frame==3&&t.delay==.1f);cases++;
    t=base;t.lookup=2;assert(run(&t,false,0));
    assert(!strcmp(t.trace,"PfaiGTddklIiRbvxhtupjbzAS")&&t.frame==0&&t.delay==.25f);cases++;
    const T same={.id=2,.frame=3,.delay=.1f,.found=true,.lookup=2,.frames=6,.reverse=true};
    const char*trace="PfaiGTddklIiRbvnxhtupjbzAS";
    t=same;assert(run(&t,false,0));assert(!strcmp(t.trace,trace)&&t.frame==5);cases++;
    for(unsigned n=1;n<=strlen(trace);n++){t=same;t.fail=n;assert(!run(&t,false,0));assert(t.n==n&&!strncmp(t.trace,trace,n));cases++;}
    t=base;t.found=false;t.no_frame=true;assert(run(&t,false,0));assert(!strcmp(t.trace,"PfaiGTddklmcewiRbS")&&t.id==2);cases++;
    t=base;t.found=false;assert(run(&t,true,0));assert(!strcmp(t.trace,"PfaiGTddklmcewiFAS"));cases++;
    t=base;t.reenable=true;assert(run(&t,false,1));
    assert(!strcmp(t.trace,"OrogoEoNWPfaiGTddklIiS")&&t.enabled);cases++;
    t=base;t.reenable=true;t.enabled=true;assert(run(&t,false,1));assert(!strcmp(t.trace,"OrogoNWPfaiGTddklIiS"));cases++;
    t=base;assert(run(&t,false,1));assert(!strcmp(t.trace,"OroNWPfaiGTddklIiS"));cases++;
    t=base;assert(run(&t,false,2));assert(!strcmp(t.trace,"BoQWPfaiGTddklIiS"));cases++;
    t=base;t.bad_visit=true;assert(!run(&t,false,2));assert(!strcmp(t.trace,"BoQW"));cases++;
    t=same;MarvelOriginalAnimatorQueryOps q=query(&t);MarvelOriginalAnimatorPlayOps p=play(&t,&q);
    const MarvelOriginalAnimatorCall c={10,11};
    assert(marvel_original_animator_replay_request(&p,&c,true));assert(!strcmp(t.trace,"RbVvxhtupjbzA")&&!t.reverse&&t.frame==0);cases++;
    printf("PASS %u original shared Animator play request host cases\n",cases);
}
