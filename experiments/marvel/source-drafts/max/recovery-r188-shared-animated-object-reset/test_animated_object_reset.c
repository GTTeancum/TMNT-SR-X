#include "marvel_original_animated_object_reset.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    char trace[240];unsigned n,fail;
    bool enabled,active,startvisible,editor,empty_id,indexed,random,wrong_visit;
    bool visible,flipped;
    MarvelOriginalAnimatorRef data;
    int32_t id,frame;
    float time,rotation;
} T;
static bool hit(T*t,char ch){assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
#define OSIG void*v,const MarvelOriginalAnimatedObjectCall*c
#define OH(ch) (assert(c->object==90&&c->source_visit==91),hit(v,ch))
static bool own(OSIG,unsigned m)
{switch(m){case 17765:return OH('A');case 17857:return OH('B');case 17860:return OH('C');default:assert(0);return false;}}
static bool base(OSIG){return OH('b');}
static bool animator(OSIG,MarvelOriginalAnimatorRef*out){*out=10;return OH('a');}
static bool visit(OSIG,MarvelOriginalAnimatorRef r,unsigned m,MarvelOriginalAnimatorCall*out)
{T*t=v;assert(r==10);*out=(MarvelOriginalAnimatorCall){t->wrong_visit?11:10,12};switch(m){case 16900:return OH('R');case 16885:return OH('E');case 16889:return OH('V');case 16815:return OH('D');case 16866:return OH('P');case 16854:return OH('I');case 16871:return OH('F');case 16883:return OH('X');case 16894:return OH('T');case 16872:return OH('N');default:assert(0);return false;}}
static bool enable_on_start(OSIG,bool*out){*out=true;return OH('e');}
static bool master(OSIG,bool x){assert(x);return OH('m');}
static bool invisible(OSIG,bool x){assert(!x);return OH('i');}
static bool face(OSIG,bool*out){*out=true;return OH('f');}
static bool flip(OSIG,bool x){T*t=v;if(!OH('h'))return false;t->flipped=x;return true;}
static bool pos(OSIG,MarvelOriginalAnimatedResetVec3*out){*out=(MarvelOriginalAnimatedResetVec3){1,2,3};return OH('p');}
static bool offset(OSIG,MarvelOriginalAnimatedResetVec3*out){*out=(MarvelOriginalAnimatedResetVec3){4,5,6};return OH('o');}
static bool setpos(OSIG,MarvelOriginalAnimatorRef a,MarvelOriginalAnimatedResetVec2 x){assert(a==10&&x.x==5&&x.y==-2);return OH('s');}
static bool color(OSIG,MarvelOriginalAnimatorRef a){assert(a==10);return OH('c');}
static bool zero(OSIG){return OH('z');}
static bool fade(OSIG,float x){assert(!x);return OH('d');}
static bool fade_state(OSIG,int32_t x){assert(!x);return OH('q');}
#define OBGET(name,ch,f) static bool name(OSIG,bool*out){T*t=v;*out=t->f;return OH(ch);}
OBGET(active,'u',active) OBGET(startvisible,'v',startvisible)
static bool manager(OSIG,MarvelOriginalAnimatorRef*out){*out=20;return OH('k');}
static bool editor(OSIG,MarvelOriginalAnimatorRef r,bool*out){T*t=v;assert(r==20);*out=t->editor;return OH('l');}
static bool animid(OSIG,MarvelOriginalAnimatorRef*out){*out=100;return OH('g');}
static bool isempty(OSIG,MarvelOriginalAnimatorRef r,bool*out){T*t=v;assert(r==100);*out=t->empty_id;return OH('w');}
static bool idvisit(OSIG,MarvelOriginalAnimatorRef r,unsigned m,MarvelOriginalAnimationIDCall*out){assert(r==100&&m==17054);*out=(MarvelOriginalAnimationIDCall){100,101};return OH('j');}
static bool indexed(OSIG,MarvelOriginalAnimatorRef r,bool*out){T*t=v;assert(r==t->data);*out=t->indexed;return OH('y');}
static bool palette(OSIG,int32_t*out){*out=7;return OH('r');}
static bool initial(OSIG,int32_t*out){*out=2;return OH('n');}
static bool hflip(OSIG,bool*out){*out=true;return OH('x');}
static bool vflip(OSIG,bool*out){*out=true;return OH('t');}
static bool rotation(OSIG,float*out){*out=90.f;return OH('Z');}
OBGET(random,'?',random)
static bool randomframe(OSIG,int32_t min,int32_t max,int32_t*out){assert(min==0&&max==-1);*out=0;return OH('Q');}
#define ASIG void*v,const MarvelOriginalAnimatorCall*c
#define AH(ch) (assert(c->animator==10&&c->source_visit==12),hit(v,ch))
static bool aown(ASIG,unsigned m)
{switch(m){case 16900:return AH('0');case 16854:return AH('1');case 16871:return AH('2');case 16872:return AH('3');default:assert(0);return false;}}
#define AG(name,type,ch,f) static bool name(ASIG,type*out){T*t=v;*out=t->f;return AH(ch);}
#define AS(name,type,ch,f) static bool name(ASIG,type x){T*t=v;if(!AH(ch))return false;t->f=x;return true;}
AG(enabled,bool,'e',enabled) AS(setenabled,bool,'E',enabled)
AG(id,int32_t,'i',id) AS(setid,int32_t,'I',id) AG(frame,int32_t,'f',frame)
AS(setframe,int32_t,'F',frame) AS(settime,float,'T',time) AG(data,MarvelOriginalAnimatorRef,'d',data)
AS(setvisible,bool,'V',visible) AS(setrotation,float,'R',rotation)
static bool white(ASIG){return AH('W');}
static bool blinkwhite(ASIG){return AH('K');}
static bool texmin(ASIG,int32_t*out){*out=4;return AH('m');}
static bool texset(ASIG,int32_t x){assert(x==4);return AH('M');}
static bool palmin(ASIG,int32_t*out){*out=5;return AH('u');}
static bool palset(ASIG,int32_t x){assert(x==5||x==7);return AH('U');}
static bool blinktype(ASIG,int32_t x){assert(!x);return AH('t');}
static bool blinktex(ASIG,int32_t x){assert(!x);return AH('P');}
static bool blinktime(ASIG,float x){assert(x==.1f);return AH('B');}
static bool scale(ASIG,float x){assert(x==1.f);return AH('C');}
static bool ahflip(ASIG,bool x){assert(!x);return AH('X');}
static bool avflip(ASIG,bool x){return AH(x?'J':'Y');}
static bool speed(ASIG,float x){assert(x==1.f);return AH('S');}
static bool looped(ASIG,bool x){assert(!x);return AH('o');}
static bool sound(ASIG,MarvelOriginalAnimatorRef x){assert(!x);return AH('s');}
#define ISIG void*v,const MarvelOriginalAnimationIDCall*c
#define IH(ch) (assert(c->id==100&&c->source_visit==101),hit(v,ch))
static bool iown(ISIG,unsigned m){assert(m==17054||m==17053);return IH(m==17054?'G':'H');}
static bool iempty(ISIG,bool*out){*out=false;return IH('e');}
static bool iindex(ISIG,int32_t*out){*out=1;return IH('i');}
static bool run(T*t,int op)
{
    const MarvelOriginalAnimatedObjectCall c={90,91};
    MarvelOriginalAnimatorQueryOps q={.ctx=t,.owns_body=aown,.current_animation_id=id,.animation_data=data};
    MarvelOriginalAnimatorPlayOps p={.ctx=t,.query=&q,.current_frame_id=frame,.store_current_frame=setframe,
        .set_time_to_current_frame=settime,.set_visible=setvisible,.set_play_speed=speed};
    MarvelOriginalAnimatorSetterOps s={.ctx=t,.play=&p,.owns_body=aown,.store_current_animation_id=setid,
        .store_looped_once=looped,.store_looping_sound=sound};
    MarvelOriginalAnimatorDataLifecycleOps l={.ctx=t,.setter=&s,.owns_body=aown,.enable_animation_messages=enabled,
        .set_enable_animation_messages=setenabled,.set_anim_color_white=white,.set_blink_color_white=blinkwhite,.animation_texture_id_min=texmin,
        .set_current_animation_texture_id=texset,.shader_palette_index_min=palmin,.set_current_shader_palette_index=palset,
        .set_blink_type=blinktype,.set_blink_texture=blinktex,.set_blink_time=blinktime,.set_scale=scale,.set_horizontal_flipped=ahflip,
        .set_vertical_flipped=avflip,.set_rotation=setrotation};
    MarvelOriginalAnimationIDOps idops={.ctx=t,.owns_body=iown,.is_empty=iempty,.anim_index=iindex};
    MarvelOriginalAnimatedObjectInitOps identity={.ctx=t,.id=&idops,.animator=animator,.animator_visit=visit,.animation_id=animid,.id_visit=idvisit};
    MarvelOriginalAnimatedObjectResetOps o={.ctx=t,.identity=&identity,.animator=&l,.owns_body=own,.base_game_object_reset=base,
        .enable_animation_messages_on_start=enable_on_start,.set_master_visibility=master,.set_invisible_from_blinking=invisible,
        .face_right_on_start=face,.set_object_horizontal_flipped=flip,.position=pos,.animation_offset=offset,.set_animator_position2d=setpos,
        .apply_retained_anim_color=color,.store_animation_offset_zero=zero,.store_fade_duration=fade,.store_fade_state=fade_state,
        .start_active=active,.start_visible=startvisible,.context_manager=manager,.editor_mode=editor,.animation_id_is_empty=isempty,
        .has_indexed_shader=indexed,.shader_palette_index=palette,.initial_frame=initial,.horizontal_flip=hflip,.vertical_flip=vflip,
        .rotation_degrees=rotation,.use_random_frame=random,.random_frame=randomframe};
    switch(op){case 0:return marvel_original_animated_object_reset(&o,&c);case 1:return marvel_original_basic_animated_object_reset(&o,&c);case 2:return marvel_original_basic_animated_object_apply_shader_palette_index(&o,&c);}
    return false;
}
int main(void)
{
    unsigned cases=0;const T base={.id=2,.frame=3,.time=7.f,.enabled=false,.active=true,.startvisible=true,.empty_id=true};
    T t=base;assert(run(&t,0));
    const char *atrace="AbaR0eEiI1dEWmMuUtPKBCXYRSoseaEEmifhap osac";
    char expected[200];unsigned j=0;for(unsigned i=0;i<strlen(atrace);i++)if(atrace[i]!=' ')expected[j++]=atrace[i];expected[j]=0;
    if(strcmp(t.trace,expected)){fprintf(stderr,"actual %s\nexpect %s\n",t.trace,expected);return 1;}
    assert(t.enabled&&!t.flipped&&t.id==-1);cases++;
    t=base;assert(run(&t,1));
    const char *trace="BbzdqaR0eEiI1dEWmMuUtPKBCXYRSosacuvklaVVgwCaDdanF23dFTf xha tXJaZT RklaVV?";
    j=0;for(unsigned i=0;i<strlen(trace);i++)if(trace[i]!=' ')expected[j++]=trace[i];expected[j]=0;
    if(strcmp(t.trace,expected)){fprintf(stderr,"actual %s\nexpect %s\n",t.trace,expected);return 1;}
    assert(t.frame==0&&t.flipped&&t.visible&&t.rotation>1.57f&&t.rotation<1.58f);cases++;
    for(unsigned n=1;n<=strlen(expected);n++){t=base;t.fail=n;assert(!run(&t,1)&&t.n==n&&!strncmp(t.trace,expected,n));cases++;}
    t=base;t.empty_id=false;assert(run(&t,1));
    assert(strstr(t.trace,"gwagjGHeiiI1d"));cases++;
    t=base;t.editor=true;assert(run(&t,1)&&!strchr(t.trace,'?')&&!strstr(t.trace,"aVV"));cases++;
    t=base;t.active=false;assert(run(&t,1)&&!t.visible&&!strstr(t.trace,"uv"));cases++;
    t=base;t.random=true;assert(run(&t,1)&&strstr(t.trace,"?aaN3dQF23dFTf"));cases++;
    t=base;t.data=50;t.indexed=false;assert(run(&t,2)&&!strcmp(t.trace,"CaDdaDdy"));cases++;
    t=base;t.data=50;t.indexed=true;assert(run(&t,2)&&!strcmp(t.trace,"CaDdaDdyarPU"));cases++;
    t=base;t.wrong_visit=true;assert(!run(&t,0)&&!strcmp(t.trace,"AbaR"));cases++;
    printf("PASS %u original shared animated object Reset host cases\n",cases);
}
