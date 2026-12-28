#include "marvel_original_player_init_prefix.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor { int dummy; };
struct MOActionBuffer { int dummy; };
static struct MOJumpActor actor;
static struct MOActionBuffer array;
typedef struct T {
    char trace[128]; unsigned n, fail, method;
    int32_t palette, index, height, count, data_calls, texture_calls;
    bool no_data, no_texture, wrong_visit;
} T;
static bool step(T *t,char c){t->trace[t->n++]=c;t->trace[t->n]=0;return t->n!=t->fail;}
#define A const MarvelOriginalAnimatedObjectCall *
#define Q const MarvelOriginalAnimatorCall *
#define PA assert(a->object==10&&a->source_visit==20)
#define QA assert(q->animator==30&&q->source_visit)
static bool owns(void *v,A a,unsigned i){PA;assert(i==9592);return step(v,'O');}
static bool parent(void *v,A a){PA;return step(v,'P');}
static bool anim(void *v,A a,MarvelOriginalAnimatorRef *r){PA;*r=30;return step(v,'A');}
static bool visit(void *v,A a,MarvelOriginalAnimatorRef r,unsigned off,MarvelOriginalAnimatorCall *q){T*t=v;PA;assert(r==30&&(off==8||off==0x31||off==0x47));*q=(MarvelOriginalAnimatorCall){t->wrong_visit?31:30,off};return step(t,'V');}
static bool pdata(void *v,Q q,MarvelOriginalAnimatorRef *r){T*t=v;QA;++t->data_calls;*r=t->no_data?0:40;return step(t,'D');}
static bool palown(void *v,Q q,unsigned i){QA;assert(i==16868);return step(v,'M');}
static bool tex(void *v,Q q,MarvelOriginalAnimatorRef d,MarvelOriginalAnimatorRef *r){T*t=v;QA;assert(d==40);++t->texture_calls;*r=t->no_texture?0:50;return step(t,'T');}
static bool height(void *v,Q q,MarvelOriginalAnimatorRef r,int32_t *h){T*t=v;QA;assert(r==50);*h=t->height;return step(t,'H');}
static bool names(void *v,A a,MarvelOriginalAnimatorRef d,MarvelOriginalAnimatorRef *r){PA;assert(d==40);*r=60;return step(v,'N');}
static bool literal(void *v,A a,MarvelOriginalAnimatorRef *r){PA;*r=61;return step(v,'L');}
static bool idx(void *v,A a,MarvelOriginalAnimatorRef n,MarvelOriginalAnimatorRef l,int32_t *r){T*t=v;PA;assert(n==60&&l==61);*r=t->index;return step(t,'I');}
static bool store(void *v,A a,int32_t r){T*t=v;PA;t->palette=r;return step(t,'S');}
static bool readpal(void *v,A a,int32_t *r){T*t=v;PA;*r=t->palette;return step(t,'R');}
static bool path(void *v,Q q,MarvelOriginalAnimatorRef *r){QA;*r=0;return step(v,'p');}
static bool message(void *v,A a,MarvelOriginalAnimatorRef p,MarvelOriginalAnimatorRef *r){PA;assert(p==0);*r=70;return step(v,'m');}
static bool diagnostic(void *v,A a,bool b,MarvelOriginalAnimatorRef r){PA;assert(!b&&r==70);return step(v,'!');}
static bool settings(void *v,A a,MarvelOriginalAnimatorRef *r){PA;*r=71;return step(v,'G');}
static bool quick(void *v,A a,MarvelOriginalAnimatorRef r,int32_t *n){PA;assert(r==71);*n=3;return step(v,'Q');}
static bool threshold(void *v,A a,int32_t n){PA;assert(n==3);return step(v,'K');}
static bool map(void *v,A a,MOJumpActor **r){PA;*r=&actor;return step(v,'B');}
static bool owncount(void *v,MOJumpActor *a,unsigned i){T*t=v;assert(a==&actor&&i==t->method);return step(v,'C');}
static bool resolve(void *v,MOJumpActor *a,unsigned *i){T*t=v;assert(a==&actor);*i=t->method;return step(v,'c');}
static bool newarray(void *v,A a,int32_t n,MOActionBuffer **r){T*t=v;PA;t->count=n;*r=&array;return step(t,'n');}
static bool storearray(void *v,A a,MOJumpActor *b,MOActionBuffer *r){PA;assert(b==&actor&&r==&array);return step(v,'s');}
static bool damage(void *v,A a,MarvelOriginalAnimatorRef *r){PA;*r=72;return step(v,'d');}
static bool blink(void *v,A a,MarvelOriginalAnimatorRef r,bool b){PA;assert(r==72&&b);return step(v,'b');}
static bool run(T*t){
    MarvelOriginalAnimatorQueryOps q={.ctx=t,.animation_data=pdata};
    MarvelOriginalAnimatorPaletteOps p={t,&q,palown,tex,height};
    MarvelOriginalPlayerBackBufferOps b={.ctx=t,.owns_method=owncount,.resolve_count_method=resolve};
    MarvelOriginalPlayerInitPrefixOps o={t,&p,&b,owns,parent,anim,visit,names,literal,idx,store,readpal,path,message,diagnostic,settings,quick,threshold,map,newarray,storearray,damage,blink};
    return marvel_original_player_init_prefix(&o,&(MarvelOriginalAnimatedObjectCall){10,20});
}
static bool query(T*t,int32_t *out){
    MarvelOriginalAnimatorQueryOps q={.ctx=t,.animation_data=pdata};
    MarvelOriginalAnimatorPaletteOps p={t,&q,palown,tex,height};
    return marvel_original_animator_shader_palette_index_max(&p,&(MarvelOriginalAnimatorCall){30,0x31},out);
}
int main(void){
    unsigned total=0;int32_t out;
    const char *normal="OPAVDNLISRGQKBcCnsdb";
    T t={.method=9409,.index=2};assert(run(&t)&&!strcmp(t.trace,normal)&&t.palette==2&&t.count==8);++total;
    t=(T){.method=9830,.index=-1,.height=6};assert(run(&t));const char *missing="OPAVDNLISRAVMDDTDTHSAVpm!GQKBcCnsdb";assert(!strcmp(t.trace,missing)&&t.palette==5&&t.count==10&&t.data_calls==4&&t.texture_calls==2);++total;
    for(unsigned i=1;i<=strlen(missing);++i){t=(T){.method=9830,.index=-1,.height=6,.fail=i};assert(!run(&t)&&t.n==i);++total;}
    t=(T){.method=999,.index=0};assert(!run(&t)&&!strcmp(t.trace,"OPAVDNLISRGQKBc"));++total;
    t=(T){.method=9409,.wrong_visit=true};assert(!run(&t)&&!strcmp(t.trace,"OPAV"));++total;
    t=(T){.no_data=true};assert(query(&t,&out)&&out==0&&!strcmp(t.trace,"MD"));++total;
    t=(T){.no_texture=true};assert(query(&t,&out)&&out==0&&!strcmp(t.trace,"MDDT"));++total;
    t=(T){.height=INT32_MIN};assert(query(&t,&out)&&out==INT32_MAX&&!strcmp(t.trace,"MDDTDTH"));++total;
    t=(T){.method=9409,.index=-3,.no_texture=true};assert(run(&t)&&t.palette==0&&t.count==8&&t.data_calls==3&&t.texture_calls==1);++total;
    t=(T){.method=9409,.index=2,.no_data=true};assert(!run(&t)&&!strcmp(t.trace,"OPAVD"));++total;
    printf("PASS %u original Player.Init prefix / palette query cases\n",total);
}
