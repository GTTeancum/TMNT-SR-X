#include "marvel_original_text_control_metadata.h"
#include <assert.h>
#include <stdio.h>
static const int textobj=1,formatobj=2,floatobj=3,wrongobj=4;
static MarvelOriginalRepresentativeRef R(const void*p){return (MarvelOriginalRepresentativeRef){p,p?1u:0u};}
typedef struct T {unsigned fail,reads,visits,last;MarvelOriginalRepresentativeRef value;float scale;int32_t n;MarvelOriginalVector2 vec;} T;
static bool fown(void*x,MarvelOriginalRepresentativeRef r,unsigned m){T*t=x;return r.object==&floatobj&&r.lifetime==1&&t->fail!=3&&(m==17377||m==17379||m==17381||m==17383);}
static bool fv(void*x,MarvelOriginalRepresentativeRef r,float*out){T*t=x;(void)r;++t->reads;*out=-7.5f;return true;}
static bool fs(void*x,MarvelOriginalRepresentativeRef r,bool format,MarvelOriginalRepresentativeRef*out){T*t=x;(void)r;++t->reads;*out=format?R(&formatobj):t->value;return true;}
static bool own(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m){T*t=x;return a->object==22&&t->fail!=1&&((m>=14735&&m<=14763)||(m>=14826&&m<=14856));}
static bool rf(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m,MarvelOriginalRepresentativeRef*r){T*t=x;(void)a;t->last=m;*r=t->value;return true;}
static bool inf(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m,int32_t*r){T*t=x;(void)a;t->last=m;*r=t->n;return true;}
static bool ff(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m,float*r){T*t=x;(void)a;t->last=m;*r=t->scale;return true;}
static bool vf(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m,MarvelOriginalVector2*r){T*t=x;(void)a;t->last=m;*r=t->vec;return true;}
static bool bf(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m,bool*r){T*t=x;(void)a;t->last=m;*r=true;return true;}
static bool field(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalRepresentativeRef*r){T*t=x;(void)a;*r=t->fail==2?R(NULL):R(&floatobj);return true;}
static bool visit(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalRepresentativeRef r,unsigned m,MarvelOriginalRepresentativeRef*v){T*t=x;(void)a;assert(m==17377||m==17379);++t->visits;*v=t->fail==4?R(&wrongobj):r;return true;}
static bool sr(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m,MarvelOriginalRepresentativeRef r){T*t=x;(void)a;t->last=m;t->value=r;return true;}
static bool si(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m,int32_t n){T*t=x;(void)a;t->last=m;t->n=n;return true;}
static bool sf(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m,float v){T*t=x;(void)a;t->last=m;t->scale=v;return true;}
static bool sv(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m,MarvelOriginalVector2 v){T*t=x;(void)a;t->last=m;t->vec=v;return true;}
int main(void){T t={.value=R(&textobj),.n=-8,.scale=-3,.vec={-1,2}};MarvelFloatStringMetadataOps s={&t,fown,fv,fs};MarvelTextControlMetadataOps o={&s,own,rf,inf,ff,vf,bf,field,visit,sr,si,sf,sv};MarvelOriginalAnimatedObjectCall a={22,5};MarvelOriginalRepresentativeRef r;float f=0;int32_t n=0;MarvelOriginalVector2 v;bool b=false;unsigned checks=0;
#define CK(q) do{assert(q);++checks;}while(0)
CK(marvel_original_float_string_get_value(&s,R(&floatobj),&f)&&f==-7.5f);
CK(marvel_original_float_string_get_string(&s,R(&floatobj),17379,&r)&&r.object==&textobj&&marvel_original_float_string_get_string(&s,R(&floatobj),17383,&r)&&r.object==&textobj&&marvel_original_float_string_get_string(&s,R(&floatobj),17381,&r)&&r.object==&formatobj);
CK(marvel_original_text_control_get_float(&o,&t,&a,14757,&f)&&f==-7.5f&&t.visits==1);
CK(marvel_original_text_control_get_ref(&o,&t,&a,14759,&r)&&r.object==&textobj&&t.visits==2);
t.fail=2;f=99;CK(!marvel_original_text_control_get_float(&o,&t,&a,14757,&f)&&f==99&&t.visits==2);
t.fail=4;CK(!marvel_original_text_control_get_float(&o,&t,&a,14757,&f)&&f==99&&t.visits==3);
t.fail=3;CK(!marvel_original_text_control_get_float(&o,&t,&a,14757,&f)&&f==99&&t.visits==4);
t.fail=0;t.value=R(NULL);CK(marvel_original_text_control_get_ref(&o,&t,&a,14826,&r)&&!r.object&&!r.lifetime&&t.last==14826&&marvel_original_text_control_get_ref(&o,&t,&a,14759,&r)&&!r.object&&!r.lifetime);
CK(marvel_original_text_control_get_int(&o,&t,&a,14854,&n)&&n==-8&&t.last==14854&&marvel_original_text_control_get_int(&o,&t,&a,14737,&n)&&n==-8);
CK(marvel_original_text_control_get_float(&o,&t,&a,14763,&f)&&f==-3&&marvel_original_text_control_get_vec2(&o,&t,&a,14846,&v)&&v.x==-1&&v.y==2);
CK(marvel_original_text_control_get_keep_safe_frame(&o,&t,&a,&b)&&b);
CK(marvel_original_menu_text_set_override_string(&o,&t,&a,R(NULL))&&t.last==14851&&!t.value.object);
CK(marvel_original_menu_text_set_int(&o,&t,&a,14829,17)&&t.n==17&&t.last==14829&&marvel_original_menu_text_set_int(&o,&t,&a,14843,-7)&&t.n==-7&&t.last==14843);
CK(marvel_original_menu_text_set_scale(&o,&t,&a,1.f)&&t.last==14837&&t.scale==1.f);
CK(marvel_original_menu_text_set_shadow_offset(&o,&t,&a,(MarvelOriginalVector2){0,0})&&t.last==14847&&t.vec.x==0&&t.vec.y==0);
r=R(&wrongobj);CK(!marvel_original_text_control_get_ref(&o,&t,&a,14853,&r)&&r.object==&wrongobj);
printf("PASS %u text control retained metadata checks\n",checks);return 0;}
