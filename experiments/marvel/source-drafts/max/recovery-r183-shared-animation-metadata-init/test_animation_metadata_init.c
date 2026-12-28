#include "marvel_original_animation_metadata_init.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    char trace[260];unsigned n,fail,opened,disposed,depth;
    bool init[5],null_data,duplicate,wrong_child;
    unsigned cursors[8],lists[8],writes,hitbox_setup,dict_clear;
    int32_t latest_index;
} T;
#define MSIG void*v,const MarvelOriginalAnimationMetadataCall*c
#define ASIG void*v,const MarvelOriginalAnimatorCall*c
static bool hit(T*t,char ch){assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
#define MH(ch) (assert(c->object>=100&&c->object<=104&&c->source_visit==c->object+1000),hit(v,ch))
#define AH(ch) (assert(c->animator==10&&c->source_visit==11),hit(v,ch))
static bool own(MSIG,unsigned m)
{switch(m){case 16988:assert(c->object==100);return MH('D');case 17046:return MH('A');case 17034:return MH('F');case 16989:return MH('U');default:assert(0);return false;}}
static bool initialized(MSIG,bool*out){T*t=v;*out=t->init[c->object-100];return MH('i');}
static bool setinit(MSIG,bool x){T*t=v;assert(x);if(!MH('I'))return false;t->init[c->object-100]=x;return true;}
static bool anims(MSIG,MarvelOriginalAnimatorRef*out){assert(c->object==100);*out=200;return MH('l');}
static bool count(MSIG,MarvelOriginalAnimatorRef r,int32_t*out){assert(c->object==100&&r==200);*out=2;return MH('n');}
static bool at(MSIG,MarvelOriginalAnimatorRef r,int32_t i,MarvelOriginalAnimatorRef*out)
{assert(r==200&&i>=0&&i<2);*out=101+i;return MH('a');}
static bool dict(MSIG,MarvelOriginalAnimatorRef*out){*out=300;return MH('d');}
static bool clear(MSIG,MarvelOriginalAnimatorRef r){T*t=v;assert(r==300);if(!MH('C'))return false;t->dict_clear++;return true;}
static bool name(MSIG,MarvelOriginalAnimatorRef a,MarvelOriginalAnimatorRef*out)
{T*t=v;assert(a==101||a==102);*out=t->duplicate?400:400+a-101;return MH('s');}
static bool index_set(MSIG,MarvelOriginalAnimatorRef d,MarvelOriginalAnimatorRef n,int32_t i)
{T*t=v;assert(d==300&&n>=400&&i>=0&&i<2);if(!MH('S'))return false;t->latest_index=i;t->writes++;return true;}
static bool frames(MSIG,MarvelOriginalAnimatorRef*out)
{assert(c->object==101||c->object==102);*out=201+c->object-101;return MH('f');}
static bool metadata_list(MSIG,MarvelOriginalFrameMetadataKind k,MarvelOriginalAnimatorRef*out)
{assert(c->object==103);*out=210+k;return MH('b');}
static bool metadata_dict(MSIG,MarvelOriginalFrameMetadataKind k,MarvelOriginalAnimatorRef*out)
{assert(c->object==103);*out=310+k;return MH('g');}
static bool en(MSIG,MarvelOriginalAnimatorRef l,MarvelOriginalAnimatorRef*out)
{
    T*t=v;if(!MH('E'))return false;assert(t->depth<8);
    unsigned d=t->depth++;t->lists[d]=(unsigned)l;t->cursors[d]=0;t->opened++;*out=500+d;return true;
}
static bool move(MSIG,MarvelOriginalAnimatorRef r,bool*out)
{T*t=v;assert(t->depth&&r==499+t->depth);if(!MH('M'))return false;*out=++t->cursors[t->depth-1]<=1;return true;}
static bool current(MSIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out)
{
    T*t=v;assert(t->depth&&r==499+t->depth&&t->cursors[t->depth-1]==1);
    unsigned l=t->lists[t->depth-1];*out=l==201||l==202?103:600+l-210;return MH('c');
}
static bool dispose(MSIG,MarvelOriginalAnimatorRef r)
{
    T*t=v;assert(t->depth&&r==499+t->depth);t->depth--;t->disposed++;return MH('X');
}
static bool child(MSIG,MarvelOriginalAnimatorRef ref,unsigned m,MarvelOriginalAnimationMetadataCall*out)
{T*t=v;assert(m==17034||m==17046);*out=(MarvelOriginalAnimationMetadataCall){t->wrong_child?104:ref,ref+1000};return MH('v');}
static bool setup(MSIG,MarvelOriginalAnimatorRef r){T*t=v;assert(r==600||r==601);if(!MH('H'))return false;t->hitbox_setup++;return true;}
static bool metaname(MSIG,MarvelOriginalFrameMetadataKind k,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out)
{assert(r==600+(unsigned)k);*out=700+k;return MH('N');}
static bool metaset(MSIG,MarvelOriginalFrameMetadataKind k,MarvelOriginalAnimatorRef d,MarvelOriginalAnimatorRef n,MarvelOriginalAnimatorRef r)
{assert(d==310+(unsigned)k&&n==700+(unsigned)k&&r==600+(unsigned)k);return MH('W');}
static MarvelOriginalAnimationMetadataInitOps metadata(T*t)
{return (MarvelOriginalAnimationMetadataInitOps){.ctx=t,.owns_body=own,.initialized=initialized,.set_initialized=setinit,
    .animations=anims,.animation_count=count,.animation_at=at,.animation_indexes_by_name=dict,.clear_index_dictionary=clear,
    .animation_name=name,.set_animation_index=index_set,.frames=frames,.frame_metadata_list=metadata_list,
    .frame_metadata_dictionary=metadata_dict,.enumerator=en,.move_next=move,.current=current,.dispose=dispose,
    .child_visit=child,.hitbox_setup=setup,.metadata_name=metaname,.set_metadata_by_name=metaset};}
static bool animatorown(ASIG,unsigned m){assert(m==16898||m==16899);return AH(m==16898?'Q':'R');}
static bool visible(ASIG,bool x){assert(x);return AH('V');}
static bool blinktype(ASIG,int32_t x){assert(!x);return AH('b');}
static bool blinktexture(ASIG,int32_t x){assert(!x);return AH('t');}
static bool blinkcolor(ASIG){return AH('w');}
static bool blinktime(ASIG,float x){assert(x==.1f);return AH('T');}
static bool reverse(ASIG,bool x){assert(!x);return AH('r');}
static bool audioflag(ASIG,bool x){assert(x);return AH('a');}
static bool data(ASIG,MarvelOriginalAnimatorRef*out){T*t=v;*out=t->null_data?0:100;return AH('d');}
static bool path(ASIG,MarvelOriginalAnimatorRef*out){*out=20;return AH('p');}
static bool warn(ASIG,MarvelOriginalAnimatorRef r){assert(r==20);return AH('!');}
static bool datavisit(ASIG,MarvelOriginalAnimatorRef d,MarvelOriginalAnimationMetadataCall*out)
{assert(d==100);*out=(MarvelOriginalAnimationMetadataCall){d,d+1000};return AH('z');}
static bool run(T*t,int op)
{
    MarvelOriginalAnimationMetadataInitOps m=metadata(t);
    const MarvelOriginalAnimationMetadataCall c={100,1100};
    if(op==0)return marvel_original_animator_data_init(&m,&c);
    if(op==1)return marvel_original_animator_data_uninit(&m,&c);
    const MarvelOriginalAnimatorCall a={10,11};
    MarvelOriginalAnimatorQueryOps q={.ctx=t,.animation_data=data};
    MarvelOriginalAnimatorPlayOps p={.ctx=t,.query=&q,.set_visible=visible,.store_play_reversed=reverse};
    MarvelOriginalAnimatorSetterOps s={.ctx=t,.play=&p};
    MarvelOriginalAnimatorDataLifecycleOps l={.ctx=t,.setter=&s,.set_blink_type=blinktype,.set_blink_texture=blinktexture,
        .set_blink_color_white=blinkcolor,.set_blink_time=blinktime};
    MarvelOriginalAnimatorInitOps o={.ctx=t,.metadata=&m,.lifecycle=&l,.owns_body=animatorown,
        .set_audio_message_enabled=audioflag,.animation_set_path=path,.warn_unloaded_animation_data=warn,.data_visit=datavisit};
    return op==2?marvel_original_animator_init(&o,&a):marvel_original_animator_uninit(&o,&a);
}
int main(void)
{
    unsigned cases=0;T t={.duplicate=true};
    const char*trace="DiIdClnlavAiIfEMcvFiIbEMcHgNW MXbEMcHgNWMXbEMcgNWMXMXdsSlnlavAiIfEMcvFiMXdsSln";
    char expected[180];unsigned j=0;for(unsigned i=0;i<strlen(trace);i++)if(trace[i]!=' ')expected[j++]=trace[i];expected[j]=0;
    assert(run(&t,0));
    if(strcmp(t.trace,expected)){fprintf(stderr,"actual %s\nexpect %s\n",t.trace,expected);return 1;}
    assert(t.dict_clear==1&&t.writes==2&&t.latest_index==1&&t.hitbox_setup==2&&t.opened==5&&t.disposed==5&&!t.depth);cases++;
    for(unsigned n=1;n<=strlen(expected);n++){
        t=(T){.fail=n,.duplicate=true};assert(!run(&t,0));
        assert(t.opened==t.disposed&&!t.depth&&t.n>=n&&!strncmp(t.trace,expected,n));
        for(unsigned i=n;i<t.n;i++)assert(t.trace[i]=='X');
        cases++;
    }
    t=(T){.init={true}};assert(run(&t,0)&&!strcmp(t.trace,"Di")&&!t.opened&&!t.dict_clear);cases++;
    t=(T){.wrong_child=true};assert(!run(&t,0)&&!strcmp(t.trace,"DiIdClnlav")&&t.init[0]&&!t.init[1]);cases++;
    t=(T){0};assert(run(&t,1)&&!strcmp(t.trace,"U"));cases++;
    t=(T){.null_data=true};assert(run(&t,2)&&!strcmp(t.trace,"QVbtwTradp!"));cases++;
    t=(T){.init={true}};assert(run(&t,2)&&!strcmp(t.trace,"QVbtwTraddzDi"));cases++;
    t=(T){0};assert(run(&t,3)&&!strcmp(t.trace,"R"));cases++;
    printf("PASS %u original shared Animation metadata init host cases\n",cases);
}
