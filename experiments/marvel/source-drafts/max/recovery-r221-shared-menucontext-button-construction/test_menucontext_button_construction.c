#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include "marvel_original_menucontext_button_construction.h"
typedef struct T {char trace[64];unsigned n,fail;bool denied,badchild,badchildvisit,badfield,badsetter,badsettervisit;MarvelOriginalAnimatorRef settings,display;int32_t value;bool dirty;MarvelOriginalButtonStyleVec2 res,origin;} T;
static bool hit(T*t,char c){assert(t->n+1<sizeof t->trace);t->trace[t->n++]=c;return t->n!=t->fail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define H(c) (assert(a->object==10&&a->source_visit==11),hit(v,c))
#define D(c) (assert(a->object==20&&a->source_visit==22),hit(v,c))
static bool own(A,unsigned m){assert(m==13895);return H('O');}
static bool prior(A){T*t=v;return H('P')&&!t->denied;}
static bool settings(A,MarvelOriginalAnimatorRef*out){T*t=v;*out=t->settings;return H('E');}
static bool resolution(A,MarvelOriginalAnimatorRef r,MarvelOriginalButtonStyleVec2*out){T*t=v;assert(r==40);*out=t->res;return H('R');}
static bool vec(A,float x,float y,MarvelOriginalButtonStyleVec2*out){assert(x==-9&&y==-9);*out=(MarvelOriginalButtonStyleVec2){x,y};return H('v');}
static bool add(A,MarvelOriginalButtonStyleVec2 p,MarvelOriginalButtonStyleVec2 q,MarvelOriginalButtonStyleVec2*out){T*t=v;assert(p.x==t->res.x&&p.y==t->res.y&&q.x==-9&&q.y==-9);*out=(MarvelOriginalButtonStyleVec2){p.x+q.x,p.y+q.y};return H('a');}
static bool child(A,MarvelOriginalButtonStyleVec2 p,MarvelOriginalAnimatedObjectCall*out){T*t=v;t->origin=p;*out=(MarvelOriginalAnimatedObjectCall){t->badchild?10:20,t->badchildvisit?11:21};return H('C');}
static bool store(A,MarvelOriginalAnimatorRef r){T*t=v;assert(r==20);if(!H('S'))return false;t->display=r;return true;}
static bool field(A,MarvelOriginalAnimatorRef*out){T*t=v;*out=t->badfield?99:t->display;return H('F');}
static bool visit(A,const MarvelOriginalAnimatedObjectCall*c,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatedObjectCall*out){T*t=v;assert(c->object==20&&c->source_visit==21&&r==20);*out=(MarvelOriginalAnimatedObjectCall){t->badsetter?99:r,t->badsettervisit?21:22};return H('V');}
static bool down(A,unsigned m){assert(m==14611);return D('d');}
static bool active(A,int32_t n){T*t=v;if(!D('A'))return false;t->value=n;return true;}
static bool dirty(A,bool n){T*t=v;assert(n);if(!D('!'))return false;t->dirty=n;return true;}
static T fresh(void){return(T){.settings=40,.res={640.25f,480.75f}};}
static bool run(T*t,int32_t b){
    MarvelOriginalButtonDisplayMetadataOps d={.ctx=t,.owns_method=down,.store_active_buttons=active,.store_layout_dirty=dirty};
    MarvelOriginalMenuContextButtonConstructionOps o={t,&d,own,prior,settings,resolution,vec,add,child,store,field,visit};
    return marvel_original_menu_context_button_construction(&o,&(MarvelOriginalAnimatedObjectCall){10,11},b);
}
int main(void){
    unsigned n=0;const char*all="OPERvaCSFVdA!";T t=fresh();
    assert(run(&t,INT32_MIN)&&!strcmp(t.trace,all)&&t.origin.x==631.25f&&t.origin.y==471.75f&&t.display==20&&t.value==INT32_MIN&&t.dirty);++n;
    for(unsigned i=1;i<=strlen(all);++i){t=fresh();t.fail=i;assert(!run(&t,-9)&&t.n==i&&!strncmp(t.trace,all,i)&&!t.dirty);++n;}
    t=fresh();t.res=(MarvelOriginalButtonStyleVec2){-100,3};assert(run(&t,INT32_MAX)&&t.origin.x==-109&&t.origin.y==-6&&t.value==INT32_MAX);++n;
    t=fresh();t.denied=true;assert(!run(&t,0)&&!strcmp(t.trace,"OP"));++n;
    t=fresh();t.settings=0;assert(!run(&t,0)&&!strcmp(t.trace,"OPE"));++n;
    t=fresh();t.badchild=true;assert(!run(&t,0)&&!strcmp(t.trace,"OPERvaC")&&!t.display);++n;
    t=fresh();t.badchildvisit=true;assert(!run(&t,0)&&!strcmp(t.trace,"OPERvaC"));++n;
    t=fresh();t.badfield=true;assert(!run(&t,0)&&!strcmp(t.trace,"OPERvaCSF")&&t.display==20);++n;
    t=fresh();t.badsetter=true;assert(!run(&t,0)&&!strcmp(t.trace,"OPERvaCSFV"));++n;
    t=fresh();t.badsettervisit=true;assert(!run(&t,0)&&!strcmp(t.trace,"OPERvaCSFV"));++n;
    assert(!marvel_original_menu_context_button_construction(NULL,NULL,0));++n;
    printf("PASS %u original MenuContext logical ButtonDisplay construction cases\n",n);
}
