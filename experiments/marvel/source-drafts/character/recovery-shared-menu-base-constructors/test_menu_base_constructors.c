#include "marvel_original_menu_base_constructors.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T {char trace[48];unsigned n;int fail;} T;
static void add(T*t,char ch){assert(t->n+1<sizeof t->trace);t->trace[t->n++]=ch;t->trace[t->n]=0;}
static bool own(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m){T*t=x;assert(a->object==42);if(t->fail==1)return false;switch(m){case 14002:add(t,'G');break;case 14049:add(t,'M');break;case 15217:add(t,'R');break;case 14417:add(t,'S');break;default:return false;}return true;}
static bool nl(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelMenuCtorListKind k,MarvelOriginalAnimatorRef*r){T*t=x;(void)a;add(t,k==MARVEL_MENU_CTOR_OBJECT_LIST?'L':'D');*r=t->fail==2?0:k==MARVEL_MENU_CTOR_OBJECT_LIST?111:222;return true;}
static bool sl(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelMenuCtorListKind k,MarvelOriginalAnimatorRef r){T*t=x;(void)a;assert(r==(k==MARVEL_MENU_CTOR_OBJECT_LIST?111u:222u));add(t,k==MARVEL_MENU_CTOR_OBJECT_LIST?'l':'d');return t->fail!=3;}
static bool vis(void*x,const MarvelOriginalAnimatedObjectCall*a,bool b){T*t=x;(void)a;assert(b);add(t,'V');return true;}
static bool zero(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalVector2*v){T*t=x;(void)a;add(t,'Z');*v=(MarvelOriginalVector2){0,0};return true;}
static bool offset(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalVector2 v){T*t=x;(void)a;assert(v.x==0&&v.y==0);add(t,'O');return true;}
static bool empty(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*r){T*t=x;(void)a;add(t,'E');*r=333;return true;}
static bool path(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r){T*t=x;(void)a;assert(r==333);add(t,'P');return true;}
static bool visit(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatedObjectCall*v){T*t=x;add(t,'C');*v=(MarvelOriginalAnimatedObjectCall){a->object,a->source_visit+(t->fail==4?0:1)};return true;}
static bool base(void*x,const MarvelOriginalAnimatedObjectCall*a){T*t=x;assert(a->object==42);add(t,'B');return false;}
static bool sys(void*x,const MarvelOriginalAnimatedObjectCall*a){T*t=x;assert(a->object==42);add(t,'Y');return false;}
int main(void){T t={0};MarvelMenuBaseConstructorOps o={own,nl,sl,vis,zero,offset,empty,path,visit,base,sys};MarvelOriginalAnimatedObjectCall a={42,5};unsigned checks=0;
#define CK(q,s) do{assert((q)&&strcmp(t.trace,(s))==0);++checks;}while(0)
CK(marvel_original_game_menu_ctor_prefix(&o,&t,&a),"GLl");
t=(T){0};CK(!marvel_original_game_menu_ctor(&o,&t,&a),"GLlY");
t=(T){0};CK(marvel_original_menu_object_ctor_prefix(&o,&t,&a),"MVZODd");
t=(T){0};CK(!marvel_original_menu_object_ctor(&o,&t,&a),"MVZODdB");
t=(T){0};CK(!marvel_original_group_control_ctor(&o,&t,&a),"RCMVZODdB");
t=(T){0};CK(!marvel_original_submenu_control_ctor(&o,&t,&a),"SEPCMVZODdB");
t=(T){.fail=1};CK(!marvel_original_menu_object_ctor(&o,&t,&a),"");
t=(T){.fail=2};CK(!marvel_original_game_menu_ctor(&o,&t,&a),"GL");
t=(T){.fail=3};CK(!marvel_original_menu_object_ctor(&o,&t,&a),"MVZODd");
t=(T){.fail=4};CK(!marvel_original_submenu_control_ctor(&o,&t,&a),"SEPC");
t=(T){0};{MarvelMenuBaseConstructorOps bad=o;bad.store_submenu_path=NULL;CK(!marvel_original_submenu_control_ctor(&bad,&t,&a),"SE");}
printf("PASS %u bounded menu constructor order/negative gates\n",checks);return 0;}
