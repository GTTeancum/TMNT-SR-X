#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "marvel_original_button_display_constructor_defaults.h"
typedef struct F {char trace[64];unsigned n,fail,colors,literals;bool denied;MarvelOriginalAnimatorRef settings;MarvelOriginalButtonStyleVec2 resolution,origin,shadow;MarvelOriginalButtonStyleColor values[6];} F;
static bool hit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define H(c) (assert(a->object==20&&a->source_visit==21),hit(v,c))
static bool own(A,unsigned m){assert(m==14581);return H('O');}
static bool prior(A){F*f=v;return H('P')&&!f->denied;}
static bool setting(A,MarvelOriginalAnimatorRef*out){F*f=v;*out=f->settings;return H('E');}
static bool resolution(A,MarvelOriginalAnimatorRef r,MarvelOriginalButtonStyleVec2*out){F*f=v;assert(r==40);*out=f->resolution;return H('R');}
static bool ctor(A,float x,float y,MarvelOriginalButtonStyleVec2*out){assert(x==-9&&y==-9);*out=(MarvelOriginalButtonStyleVec2){x,y};return H('v');}
static bool add(A,MarvelOriginalButtonStyleVec2 p,MarvelOriginalButtonStyleVec2 q,MarvelOriginalButtonStyleVec2*out){F*f=v;assert(p.x==f->resolution.x&&p.y==f->resolution.y&&q.x==-9&&q.y==-9);*out=(MarvelOriginalButtonStyleVec2){p.x+q.x,p.y+q.y};return H('a');}
static bool origin(A,MarvelOriginalButtonStyleVec2 p){F*f=v;f->origin=p;return H('o');}
static bool literal(A,MarvelOriginalButtonStyleColorLiteral l,MarvelOriginalButtonStyleColor*out){F*f=v;assert(l==(f->literals<2?MARVEL_BUTTON_STYLE_WHITE:MARVEL_BUTTON_STYLE_TRANSPARENT));*out=(MarvelOriginalButtonStyleColor){100u+f->literals++};return H(l==MARVEL_BUTTON_STYLE_WHITE?'w':'t');}
static bool rgb(A,int32_t r,int32_t g,int32_t b,MarvelOriginalButtonStyleColor*out){assert(r==g&&g==b&&(r==208||r==172));*out=(MarvelOriginalButtonStyleColor){(uint32_t)r};return H(r==208?'h':'f');}
static bool color(A,MarvelOriginalButtonDisplayDefaultColorField field,MarvelOriginalButtonStyleColor p){F*f=v;assert((unsigned)field==f->colors++);f->values[field]=p;return H((char)('0'+field));}
static bool zero(A,MarvelOriginalButtonStyleVec2*out){*out=(MarvelOriginalButtonStyleVec2){0,0};return H('z');}
static bool shadow(A,MarvelOriginalButtonStyleVec2 p){F*f=v;assert(p.x==0&&p.y==0);f->shadow=p;return H('S');}
static F fresh(void){return(F){.settings=40,.resolution={640.25f,480.75f},.shadow={8,9}};}
static bool run(F*f){MarvelOriginalButtonDisplayCtorDefaultsOps o={f,own,prior,setting,resolution,ctor,add,origin,literal,rgb,color,zero,shadow};return marvel_original_button_display_constructor_defaults(&o,&(MarvelOriginalAnimatedObjectCall){20,21});}
int main(void){
    unsigned n=0;F f=fresh();const char*all="OPERvaow0w1t2t3zSh4f5";
    assert(run(&f)&&!strcmp(f.trace,all)&&f.origin.x==631.25f&&f.origin.y==471.75f&&!f.shadow.x&&!f.shadow.y&&f.colors==6&&f.literals==4&&f.values[0].packed==100&&f.values[1].packed==101&&f.values[2].packed==102&&f.values[3].packed==103&&f.values[4].packed==208&&f.values[5].packed==172);++n;
    for(unsigned i=1;i<=strlen(all);++i){f=fresh();f.fail=i;assert(!run(&f)&&f.n==i&&!strncmp(f.trace,all,i));++n;}
    f=fresh();f.denied=true;assert(!run(&f)&&!strcmp(f.trace,"OP"));++n;
    f=fresh();f.settings=0;assert(!run(&f)&&!strcmp(f.trace,"OPE"));++n;
    f=fresh();f.resolution=(MarvelOriginalButtonStyleVec2){-4,0};assert(run(&f)&&f.origin.x==-13&&f.origin.y==-9);++n;
    assert(!marvel_original_button_display_constructor_defaults(NULL,NULL));++n;
    printf("PASS %u original ButtonDisplay logical constructor default cases\n",n);
}
