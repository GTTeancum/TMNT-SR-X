#include "marvel_original_menu_object_properties.h"
#include <assert.h>
#include <stdio.h>
typedef struct T {unsigned reads,visits,last;int mode;bool null_panel;} T;
static bool mo(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m){(void)x;return a->object==8&&m>=14050&&m<=14075;}
static bool go(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m){(void)x;return a->object==8&&(m==9384||m==9389);}
static bool bf(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m,bool*r){T*t=x;(void)a;++t->reads;*r=m!=14053;return true;}
static bool rf(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m,MarvelOriginalAnimatorRef*r){T*t=x;(void)a;++t->reads;*r=m==14061?0:987;return true;}
static bool pf(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m,MarvelOriginalVector3*r){T*t=x;(void)a;++t->reads;t->last=m;*r=(MarvelOriginalVector3){m==9384?2.f:4.f,-3.f,0.5f};return true;}
static bool pv(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned request,bool virt,unsigned*m,MarvelOriginalAnimatedObjectCall*v){T*t=x;++t->visits;*m=t->mode==2?999:(virt&&t->mode==1?14065:request);*v=(MarvelOriginalAnimatedObjectCall){a->object+(t->mode==3?1:0),a->source_visit+1};return true;}
static bool po(void*x,const MarvelSelectionPanelCall*a,unsigned m){(void)x;return a->panel==24&&m==1694;}
static bool panel(void*x,const MarvelSelectionPanelCall*a,unsigned m,MarvelOriginalAnimatorRef*r){T*t=x;(void)a;assert(m==1694);++t->reads;*r=t->null_panel?0:8;return true;}
static bool ppv(void*x,const MarvelSelectionPanelCall*a,MarvelOriginalAnimatorRef r,unsigned*m,MarvelOriginalAnimatedObjectCall*v){T*t=x;++t->visits;*m=t->mode==1?14065:9384;*v=(MarvelOriginalAnimatedObjectCall){r,a->source_visit+1};return true;}
static bool zero(void*x,const MarvelSelectionPanelCall*a,MarvelOriginalVector3*r){T*t=x;(void)a;++t->reads;*r=(MarvelOriginalVector3){0,0,0};return true;}
int main(void){T t={0};MarvelMenuObjectMetadataOps menu={.owns_body=mo};MarvelFrontendRetainedOps front={.menu=&menu,.owns_panel=po,.panel_field=panel};MarvelMenuObjectPropertyOps o={&menu,&front,bf,rf,go,pf,pv,ppv,zero};MarvelOriginalAnimatedObjectCall a={8,10};MarvelSelectionPanelCall p={24,100};bool b=false;MarvelOriginalAnimatorRef r=99;MarvelOriginalVector3 v={0};unsigned checks=0;
#define CK(q) do{assert(q);++checks;}while(0)
CK(marvel_original_menu_object_bool_property(&o,&t,&a,14050,&b)&&b&&t.reads==0);
CK(marvel_original_menu_object_bool_property(&o,&t,&a,14057,&b)&&!b&&t.reads==0);
CK(marvel_original_menu_object_bool_property(&o,&t,&a,14051,&b)&&b&&marvel_original_menu_object_bool_property(&o,&t,&a,14053,&b)&&!b&&marvel_original_menu_object_bool_property(&o,&t,&a,14055,&b)&&b&&t.reads==3);
CK(marvel_original_menu_object_ref_property(&o,&t,&a,14059,&r)&&r==987);
CK(marvel_original_menu_object_ref_property(&o,&t,&a,14061,&r)&&r==0);
CK(marvel_original_menu_object_ref_property(&o,&t,&a,14075,&r)&&r==987);
CK(marvel_original_game_object_get_position(&o,&t,&a,9384,&v)&&v.x==2&&v.y==-3&&v.z==0.5f&&t.last==9384);
t=(T){0};CK(marvel_original_menu_object_get_position(&o,&t,&a,14065,&v)&&t.visits==1&&t.last==9384);
t=(T){0};CK(marvel_original_menu_object_get_position(&o,&t,&a,14067,&v)&&t.visits==1&&t.last==9389&&v.x==4);
t=(T){.mode=1};CK(marvel_original_menu_object_get_position(&o,&t,&a,14063,&v)&&t.visits==2&&t.reads==1&&v.x==2);
t=(T){0};CK(marvel_original_menu_object_get_position(&o,&t,&a,14063,&v)&&t.visits==1&&t.reads==1);
t=(T){.mode=2};v.x=98;CK(!marvel_original_menu_object_get_position(&o,&t,&a,14063,&v)&&v.x==98&&t.reads==0);
t=(T){.mode=3};CK(!marvel_original_menu_object_get_position(&o,&t,&a,14065,&v)&&v.x==98&&t.reads==0);
t=(T){.null_panel=true};CK(marvel_original_selection_panel_get_position(&o,&t,&p,&v)&&v.x==0&&v.y==0&&v.z==0&&t.reads==2&&t.visits==0);
t=(T){.mode=1};CK(marvel_original_selection_panel_get_position(&o,&t,&p,&v)&&v.x==2&&t.visits==2&&t.reads==2);
{MarvelMenuObjectPropertyOps bad=o;bad.vector3_zero=NULL;t=(T){.null_panel=true};v.x=98;CK(!marvel_original_selection_panel_get_position(&bad,&t,&p,&v)&&v.x==98);}
printf("PASS %u menu object retained property source checks\n",checks);return 0;}
