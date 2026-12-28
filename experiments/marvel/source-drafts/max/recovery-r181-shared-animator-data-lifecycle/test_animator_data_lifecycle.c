#include "marvel_original_animator_data_lifecycle.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    char trace[200];unsigned n,fail;
    MarvelOriginalAnimatorRef data,event,sound;
    int32_t id,frame,count,frames;
    float time,delay,speed;
    bool enabled,finished,found;
} T;
#define SIG void*v,const MarvelOriginalAnimatorCall*c
static bool hit(T*t,const MarvelOriginalAnimatorCall*c,char ch)
{assert(c->animator==11&&c->source_visit==12);assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
static bool own(SIG,unsigned m)
{
    const unsigned ms[]={16901,16900,16903,16930,16854,16873,16855,16932};
    for(unsigned i=0;i<sizeof(ms)/sizeof(*ms);i++)if(m==ms[i])return hit(v,c,(char)('A'+i));
    assert(0);return false;
}
#define GET(name,type,ch,field) static bool name(SIG,type*out){T*t=v;*out=t->field;return hit(t,c,ch);}
#define SET(name,type,ch,field) static bool name(SIG,type x){T*t=v;if(!hit(t,c,ch))return false;t->field=x;return true;}
GET(data,MarvelOriginalAnimatorRef,'d',data) SET(storedata,MarvelOriginalAnimatorRef,'D',data)
GET(id,int32_t,'i',id) SET(setid,int32_t,'I',id)
GET(frame,int32_t,'f',frame) SET(setframe,int32_t,'F',frame)
SET(settime,float,'T',time) SET(delay,float,'a',delay) SET(speed,float,'S',speed)
GET(enabled,bool,'e',enabled) SET(setenabled,bool,'E',enabled)
SET(finished,bool,'j',finished) SET(sound,MarvelOriginalAnimatorRef,'s',sound)
GET(event,MarvelOriginalAnimatorRef,'h',event)
static bool event_invoke(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef sender,MarvelOriginalAnimatorRef args)
{T*t=v;assert(r==t->event&&sender==11&&!args);return hit(t,c,'H');}
static bool anims(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){T*t=v;assert(r==t->data&&r);*out=22;return hit(t,c,'l');}
static bool count(SIG,MarvelOriginalAnimatorRef r,int32_t*out){T*t=v;assert(r==22);*out=t->count;return hit(t,c,'n');}
static bool at(SIG,MarvelOriginalAnimatorRef r,int32_t i,MarvelOriginalAnimatorRef*out)
{T*t=v;assert(r==22);if(!hit(t,c,'g'))return false;if(i<0||i>=t->count)return false;*out=100+i;return true;}
static bool empty(SIG,MarvelOriginalAnimatorRef*out){*out=23;return hit(v,c,'Q');}
static bool frames(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){assert(r>=100);*out=r+100;return hit(v,c,'b');}
static bool fcount(SIG,MarvelOriginalAnimatorRef r,int32_t*out){T*t=v;assert(r>=200);*out=t->frames;return hit(t,c,'c');}
static bool fat(SIG,MarvelOriginalAnimatorRef r,int32_t i,MarvelOriginalAnimatorRef*out){assert(r>=200&&i==0);*out=300;return hit(v,c,'q');}
static bool duration(SIG,MarvelOriginalAnimatorRef r,float*out){assert(r==300);*out=.25f;return hit(v,c,'z');}
static bool cycle(SIG,MarvelOriginalAnimatorRef r,bool*out){assert(r>=100);*out=true;return hit(v,c,'y');}
static bool freeze(SIG,MarvelOriginalAnimatorRef r,bool*out){assert(r>=100);*out=true;return hit(v,c,'w');}
static bool loop(SIG,MarvelOriginalAnimatorRef r,int32_t*out){assert(r>=100);*out=1;return hit(v,c,'x');}
static bool debug(SIG,MarvelOriginalAnimatorRef*out){*out=31;return hit(v,c,'1');}
static bool logoutput(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){assert(r==31);*out=32;return hit(v,c,'2');}
static bool debugenabled(SIG,MarvelOriginalAnimatorRef r,bool*out){assert(r==32);*out=false;return hit(v,c,'4');}
#define CB(name,ch,val) static bool name(SIG,bool x){assert(x==val);return hit(v,c,ch);}
CB(paused,'p',false) CB(visible,'v',true) CB(reverse,'r',false) CB(looped,'o',false)
CB(cset,'Y',true) CB(fset,'Z',true) CB(changed,'K',true)
CB(hflip,'X',false) CB(vflip,'V',false)
static bool loopset(SIG,int32_t n){assert(n==1);return hit(v,c,'L');}
static bool texmin(SIG,int32_t*out){*out=4;return hit(v,c,'m');}
static bool texset(SIG,int32_t x){assert(x==4);return hit(v,c,'M');}
static bool palmin(SIG,int32_t*out){*out=5;return hit(v,c,'u');}
static bool palset(SIG,int32_t x){assert(x==5);return hit(v,c,'U');}
static bool white(SIG){return hit(v,c,'W');}
static bool blinkwhite(SIG){return hit(v,c,'k');}
static bool blinktype(SIG,int32_t x){assert(!x);return hit(v,c,'t');}
static bool blinktex(SIG,int32_t x){assert(!x);return hit(v,c,'P');}
static bool blinktime(SIG,float x){assert(x==.1f);return hit(v,c,'B');}
static bool scale(SIG,float x){assert(x==1.f);return hit(v,c,'C');}
static bool rotation(SIG,float x){assert(!x);return hit(v,c,'R');}
static bool clearstring(SIG,MarvelOriginalAnimatorRef r){assert(!r);return hit(v,c,'<');}
static bool clearcustom(SIG,MarvelOriginalAnimatorRef r){assert(!r);return hit(v,c,'>');}
static bool dict(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){T*t=v;assert(r==t->data);*out=40;return hit(t,c,'#');}
static bool lookup(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef name,int32_t*out,bool*yes)
{T*t=v;assert(r==40&&name==41);*out=2;*yes=t->found;return hit(t,c,'?');}
static bool run(T*t,int op,MarvelOriginalAnimatorRef new_data,bool reset,bool*out)
{
    const MarvelOriginalAnimatorCall c={11,12};
    MarvelOriginalAnimatorQueryOps q={.ctx=t,.owns_body=own,.animation_data=data,.animations=anims,.animation_count=count,
        .current_animation_id=id,.animation_at=at,.interned_empty_string=empty,.frames=frames,.frame_count=fcount,
        .frame_at=fat,.frame_duration=duration,.animation_indexes_by_name=dict,.try_get_index=lookup};
    MarvelOriginalAnimatorPlayOps p={.ctx=t,.query=&q,.current_frame_id=frame,.store_current_frame=setframe,.set_delay=delay,
        .set_time_to_current_frame=settime,.set_paused=paused,.set_visible=visible,.set_finished=finished,.store_play_reversed=reverse,
        .set_has_just_changed_frame=changed,.set_play_speed=speed};
    MarvelOriginalAnimatorSetterOps s={.ctx=t,.play=&p,.owns_body=own,.store_current_animation_id=setid,.store_looped_once=looped,
        .store_looping_sound=sound,.cycle_on_last_frame=cycle,.freeze_on_allowed_frames=freeze,.loop_frame=loop,
        .set_cycle_on_last_frame=cset,.set_freeze_on_allowed_frames=fset,.set_loop_frame=loopset,
        .debug_settings=debug,.log_output=logoutput,.debug_enabled=debugenabled};
    MarvelOriginalAnimatorDataLifecycleOps o={.ctx=t,.setter=&s,.owns_body=own,.store_animation_data=storedata,
        .animation_texture_id_min=texmin,.set_current_animation_texture_id=texset,.shader_palette_index_min=palmin,
        .set_current_shader_palette_index=palset,.animation_data_changed=event,.invoke_animation_data_changed=event_invoke,
        .enable_animation_messages=enabled,.set_enable_animation_messages=setenabled,.set_anim_color_white=white,
        .set_blink_color_white=blinkwhite,.set_blink_type=blinktype,.set_blink_texture=blinktex,.set_blink_time=blinktime,
        .set_scale=scale,.set_horizontal_flipped=hflip,.set_vertical_flipped=vflip,.set_rotation=rotation,
        .store_string_message_handler=clearstring,.store_custom_message_handler=clearcustom};
    switch(op){
      case 0:return marvel_original_animator_set_animation_data(&o,&c,new_data,reset);
      case 1:return marvel_original_animator_reset(&o,&c);
      case 2:return marvel_original_animator_clear_anim_message_handler(&o,&c);
      case 3:return marvel_original_animator_has_animation_by_name(&o,&c,41,out);
    }
    return false;
}
int main(void)
{
    unsigned cases=0;bool yes;
    const T base={.data=20,.event=50,.sound=60,.id=1,.frame=3,.count=3,.frames=4,.time=5.f,.delay=6.f,.speed=2.f,.enabled=true,.finished=true};
    T t=base;
    assert(run(&t,0,21,false,&yes));
    assert(!strcmp(t.trace,"ADFTddlnidlniajhH")&&t.data==21&&t.id==1&&t.frame==0&&!t.finished&&t.time==0&&t.delay==0);cases++;
    t=base;t.event=0;assert(run(&t,0,0,false,&yes));
    assert(!strcmp(t.trace,"ADFTdiIEdmMuUajh")&&t.id==-1&&!t.data);cases++;
    t=base;t.id=-1;assert(run(&t,0,21,false,&yes)&&t.id==-1&&!strcmp(t.trace,"ADFTddlnidlniajhH"));cases++;
    t=base;t.id=4;assert(run(&t,0,21,false,&yes)&&t.id==2&&t.delay==0.f&&t.time==0.f&&t.sound==0&&t.trace[t.n-1]=='H');cases++;
    t=base;assert(run(&t,0,21,true,&yes)&&t.id==1&&t.delay==0.f&&t.sound==0);
    const char *trace="ADFTddlnidlnIEdpv124QidlnIrFosTjdligyYdligwZdligxLF GddligffGddligbcGddligbfqzaK124mMuUajhH";
    char expected[200];unsigned j=0;for(unsigned i=0;i<strlen(trace);i++)if(trace[i]!=' ')expected[j++]=trace[i];expected[j]=0;
    if(strcmp(t.trace,expected)){fprintf(stderr,"actual %s\nexpect %s\n",t.trace,expected);return 1;}cases++;
    for(unsigned n=1;n<=strlen(expected);n++){
        t=base;t.fail=n;assert(!run(&t,0,21,true,&yes));
        assert(t.n==n&&!strncmp(t.trace,expected,n));cases++;
    }
    t=base;assert(run(&t,1,0,false,&yes));assert(t.id==1&&t.enabled&&t.frame==0&&t.speed==1.f&&!t.sound);
    assert(!strncmp(t.trace,"BeEiIE",6)&&strstr(t.trace,"EWmMuUtPkBCXVRSos"));cases++;
    t=base;t.data=0;t.id=-2;t.enabled=false;assert(run(&t,1,0,false,&yes));assert(t.id==-1&&!t.enabled&&!strcmp(t.trace,"BeEiIEdEWmMuUtPkBCXVRSos"));cases++;
    t=base;assert(run(&t,2,0,false,&yes)&&!strcmp(t.trace,"C<>"));cases++;
    t=base;t.found=true;assert(run(&t,3,0,false,&yes)&&yes&&!strcmp(t.trace,"DHdd#?"));cases++;
    t=base;assert(run(&t,3,0,false,&yes)&&!yes&&!strcmp(t.trace,"DHdd#?"));cases++;
    printf("PASS %u original shared Animator data lifecycle host cases\n",cases);
}
