#include "marvel_original_animation_metadata_registration.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    char trace[180];unsigned n,fail,expected_literal,box_type;
    MarvelOriginalAnimatorRef box_name,path,data,loaded;
    bool audio,empty,event;
    int32_t id,frame;
    float time,delay;
} T;
#define MSIG void*v,const MarvelOriginalAnimationMetadataCall*c
#define ASIG void*v,const MarvelOriginalAnimatorCall*c
static bool hit(T*t,char ch){assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
#define MH(ch) (assert(c->object==100&&c->source_visit==101),hit(v,ch))
#define AH(ch) (assert(c->animator==10&&c->source_visit==11),hit(v,ch))
static bool mown(MSIG,unsigned method){assert(method==17004);return MH('O');}
static bool boxname(MSIG,MarvelOriginalAnimatorRef*out){T*t=v;*out=t->box_name;return MH('N');}
static bool literal(MSIG,MarvelOriginalHitBoxNameLiteral l,MarvelOriginalAnimatorRef*out)
{T*t=v;assert(l==t->expected_literal++);*out=200+l;return MH('L');}
static bool equals(MSIG,MarvelOriginalAnimatorRef a,MarvelOriginalAnimatorRef b,bool*out)
{T*t=v;assert(a==t->box_name);*out=a==b;return MH('E');}
static bool type(MSIG,int32_t value){T*t=v;if(!MH('S'))return false;t->box_type=(unsigned)value;return true;}
static bool hitbox(T*t)
{
    const MarvelOriginalAnimationMetadataCall c={100,101};
    MarvelOriginalHitBoxSetupOps o={.ctx=t,.owns_body=mown,.name=boxname,.source_string_literal=literal,.string_equality=equals,.set_box_type=type};
    return marvel_original_hitbox_setup(&o,&c);
}
static bool own(ASIG,unsigned m)
{
    const unsigned ms[]={16842,16843,16901,16854,16873,16855};
    for(unsigned i=0;i<sizeof(ms)/sizeof(*ms);i++)if(ms[i]==m)return AH((char)('A'+i));
    assert(0);return false;
}
#define GET(name,type,ch,field) static bool name(ASIG,type*out){T*t=v;*out=t->field;return AH(ch);}
#define SET(name,type,ch,field) static bool name(ASIG,type x){T*t=v;if(!AH(ch))return false;t->field=x;return true;}
GET(audio,bool,'u',audio) SET(setaudio,bool,'U',audio) GET(path,MarvelOriginalAnimatorRef,'p',path)
SET(storepath,MarvelOriginalAnimatorRef,'P',path) GET(data,MarvelOriginalAnimatorRef,'d',data) SET(storedata,MarvelOriginalAnimatorRef,'D',data)
GET(id,int32_t,'i',id) SET(setid,int32_t,'I',id) GET(frame,int32_t,'f',frame)
SET(setframe,int32_t,'J',frame) SET(settime,float,'T',time) SET(setdelay,float,'a',delay)
static bool empty(ASIG,MarvelOriginalAnimatorRef r,bool*out){T*t=v;assert(r==t->path);*out=!r||t->empty;return AH('e');}
static bool loader(ASIG,MarvelOriginalAnimatorRef owner,MarvelOriginalAnimatorRef r,bool reload,MarvelOriginalAnimatorRef*out)
{T*t=v;assert(owner==10&&r==t->path);*out=t->loaded;return AH(reload?'R':'l');}
static bool anims(ASIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){T*t=v;assert(r==t->data&&r);*out=30;return AH('k');}
static bool count(ASIG,MarvelOriginalAnimatorRef r,int32_t*out){assert(r==30);*out=1;return AH('n');}
static bool at(ASIG,MarvelOriginalAnimatorRef r,int32_t i,MarvelOriginalAnimatorRef*out){assert(r==30&&!i);*out=31;return AH('g');}
static bool emptyname(ASIG,MarvelOriginalAnimatorRef*out){*out=32;return AH('Q');}
static bool frames(ASIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){assert(r==31);*out=33;return AH('b');}
static bool fcount(ASIG,MarvelOriginalAnimatorRef r,int32_t*out){assert(r==33);*out=1;return AH('c');}
static bool fat(ASIG,MarvelOriginalAnimatorRef r,int32_t i,MarvelOriginalAnimatorRef*out){assert(r==33&&!i);*out=34;return AH('q');}
static bool duration(ASIG,MarvelOriginalAnimatorRef r,float*out){assert(r==34);*out=.25f;return AH('z');}
#define CB(name,ch,val) static bool name(ASIG,bool x){assert(x==val);return AH(ch);}
CB(paused,'v',false) CB(visible,'V',true) CB(reverse,'r',false) CB(looped,'o',false)
CB(finished,'j',false) CB(changed,'h',true) CB(cset,'Y',true) CB(fset,'Z',true)
static bool sound(ASIG,MarvelOriginalAnimatorRef r){assert(!r);return AH('s');}
static bool debug(ASIG,MarvelOriginalAnimatorRef*out){*out=35;return AH('1');}
static bool logoutput(ASIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){assert(r==35);*out=36;return AH('2');}
static bool enabled(ASIG,MarvelOriginalAnimatorRef r,bool*out){assert(r==36);*out=false;return AH('4');}
static bool cycle(ASIG,MarvelOriginalAnimatorRef r,bool*out){assert(r==31);*out=true;return AH('y');}
static bool freeze(ASIG,MarvelOriginalAnimatorRef r,bool*out){assert(r==31);*out=true;return AH('w');}
static bool loop(ASIG,MarvelOriginalAnimatorRef r,int32_t*out){assert(r==31);*out=0;return AH('x');}
static bool loopset(ASIG,int32_t r){assert(!r);return AH('X');}
static bool texmin(ASIG,int32_t*out){*out=4;return AH('m');}
static bool texset(ASIG,int32_t r){assert(r==4);return AH('M');}
static bool palmin(ASIG,int32_t*out){*out=5;return AH('t');}
static bool palset(ASIG,int32_t r){assert(r==5);return AH('T');}
static bool event(ASIG,MarvelOriginalAnimatorRef*out){T*t=v;*out=t->event?37:0;return AH('h');}
static bool invoke(ASIG,MarvelOriginalAnimatorRef e,MarvelOriginalAnimatorRef sender,MarvelOriginalAnimatorRef args)
{assert(e==37&&sender==10&&!args);return AH('H');}
static bool run(T*t,int op,MarvelOriginalAnimatorRef value,MarvelOriginalAnimatorRef*out)
{
    const MarvelOriginalAnimatorCall c={10,11};
    MarvelOriginalAnimatorQueryOps q={.ctx=t,.owns_body=own,.animation_data=data,.animations=anims,.animation_count=count,
        .current_animation_id=id,.animation_at=at,.interned_empty_string=emptyname,.frames=frames,.frame_count=fcount,.frame_at=fat,.frame_duration=duration};
    MarvelOriginalAnimatorPlayOps p={.ctx=t,.query=&q,.current_frame_id=frame,.store_current_frame=setframe,.set_time_to_current_frame=settime,
        .set_delay=setdelay,.set_paused=paused,.set_visible=visible,.set_finished=finished,.store_play_reversed=reverse,.set_has_just_changed_frame=changed};
    MarvelOriginalAnimatorSetterOps s={.ctx=t,.play=&p,.owns_body=own,.store_current_animation_id=setid,.store_looped_once=looped,
        .store_looping_sound=sound,.cycle_on_last_frame=cycle,.freeze_on_allowed_frames=freeze,.loop_frame=loop,.set_cycle_on_last_frame=cset,
        .set_freeze_on_allowed_frames=fset,.set_loop_frame=loopset,.debug_settings=debug,.log_output=logoutput,.debug_enabled=enabled};
    MarvelOriginalAnimatorDataLifecycleOps l={.ctx=t,.setter=&s,.owns_body=own,.store_animation_data=storedata,.animation_texture_id_min=texmin,
        .set_current_animation_texture_id=texset,.shader_palette_index_min=palmin,.set_current_shader_palette_index=palset,
        .animation_data_changed=event,.invoke_animation_data_changed=invoke};
    MarvelOriginalAnimatorPathOps o={.ctx=t,.lifecycle=&l,.owns_body=own,.audio_message_enabled=audio,.set_audio_message_enabled=setaudio,
        .store_animation_set_path=storepath,.animation_set_path=path,.string_is_null_or_empty=empty,.load_typed_animation_data=loader};
    return op==0?marvel_original_animator_set_animation_set_path(&o,&c,value):marvel_original_animator_load_animation_data(&o,&c,true,out);
}
int main(void)
{
    unsigned cases=0;T t;
    const unsigned types[]={2,4,32,64,8,16};
    for(unsigned i=0;i<6;i++){t=(T){.box_name=200+i,.box_type=9};assert(hitbox(&t)&&t.box_type==types[i]&&t.expected_literal==i+1);cases++;}
    t=(T){.box_name=0,.box_type=9};assert(hitbox(&t)&&t.box_type==9&&t.expected_literal==6);cases++;
    const char *box_trace="ONLELELELELELES";
    t=(T){.box_name=205};assert(hitbox(&t)&&!strcmp(t.trace,box_trace));cases++;
    for(unsigned n=1;n<=strlen(box_trace);n++){t=(T){.box_name=205,.fail=n,.box_type=9};assert(!hitbox(&t)&&t.box_type==9&&t.n==n);cases++;}
    const T base={.path=23,.data=24,.loaded=25,.id=0,.frame=2,.time=8.f,.delay=9.f,.audio=true,.event=true};
    MarvelOriginalAnimatorRef out;
    t=base;assert(run(&t,0,0,&out)&&!strcmp(t.trace,"AuUPeU")&&t.audio&&!t.path&&t.data==24);cases++;
    t=base;t.audio=false;t.empty=true;assert(run(&t,0,26,&out)&&!strcmp(t.trace,"AuUPeU")&&!t.audio&&t.path==26);cases++;
    t=base;assert(run(&t,1,0,&out)&&out==25&&!strcmp(t.trace,"BpR"));cases++;
    t=base;t.loaded=0;assert(run(&t,0,26,&out)&&t.audio&&!t.data&&t.id==-1&&t.delay==0.f&&!strcmp(t.trace,"AuUPeBplCDJTdIDdmMtTajhHU"));cases++;
    t=base;assert(run(&t,0,26,&out)&&t.path==26&&t.data==25&&t.id==0&&t.frame==0&&t.delay==0.f&&t.audio);
    const char*trace="AuUPeBplCDJTddknidknIDdvV124QidknIrJosTjdkigyYdkigwZdkigxXE FddkigffFddkigbcFddkigbfqzah124mMtTajhHU";
    char expected[180];unsigned j=0;for(unsigned i=0;i<strlen(trace);i++)if(trace[i]!=' ')expected[j++]=trace[i];expected[j]=0;
    if(strcmp(t.trace,expected)){fprintf(stderr,"actual %s\nexpect %s\n",t.trace,expected);return 1;}cases++;
    for(unsigned n=1;n<=strlen(expected);n++){t=base;t.fail=n;assert(!run(&t,0,26,&out));assert(t.n==n&&!strncmp(t.trace,expected,n));cases++;}
    printf("PASS %u original shared animation registration host cases\n",cases);
}
