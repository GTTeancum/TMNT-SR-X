#include "marvel_original_animator_setters.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    char trace[220];unsigned n,fail;
    int32_t id,frame,count,frames,loop;
    float time,delay;
    bool null_data,editor,debug,cycle,freeze,reverse,looped,finished,paused,visible,changed;
    MarvelOriginalAnimatorRef sound;
} T;
#define SIG void*v,const MarvelOriginalAnimatorCall*c
static bool hit(T*t,const MarvelOriginalAnimatorCall*c,char ch)
{assert(c->animator==11&&c->source_visit==12);assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
static bool own(SIG,unsigned m)
{switch(m){case 16854:return hit(v,c,'A');case 16871:return hit(v,c,'B');case 16872:return hit(v,c,'C');case 16873:return hit(v,c,'D');case 16855:return hit(v,c,'E');case 16856:return hit(v,c,'F');default:assert(0);return false;}}
static bool data(SIG,MarvelOriginalAnimatorRef*out){T*t=v;*out=t->null_data?0:21;return hit(t,c,'d');}
static bool anims(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){assert(r==21);*out=22;return hit(v,c,'l');}
#define GET(name,type,ch,field) static bool name(SIG,type*out){T*t=v;*out=t->field;return hit(t,c,ch);}
#define SET(name,type,ch,field) static bool name(SIG,type x){T*t=v;if(!hit(t,c,ch))return false;t->field=x;return true;}
GET(id,int32_t,'i',id) GET(frame,int32_t,'f',frame) GET(time,float,'t',time)
SET(setid,int32_t,'I',id) SET(setframe,int32_t,'J',frame) SET(settime,float,'T',time)
SET(delay,float,'a',delay) SET(paused,bool,'p',paused) SET(visible,bool,'v',visible) SET(finished,bool,'j',finished)
SET(reverse,bool,'r',reverse) SET(looped,bool,'o',looped) SET(sound,MarvelOriginalAnimatorRef,'s',sound)
SET(cycle_set,bool,'Y',cycle) SET(freeze_set,bool,'Z',freeze) SET(loop_set,int32_t,'L',loop)
SET(changed,bool,'h',changed)
static bool count(SIG,MarvelOriginalAnimatorRef r,int32_t*out){T*t=v;assert(r==22);*out=t->count;return hit(t,c,'n');}
static bool at(SIG,MarvelOriginalAnimatorRef r,int32_t i,MarvelOriginalAnimatorRef*out){T*t=v;assert(r==22);if(!hit(t,c,'g'))return false;if(i<0||i>=t->count)return false;*out=100+i;return true;}
static bool name(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){assert(r>=100);*out=200+r;return hit(v,c,'N');}
static bool empty(SIG,MarvelOriginalAnimatorRef*out){*out=23;return hit(v,c,'e');}
static bool frames(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){assert(r>=100);*out=r+100;return hit(v,c,'b');}
static bool fcount(SIG,MarvelOriginalAnimatorRef r,int32_t*out){T*t=v;assert(r>=200);*out=t->frames;return hit(t,c,'c');}
static bool fat(SIG,MarvelOriginalAnimatorRef r,int32_t i,MarvelOriginalAnimatorRef*out){T*t=v;assert(r>=200);if(!hit(t,c,'q'))return false;if(i<0||i>=t->frames)return false;*out=400+i;return true;}
static bool duration(SIG,MarvelOriginalAnimatorRef r,float*out){assert(r>=400);*out=.25f*(float)(r-399);return hit(v,c,'z');}
static bool cycle(SIG,MarvelOriginalAnimatorRef r,bool*out){assert(r>=100);*out=true;return hit(v,c,'y');}
static bool freeze(SIG,MarvelOriginalAnimatorRef r,bool*out){assert(r>=100);*out=true;return hit(v,c,'w');}
static bool loop(SIG,MarvelOriginalAnimatorRef r,int32_t*out){assert(r>=100);*out=1;return hit(v,c,'x');}
static bool manager(SIG,MarvelOriginalAnimatorRef*out){*out=24;return hit(v,c,'m');}
static bool editor(SIG,MarvelOriginalAnimatorRef r,bool*out){T*t=v;assert(r==24);*out=t->editor;return hit(t,c,'k');}
static bool path(SIG,MarvelOriginalAnimatorRef*out){*out=25;return hit(v,c,'u');}
static bool folder(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){assert(r==25);*out=26;return hit(v,c,'U');}
static bool warnneg(SIG,int32_t i,MarvelOriginalAnimatorRef r){assert(i<0&&r==26);return hit(v,c,'-');}
static bool warnupper(SIG,int32_t i,MarvelOriginalAnimatorRef r,int32_t n){T*t=v;assert(i>=t->count&&r==26&&n==t->count);return hit(t,c,'+');}
static bool debug(SIG,MarvelOriginalAnimatorRef*out){*out=27;return hit(v,c,'1');}
static bool logoutput(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){assert(r==27);*out=28;return hit(v,c,'2');}
static bool gamelog(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){assert(r==28);*out=29;return hit(v,c,'3');}
static bool enabled(SIG,MarvelOriginalAnimatorRef r,bool*out){T*t=v;assert(r==28||r==29);*out=t->debug;return hit(t,c,'4');}
static bool animdebug(SIG,MarvelOriginalAnimatorRef r,bool*out){T*t=v;assert(r==29);*out=t->debug;return hit(t,c,'5');}
static bool logchange(SIG,MarvelOriginalAnimatorRef old,MarvelOriginalAnimatorRef req,int32_t i,MarvelOriginalAnimatorRef now)
{assert(old>=300&&req==300+(unsigned)i&&req==now);return hit(v,c,'!');}
static bool run(T*t,int op,int32_t value,MarvelOriginalAnimatorRef*out)
{
    const MarvelOriginalAnimatorCall c={11,12};
    MarvelOriginalAnimatorQueryOps q={.ctx=t,.owns_body=own,.animation_data=data,.animations=anims,.animation_count=count,
        .current_animation_id=id,.animation_at=at,.animation_name=name,.interned_empty_string=empty,.frames=frames,
        .frame_count=fcount,.frame_at=fat,.frame_duration=duration};
    MarvelOriginalAnimatorPlayOps p={.ctx=t,.query=&q,.current_frame_id=frame,.store_current_frame=setframe,.set_delay=delay,
        .set_time_to_current_frame=settime,.set_paused=paused,.set_visible=visible,.set_finished=finished,.store_play_reversed=reverse,
        .set_has_just_changed_frame=changed,.context_manager=manager,.editor_mode=editor};
    MarvelOriginalAnimatorSetterOps o={.ctx=t,.play=&p,.owns_body=own,.store_current_animation_id=setid,.store_looped_once=looped,
        .store_looping_sound=sound,.time_to_current_frame=time,.cycle_on_last_frame=cycle,.freeze_on_allowed_frames=freeze,.loop_frame=loop,
        .set_cycle_on_last_frame=cycle_set,.set_freeze_on_allowed_frames=freeze_set,.set_loop_frame=loop_set,
        .animation_set_path=path,.folder_safe=folder,.log_invalid_negative_id=warnneg,.log_invalid_upper_id=warnupper,
        .debug_settings=debug,.log_output=logoutput,.game_object_log=gamelog,.debug_enabled=enabled,.animation_debug_enabled=animdebug,
        .log_animation_change=logchange};
    if(op==0)return marvel_original_animator_set_current_animation_id(&o,&c,value);
    if(op==1)return marvel_original_animator_set_current_frame_id(&o,&c,value);
    return marvel_original_animator_get_current_frame(&o,&c,out);
}
int main(void)
{
    unsigned cases=0;const T base={.id=1,.frame=2,.count=3,.frames=4,.time=9.f,.delay=8.f,.reverse=true,.looped=true,.sound=99,.finished=true,.paused=true};
    T t=base;MarvelOriginalAnimatorRef out;
    assert(run(&t,0,-1,&out));assert(!strcmp(t.trace,"AImkuU-")&&t.id==0&&t.frame==2&&t.paused);cases++;
    t=base;t.editor=true;assert(run(&t,0,-2,&out));assert(!strcmp(t.trace,"AImk"));cases++;
    t=base;t.null_data=true;assert(run(&t,0,2,&out));assert(!strcmp(t.trace,"Ad")&&t.id==1);cases++;
    t=base;assert(run(&t,0,1,&out));assert(!strcmp(t.trace,"Adpv124ei")&&!t.paused&&t.visible&&t.frame==2&&t.reverse);cases++;
    const char*trace="Adpv124eidl nI rJosTj dligyY dligwZ dligxL DEddligffEddligbcEddligbfqzah124";
    char expected[180];unsigned j=0;for(unsigned i=0;i<strlen(trace);i++)if(trace[i]!=' ')expected[j++]=trace[i];expected[j]=0;
    t=base;assert(run(&t,0,2,&out));
    if(strcmp(t.trace,expected)){fprintf(stderr,"actual %s\nexpect %s\n",t.trace,expected);return 1;}
    assert(t.id==2&&t.frame==0&&!t.reverse&&!t.looped&&!t.sound&&t.time==0&&!t.finished&&t.cycle&&t.freeze&&t.loop==1&&t.delay==.25f&&t.changed);cases++;
    for(unsigned n=1;n<=strlen(expected);n++){t=base;t.fail=n;assert(!run(&t,0,2,&out));assert(t.n==n&&!strncmp(t.trace,expected,n));cases++;}
    t=base;assert(run(&t,0,3,&out));assert(t.id==0&&strstr(t.trace,"nImkuUdln+"));cases++;
    t=base;t.debug=true;assert(run(&t,0,2,&out));assert(strstr(t.trace,"12412341235iF")&&t.trace[t.n-1]=='!');cases++;
    t=base;t.debug=true;assert(!run(&t,0,3,&out));assert(t.id==0&&t.trace[t.n-1]=='g');cases++;
    t=base;assert(run(&t,1,2,&out));assert(t.frame==2&&t.time==.75f&&t.delay==8.f&&!strcmp(t.trace,"BCdEddligbcJTftdligbqzTftdligbqzTf"));cases++;
    t=base;assert(run(&t,1,99,&out));assert(t.frame==3&&t.time==1.5f);cases++;
    t=base;t.frames=0;assert(run(&t,1,99,&out));assert(t.frame==0&&t.time==0.f);cases++;
    t=base;t.null_data=true;assert(run(&t,1,99,&out));assert(t.frame==0&&t.time==0.f&&!strcmp(t.trace,"BCdJTf"));cases++;
    t=base;t.frame=-1;assert(run(&t,2,0,&out)&&!out&&!strcmp(t.trace,"DEddligf"));cases++;
    t=base;t.frame=4;assert(run(&t,2,0,&out)&&!out&&!strcmp(t.trace,"DEddligffEddligbc"));cases++;
    printf("PASS %u original shared Animator setter host cases\n",cases);
}
