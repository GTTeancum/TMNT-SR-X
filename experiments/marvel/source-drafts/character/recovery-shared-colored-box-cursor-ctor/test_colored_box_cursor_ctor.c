#include "marvel_original_colored_box_cursor_ctor.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T {char trace[32];unsigned n;int fail;MarvelOriginalPlayerFlashColor colors[2];MarvelOriginalRectangle dimensions;} T;
static void tr(T*t,char ch){assert(t->n+1<sizeof t->trace);t->trace[t->n++]=ch;t->trace[t->n]=0;}
static bool own(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m){T*t=x;assert(a->object==22);if(m==15215)tr(t,'B');if(m==14660)tr(t,'C');return t->fail!=1&&(m==15215||m==14660||m==15203||m==15209||m==15207||m==14651||m==14653||m==14655);}
static bool literal(void*x,const MarvelOriginalAnimatedObjectCall*a,bool transparent,MarvelOriginalPlayerFlashColor*r){T*t=x;(void)a;tr(t,transparent?'T':'W');r->packed=transparent?0x12:0xff123456;return true;}
static bool sc(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelBoxColorField f,MarvelOriginalPlayerFlashColor v){T*t=x;(void)a;tr(t,f==MARVEL_BOX_COLOR?'c':'o');t->colors[f]=v;return true;}
static bool rc(void*x,const MarvelOriginalAnimatedObjectCall*a,int32_t x0,int32_t y0,int32_t w,int32_t h,MarvelOriginalRectangle*r){T*t=x;(void)a;assert(x0==0&&y0==0&&w==20&&h==10);tr(t,'R');*r=(MarvelOriginalRectangle){x0,y0,w,h};return t->fail!=2;}
static bool sd(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalRectangle v){T*t=x;(void)a;tr(t,'d');t->dimensions=v;return true;}
static bool dr(void*x,const MarvelOriginalAnimatedObjectCall*a,bool b){T*t=x;(void)a;assert(b);tr(t,'D');return true;}
static bool cv(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatedObjectCall*v){T*t=x;tr(t,'V');*v=(MarvelOriginalAnimatedObjectCall){a->object,a->source_visit+(t->fail==3?0:1)};return true;}
static bool gc(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelBoxColorField f,MarvelOriginalPlayerFlashColor*r){T*t=x;(void)a;*r=t->colors[f];return true;}
static bool gd(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalRectangle*r){T*t=x;(void)a;*r=t->dimensions;return true;}
static bool bt(void*x,const MarvelOriginalAnimatedObjectCall*a,bool off,float*r){(void)x;(void)a;*r=off?2.f:1.f;return true;}
static bool of(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalVector2*r){(void)x;(void)a;*r=(MarvelOriginalVector2){-2,3};return true;}
int main(void){T t={0};MarvelColoredBoxCursorOps o={NULL,own,literal,sc,rc,sd,dr,cv,gc,gd,bt,of};MarvelOriginalAnimatedObjectCall a={22,5};MarvelOriginalPlayerFlashColor col;MarvelOriginalRectangle rect;MarvelOriginalVector2 v;float f=0;unsigned checks=0;
#define CK(q,s) do{assert((q)&&strcmp(t.trace,(s))==0);++checks;}while(0)
CK(marvel_original_colored_box_ctor_prefix(&o,&t,&a),"BWcRdTo");
CK(marvel_original_colored_box_get_color(&o,&t,&a,15203,&col)&&col.packed==0xff123456&&marvel_original_colored_box_get_color(&o,&t,&a,15209,&col)&&col.packed==0x12,"BWcRdTo");
CK(marvel_original_colored_box_get_dimensions(&o,&t,&a,&rect)&&rect.x==0&&rect.y==0&&rect.width==20&&rect.height==10,"BWcRdTo");
CK(marvel_original_cursor_control_get_blink_time(&o,&t,&a,14651,&f)&&f==1.f&&marvel_original_cursor_control_get_blink_time(&o,&t,&a,14653,&f)&&f==2.f,"BWcRdTo");
CK(marvel_original_cursor_control_get_offset(&o,&t,&a,&v)&&v.x==-2&&v.y==3,"BWcRdTo");
t=(T){0};CK(!marvel_original_colored_box_ctor(&o,&t,&a),"BWcRdTo");
t=(T){0};CK(!marvel_original_cursor_control_ctor(&o,&t,&a),"CDVBWcRdTo");
t=(T){.fail=2};CK(!marvel_original_colored_box_ctor_prefix(&o,&t,&a),"BWcR");
t=(T){.fail=3};CK(!marvel_original_cursor_control_ctor(&o,&t,&a),"CDV");
t=(T){.fail=1};CK(!marvel_original_colored_box_ctor_prefix(&o,&t,&a),"B");
printf("PASS %u ColoredBox/Cursor retained ctor metadata checks\n",checks);return 0;}
