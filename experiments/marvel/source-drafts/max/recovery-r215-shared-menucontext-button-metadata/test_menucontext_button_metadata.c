#include "marvel_original_menucontext_button_metadata.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
typedef struct T {char trace[32];unsigned n,fail,reads;bool wrong_visit,wrong_receiver,dirty,vertical,disable,flash;int32_t active;MarvelOriginalAnimatorRef display,order,second_order,static_order;bool override_second;} T;
static bool step(T*t,char c){assert(t->n<sizeof t->trace-1);t->trace[t->n++]=c;return t->n!=t->fail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define H(c) (assert(a->object==10&&a->source_visit==11),step(v,c))
#define D(c) (assert(a->object==20&&a->source_visit==21),step(v,c))
static bool cown(A,unsigned m){switch(m){case 13909:return H('G');case 13910:return H('S');case 13913:return H('B');case 13914:return H('I');case 13915:return H('i');case 13922:return H('F');case 13923:return H('f');default:assert(0);return false;}}
static bool down(A,unsigned m){switch(m){case 14610:return D('g');case 14611:return D('s');case 14616:return D('V');case 14617:return D('v');case 14618:return D('O');case 14619:return D('o');case 14568:return D('M');default:assert(0);return false;}}
static bool display(A,MarvelOriginalAnimatorRef*out){T*t=v;*out=t->display;return H('d');}
static bool visit(A,MarvelOriginalAnimatorRef r,unsigned m,MarvelOriginalAnimatedObjectCall*out){T*t=v;assert(r==20&&(m==14610||m==14611));*out=(MarvelOriginalAnimatedObjectCall){t->wrong_receiver?99:20,t->wrong_visit?11:21};return H('q');}
static bool active(A,int32_t*out){T*t=v;*out=t->active;return D('a');}
static bool setactive(A,int32_t x){T*t=v;t->active=x;return D('A');}
static bool vertical(A,bool*out){T*t=v;*out=t->vertical;return D('t');}
static bool setvertical(A,bool x){T*t=v;t->vertical=x;return D('T');}
static bool order(A,MarvelOriginalAnimatorRef*out){T*t=v;*out=t->override_second&&t->reads?t->second_order:t->order;++t->reads;return D('r');}
static bool setorder(A,MarvelOriginalAnimatorRef r){T*t=v;t->order=r;return D('W');}
static bool defaultorder(A,MarvelOriginalAnimatorRef*out){T*t=v;*out=t->static_order;return D('D');}
static bool dirty(A,bool b){T*t=v;assert(b);t->dirty=b;return D('!');}
static bool disable(A,bool*out){T*t=v;*out=t->disable;return H('x');}
static bool setdisable(A,bool b){T*t=v;t->disable=b;return H('X');}
static bool flash(A,bool*out){T*t=v;*out=t->flash;return H('y');}
static bool setflash(A,bool b){T*t=v;t->flash=b;return H('Y');}
typedef struct Result {int32_t active;bool b;MarvelOriginalAnimatorRef ref;}Result;
static bool run(T*t,unsigned op,int32_t input,MarvelOriginalAnimatorRef ref,Result*out){
    MarvelOriginalButtonDisplayMetadataOps d={t,down,active,setactive,vertical,setvertical,order,setorder,defaultorder,dirty};
    MarvelOriginalMenuContextButtonMetadataOps c={t,&d,cown,display,visit,disable,setdisable,flash,setflash};
    MarvelOriginalAnimatedObjectCall a={10,11},b={20,21};
    switch(op){
    case 0:return marvel_original_menu_context_get_active_buttons(&c,&a,&out->active);
    case 1:return marvel_original_menu_context_set_active_buttons(&c,&a,input);
    case 2:return marvel_original_menu_context_get_button_display(&c,&a,&out->ref);
    case 3:return marvel_original_menu_context_get_disable_input(&c,&a,&out->b);
    case 4:return marvel_original_menu_context_set_disable_input(&c,&a,input!=0);
    case 5:return marvel_original_menu_context_get_disable_button_flashing(&c,&a,&out->b);
    case 6:return marvel_original_menu_context_set_disable_button_flashing(&c,&a,input!=0);
    case 7:return marvel_original_button_display_get_is_vertical(&d,&b,&out->b);
    case 8:return marvel_original_button_display_set_is_vertical(&d,&b,input!=0);
    case 9:return marvel_original_button_display_get_override_order(&d,&b,&out->ref);
    case 10:return marvel_original_button_display_set_override_order(&d,&b,ref);
    case 11:return marvel_original_button_display_get_menu_buttons_order(&d,&b,&out->ref);
    }
    return false;
}
int main(void){
    unsigned cases=0;Result r={0};T t={.display=20,.active=INT32_MIN};
    assert(run(&t,0,0,0,&r)&&r.active==INT32_MIN&&!strcmp(t.trace,"Gdqga"));++cases;
    t=(T){.display=20,.active=-5};assert(run(&t,1,-5,0,&r)&&t.active==-5&&t.dirty&&!strcmp(t.trace,"SdqsA!"));++cases;
    for(unsigned n=1;n<=strlen("SdqsA!");++n){t=(T){.display=20,.active=7,.fail=n};assert(!run(&t,1,-5,0,&r)&&t.n==n&&!strncmp(t.trace,"SdqsA!",n));++cases;}
    t=(T){.display=0};assert(!run(&t,0,0,0,&r)&&!strcmp(t.trace,"Gd"));++cases;
    t=(T){.display=20,.wrong_receiver=true};assert(!run(&t,0,0,0,&r)&&!strcmp(t.trace,"Gdq"));++cases;
    t=(T){.display=20,.wrong_visit=true};assert(!run(&t,1,0,0,&r)&&!strcmp(t.trace,"Sdq"));++cases;
    t=(T){0};assert(run(&t,2,0,0,&r)&&r.ref==0&&!strcmp(t.trace,"Bd"));++cases;
    t=(T){.disable=true};assert(run(&t,3,0,0,&r)&&r.b&&!strcmp(t.trace,"Ix"));++cases;
    t=(T){.disable=true};assert(run(&t,4,0,0,&r)&&!t.disable&&!strcmp(t.trace,"iX"));++cases;
    t=(T){.flash=true};assert(run(&t,5,0,0,&r)&&r.b&&!strcmp(t.trace,"Fy"));++cases;
    t=(T){0};assert(run(&t,6,1,0,&r)&&t.flash&&!strcmp(t.trace,"fY"));++cases;
    t=(T){.vertical=true};assert(run(&t,7,0,0,&r)&&r.b&&!strcmp(t.trace,"Vt"));++cases;
    t=(T){.vertical=true};assert(run(&t,8,1,0,&r)&&t.dirty&&!strcmp(t.trace,"vT!"));++cases;
    t=(T){.order=55};assert(run(&t,9,0,0,&r)&&r.ref==55&&!strcmp(t.trace,"Or"));++cases;
    t=(T){.order=55};assert(run(&t,10,0,0,&r)&&!t.order&&t.dirty&&!strcmp(t.trace,"oW!"));++cases;
    t=(T){.static_order=99};assert(run(&t,11,0,0,&r)&&r.ref==99&&!strcmp(t.trace,"MrD"));++cases;
    t=(T){.order=55,.static_order=99};assert(run(&t,11,0,0,&r)&&r.ref==55&&!strcmp(t.trace,"Mrr"));++cases;
    t=(T){.order=55,.second_order=0,.override_second=true,.static_order=99};assert(run(&t,11,0,0,&r)&&!r.ref&&!strcmp(t.trace,"Mrr"));++cases;
    t=(T){0};assert(run(&t,11,0,0,&r)&&!r.ref&&!strcmp(t.trace,"MrD"));++cases;
    for(unsigned n=1;n<=3;++n){t=(T){.order=55,.fail=n};assert(!run(&t,11,0,0,&r)&&t.n==n);++cases;}
    printf("PASS %u original MenuContext/ButtonDisplay retained metadata checks\n",cases);
}
