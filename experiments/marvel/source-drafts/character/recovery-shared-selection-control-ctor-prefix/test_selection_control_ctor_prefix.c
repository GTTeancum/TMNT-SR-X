#include "marvel_original_selection_control_ctor_prefix.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T {char trace[64];unsigned n,ctorcalls,stores,fail;MarvelOriginalAnimatorCall current;} T;
static void tr(T*t,char ch){assert(t->n+1<sizeof t->trace);t->trace[t->n++]=ch;t->trace[t->n]=0;}
static bool ac(T*t,const MarvelOriginalAnimatorCall*a){assert(a->animator==t->current.animator&&a->source_visit==t->current.source_visit);++t->ctorcalls;return true;}
static bool ao(void*x,const MarvelOriginalAnimatorCall*a,unsigned m){T*t=x;assert(m==16808);return ac(t,a)&&!(t->fail==4&&a->animator==102);}
static bool a0(void*x,const MarvelOriginalAnimatorCall*a){return ac(x,a);}
static bool ab(void*x,const MarvelOriginalAnimatorCall*a,bool b){(void)b;return ac(x,a);}
static bool af(void*x,const MarvelOriginalAnimatorCall*a,float f){(void)f;return ac(x,a);}
static bool ar(void*x,const MarvelOriginalAnimatorCall*a,MarvelOriginalAnimatorRef r){(void)r;return ac(x,a);}
static bool ae(void*x,const MarvelOriginalAnimatorCall*a,MarvelOriginalAnimatorRef*r){*r=999;return ac(x,a);}
static bool own(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m){T*t=x;assert(a->object==33&&m==15327);tr(t,'X');return t->fail!=1;}
static bool na(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelSelectionCtorAnimator f,MarvelOriginalAnimatorCall*v){T*t=x;tr(t,(char)('a'+f));*v=(MarvelOriginalAnimatorCall){100+f,200+f};if(t->fail==2&&f==1)v->animator=100;if(t->fail==3&&f==1)v->source_visit=a->source_visit;t->current=*v;return true;}
static bool sa(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelSelectionCtorAnimator f,MarvelOriginalAnimatorRef r){T*t=x;(void)a;assert(r==100+(unsigned)f);tr(t,(char)('A'+f));++t->stores;return true;}
static bool vz(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelSelectionCtorVector f,MarvelOriginalVector2*v){T*t=x;(void)a;(void)f;tr(t,'v');*v=(MarvelOriginalVector2){0,0};return true;}
static bool vs(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelSelectionCtorVector f,MarvelOriginalVector2 v){T*t=x;(void)a;assert(v.x==0&&v.y==0);tr(t,(char)('x'+f));return t->fail!=5;}
static bool pe(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelSelectionCtorPath f,MarvelOriginalAnimatorRef*r){T*t=x;(void)a;(void)f;tr(t,'p');*r=999;return true;}
static bool ps(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelSelectionCtorPath f,MarvelOriginalAnimatorRef r){T*t=x;(void)a;assert(r==999);tr(t,(char)('P'+f));return true;}
static bool nl(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelSelectionCtorList f,MarvelOriginalAnimatorRef*r){T*t=x;(void)a;tr(t,'l');*r=t->fail==6&&f==1?700:700+f;return true;}
static bool sl(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelSelectionCtorList f,MarvelOriginalAnimatorRef r){T*t=x;(void)a;assert(r==700+(unsigned)f);tr(t,(char)('L'+f));return true;}
static bool ol(void*x,const MarvelOriginalAnimatedObjectCall*a,int32_t n){T*t=x;(void)a;assert(n==1);tr(t,'O');return true;}
static bool ready(void*x,const MarvelOriginalAnimatedObjectCall*a,bool b){T*t=x;(void)a;assert(b);tr(t,'R');return t->fail!=7;}
int main(void){T t={0};MarvelOriginalAnimatorQueryOps q={.ctx=&t,.interned_empty_string=ae};MarvelOriginalAnimatorPlayOps p={.ctx=&t,.query=&q,.set_play_speed=af,.set_visible=ab,.set_has_just_changed_frame=ab,.set_delay=af,.set_finished=ab};MarvelOriginalAnimatorSetterOps s={.ctx=&t,.play=&p};MarvelOriginalAnimatorDataLifecycleOps l={.ctx=&t,.setter=&s,.set_horizontal_flipped=ab,.set_vertical_flipped=ab,.set_anim_color_white=a0,.store_animation_data=ar,.set_scale=af};MarvelOriginalAnimatorPathOps path={.ctx=&t,.store_animation_set_path=ar};MarvelOriginalAnimatorConstructorOps anim={.ctx=&t,.lifecycle=&l,.path=&path,.owns_body=ao,.store_blink_original_color_white=a0,.store_enable_animation_messages=ab,.system_object_ctor=a0,.set_position2d_zero=a0,.set_is_blinking=ab,.set_visible_on_screen=ab,.set_audible_on_screen=ab,.set_align_screen=ab,.set_override_texture=ar};MarvelSelectionControlCtorPrefixOps o={&anim,own,na,sa,vz,vs,pe,ps,nl,sl,ol,ready};MarvelOriginalAnimatedObjectCall a={33,10};unsigned checks=0;
#define CK(q,s) do{assert((q)&&strcmp(t.trace,(s))==0);++checks;}while(0)
CK(marvel_original_selection_control_ctor_prefix(&o,&t,&a)&&t.stores==4&&t.ctorcalls==88,"XaAbBvxvycCdDpPpQvzlLlMORX");
t=(T){.fail=1};CK(!marvel_original_selection_control_ctor_prefix(&o,&t,&a)&&t.ctorcalls==0,"X");
t=(T){.fail=2};CK(!marvel_original_selection_control_ctor_prefix(&o,&t,&a)&&t.stores==1&&t.ctorcalls==22,"XaAb");
t=(T){.fail=3};CK(!marvel_original_selection_control_ctor_prefix(&o,&t,&a)&&t.stores==1,"XaAb");
t=(T){.fail=4};CK(!marvel_original_selection_control_ctor_prefix(&o,&t,&a)&&t.stores==2&&t.ctorcalls==45,"XaAbBvxvyc");
t=(T){.fail=5};CK(!marvel_original_selection_control_ctor_prefix(&o,&t,&a)&&t.stores==2,"XaAbBvx");
t=(T){.fail=6};CK(!marvel_original_selection_control_ctor_prefix(&o,&t,&a)&&t.stores==4,"XaAbBvxvycCdDpPpQvzlLl");
t=(T){.fail=7};CK(!marvel_original_selection_control_ctor_prefix(&o,&t,&a),"XaAbBvxvycCdDpPpQvzlLlMOR");
printf("PASS %u SelectionMenuControl bounded ctor checks\n",checks);return 0;}
