#include "marvel_original_player_constructor_prefix.h"
#include <assert.h>
#include <float.h>
#include <stdio.h>
#include <string.h>
typedef struct T{char trace[256];unsigned n,fail,published,animators,settings;bool alias,bad_visit,duplicate_visit;}T;
static bool hit(T*t,char c){assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=c;return t->n!=t->fail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define Q void*v,const MarvelOriginalAnimatorCall*c
#define H(ch) (assert(a->object==90&&a->source_visit==91),hit(v,ch))
#define I(ch) (assert(c->animator>=102&&c->animator<=104&&c->source_visit),hit(v,ch))
static bool own(A,unsigned m){assert(m==9581);return H('O');}
static bool sprint(A,MarvelOriginalAnimatorRef*r){*r=100;return H('s');}
static bool sprintctor(A,MarvelOriginalAnimatorRef r){assert(r==100);return H('S');}
static bool publish(A,MarvelOriginalPlayerCtorRefField f,MarvelOriginalAnimatorRef r){T*t=v;assert((unsigned)f==t->published&&r==100+t->published);++t->published;return H('p');}
static bool zero(A,MarvelOriginalPlayerCtorZeroField f){assert(f<=MARVEL_CTOR_CLIMB_OUT_POS);return H((char)('0'+f));}
static bool collision(A,bool b){assert(b);return H('c');}
static bool state(A,int32_t n){assert(n==5);return H('n');}
static bool maxtime(A,float f){assert(f==FLT_MAX);return H('m');}
static bool deactivated(A,uint8_t x){assert(x==255);return H('d');}
static bool trail(A,int32_t n,float f,int32_t mode,MarvelOriginalAnimatorRef*r){assert(n==5&&f==0.03333333507180214f&&mode==1);*r=101;return H('T');}
static bool reserve(A,MarvelOriginalPlayerCtorRefField f,unsigned offset,MarvelOriginalAnimatorCall*q){T*t=v;const unsigned offsets[]={0x58,0x63,0x6e};assert(t->animators<3&&f==MARVEL_CTOR_SPAWN_ID_ANIMATOR+t->animators&&offset==offsets[t->animators]);*q=(MarvelOriginalAnimatorCall){t->alias&&t->animators==1?102:102+t->animators,t->bad_visit?0:t->duplicate_visit?0x58:offset};++t->animators;return H('a');}
static bool settings(A,MarvelOriginalAnimatorRef*r){T*t=v;*r=200+ ++t->settings;return H('G');}
static bool maxplayers(A,MarvelOriginalAnimatorRef r,int32_t*n){T*t=v;assert(r==200+t->settings);*n=t->settings==1?4:6;return H('M');}
static bool list(A,MarvelOriginalPlayerCtorRefField f,bool cap,int32_t n,MarvelOriginalAnimatorRef*r){assert(f==MARVEL_CTOR_GROUND_IMPACT_TARGETS||f==MARVEL_CTOR_TEAM_WAITING_IDS||f==MARVEL_CTOR_TEAM_ACTIVATED_IDS||f>=MARVEL_CTOR_ATTACKS);assert(cap==(f==MARVEL_CTOR_TEAM_WAITING_IDS||f==MARVEL_CTOR_TEAM_ACTIVATED_IDS));assert(n==(f==MARVEL_CTOR_TEAM_WAITING_IDS?4:f==MARVEL_CTOR_TEAM_ACTIVATED_IDS?6:0));*r=100+f;return H('L');}
static bool jump(A,MarvelOriginalAnimatorRef*r){*r=300;return H('j');}
static bool doubletap(A,MarvelOriginalAnimatorRef n,MarvelOriginalAnimatorRef*r){assert(n==300);*r=108;return H('D');}
static bool aown(Q,unsigned m){assert(m==16808);return I('A');}
static bool white(Q){return I('w');}
static bool empty(Q,MarvelOriginalAnimatorRef*r){*r=400;return I('e');}
static bool path(Q,MarvelOriginalAnimatorRef r){assert(r==400);return I('t');}
static bool btrue(Q,bool x){assert(x);return I('+');}
static bool bfalse(Q,bool x){assert(!x);return I('-');}
static bool objectctor(Q){return I('B');}
static bool one(Q,float f){assert(f==1.f);return I('1');}
static bool zero_f(Q,float f){assert(f==0.f);return I('z');}
static bool position(Q){return I('Z');}
static bool nullref(Q,MarvelOriginalAnimatorRef r){assert(!r);return I('0');}
static bool run(T*t){
    MarvelOriginalAnimatorQueryOps q={.ctx=t,.interned_empty_string=empty};
    MarvelOriginalAnimatorPlayOps p={.ctx=t,.query=&q,.set_play_speed=one,.set_visible=btrue,.set_has_just_changed_frame=bfalse,.set_delay=zero_f,.set_finished=bfalse};
    MarvelOriginalAnimatorSetterOps s={.ctx=t,.play=&p};
    MarvelOriginalAnimatorDataLifecycleOps l={.ctx=t,.setter=&s,.set_horizontal_flipped=bfalse,.set_vertical_flipped=bfalse,.set_anim_color_white=white,.store_animation_data=nullref,.set_scale=one};
    MarvelOriginalAnimatorPathOps r={.ctx=t,.store_animation_set_path=path};
    MarvelOriginalAnimatorConstructorOps ac={t,&l,&r,aown,white,btrue,objectctor,position,bfalse,btrue,btrue,bfalse,nullref};
    MarvelOriginalPlayerCtorPrefixOps o={t,&ac,own,sprint,sprintctor,publish,zero,collision,state,maxtime,deactivated,trail,reserve,settings,maxplayers,list,jump,doubletap};
    return marvel_original_player_constructor_prefix(&o,&(MarvelOriginalAnimatedObjectCall){90,91});
}
int main(void){
    unsigned cases=0;T t={0};assert(run(&t)&&t.published==12&&t.animators==3&&t.settings==2);
    const char *expected="OsSp0cnmdTp1aAwet+B1+Z---z--w++0-01paAwet+B1+Z---z--w++0-01paAwet+B1+Z---z--w++0-01p23LpGMLpGMLpjDpLpLpLp";assert(!strcmp(t.trace,expected));++cases;
    for(unsigned i=1;i<=strlen(expected);++i){t=(T){.fail=i};assert(!run(&t)&&t.n==i&&!strncmp(t.trace,expected,i));++cases;}
    t=(T){.alias=true};assert(!run(&t)&&t.published==3&&t.animators==2);++cases;
    t=(T){.bad_visit=true};assert(!run(&t)&&t.published==2&&t.animators==1);++cases;
    t=(T){.duplicate_visit=true};assert(!run(&t)&&t.published==3&&t.animators==2);++cases;
    printf("PASS %u original Player constructor prefix cases\n",cases);
}
