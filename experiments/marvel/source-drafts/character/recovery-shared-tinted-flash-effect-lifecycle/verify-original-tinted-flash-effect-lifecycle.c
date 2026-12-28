#include "marvel_original_tinted_flash_effect_lifecycle.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalAnimatorRef R;typedef MarvelOriginalTintedFlashCall A;
#define DONE MARVEL_COMPONENT_COMPLETE
#define INC MARVEL_COMPONENT_INCOMPLETE
#define NS MARVEL_COMPONENT_NOT_STARTED
typedef struct F{char trace[64],fail;unsigned n;bool own,editor,bad_child,null_data,active,interruptible,color_present;R shader,data,animation;float timer;MarvelTintedFlashKind kind;}F;
static bool st(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->fail!=c;}
static bool own(void*c,const A*a,MarvelTintedFlashEffectMethod m){F*f=c;if(!f->own||a->fx!=10||a->kind!=f->kind)return false;char ch='?';switch(m){case MARVEL_TINTED_FLASH_INDEXED_CTOR:case MARVEL_TINTED_FLASH_STANDARD_CTOR:assert(m==(f->kind==MARVEL_TINTED_FLASH_INDEXED?17903:17943));ch='D';break;case MARVEL_TINTED_FLASH_GENERIC_CTOR:ch='G';break;case MARVEL_TINTED_FLASH_EFFECT_INIT:ch='I';break;case MARVEL_TINTED_FLASH_EFFECT_UNINIT:ch='U';break;case MARVEL_TINTED_FLASH_EFFECT_RESET:ch='R';break;case MARVEL_TINTED_FLASH_EFFECT_STOP:ch='T';break;}return st(f,ch);}
static bool child(void*c,const A*a,MarvelTintedFlashEffectMethod m,A*v){F*f=c;assert(m==MARVEL_TINTED_FLASH_GENERIC_CTOR||m==MARVEL_TINTED_FLASH_EFFECT_STOP);*v=(A){a->fx,f->bad_child?a->source_visit:101,a->kind};return st(f,'v');}
static bool object(void*c,const A*a){F*f=c;assert(a->source_visit==101);return st(f,'O');}
static bool context(void*c,const A*a,R*r){F*f=c;(void)a;*r=20;return st(f,'M');}
static bool editor(void*c,const A*a,R r,bool*b){F*f=c;(void)a;*b=f->editor;return r==20&&st(f,'e');}
static bool store_shader(void*c,const A*a,R r){F*f=c;(void)a;if(!st(f,'S'))return false;f->shader=r;return true;}
static bool shader(void*c,const A*a,R*r){F*f=c;(void)a;*r=f->shader;return st(f,'s');}
static bool create(void*c,const A*a,R r,R*d){F*f=c;(void)a;assert(r==f->shader);*d=f->null_data?0:31;return st(f,'C')&&r!=0;}
static bool data(void*c,const A*a,R r){F*f=c;assert(a->kind==f->kind);if(!st(f,'d'))return false;f->data=r;return true;}
static bool shader_default(void*c,const A*a){F*f=c;(void)a;if(!st(f,'z'))return false;f->shader=0;return true;}
static bool data_default(void*c,const A*a){F*f=c;(void)a;if(!st(f,'Z'))return false;f->data=0;return true;}
static bool interruptible(void*c,const A*a,bool b){F*f=c;(void)a;if(!st(f,'i'))return false;f->interruptible=b;return b;}
static bool active(void*c,const A*a,bool b){F*f=c;(void)a;if(!st(f,'a'))return false;f->active=b;return !b;}
static bool animation(void*c,const A*a,R r){F*f=c;(void)a;if(!st(f,'n'))return false;f->animation=r;return !r;}
static bool color_default(void*c,const A*a){F*f=c;(void)a;if(!st(f,'c'))return false;f->color_present=false;return true;}
static bool timer(void*c,const A*a,float t){F*f=c;(void)a;if(!st(f,'t'))return false;f->timer=t;return t==0;}
static F fresh(void){F f={0};f.own=true;f.shader=21;f.data=22;f.animation=41;f.color_present=f.active=true;f.timer=4.0f;return f;}
static MarvelComponentStatus run(F*f,MarvelTintedFlashEffectMethod m,R shader_arg){MarvelTintedFlashEffectOps o={own,child,object,context,editor,store_shader,shader,create,data,shader_default,data_default,interruptible,active,animation,color_default,timer};const A a={10,100,f->kind};if(m==MARVEL_TINTED_FLASH_INDEXED_CTOR||m==MARVEL_TINTED_FLASH_STANDARD_CTOR)return marvel_original_tinted_flash_effect_ctor(&o,f,&a,shader_arg);return marvel_original_tinted_flash_effect_lifecycle(&o,f,&a,m);}
#define CK(m,arg,w,t) do{MarvelComponentStatus r=run(&f,m,arg);if(r!=(w)||strcmp(f.trace,(t)))fprintf(stderr,"actual %s %d expected %s %d\n",f.trace,(int)r,(t),(int)(w));assert(r==(w)&&!strcmp(f.trace,(t)));++count;}while(0)
int main(void){unsigned count=0;F f=fresh();CK(MARVEL_TINTED_FLASH_INDEXED_CTOR,50,DONE,"DvGOMeS");assert(f.shader==50&&f.data==22);
 f=fresh();f.kind=MARVEL_TINTED_FLASH_STANDARD;f.editor=true;CK(MARVEL_TINTED_FLASH_STANDARD_CTOR,0,DONE,"DvGOMeS");assert(!f.shader);
 f=fresh();f.bad_child=true;CK(MARVEL_TINTED_FLASH_INDEXED_CTOR,50,INC,"Dv");
 f=fresh();CK(MARVEL_TINTED_FLASH_EFFECT_INIT,0,DONE,"IMesCd");assert(f.data==31);
 f=fresh();f.editor=true;CK(MARVEL_TINTED_FLASH_EFFECT_INIT,0,DONE,"IMe");assert(f.data==22);
 f=fresh();f.shader=0;CK(MARVEL_TINTED_FLASH_EFFECT_INIT,0,INC,"IMesC");assert(f.data==22);
 f=fresh();f.null_data=true;CK(MARVEL_TINTED_FLASH_EFFECT_INIT,0,DONE,"IMesCd");assert(!f.data);
 f=fresh();CK(MARVEL_TINTED_FLASH_EFFECT_UNINIT,0,DONE,"UzZ");assert(!f.shader&&!f.data&&f.active&&f.animation==41);
 f=fresh();f.fail='Z';CK(MARVEL_TINTED_FLASH_EFFECT_UNINIT,0,INC,"UzZ");assert(!f.shader&&f.data==22);
 f=fresh();CK(MARVEL_TINTED_FLASH_EFFECT_RESET,0,DONE,"RvTianct");assert(f.interruptible&&!f.active&&!f.animation&&!f.color_present&&!f.timer&&f.shader==21&&f.data==22);
 f=fresh();CK(MARVEL_TINTED_FLASH_EFFECT_STOP,0,DONE,"Tianct");assert(!f.active&&!f.timer);
 f=fresh();f.own=false;CK(MARVEL_TINTED_FLASH_EFFECT_INIT,0,NS,"");
 printf("PASS %u original TintedFlashFX lifecycle checks\n",count);return 0;}
