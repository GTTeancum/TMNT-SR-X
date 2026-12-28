#include "marvel_original_animated_control_constructor.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T {char trace[32];unsigned n,fail,visits;MarvelAnimatedControlColor color,animcolor;float scale;} T;
static void add(T*t,char c){assert(t->n+1<sizeof t->trace);t->trace[t->n++]=c;t->trace[t->n]=0;}
static bool own(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m){T*t=x;assert(a->object==25);if(t->fail==1)return false;switch(m){case 15116:add(t,'C');break;case 15119:add(t,'g');break;case 15120:add(t,'s');break;case 15127:add(t,'q');break;case 15128:add(t,'Q');break;default:return false;}return true;}
static bool white(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelAnimatedControlColor*r){T*t=x;(void)a;add(t,'W');r->packed=0xff123456;return true;}
static bool gc(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelAnimatedControlColor*r){T*t=x;(void)a;add(t,'c');*r=t->color;return true;}
static bool sc(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelAnimatedControlColor r){T*t=x;(void)a;add(t,'F');t->color=r;return true;}
static bool gs(void*x,const MarvelOriginalAnimatedObjectCall*a,float*r){T*t=x;(void)a;add(t,'r');*r=t->scale;return true;}
static bool ss(void*x,const MarvelOriginalAnimatedObjectCall*a,float r){T*t=x;(void)a;add(t,'R');t->scale=r;return true;}
static bool na(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorCall*v){T*t=x;add(t,'A');*v=(MarvelOriginalAnimatorCall){t->fail==2?a->object:44,a->source_visit+1};return true;}
static bool mv(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m,MarvelOriginalAnimatedObjectCall*v){T*t=x;assert(m==15117);add(t,'V');*v=(MarvelOriginalAnimatedObjectCall){a->object+(t->fail==3),a->source_visit+1};return true;}
static bool ma(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m){T*t=x;assert(a->object==25&&m==15117);add(t,'I');return true;}
static bool af(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*r){T*t=x;(void)a;add(t,'i');*r=t->fail==4?0:44;return true;}
static bool av(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,unsigned*m,MarvelOriginalAnimatorCall*v){T*t=x;add(t,'B');*m=t->fail==5?999:16824;*v=(MarvelOriginalAnimatorCall){r,a->source_visit+(t->fail==6?1:2)};return true;}
static bool ao(void*x,const MarvelOriginalAnimatorCall*a,unsigned m){T*t=x;assert(a->animator==44&&m==16824);add(t,'O');return true;}
static bool ac(void*x,const MarvelOriginalAnimatorCall*a,MarvelAnimatedControlColor r){T*t=x;(void)a;add(t,'f');t->animcolor=r;return true;}
int main(void){T t={0};MarvelMenuObjectMetadataOps md={.owns_body=ma,.animator_field=af};MarvelAnimatedControlCtorOps o={.metadata=&md,.owns_body=own,.color_white=white,.color_field=gc,.store_color_field=sc,.scale_field=gs,.store_scale_field=ss,.new_animator=na,.control_visit=mv,.animator_color_visit=av,.owns_animator_method=ao,.store_animator_color=ac};MarvelOriginalAnimatedObjectCall a={25,10};MarvelAnimatedControlColor val={0xaabbccdd},out={0};float f=0;unsigned checks=0;
#define CK(q,s) do{assert((q)&&strcmp(t.trace,(s))==0);++checks;}while(0)
CK(!marvel_original_animated_control_ctor_prefix(&o,&t,&a)&&t.color.packed==0xff123456,"CWFA");
t=(T){.fail=2};CK(!marvel_original_animated_control_ctor(&o,&t,&a),"CWFA");
t=(T){.fail=1};CK(!marvel_original_animated_control_ctor(&o,&t,&a),"");
t=(T){.color=val};CK(marvel_original_animated_control_get_start_color(&o,&t,&a,&out)&&out.packed==val.packed,"gc");
t=(T){0};CK(marvel_original_animated_control_set_start_color(&o,&t,&a,val)&&t.color.packed==val.packed&&t.animcolor.packed==val.packed,"sFVIiBOf");
t=(T){.fail=3};CK(!marvel_original_animated_control_set_start_color(&o,&t,&a,val)&&t.color.packed==val.packed,"sFV");
t=(T){.fail=4};CK(!marvel_original_animated_control_set_start_color(&o,&t,&a,val),"sFVIi");
t=(T){.fail=5};CK(!marvel_original_animated_control_set_start_color(&o,&t,&a,val),"sFVIiB");
t=(T){.fail=6};CK(!marvel_original_animated_control_set_start_color(&o,&t,&a,val),"sFVIiB");
t=(T){.scale=-2.f};CK(marvel_original_animated_control_get_scale(&o,&t,&a,&f)&&f==-2.f,"qr");
t=(T){0};CK(marvel_original_animated_control_set_scale(&o,&t,&a,3.f)&&t.scale==3.f,"QR");
t=(T){.fail=1};f=99;CK(!marvel_original_animated_control_get_scale(&o,&t,&a,&f)&&f==99,"");
printf("PASS %u animated control retained fields/ctor boundary checks\n",checks);return 0;}
