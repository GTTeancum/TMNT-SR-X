#include "marvel_original_menu_object_lookup.h"
#include <assert.h>
#include <stdio.h>
typedef struct E {MarvelOriginalAnimatorRef list;int index;bool live;} E;
typedef struct T {E e[32];unsigned creates,disposes,menureads,names,casts,nextvisit;int fail;bool submenu_null;} T;
static bool own(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m){(void)x;if(m==14003||m==14007||m==14010||m==14029)return a->object==10;if(m==14414)return a->object==20;return a->object>=1&&a->object<=5&&(m==9408||m==9430||m==9559||m==9560);}
static bool ref(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m,MarvelOriginalAnimatorRef*r){T*t=x;switch(m){case 14003:*r=0;return true;case 14010:*r=99;return true;case 9408:++t->names;*r=100+a->object;return true;case 9430:*r=200+a->object;return true;default:return false;}}
static bool bf(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m,bool*r){(void)x;(void)a;assert(m==14007);*r=true;return true;}
static bool sub(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*r){T*t=x;(void)a;++t->menureads;*r=t->submenu_null?0:10;return true;}
static bool visit(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,unsigned request,bool virt,unsigned*m,MarvelOriginalAnimatedObjectCall*v){T*t=x;if(request==9560)assert(!virt&&r==a->object);if(request==9408||request==9430||request==9559)assert(virt);*m=t->fail==1&&request==9559?999:request;*v=(MarvelOriginalAnimatedObjectCall){r,1000+(++t->nextvisit)};return true;}
static bool en(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef l,bool menu,MarvelOriginalAnimatorRef*r){T*t=x;(void)a;assert(menu==(l==99));assert(t->creates<31);*r=++t->creates;t->e[*r]=(E){l,-1,true};return true;}
static int length(MarvelOriginalAnimatorRef l){return l==99?2:l==201?2:l==203?1:0;}
static bool next(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef e,bool*r){T*t=x;(void)a;assert(t->e[e].live);++t->e[e].index;*r=t->e[e].index<length(t->e[e].list);return true;}
static bool current(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef e,MarvelOriginalAnimatorRef*r){T*t=x;E*v=&t->e[e];(void)a;assert(v->live);*r=v->list==99?1+v->index:v->list==201?3+v->index:5;return true;}
static bool dispose(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef e){T*t=x;(void)a;assert(t->e[e].live);t->e[e].live=false;++t->disposes;return t->fail!=3;}
static bool equal(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef l,MarvelOriginalAnimatorRef r,bool*b){(void)x;(void)a;*b=l==r;return true;}
static bool cast(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r){T*t=x;(void)a;++t->casts;return !(t->fail==2&&r==5);}
int main(void){T t={0};MarvelMenuLookupOps o={own,ref,bf,sub,visit,en,next,current,dispose,equal,cast};MarvelOriginalAnimatedObjectCall game={10,1},sm={20,2},obj={1,3};MarvelOriginalAnimatorRef r=99;bool b=false;unsigned checks=0;
#define CK(q) do{assert(q);++checks;}while(0)
CK(marvel_original_menu_lookup_get_ref(&o,&t,&game,14003,&r)&&r==0);
CK(marvel_original_menu_lookup_get_ref(&o,&t,&game,14010,&r)&&r==99);
CK(marvel_original_game_menu_get_just_switched_focus(&o,&t,&game,&b)&&b);
t=(T){0};CK(marvel_original_game_menu_get_object_by_name(&o,&t,&game,101,&r)&&r==1&&t.names==1&&t.creates==1&&t.disposes==1&&t.casts==0);
t=(T){0};CK(marvel_original_game_menu_get_object_by_name(&o,&t,&game,105,&r)&&r==5&&t.names==3&&t.creates==3&&t.disposes==3&&t.casts==2);
t=(T){0};CK(marvel_original_game_menu_get_object_by_name(&o,&t,&game,999,&r)&&r==0&&t.creates==6&&t.disposes==6&&t.names==5);
t=(T){0};CK(marvel_original_game_object_get_child_object(&o,&t,&obj,105,&r)&&r==5&&t.creates==2&&t.disposes==2&&t.casts==1);
t=(T){.submenu_null=true};CK(marvel_original_submenu_get_object_by_name(&o,&t,&sm,101,&r)&&r==0&&t.menureads==1&&t.creates==0);
t=(T){0};CK(marvel_original_submenu_get_object_by_name(&o,&t,&sm,105,&r)&&r==5&&t.menureads==2&&t.creates==3&&t.disposes==3);
t=(T){.fail=1};r=999;CK(!marvel_original_game_menu_get_object_by_name(&o,&t,&game,105,&r)&&r==999&&t.creates==1&&t.disposes==1);
t=(T){.fail=2};CK(!marvel_original_game_menu_get_object_by_name(&o,&t,&game,105,&r)&&r==999&&t.creates==3&&t.disposes==3);
t=(T){.fail=3};CK(!marvel_original_game_menu_get_object_by_name(&o,&t,&game,101,&r)&&r==999&&t.disposes==1);
printf("PASS %u retained menu lookup source checks\n",checks);return 0;}
