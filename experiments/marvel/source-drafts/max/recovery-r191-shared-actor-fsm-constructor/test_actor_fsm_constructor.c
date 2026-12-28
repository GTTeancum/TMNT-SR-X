#include "marvel_original_actor_fsm_constructor.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    char trace[100];unsigned n,fail,box_reads,body_reads;
    bool empty,alias,has_changed;
    MarvelOriginalAnimatorRef body,fsm,animator,states;
    uint8_t current,next,previous;
} T;
static bool hit(T*t,char ch){assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
#define FSIG void*v,const MarvelOriginalFSMCall*c
#define FH(ch) (assert(c->fsm==50&&c->source_visit==51),hit(v,ch))
static bool fown(FSIG,unsigned m){assert(m==9747||m==9748||m==9755);return FH(m==9747?'D':m==9748?'E':'F');}
#define FS(name,ch,f) static bool name(FSIG,uint8_t x){T*t=v;assert(x==255);if(!FH(ch))return false;t->f=x;return true;}
FS(current,'c',current) FS(next,'n',next) FS(previous,'p',previous)
static bool changed(FSIG,bool x){T*t=v;assert(!x);if(!FH('h'))return false;t->has_changed=x;return true;}
static bool newstates(FSIG,MarvelOriginalAnimatorRef*out){*out=60;return FH('s');}
static bool storestates(FSIG,MarvelOriginalAnimatorRef x){T*t=v;assert(x==60);if(!FH('S'))return false;t->states=x;return true;}
static bool states(FSIG,MarvelOriginalAnimatorRef*out){T*t=v;*out=t->states;return FH('l');}
static bool clear(FSIG,MarvelOriginalAnimatorRef x){assert(x==60);return FH('L');}
static bool fbase(FSIG){return FH('O');}
#define OSIG void*v,const MarvelOriginalGameObjectCall*c
#define OH(ch) (assert(c->object==90&&c->source_visit==91),hit(v,ch))
static bool own(OSIG,unsigned m){assert(m==9027||m==9062);return OH(m==9027?'A':'B');}
static bool newfsm(OSIG,MarvelOriginalFSMCall*out){T*t=v;*out=(MarvelOriginalFSMCall){t->alias?90:50,51};return OH('f');}
static bool storefsm(OSIG,MarvelOriginalAnimatorRef x){T*t=v;assert(x==50);if(!OH('F'))return false;t->fsm=x;return true;}
static bool boxempty(OSIG){return OH('e');}
static bool face(OSIG,bool x){assert(x);return OH('r');}
static bool body(OSIG,MarvelOriginalAnimatorRef*out){T*t=v;t->body_reads++;*out=t->body;return OH('b');}
static bool setbody(OSIG,MarvelOriginalAnimatorRef x){T*t=v;if(!OH('B'))return false;t->body=x;return true;}
static bool box(OSIG,MarvelOriginalActorCollisionRect*out){T*t=v;t->box_reads++;*out=(MarvelOriginalActorCollisionRect){1,2,3+(int32_t)t->box_reads,5};return OH('q');}
static bool isempty(OSIG,MarvelOriginalActorCollisionRect x,bool*out){T*t=v;assert(x.x==1&&x.y==2&&x.width==4&&x.height==5);*out=t->empty;return OH('i');}
static bool newbody(OSIG,MarvelOriginalAnimatorRef owner,MarvelOriginalActorCollisionRect x,MarvelOriginalAnimatorRef*out)
{T*t=v;assert(owner==90&&x.x==1&&x.y==2&&x.width==5&&x.height==5);*out=t->alias?90:70;return OH('N');}
static bool h_offset(OSIG,int32_t*out){*out=7;return OH('x');}
static bool v_offset(OSIG,int32_t*out){*out=8;return OH('y');}
static bool set_h_offset(OSIG,MarvelOriginalAnimatorRef r,int32_t x){assert(r==70&&x==7);return OH('X');}
static bool set_v_offset(OSIG,MarvelOriginalAnimatorRef r,int32_t x){assert(r==70&&x==8);return OH('Y');}
static bool pos(OSIG,MarvelOriginalAnimatedResetVec3*out){*out=(MarvelOriginalAnimatedResetVec3){1,2,3};return OH('p');}
static bool setpos(OSIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatedResetVec3 x){assert(r==70&&x.x==1&&x.y==2&&x.z==3);return OH('P');}
static bool reset(OSIG,MarvelOriginalAnimatorRef r){assert(r==70);return OH('R');}
/* Actual R186 source animated base constructor callbacks. */
static bool oown(OSIG,unsigned m){assert(m==17718);return OH('C');}
static bool ofield(OSIG,MarvelOriginalAnimatedObjectInitialField f,bool x){assert(x);return OH((char)('0'+f));}
static bool ovalue(OSIG,MarvelOriginalAnimatedObjectStaticValue f){return OH((char)('a'+f));}
static bool obase(OSIG){return OH('G');}
static bool newanim(OSIG,MarvelOriginalAnimatorCall*out){*out=(MarvelOriginalAnimatorCall){10,11};return OH('n');}
static bool setanim(OSIG,MarvelOriginalAnimatorRef r){T*t=v;assert(r==10);if(!OH('S'))return false;t->animator=r;return true;}
#define ASIG void*v,const MarvelOriginalAnimatorCall*c
#define AH(ch) (assert(c->animator==10&&c->source_visit==11),hit(v,ch))
static bool aown(ASIG,unsigned m){assert(m==16808);return AH('a');}
static bool white(ASIG){return AH('w');}
static bool string(ASIG,MarvelOriginalAnimatorRef*out){*out=20;return AH('e');}
static bool path(ASIG,MarvelOriginalAnimatorRef x){assert(x==20);return AH('p');}
#define AB(name,ch,val) static bool name(ASIG,bool x){assert(x==val);return AH(ch);}
#define AF(name,ch,val) static bool name(ASIG,float x){assert(x==val);return AH(ch);}
AB(messages,'m',true) AB(visible,'v',true) AB(changedframe,'h',false) AB(hflip,'f',false) AB(vflip,'g',false)
AB(finished,'j',false) AB(blink,'b',false) AB(screenvisible,'V',true) AB(screenaudible,'U',true) AB(align,'a',false)
AF(speed,'s',1.f) AF(delay,'d',0.f) AF(scale,'k',1.f)
static bool objctor(ASIG){return AH('O');}
static bool position(ASIG){return AH('z');}
static bool animcolor(ASIG){return AH('c');}
static bool nulldata(ASIG,MarvelOriginalAnimatorRef x){assert(!x);return AH('D');}
static bool nulltex(ASIG,MarvelOriginalAnimatorRef x){assert(!x);return AH('T');}
static bool run(T*t,int op)
{
    const MarvelOriginalFSMCall fc={50,51};
    MarvelOriginalFSMConstructorOps f={.ctx=t,.owns_body=fown,.store_current_state=current,.store_next_state=next,.store_previous_state=previous,
        .store_has_changed=changed,.new_state_collection=newstates,.store_state_collection=storestates,.state_collection=states,.clear_states=clear,
        .system_object_ctor=fbase};
    if(op==2)return marvel_original_fsm_ctor(&f,&fc);
    if(op==3)return marvel_original_fsm_init(&f,&fc);
    if(op==4)return marvel_original_fsm_uninit(&f,&fc);
    const MarvelOriginalGameObjectCall c={90,91};
    MarvelOriginalActor2dLifecycleOps l={.ctx=t,.body_component=body,.set_body_component=setbody,.position=pos,.set_body_position=setpos,.body_reset=reset};
    MarvelOriginalAnimatorQueryOps q={.ctx=t,.interned_empty_string=string};
    MarvelOriginalAnimatorPlayOps p={.ctx=t,.query=&q,.set_play_speed=speed,.set_visible=visible,.set_has_just_changed_frame=changedframe,
        .set_delay=delay,.set_finished=finished};
    MarvelOriginalAnimatorSetterOps s={.ctx=t,.play=&p};
    MarvelOriginalAnimatorDataLifecycleOps dl={.ctx=t,.setter=&s,.set_horizontal_flipped=hflip,.set_vertical_flipped=vflip,
        .set_anim_color_white=animcolor,.store_animation_data=nulldata,.set_scale=scale};
    MarvelOriginalAnimatorPathOps po={.ctx=t,.store_animation_set_path=path};
    MarvelOriginalAnimatorConstructorOps ac={.ctx=t,.lifecycle=&dl,.path=&po,.owns_body=aown,.store_blink_original_color_white=white,
        .store_enable_animation_messages=messages,.system_object_ctor=objctor,.set_position2d_zero=position,.set_is_blinking=blink,
        .set_visible_on_screen=screenvisible,.set_audible_on_screen=screenaudible,.set_align_screen=align,.set_override_texture=nulltex};
    MarvelOriginalAnimatedObjectConstructorOps oc={.ctx=t,.animator=&ac,.owns_body=oown,.store_bool_field=ofield,.store_static_value=ovalue,
        .base_game_object_ctor=obase,.new_animator=newanim,.set_animator=setanim};
    MarvelOriginalActorConstructorOps o={.ctx=t,.life=&l,.animated=&oc,.fsm=&f,.owns_body=own,.new_fsm=newfsm,
        .store_fsm=storefsm,.store_collision_box_empty=boxempty,.set_face_right_on_start=face,.collision_box=box,.rectangle_is_empty=isempty,
        .new_rigid_body=newbody,.collision_camera_bounds_offset_horizontal=h_offset,.collision_camera_bounds_offset_vertical=v_offset,
        .set_body_camera_bounds_offset_horizontal=set_h_offset,.set_body_camera_bounds_offset_vertical=set_v_offset};
    return op==0?marvel_original_actor2d_ctor(&o,&c):marvel_original_actor2d_create_body(&o,&c);
}
int main(void)
{
    unsigned cases=0;T t={.body=70};const char*ctor="AfDcnpsSOFeC0abc123Gn awepmOsvzhfgdjbcVUDaTkSrB";
    char expected[100];unsigned j=0;for(unsigned i=0;i<strlen(ctor);i++)if(ctor[i]!=' ')expected[j++]=ctor[i];expected[j]=0;
    assert(run(&t,0));
    if(strcmp(t.trace,expected)){fprintf(stderr,"actual %s\nexpect %s\n",t.trace,expected);return 1;}
    assert(t.fsm==50&&t.animator==10&&!t.body&&t.states==60&&t.current==255&&t.next==255&&t.previous==255);cases++;
    for(unsigned n=1;n<=strlen(expected);n++){t=(T){.fail=n,.body=70};assert(!run(&t,0)&&t.n==n&&!strncmp(t.trace,expected,n));cases++;}
    t=(T){.alias=true};assert(!run(&t,0)&&!t.fsm&&!strcmp(t.trace,"Af"));cases++;
    t=(T){0};assert(run(&t,2)&&!strcmp(t.trace,"DcnpsSO"));cases++;
    t=(T){.current=1,.next=2,.previous=3,.has_changed=true};assert(run(&t,3)&&!strcmp(t.trace,"Ech")&&t.current==255&&t.next==2&&t.previous==3&&!t.has_changed);cases++;
    t=(T){.current=1,.next=2,.previous=3,.has_changed=true,.states=60};assert(run(&t,4)&&!strcmp(t.trace,"FclL")&&t.current==255&&t.next==2&&t.previous==3&&t.has_changed);cases++;
    t=(T){.empty=true};assert(run(&t,1)&&!strcmp(t.trace,"Bqi")&&!t.body_reads);cases++;
    t=(T){.body=70};assert(run(&t,1)&&!strcmp(t.trace,"Bqib")&&t.box_reads==1);cases++;
    const char*create="BqibqNBbxXbyYbpPbR";
    t=(T){0};assert(run(&t,1)&&!strcmp(t.trace,create)&&t.body==70&&t.box_reads==2&&t.body_reads==5);cases++;
    for(unsigned n=1;n<=strlen(create);n++){t=(T){.fail=n};assert(!run(&t,1)&&t.n==n&&!strncmp(t.trace,create,n));cases++;}
    t=(T){.alias=true};assert(!run(&t,1)&&!t.body&&!strcmp(t.trace,"BqibqN"));cases++;
    printf("PASS %u original shared Actor/FSM constructor host cases\n",cases);
}
