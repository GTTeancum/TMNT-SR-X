#include "marvel_original_button_display_style.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T{char trace[128];unsigned n,fail;MarvelOriginalAnimatorRef style_font,display_font,source_id,stored_id;MarvelOriginalButtonStyleColor colors[4],display_colors[4];MarvelOriginalButtonStyleVec2 offset,display_offset;int32_t text_case,display_case;bool wrong_style;}T;
static bool step(T*t,char c){assert(t->n<sizeof t->trace-1);t->trace[t->n++]=c;return t->n!=t->fail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define S(c) (assert(a->object==20&&a->source_visit==21),step(v,c))
#define D(c) (assert(a->object==10&&a->source_visit==11),step(v,c))
static bool style_own(A,unsigned m){assert(m>=14634&&m<=14648);return S((char)('a'+m-14634));}
static bool newfont(A,MarvelOriginalAnimatorRef*out){*out=30;return S('N');}
static bool stylefont(A,MarvelOriginalAnimatorRef*out){T*t=v;*out=t->style_font;return S('F');}
static bool storefont(A,MarvelOriginalAnimatorRef r){T*t=v;t->style_font=r;return S('f');}
static bool literal(A,MarvelOriginalButtonStyleColorLiteral l,MarvelOriginalButtonStyleColor*out){assert(l<=MARVEL_BUTTON_STYLE_TRANSPARENT);out->packed=100+l;return S((char)('W'+l));}
static bool stylecolor(A,MarvelOriginalButtonStyleColorField f,MarvelOriginalButtonStyleColor*out){T*t=v;assert(f<=MARVEL_BUTTON_STYLE_DROP_SHADOW);*out=t->colors[f];return S((char)('0'+f));}
static bool storecolor(A,MarvelOriginalButtonStyleColorField f,MarvelOriginalButtonStyleColor c){T*t=v;assert(f<=MARVEL_BUTTON_STYLE_DROP_SHADOW);t->colors[f]=c;return S((char)('4'+f));}
static bool zero(A,MarvelOriginalButtonStyleVec2*out){*out=(MarvelOriginalButtonStyleVec2){0.f,0.f};return S('Z');}
static bool offset(A,MarvelOriginalButtonStyleVec2*out){T*t=v;*out=t->offset;return S('o');}
static bool storeoffset(A,MarvelOriginalButtonStyleVec2 r){T*t=v;t->offset=r;return S('s');}
static bool textcase(A,int32_t*out){T*t=v;*out=t->text_case;return S('t');}
static bool storetextcase(A,int32_t r){T*t=v;t->text_case=r;return S('u');}
static bool obj(A){return S('B');}
static bool down(A,unsigned m){switch(m){case 14622:return D('R');case 14614:return D('G');case 14585:return D('T');case 14589:return D('O');case 14587:return D('E');case 14597:return D('H');case 14591:return D('L');case 14572:return D('C');default:assert(0);return false;}}
static bool arg(A,const MarvelOriginalAnimatedObjectCall*s){T*t=v;assert(!s||(s->object==20&&s->source_visit==21));return D('q')&&!t->wrong_style;}
static bool displayfont(A,MarvelOriginalAnimatorRef*out){T*t=v;*out=t->display_font;return D('d');}
static bool fontget(A,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){T*t=v;assert(r==t->style_font&&r);*out=t->source_id;return S('i');}
static bool fontset(A,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef id){T*t=v;assert(r==t->display_font&&r);t->stored_id=id;return D('I');}
static bool displaycolor(A,MarvelOriginalButtonStyleColorField f,MarvelOriginalButtonStyleColor c){T*t=v;assert(f<=MARVEL_BUTTON_STYLE_DROP_SHADOW);t->display_colors[f]=c;return D((char)('0'+f));}
static bool displayoffset(A,MarvelOriginalButtonStyleVec2 r){T*t=v;t->display_offset=r;return D('l');}
static bool displaytext(A,int32_t r){T*t=v;t->display_case=r;return D('c');}
static bool run(T*t,unsigned op){
    MarvelOriginalButtonDisplayStyleOps s={t,style_own,newfont,stylefont,storefont,literal,stylecolor,storecolor,zero,offset,storeoffset,textcase,storetextcase,obj};
    MarvelOriginalButtonDisplaySetupStyleOps d={t,&s,down,arg,displayfont,fontget,fontset,displaycolor,displayoffset,displaytext};
    MarvelOriginalAnimatedObjectCall a={10,11},style={20,21};
    if(op==0)return marvel_original_button_display_style_ctor(&s,&style);
    if(op==1)return marvel_original_button_display_setup_style(&d,&a,&style);
    if(op==2)return marvel_original_button_display_setup_style(&d,&a,0);
    if(op==3)return marvel_original_button_display_style_set_font(&s,&style,0);
    if(op>=4&&op<=7)return marvel_original_button_display_style_set_color(&s,&style,(MarvelOriginalButtonStyleColorField)(op-4),(MarvelOriginalButtonStyleColor){77});
    if(op==8)return marvel_original_button_display_style_set_drop_shadow_offset(&s,&style,(MarvelOriginalButtonStyleVec2){-3.f,9.f});
    if(op==9)return marvel_original_button_display_style_set_text_case(&s,&style,97);
    if(op==10)return marvel_original_button_display_style_set_color(&s,&style,(MarvelOriginalButtonStyleColorField)99,(MarvelOriginalButtonStyleColor){77});
    return false;
}
static T base(void){return (T){.style_font=30,.display_font=40,.source_id=50,.colors={{1},{2},{3},{4}},.offset={2.f,-5.f},.text_case=-9};}
int main(void){
    unsigned cases=0;T t={0};assert(run(&t,0)&&t.style_font==30&&t.colors[0].packed==100&&t.colors[1].packed==101&&t.colors[2].packed==102&&t.colors[3].packed==101);
    const char *ctrace="oNfW4X5Y6X7ZsB";assert(!strcmp(t.trace,ctrace));++cases;
    for(unsigned i=1;i<=strlen(ctrace);++i){t=(T){.fail=i};assert(!run(&t,0)&&t.n==i&&!strncmp(t.trace,ctrace,i));++cases;}
    t=base();assert(run(&t,1)&&t.style_font==30&&t.display_font==40&&t.stored_id==50&&t.display_colors[0].packed==1&&t.display_colors[1].packed==2&&t.display_colors[2].packed==3&&t.display_colors[3].packed==4&&t.display_offset.x==2.f&&t.display_offset.y==-5.f&&t.display_case==-9);
    const char *expected="RqGdaFiIc0T0e1O1g2E2i3H3koLlmtCc";assert(!strcmp(t.trace,expected));++cases;
    for(unsigned i=1;i<=strlen(expected);++i){t=base();t.fail=i;assert(!run(&t,1)&&t.n==i&&!strncmp(t.trace,expected,i));++cases;}
    t=base();t.source_id=0;assert(run(&t,1)&&!t.stored_id);++cases;
    t=base();t.display_font=0;assert(!run(&t,1)&&!strcmp(t.trace,"RqGdaFi"));++cases;
    t=base();t.style_font=0;assert(!run(&t,1)&&!strcmp(t.trace,"RqGdaF"));++cases;
    t=base();assert(!run(&t,2)&&!strcmp(t.trace,"RqGd"));++cases;
    t=base();t.wrong_style=true;assert(!run(&t,1)&&!strcmp(t.trace,"Rq"));++cases;
    t=base();assert(run(&t,3)&&!t.style_font&&!strcmp(t.trace,"bf"));++cases;
    const char *setter_traces[]={"d4","f5","h6","j7"};
    for(unsigned i=0;i<4;++i){t=base();assert(run(&t,4+i)&&t.colors[i].packed==77&&!strcmp(t.trace,setter_traces[i]));++cases;}
    t=base();assert(run(&t,8)&&t.offset.x==-3.f&&t.offset.y==9.f&&!strcmp(t.trace,"ls"));++cases;
    t=base();assert(run(&t,9)&&t.text_case==97&&!strcmp(t.trace,"nu"));++cases;
    t=base();assert(!run(&t,10)&&!t.n);++cases;
    printf("PASS %u original ButtonDisplay style metadata constructor/setup cases\n",cases);
}
