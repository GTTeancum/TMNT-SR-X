#include "marvel_original_animated_object_init.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    char trace[180];unsigned n,fail,wrong_visit;
    MarvelOriginalAnimatorRef data,path,id_source[2],id_data[2];
    bool audio;
    int32_t cache[2];
} T;
static bool hit(T*t,char ch){assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
#define OSIG void*v,const MarvelOriginalAnimatedObjectCall*c
#define OH(ch) (assert(c->object==90&&c->source_visit==91),hit(v,ch))
static bool own(OSIG,unsigned m)
{switch(m){case 17760:return OH('A');case 17853:return OH('B');case 17764:return OH('C');case 17861:return OH('D');default:assert(0);return false;}}
static bool base_init(OSIG){return OH('i');}
static bool base_uninit(OSIG){return OH('u');}
static bool animator(OSIG,MarvelOriginalAnimatorRef*out){*out=10;return OH('a');}
static bool visit(OSIG,MarvelOriginalAnimatorRef r,unsigned m,MarvelOriginalAnimatorCall*out)
{T*t=v;assert(r==10&&(m==16898||m==16899||m==16842));*out=(MarvelOriginalAnimatorCall){m==t->wrong_visit?12:10,11};return OH('v');}
static bool animationset(OSIG,MarvelOriginalAnimatorRef*out){*out=0;return OH('s');}
static bool strhandler(OSIG,MarvelOriginalAnimatorRef a,MarvelOriginalAnimatorRef obj,unsigned m)
{assert(a==10&&obj==90&&(m==17761||m==17854));return OH(m==17761?'S':'X');}
static bool customhandler(OSIG,MarvelOriginalAnimatorRef a,MarvelOriginalAnimatorRef obj,unsigned m)
{assert(a==10&&obj==90&&(m==17762||m==17855));return OH(m==17762?'T':'Y');}
static bool animid(OSIG,MarvelOriginalAnimatorRef*out){*out=100;return OH('n');}
static bool texid(OSIG,MarvelOriginalAnimatorRef*out){*out=101;return OH('t');}
static bool idvisit(OSIG,MarvelOriginalAnimatorRef id,unsigned m,MarvelOriginalAnimationIDCall*out)
{T*t=v;assert((id==100||id==101)&&m==16780);*out=(MarvelOriginalAnimationIDCall){m==t->wrong_visit?102:id,id+1000};return OH('w');}
#define ASIG void*v,const MarvelOriginalAnimatorCall*c
#define AH(ch) (assert(c->animator==10&&c->source_visit==11),hit(v,ch))
static bool aown(ASIG,unsigned m)
{switch(m){case 16898:return AH('I');case 16899:return AH('U');case 16842:return AH('P');default:assert(0);return false;}}
static bool visible(ASIG,bool x){assert(x);return AH('V');}
static bool blinktype(ASIG,int32_t x){assert(!x);return AH('b');}
static bool blinktexture(ASIG,int32_t x){assert(!x);return AH('c');}
static bool blinkwhite(ASIG){return AH('W');}
static bool blinktime(ASIG,float x){assert(x==.1f);return AH('f');}
static bool reverse(ASIG,bool x){assert(!x);return AH('r');}
static bool audio(ASIG,bool*out){T*t=v;*out=t->audio;return AH('h');}
static bool setaudio(ASIG,bool x){T*t=v;if(!AH('H'))return false;t->audio=x;return true;}
static bool storepath(ASIG,MarvelOriginalAnimatorRef r){T*t=v;if(!AH('p'))return false;t->path=r;return true;}
static bool empty(ASIG,MarvelOriginalAnimatorRef r,bool*out){assert(!r);*out=true;return AH('e');}
static bool data(ASIG,MarvelOriginalAnimatorRef*out){T*t=v;*out=t->data;return AH('d');}
static bool path(ASIG,MarvelOriginalAnimatorRef*out){T*t=v;*out=t->path;return AH('g');}
static bool warn(ASIG,MarvelOriginalAnimatorRef r){T*t=v;assert(r==t->path);return AH('!');}
static bool datavisit(ASIG,MarvelOriginalAnimatorRef d,MarvelOriginalAnimationMetadataCall*out)
{assert(d==50);*out=(MarvelOriginalAnimationMetadataCall){d,51};return AH('j');}
#define MSIG void*v,const MarvelOriginalAnimationMetadataCall*c
#define MH(ch) (assert(c->object==50&&c->source_visit==51),hit(v,ch))
static bool mown(MSIG,unsigned m){assert(m==16988);return MH('M');}
static bool initialized(MSIG,bool*out){*out=true;return MH('q');}
#define ISIG void*v,const MarvelOriginalAnimationIDCall*c
#define IH(ch) (assert((c->id==100||c->id==101)&&c->source_visit==c->id+1000),hit(v,ch))
static bool iown(ISIG,unsigned m)
{switch(m){case 16780:return IH('F');case 16786:return IH('G');case 17052:return IH('K');case 16800:return IH('L');default:assert(0);return false;}}
static bool source(ISIG,MarvelOriginalAnimationIDRef*out){T*t=v;*out=t->id_source[c->id-100];return IH('o');}
static bool storesource(ISIG,MarvelOriginalAnimationIDRef x){T*t=v;if(!IH('O'))return false;t->id_source[c->id-100]=x;return true;}
static bool storedata(ISIG,MarvelOriginalAnimationIDRef x){T*t=v;if(!IH('J'))return false;t->id_data[c->id-100]=x;return true;}
static bool remove_handler(ISIG,MarvelOriginalAnimationIDRef r){T*t=v;assert(r==t->id_source[c->id-100]);return IH('-');}
static bool add_handler(ISIG,MarvelOriginalAnimationIDRef r){T*t=v;assert(r==t->id_source[c->id-100]);return IH('+');}
static bool raise(ISIG,MarvelOriginalAnimationIDProperty p){assert(p==MARVEL_ANIMATION_ID_SOURCE);return IH('0');}
static bool aid_data(ISIG,MarvelOriginalAnimationIDRef a,MarvelOriginalAnimationIDRef*out){T*t=v;assert(a==10);*out=t->data;return IH('x');}
static bool resolve(ISIG,unsigned*out){*out=c->id==100?17052:16800;return IH('m');}
static bool trigger(ISIG){return IH('z');}
static bool cache(ISIG,int32_t x){T*t=v;assert(x==-1);if(!IH('k'))return false;t->cache[c->id-100]=x;return true;}
static bool run(T*t,int op)
{
    const MarvelOriginalAnimatedObjectCall c={90,91};
    MarvelOriginalAnimatorQueryOps q={.ctx=t,.animation_data=data};
    MarvelOriginalAnimatorPlayOps p={.ctx=t,.query=&q,.set_visible=visible,.store_play_reversed=reverse};
    MarvelOriginalAnimatorSetterOps s={.ctx=t,.play=&p};
    MarvelOriginalAnimatorDataLifecycleOps l={.ctx=t,.setter=&s,.set_blink_type=blinktype,.set_blink_texture=blinktexture,
        .set_blink_color_white=blinkwhite,.set_blink_time=blinktime};
    MarvelOriginalAnimationMetadataInitOps m={.ctx=t,.owns_body=mown,.initialized=initialized};
    MarvelOriginalAnimatorInitOps ai={.ctx=t,.lifecycle=&l,.metadata=&m,.owns_body=aown,.set_audio_message_enabled=setaudio,
        .animation_set_path=path,.warn_unloaded_animation_data=warn,.data_visit=datavisit};
    MarvelOriginalAnimatorPathOps ap={.ctx=t,.lifecycle=&l,.owns_body=aown,.audio_message_enabled=audio,
        .set_audio_message_enabled=setaudio,.store_animation_set_path=storepath,.string_is_null_or_empty=empty};
    MarvelOriginalAnimationIDOps id={.ctx=t,.owns_body=iown,.source=source,.store_source=storesource,.store_source_data=storedata,
        .remove_data_changed=remove_handler,.add_data_changed=add_handler,.raise_property_changed=raise,.animation_data=aid_data,
        .resolve_invalidate_cache=resolve,.trigger_update_list_event=trigger,.store_anim_index=cache,.store_texture_id=cache};
    MarvelOriginalAnimatedObjectInitOps o={.ctx=t,.animator_init=&ai,.animator_path=&ap,.id=&id,.owns_body=own,
        .base_game_object_init=base_init,.base_game_object_uninit=base_uninit,.animator=animator,.animator_visit=visit,
        .animation_set=animationset,.add_string_message_handler=strhandler,.add_custom_message_handler=customhandler,
        .animation_id=animid,.animation_texture_id=texid,.id_visit=idvisit};
    switch(op){
      case 0:return marvel_original_animated_object_init(&o,&c);
      case 1:return marvel_original_basic_animated_object_init(&o,&c);
      case 2:return marvel_original_animated_object_uninit(&o,&c);
      case 3:return marvel_original_basic_animated_object_uninit(&o,&c);
    }
    return false;
}
int main(void)
{
    unsigned cases=0;const T base={.data=50,.path=40,.id_source={8,10},.id_data={60,61},.cache={3,4}};
    T t=base;assert(run(&t,0)&&!strcmp(t.trace,"AiavIVbcWfrHddjMqaSaT")&&t.audio);cases++;
    t=base;t.data=0;assert(run(&t,0)&&!strcmp(t.trace,"AiavIVbcWfrHdg!aSaT"));cases++;
    const char*trace="BiasvPhHpeHavIVbcWfrHddjMqaXaYnawFoo-O0oo+xJmKGzktawFoo-O0oo+xJmLGzk";
    t=base;assert(run(&t,1));
    if(strcmp(t.trace,trace)){fprintf(stderr,"actual %s\nexpect %s\n",t.trace,trace);return 1;}
    assert(t.id_source[0]==10&&t.id_source[1]==10&&t.id_data[0]==50&&t.id_data[1]==50&&t.cache[0]==-1&&t.cache[1]==-1);cases++;
    for(unsigned n=1;n<=strlen(trace);n++){t=base;t.fail=n;assert(!run(&t,1));assert(t.n==n&&!strncmp(t.trace,trace,n));cases++;}
    t=base;t.wrong_visit=16842;assert(!run(&t,1)&&!strcmp(t.trace,"Biasv"));cases++;
    t=base;t.wrong_visit=16898;assert(!run(&t,0)&&!strcmp(t.trace,"Aiav"));cases++;
    t=base;t.wrong_visit=16780;assert(!run(&t,1)&&t.trace[t.n-1]=='w');cases++;
    t=base;assert(run(&t,2)&&!strcmp(t.trace,"CavUu"));cases++;
    t=base;assert(run(&t,3)&&!strcmp(t.trace,"DavUu"));cases++;
    printf("PASS %u original shared animated object init host cases\n",cases);
}
