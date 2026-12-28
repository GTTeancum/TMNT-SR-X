#include "marvel_original_selection_control_metadata.h"
#include <assert.h>
#include <stdio.h>
typedef struct T {unsigned read,visits,pathreads;unsigned fail;MarvelOriginalAnimatorRef arrow,path;} T;
static bool owns(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m){(void)x;return a->object==1&&(m==14405||m==14407||(m>=15330&&m<=15389));}
static bool bm(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m){(void)x;return a->object==1&&m==14051;}
static bool bf(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m,bool*r){T*t=x;(void)a;++t->read;*r=m!=15344&&m!=15346;return true;}
static bool nf(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m,int32_t*r){T*t=x;(void)a;(void)m;++t->read;*r=-23;return true;}
static bool rf(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m,MarvelOriginalAnimatorRef*r){T*t=x;(void)a;++t->read;*r=m==14407?0:46;return true;}
static bool mv(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatedObjectCall*v){T*t=x;++t->visits;*v=(MarvelOriginalAnimatedObjectCall){a->object+(t->fail==1),a->source_visit+1};return true;}
static bool af(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*r){T*t=x;(void)a;++t->read;*r=t->arrow;return true;}
static bool av(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,unsigned*m,MarvelOriginalAnimatorCall*v){T*t=x;++t->visits;*m=t->fail==2?999:16841;*v=(MarvelOriginalAnimatorCall){r+(t->fail==3),a->source_visit+1};return true;}
static bool ao(void*x,const MarvelOriginalAnimatorCall*a,unsigned m){T*t=x;return a->animator==t->arrow&&m==16841;}
static bool ap(void*x,const MarvelOriginalAnimatorCall*a,MarvelOriginalAnimatorRef*r){T*t=x;(void)a;++t->pathreads;*r=t->path;return true;}
int main(void){T t={.arrow=10,.path=15};MarvelMenuObjectMetadataOps mo={.owns_body=bm};MarvelMenuObjectPropertyOps mp={.menu=&mo,.bool_field=bf};MarvelOriginalAnimatorSetterOps as={.ctx=&t,.owns_body=ao,.animation_set_path=ap};MarvelSelectionControlMetadataOps o={&mp,&as,owns,bf,nf,rf,mv,af,av};MarvelOriginalAnimatedObjectCall a={1,40};bool b=false;int32_t n=0;MarvelOriginalAnimatorRef r=0;unsigned checks=0;
#define CK(q) do{assert(q);++checks;}while(0)
CK(marvel_original_selection_control_get_bool(&o,&t,&a,15332,&b)&&b);
CK(marvel_original_selection_control_get_bool(&o,&t,&a,15344,&b)&&!b&&marvel_original_selection_control_get_bool(&o,&t,&a,15346,&b)&&!b&&marvel_original_selection_control_get_bool(&o,&t,&a,15368,&b)&&b);
CK(marvel_original_selection_control_get_bool(&o,&t,&a,15336,&b)&&b&&t.visits==1);
t.fail=1;CK(!marvel_original_selection_control_get_bool(&o,&t,&a,15336,&b)&&b);t.fail=0;
CK(marvel_original_selection_control_get_int(&o,&t,&a,15330,&n)&&n==-23&&marvel_original_selection_control_get_int(&o,&t,&a,15340,&n)&&n==-23);
CK(marvel_original_selection_control_get_int(&o,&t,&a,15342,&n)&&n==-23&&marvel_original_selection_control_get_int(&o,&t,&a,15378,&n)&&n==-23);
CK(marvel_original_selection_control_get_ref(&o,&t,&a,14405,&r)&&r==46);
CK(marvel_original_selection_control_get_ref(&o,&t,&a,14407,&r)&&r==0);
CK(marvel_original_selection_control_get_ref(&o,&t,&a,15385,&r)&&r==46&&marvel_original_selection_control_get_ref(&o,&t,&a,15389,&r)&&r==46);
CK(marvel_original_selection_control_get_ref(&o,&t,&a,15387,&r)&&r==15&&t.pathreads==1);
t.path=0;CK(marvel_original_selection_control_get_ref(&o,&t,&a,15387,&r)&&r==0&&t.pathreads==2);
t.arrow=0;r=55;CK(!marvel_original_selection_control_get_ref(&o,&t,&a,15387,&r)&&r==55&&t.pathreads==2);
t.arrow=10;t.fail=2;CK(!marvel_original_selection_control_get_ref(&o,&t,&a,15387,&r)&&r==55&&t.pathreads==2);
t.fail=3;CK(!marvel_original_selection_control_get_ref(&o,&t,&a,15387,&r)&&r==55&&t.pathreads==2);
CK(!marvel_original_selection_control_get_ref(&o,&t,&a,15380,&r)&&r==55);
printf("PASS %u selection control retained metadata checks\n",checks);return 0;}
