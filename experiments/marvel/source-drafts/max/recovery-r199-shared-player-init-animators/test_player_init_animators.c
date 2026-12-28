#include "marvel_original_player_init_animators.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T {unsigned n,fail,fields[4],visits,loads,names; bool alias,wrong,prefix_missing,audio[4]; MarvelOriginalAnimatorRef paths[4]; char trace[512];} T;
static bool hit(T*t,char ch){assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
#define OS void*v,const MarvelOriginalAnimatedObjectCall*a
#define AS void*v,const MarvelOriginalAnimatorCall*c
#define OP(ch) (assert(a->object==90&&a->source_visit==91),hit(v,ch))
#define AP(ch) (assert(c->animator>=10&&c->animator<=13&&c->source_visit),hit(v,ch))
static bool own(OS,unsigned m){assert(m==9592);return OP('O');}
static bool prefix(OS){T*t=v;return OP('P')&&!t->prefix_missing;}
static bool field(OS,MarvelOriginalPlayerAnimatorField f,MarvelOriginalAnimatorRef*r){T*t=v;assert(f<4);++t->fields[f];*r=t->alias&&f==MARVEL_PLAYER_SPAWN_ID_ANIMATOR?10:10+f;return OP('F');}
static bool settings(OS,MarvelOriginalAnimatorRef*r){*r=20;return OP('G');}
static bool hud(OS,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){assert(r==20);*out=21;return OP('h');}
static bool literal(OS,MarvelOriginalPlayerInitLiteral l,MarvelOriginalAnimatorRef*out){*out=22+l;return OP('L');}
static bool visit(OS,MarvelOriginalAnimatorRef r,unsigned offset,unsigned m,MarvelOriginalAnimatorCall*q){
    T*t=v;const unsigned offsets[]={0x98,0xa3,0xb3,0xbe,0xce,0xd9,0xe9,0xf9,0x104,0x114};
    const unsigned methods[]={16842,16898,16842,16898,16842,16898,16857,16842,16898,16857};
    const unsigned refs[]={10,10,11,11,12,12,12,13,13,13};assert(t->visits<10);
    assert(offset==offsets[t->visits]&&m==methods[t->visits]&&r==refs[t->visits]);
    ++t->visits;*q=(MarvelOriginalAnimatorCall){t->wrong?r+1:r,offset};return OP('V');
}
static bool aown(AS,unsigned m){
    switch(m){case 16842:return AP('p');case 16843:return AP('l');case 16901:return AP('D');case 16854:return AP('i');case 16898:return AP('I');case 16857:return AP('N');case 16931:return AP('Q');case 16932:return AP('q');default:assert(0);return false;}
}
static bool audio(AS,bool*out){T*t=v;*out=t->audio[c->animator-10];return AP('a');}
static bool setaudio(AS,bool x){T*t=v;t->audio[c->animator-10]=x;return AP('A');}
static bool storepath(AS,MarvelOriginalAnimatorRef r){T*t=v;t->paths[c->animator-10]=r;return AP('s');}
static bool path(AS,MarvelOriginalAnimatorRef*r){T*t=v;*r=t->paths[c->animator-10];return AP('g');}
static bool empty(AS,MarvelOriginalAnimatorRef r,bool*out){assert(r>=21&&r<=23);*out=false;return AP('e');}
static bool load(AS,MarvelOriginalAnimatorRef a,MarvelOriginalAnimatorRef p,bool reload,MarvelOriginalAnimatorRef*out){T*t=v;assert(a==c->animator&&!reload&&p==t->paths[a-10]);++t->loads;*out=0;return AP('x');}
static bool data(AS,MarvelOriginalAnimatorRef*out){*out=0;return AP('d');}
static bool storedata(AS,MarvelOriginalAnimatorRef r){assert(!r);return AP('S');}
static bool intzero(AS,int32_t x){assert(!x);return AP('0');}
static bool id(AS,int32_t x){assert(x==0||x==-1);return AP('j');}
static bool floatzero(AS,float x){assert(x==0.f);return AP('z');}
static bool falseval(AS,bool x){assert(!x);return AP('f');}
static bool trueval(AS,bool x){assert(x);return AP('t');}
static bool mint(AS,int32_t*out){*out=0;return AP('m');}
static bool white(AS){return AP('W');}
static bool blinktime(AS,float x){assert(x==.1f);return AP('b');}
static bool warnpath(AS,MarvelOriginalAnimatorRef r){T*t=v;assert(r==t->paths[c->animator-10]);return AP('!');}
static bool hint(AS,MarvelOriginalAnimatorRef*out){*out=40;return AP('E');}
static bool missing(AS,MarvelOriginalAnimatorRef n,MarvelOriginalAnimatorRef h,MarvelOriginalAnimatorRef*out){T*t=v;assert(h==40&&n==24+t->names&&c->animator==12+t->names);++t->names;*out=41;return AP('M');}
static bool manager(AS,MarvelOriginalAnimatorRef*out){*out=42;return AP('C');}
static bool editor(AS,MarvelOriginalAnimatorRef r,bool*out){assert(r==42);*out=true;return AP('U');}
static bool warnname(AS,MarvelOriginalAnimatorRef r){assert(r==41);return AP('w');}
static bool run(T*t){
    MarvelOriginalAnimatorQueryOps q={.ctx=t,.owns_body=aown,.animation_data=data,.interned_empty_string=hint};
    MarvelOriginalAnimatorPlayOps p={.ctx=t,.query=&q,.owns_body=aown,.store_current_frame=intzero,.set_time_to_current_frame=floatzero,.set_delay=floatzero,.set_finished=falseval,.set_visible=trueval,.store_play_reversed=falseval,.format_missing_animation=missing,.context_manager=manager,.editor_mode=editor,.warn_missing_animation=warnname};
    MarvelOriginalAnimatorSetterOps s={.ctx=t,.play=&p,.owns_body=aown,.store_current_animation_id=id};
    MarvelOriginalAnimatorDataLifecycleOps l={.ctx=t,.setter=&s,.owns_body=aown,.store_animation_data=storedata,.animation_texture_id_min=mint,.set_current_animation_texture_id=intzero,.shader_palette_index_min=mint,.set_current_shader_palette_index=intzero,.animation_data_changed=data,.set_blink_type=intzero,.set_blink_texture=intzero,.set_blink_time=blinktime,.set_blink_color_white=white};
    MarvelOriginalAnimatorInitOps i={.ctx=t,.lifecycle=&l,.owns_body=aown,.set_audio_message_enabled=setaudio,.animation_set_path=path,.warn_unloaded_animation_data=warnpath};
    MarvelOriginalAnimatorPathOps r={.ctx=t,.lifecycle=&l,.owns_body=aown,.audio_message_enabled=audio,.set_audio_message_enabled=setaudio,.store_animation_set_path=storepath,.string_is_null_or_empty=empty,.animation_set_path=path,.load_typed_animation_data=load};
    MarvelOriginalPlayerInitAnimatorsOps o={t,&r,&i,&s,own,prefix,field,settings,hud,literal,visit};
    return marvel_original_player_init_animators(&o,&(MarvelOriginalAnimatedObjectCall){90,91});
}
int main(void){
    unsigned cases=0;T t={0};assert(run(&t)&&t.visits==10&&t.loads==4&&t.names==2);
    assert(t.fields[0]==2&&t.fields[1]==2&&t.fields[2]==3&&t.fields[3]==3);
    assert(t.paths[0]==21&&t.paths[1]==22&&t.paths[2]==23&&t.paths[3]==23);
    const char *expected="OPFGhVpaAselgxDS0zdjidm0m0zfdAFVIt00WbfAdg!FLVpaAselgxDS0zdjidm0m0zfdAFVIt00WbfAdg!FLVpaAselgxDS0zdjidm0m0zfdAFVIt00WbfAdg!FLVNEQqdMCUwijCUFLVpaAselgxDS0zdjidm0m0zfdAFVIt00WbfAdg!FLVNEQqdMCUwijCU";assert(!strcmp(t.trace,expected));++cases;
    for(unsigned k=1;k<=strlen(expected);++k){t=(T){.fail=k};assert(!run(&t)&&t.n==k&&!strncmp(t.trace,expected,k));++cases;}
    t=(T){.prefix_missing=true};assert(!run(&t)&&!strcmp(t.trace,"OP"));++cases;
    t=(T){.wrong=true};assert(!run(&t)&&!strcmp(t.trace,"OPFGhV"));++cases;
    t=(T){.alias=true};assert(!run(&t)&&t.visits==2&&t.loads==1);++cases;
    printf("PASS %u original Player.Init retained Animator continuation cases\n",cases);
}
