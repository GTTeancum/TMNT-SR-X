#include "marvel_original_player_init_flash_definitions.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    char trace[128]; unsigned n,fail,colors,reads[2],steps,ctor_calls,stores,settings;
    bool custom,duplicate,prior_missing;
    float duration[2],duration_second[2],pulse_in,pulse_out;
    int32_t count,count_second,pulse_count;
    uint32_t pulse_color;
} T;
#define SIG void*v,const MarvelOriginalAnimatedObjectCall*a
static bool hit(T*t,const MarvelOriginalAnimatedObjectCall*a,char ch){assert(a->object==10&&a->source_visit==20&&t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
#define H(ch) hit(v,a,ch)
static bool owns(SIG,unsigned m){assert(m==9592);return H('O');}
static bool previous(SIG){T*t=v;return H('P')&&!t->prior_missing;}
static bool newarray(SIG,int32_t n,MarvelOriginalAnimatorRef*out){assert(n==4);*out=30;return H('A');}
static bool white(SIG,MarvelOriginalPlayerFlashColor*out){out->packed=77;return H('W');}
static bool rgba(SIG,int32_t r,int32_t g,int32_t b,int32_t al,MarvelOriginalPlayerFlashColor*out){
    T*t=v;const int32_t p[][4]={{255,238,136,192},{255,204,85,128},{255,136,102,64}};unsigned i=t->ctor_calls++;
    assert(i<3&&r==p[i][0]&&g==p[i][1]&&b==p[i][2]&&al==p[i][3]);out->packed=78+i;return H('C');}
static bool arraystore(SIG,MarvelOriginalAnimatorRef ar,int32_t i,MarvelOriginalPlayerFlashColor c){assert(ar==30&&c.packed==(uint32_t)(77+i));return H('s');}
static bool spawn(SIG,int32_t mode,float delay,MarvelOriginalAnimatorRef ar,MarvelOriginalAnimatorRef*out){assert(mode==2&&delay==0.03333333507180214f&&ar==30);*out=31;return H('F');}
static bool store(SIG,MarvelOriginalPlayerFlashField f,MarvelOriginalAnimatorRef r){T*t=v;assert(f==(MarvelOriginalPlayerFlashField)t->stores&&r==31+t->stores);++t->stores;return H('S');}
static bool customcolor(SIG,MarvelOriginalPlayerFlashColor*out){T*t=v;out->packed=t->custom?100+t->colors:0;++t->colors;return H('c');}
static bool transparent(SIG,MarvelOriginalPlayerFlashColor*out){out->packed=0;return H('t');}
static bool neq(SIG,MarvelOriginalPlayerFlashColor c,MarvelOriginalPlayerFlashColor d,bool*out){assert(d.packed==0);*out=c.packed!=d.packed;return H('!');}
static bool settings(SIG,MarvelOriginalAnimatorRef*out){T*t=v;*out=40;++t->settings;return H('G');}
static bool defcolor(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalPlayerFlashColor*out){assert(r==40);out->packed=200;return H('D');}
static bool customduration(SIG,MarvelOriginalPlayerFlashDuration k,float*out){T*t=v;assert(k<2);*out=t->reads[k]++?t->duration_second[k]:t->duration[k];return H(k?'o':'i');}
static bool defduration(SIG,MarvelOriginalAnimatorRef r,MarvelOriginalPlayerFlashDuration k,float*out){assert(r==40&&k<2);*out=k?.6f:.4f;return H(k?'Y':'X');}
static bool customcount(SIG,int32_t*out){T*t=v;*out=t->steps++?t->count_second:t->count;return H('n');}
static bool defcount(SIG,MarvelOriginalAnimatorRef r,int32_t*out){assert(r==40);*out=8;return H('k');}
static bool pulse(SIG,int32_t mode,MarvelOriginalPlayerFlashColor c,float in,float inhold,float out,float outhold,int32_t n,MarvelOriginalAnimatorRef*r){T*t=v;assert(mode==0&&inhold==0.f&&outhold==0.f);t->pulse_color=c.packed;t->pulse_in=in;t->pulse_out=out;t->pulse_count=n;*r=t->duplicate?31:32;return H('B');}
static bool frequency(SIG,float f){assert(f==.1f);return H('N');}
static bool run(T*t){
    MarvelOriginalPlayerFlashDefinitionOps o={t,owns,previous,newarray,white,rgba,arraystore,spawn,store,customcolor,transparent,neq,settings,defcolor,customduration,defduration,customcount,defcount,pulse,frequency};
    return marvel_original_player_init_flash_definitions(&o,&(MarvelOriginalAnimatedObjectCall){10,20});
}
int main(void){
    unsigned cases=0;
    T t={0};assert(run(&t));const char *def="OPAWsCsCsCsFSc t!GDiGXoGYnGkBSN";
    char ex[128];unsigned j=0;for(unsigned k=0;def[k];++k)if(def[k]!=' ')ex[j++]=def[k];ex[j]=0;assert(!strcmp(t.trace,ex));assert(t.settings==4&&t.pulse_color==200&&t.pulse_in==.4f&&t.pulse_out==.6f&&t.pulse_count==8);++cases;
    for(unsigned k=1;k<=strlen(ex);++k){t=(T){.fail=k};assert(!run(&t)&&t.n==k&&!strncmp(t.trace,ex,k));++cases;}
    const T custom={.custom=true,.duration={1.f,2.f},.duration_second={3.f,4.f},.count=-5,.count_second=-7};
    t=custom;assert(run(&t)&&!strcmp(t.trace,"OPAWsCsCsCsFSct!ciioonnBSN"));assert(t.settings==0&&t.pulse_color==101&&t.pulse_in==3.f&&t.pulse_out==4.f&&t.pulse_count==-7);++cases;
    const char *cx="OPAWsCsCsCsFSct!ciioonnBSN";
    for(unsigned k=1;k<=strlen(cx);++k){t=custom;t.fail=k;assert(!run(&t)&&t.n==k&&!strncmp(t.trace,cx,k));++cases;}
    t=(T){.duration={NAN,-1.f}};assert(run(&t)&&t.pulse_in==.4f&&t.pulse_out==.6f);++cases;
    t=custom;t.duration_second[0]=NAN;t.duration_second[1]=-2.f;t.count_second=0;assert(run(&t)&&isnan(t.pulse_in)&&t.pulse_out==-2.f&&t.pulse_count==0);++cases;
    t=(T){.prior_missing=true};assert(!run(&t)&&!strcmp(t.trace,"OP"));++cases;
    t=(T){.duplicate=true};assert(!run(&t)&&t.stores==1);++cases;
    printf("PASS %u original Player.Init flash definition cases\n",cases);
}
