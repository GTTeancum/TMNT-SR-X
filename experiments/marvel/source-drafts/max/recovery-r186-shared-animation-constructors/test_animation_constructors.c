#include "marvel_original_animation_constructors.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    char trace[180];unsigned n,fail,ctors,stores;
    bool alias,wrong_visit,duplicate_id;
    MarvelOriginalAnimatorRef animator,id,texture;
} T;
static bool hit(T*t,char ch){assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
#define ASIG void*v,const MarvelOriginalAnimatorCall*c
#define AH(ch) (assert(c->animator==10&&c->source_visit==11),hit(v,ch))
static bool aown(ASIG,unsigned m){assert(m==16808);return AH('A');}
static bool white(ASIG){return AH('w');}
static bool empty(ASIG,MarvelOriginalAnimatorRef*out){*out=20;return AH('e');}
static bool path(ASIG,MarvelOriginalAnimatorRef x){assert(x==20);return AH('p');}
#define AB(name,ch,val) static bool name(ASIG,bool x){assert(x==val);return AH(ch);}
#define AF(name,ch,val) static bool name(ASIG,float x){assert(x==val);return AH(ch);}
AB(messages,'m',true) AB(visible,'v',true) AB(changed,'h',false) AB(hflip,'f',false) AB(vflip,'g',false)
AB(finished,'j',false) AB(blink,'b',false) AB(screenvisible,'V',true) AB(screenaudible,'U',true) AB(align,'a',false)
AF(speed,'s',1.f) AF(delay,'d',0.f) AF(scale,'k',1.f)
static bool objctor(ASIG){return AH('O');}
static bool position(ASIG){return AH('z');}
static bool animcolor(ASIG){return AH('c');}
static bool null_data(ASIG,MarvelOriginalAnimatorRef x){assert(!x);return AH('D');}
static bool null_tex(ASIG,MarvelOriginalAnimatorRef x){assert(!x);return AH('T');}
#define ISIG void*v,const MarvelOriginalAnimationIDCall*c
#define IH(ch) (assert((c->id==100||c->id==101)&&c->source_visit==c->id+1000),hit(v,ch))
static bool iown(ISIG,unsigned m)
{
    const unsigned ms[]={17049,17050,16797,16798,16777,16778,9156,9157};
    for(unsigned i=0;i<sizeof(ms)/sizeof(*ms);i++)if(ms[i]==m)return IH((char)('1'+i));
    assert(0);return false;
}
static bool index(ISIG,int32_t x){assert(x==-1&&c->id==100);return IH('i');}
static bool texcache(ISIG,int32_t x){assert(x==-1&&c->id==101);return IH('t');}
static bool generic(ISIG,bool with_value,MarvelOriginalAnimationIDRef value){if(!with_value)assert(!value);return IH(with_value?'Y':'N');}
#define OSIG void*v,const MarvelOriginalAnimatedObjectCall*c
#define OH(ch) (assert(c->object==90&&c->source_visit==91),hit(v,ch))
static bool oown(OSIG,unsigned m){assert(m==17718||m==17804);return OH(m==17718?'B':'C');}
static bool o_bool(OSIG,MarvelOriginalAnimatedObjectInitialField f,bool x){assert(x&&f<=MARVEL_BASIC_START_VISIBLE);return OH((char)('0'+f));}
static bool o_value(OSIG,MarvelOriginalAnimatedObjectStaticValue f){assert(f<=MARVEL_BASIC_PARALLAX_SPEED_ZERO);return OH((char)('a'+f));}
static bool palette(OSIG,int32_t x){assert(x==1);return OH('P');}
static bool basector(OSIG){return OH('G');}
static bool newanim(OSIG,MarvelOriginalAnimatorCall*out){T*t=v;*out=(MarvelOriginalAnimatorCall){t->alias?100:10,t->wrong_visit?0:11};return OH('n');}
static bool setanim(OSIG,MarvelOriginalAnimatorRef x){T*t=v;assert(x==10);if(!OH('S'))return false;t->animator=x;return true;}
static bool storeanim(OSIG,MarvelOriginalAnimatorRef x){T*t=v;assert(x==10);if(!OH('F'))return false;t->animator=x;return true;}
static bool newid(OSIG,bool tex,MarvelOriginalAnimationIDCall*out){T*t=v;*out=(MarvelOriginalAnimationIDCall){tex&&!t->duplicate_id?101:100,tex&&!t->duplicate_id?1101:1100};return OH(tex?'x':'y');}
static bool storeid(OSIG,MarvelOriginalAnimationIDRef x){T*t=v;assert(x==100);if(!OH('I'))return false;t->id=x;return true;}
static bool storetex(OSIG,MarvelOriginalAnimationIDRef x){T*t=v;assert(x==101);if(!OH('E'))return false;t->texture=x;return true;}
static bool randomframe(OSIG,bool x){assert(x);return OH('R');}
static bool priority(OSIG,MarvelOriginalAnimatorRef*out){*out=30;return OH('q');}
static bool literal(OSIG,MarvelOriginalAnimatorRef*out){*out=31;return OH('l');}
static bool setpriority(OSIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef n){assert(r==30&&n==31);return OH('Q');}
#define MSIG void*v,const MarvelOriginalAnimationMetadataCall*c
#define MH(ch) (assert(c->object==200&&c->source_visit==201),hit(v,ch))
static bool mown(MSIG,unsigned m){assert(m==16967||m==17048||m==17035);return MH(m==16967?'D':m==17048?'E':'F');}
static bool newcollection(MSIG,MarvelOriginalAnimationMetadataCollection f,MarvelOriginalAnimatorRef cmp,MarvelOriginalAnimatorRef*out)
{T*t=v;assert(f<=MARVEL_FRAME_ANCHOR_POINTS_BY_NAME);assert(cmp==(f==MARVEL_DATA_ANIMATION_INDEXES_BY_NAME?40:0));if(!MH((char)('a'+f)))return false;t->ctors++;*out=300+f;return true;}
static bool storecollection(MSIG,MarvelOriginalAnimationMetadataCollection f,MarvelOriginalAnimatorRef r)
{T*t=v;assert(r==300+(unsigned)f);if(!MH((char)('A'+f)))return false;t->stores++;return true;}
static bool shader(MSIG,bool x){assert(x);return MH('s');}
static bool mempty(MSIG,MarvelOriginalAnimatorRef*out){*out=41;return MH('x');}
static bool mpath(MSIG,MarvelOriginalAnimatorRef x){assert(x==41);return MH('p');}
static bool comparer(MSIG,MarvelOriginalAnimatorRef*out){*out=40;return MH('q');}
static bool mbase(MSIG){return MH('Z');}
static bool run(T*t,int op,bool with_value,MarvelOriginalAnimatorRef value)
{
    const MarvelOriginalAnimatorCall ac={10,11};
    MarvelOriginalAnimatorQueryOps q={.ctx=t,.interned_empty_string=empty};
    MarvelOriginalAnimatorPlayOps p={.ctx=t,.query=&q,.set_play_speed=speed,.set_visible=visible,.set_has_just_changed_frame=changed,
        .set_delay=delay,.set_finished=finished};
    MarvelOriginalAnimatorSetterOps s={.ctx=t,.play=&p};
    MarvelOriginalAnimatorDataLifecycleOps l={.ctx=t,.setter=&s,.set_horizontal_flipped=hflip,.set_vertical_flipped=vflip,
        .set_anim_color_white=animcolor,.store_animation_data=null_data,.set_scale=scale};
    MarvelOriginalAnimatorPathOps pathops={.ctx=t,.store_animation_set_path=path};
    MarvelOriginalAnimatorConstructorOps a={.ctx=t,.lifecycle=&l,.path=&pathops,.owns_body=aown,.store_blink_original_color_white=white,
        .store_enable_animation_messages=messages,.system_object_ctor=objctor,.set_position2d_zero=position,.set_is_blinking=blink,
        .set_visible_on_screen=screenvisible,.set_audible_on_screen=screenaudible,.set_align_screen=align,.set_override_texture=null_tex};
    MarvelOriginalAnimationIDOps fields={.ctx=t,.store_anim_index=index,.store_texture_id=texcache};
    MarvelOriginalAnimationIDConstructorOps id={.ctx=t,.fields=&fields,.owns_body=iown,.generic_collection_string_ctor=generic};
    const MarvelOriginalAnimatedObjectCall oc={90,91};
    MarvelOriginalAnimatedObjectConstructorOps o={.ctx=t,.animator=&a,.id=&id,.owns_body=oown,.store_bool_field=o_bool,.store_static_value=o_value,
        .store_shader_palette_index=palette,.base_game_object_ctor=basector,.new_animator=newanim,.set_animator=setanim,.store_basic_animator=storeanim,
        .new_id=newid,.store_animation_id=storeid,.store_animation_texture_id=storetex,.set_use_random_frame=randomframe,
        .render_priority=priority,.basic_render_priority_literal=literal,.set_render_priority_id=setpriority};
    const MarvelOriginalAnimationMetadataCall mc={200,201};
    MarvelOriginalAnimationMetadataConstructorOps m={.ctx=t,.owns_body=mown,.new_collection=newcollection,.store_collection=storecollection,
        .store_shader_palette_enabled=shader,.interned_empty_string=mempty,.store_path=mpath,.ordinal_ignore_case_comparer=comparer,.system_object_ctor=mbase};
    const MarvelOriginalAnimationIDCall ai={100,1100},ti={101,1101};
    switch(op){
        case 0:return marvel_original_animator_ctor(&a,&ac);
        case 1:return marvel_original_animated_object_ctor(&o,&oc);
        case 2:return marvel_original_basic_animated_object_ctor(&o,&oc);
        case 3:return marvel_original_animation_id_ctor(&id,&ai,with_value,value);
        case 4:return marvel_original_animation_texture_id_ctor(&id,&ti,with_value,value);
        case 5:return marvel_original_animator_data_ctor(&m,&mc);
        case 6:return marvel_original_animation_ctor(&m,&mc);
        case 7:return marvel_original_frame_ctor(&m,&mc);
    }
    return false;
}
int main(void)
{
    unsigned cases=0;T t={0};
    const char*atrace="AwepmOsvzhfgdjbcVUDaTk";
    assert(run(&t,0,false,0)&&!strcmp(t.trace,atrace));cases++;
    t=(T){0};assert(run(&t,1,false,0)&&t.animator==10&&!strcmp(t.trace,"B0abc123GnAwepmOsvzhfgdjbcVUDaTkS"));cases++;
    const char*btrace="Cdy1i57NIx3t57NEPe4nAwepmOsvzhfgdjbcVUDaTkFfGRqlQ";
    t=(T){0};assert(run(&t,2,false,0)&&t.animator==10&&t.id==100&&t.texture==101);
    if(strcmp(t.trace,btrace)){fprintf(stderr,"actual %s\nexpect %s\n",t.trace,btrace);return 1;}cases++;
    for(unsigned n=1;n<=strlen(btrace);n++){t=(T){.fail=n};assert(!run(&t,2,false,0));assert(t.n==n&&!strncmp(t.trace,btrace,n));cases++;}
    t=(T){.alias=true};assert(!run(&t,2,false,0)&&!t.animator&&t.id==100&&t.texture==101&&t.trace[t.n-1]=='n');cases++;
    t=(T){.duplicate_id=true};assert(!run(&t,2,false,0)&&t.id==100&&!t.texture&&!t.animator&&t.trace[t.n-1]=='x');cases++;
    t=(T){.wrong_visit=true};assert(!run(&t,1,false,0)&&!t.animator&&t.trace[t.n-1]=='n');cases++;
    t=(T){0};assert(run(&t,3,false,0)&&!strcmp(t.trace,"1i57N"));cases++;
    t=(T){0};assert(run(&t,3,true,0)&&!strcmp(t.trace,"2i68Y"));cases++;
    t=(T){0};assert(run(&t,4,true,55)&&!strcmp(t.trace,"4t68Y"));cases++;
    const char*dtrace="DaAbBscCdDxpqeEZ";
    t=(T){0};assert(run(&t,5,false,0)&&!strcmp(t.trace,dtrace)&&t.ctors==5&&t.stores==5);cases++;
    for(unsigned n=1;n<=strlen(dtrace);n++){t=(T){.fail=n};assert(!run(&t,5,false,0)&&t.n==n&&!strncmp(t.trace,dtrace,n));cases++;}
    t=(T){0};assert(run(&t,6,false,0)&&!strcmp(t.trace,"EfFZ"));cases++;
    t=(T){0};assert(run(&t,7,false,0)&&!strcmp(t.trace,"FgGhHiIjJkKlLmMZ")&&t.ctors==7&&t.stores==7);cases++;
    printf("PASS %u original shared animation constructors host cases\n",cases);
}
