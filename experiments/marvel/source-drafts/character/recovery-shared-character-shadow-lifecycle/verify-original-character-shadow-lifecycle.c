#include "marvel_original_character_shadow_lifecycle.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalAnimatorRef R;typedef MarvelOriginalAnimatedObjectCall A;typedef MarvelOriginalShadowCall S;typedef MarvelOriginalComponentCall C;typedef MarvelOriginalAnimatorCall N;
#define D MARVEL_COMPONENT_COMPLETE
#define I MARVEL_COMPONENT_INCOMPLETE
#define NS MARVEL_COMPONENT_NOT_STARTED
typedef struct F{char trace[128];unsigned n,next,shadow_method,field_reads;bool own,equipment,overlay,has,visible_main,visible_equip,bad_visit,bad_setup,fail_setup;char fail;R blob_main,blob_equip,source_main,source_equip;}F;
static bool st(F*f,char ch){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=ch;return f->fail!=ch;}
static bool sh_phase(void*c,const A*a,MarvelCharacterShadowPhase m,unsigned entry,unsigned exit){F*f=c;return f->own&&a->object==1&&a->source_visit==10&&((m==5363&&entry==0x314&&exit==0x383)||(m==5379&&entry==0xab&&exit==0x119)||(m==5364&&entry==0x4e&&exit==0x6a))&&st(f,'Q');}
static bool sh_field(void*c,const A*a,bool eq,R*r){F*f=c;(void)a;++f->field_reads;*r=eq?(f->equipment?22:0):21;return st(f,eq?'e':'m');}
static bool sh_type(void*c,const A*a,int32_t*v){(void)a;*v=2;return st(c,'y');}
static bool sh_visit(void*c,const A*a,R r,MarvelShadowMethod m,S*v){F*f=c;(void)a;f->shadow_method=m;*v=(S){f->bad_visit?r+1:r,++f->next};return st(f,'v');}
static bool sh_own(void*c,const S*a,MarvelShadowMethod m){F*f=c;char k='?';if(a->shadow!=21&&a->shadow!=22)return false;switch(m){case MARVEL_SHADOW_SET_TYPE:k='T';break;case MARVEL_SHADOW_SET_SOURCE:k='S';break;case MARVEL_SHADOW_GET_VISIBLE:k='G';break;case MARVEL_SHADOW_SET_VISIBLE:k='V';break;case MARVEL_SHADOW_INIT:k='I';break;case MARVEL_SHADOW_SETUP_TYPE:k='P';break;case MARVEL_SHADOW_UNINIT:k='U';break;case MARVEL_SHADOW_RESET:k='R';break;}return (m==MARVEL_SHADOW_SETUP_TYPE||m==f->shadow_method)&&st(f,k);}
static bool sh_store_type(void*c,const S*a,int32_t v){(void)a;return v==2&&st(c,'t');}
static bool sh_source(void*c,const S*a,R r){F*f=c;if(!st(f,'s'))return false;if(a->shadow==21)f->source_main=r;else f->source_equip=r;return true;}
static bool sh_get_visible(void*c,const S*a,bool*b){F*f=c;*b=a->shadow==21?f->visible_main:f->visible_equip;return st(f,'g');}
static bool sh_set_visible(void*c,const S*a,bool b){F*f=c;if(!st(f,'w'))return false;if(a->shadow==21)f->visible_main=b;else f->visible_equip=b;return true;}
static bool sh_state(void*c,const S*a,int32_t v){(void)a;return v==0&&st(c,'z');}
static bool sh_nullable(void*c,const S*a){(void)a;return st(c,'n');}
static bool sh_force(void*c,const S*a,bool b){(void)a;return !b&&st(c,'f');}
static bool sh_setup_visit(void*c,const S*a,S*v){F*f=c;*v=(S){a->shadow,f->bad_setup?a->source_visit:++f->next};return st(f,'c');}
static bool sh_setup(void*c,const S*a){F*f=c;(void)a;return st(f,'p')&&!f->fail_setup;}
static bool sh_blob(void*c,const S*a,R*r){F*f=c;*r=a->shadow==21?f->blob_main:f->blob_equip;return st(f,'b');}
static bool sh_blob_visit(void*c,const S*a,R r,N*v){F*f=c;(void)a;*v=(N){r,++f->next};return st(f,'j');}
static bool sh_blob_store(void*c,const S*a,R r){F*f=c;if(r||!st(f,'c'))return false;if(a->shadow==21)f->blob_main=0;else f->blob_equip=0;return true;}
static bool sh_animator_uninit(void*c,const N*a,unsigned m){return a->animator==41&&m==16899&&st(c,'u');}
static bool sh_character_animator(void*c,const A*a,R*r){(void)a;*r=31;return st(c,'a');}
static bool sh_overlay(void*c,const A*a,R*r){F*f=c;(void)a;*r=f->overlay?32:0;return st(f,'o');}
static bool sh_overlay_visit(void*c,const A*a,R r,C*v){F*f=c;(void)a;*v=(C){r,++f->next};return r==32&&st(f,'j');}
static bool sh_overlay_animator(void*c,const C*a,R*r){*r=33;return a->component==32&&st(c,'a');}
static bool sh_has(void*c,const A*a,bool*b){F*f=c;(void)a;*b=f->has;return st(f,'h');}
static bool sh_toggle(void*c,const A*a,bool b){(void)a;return !b&&st(c,'k');}
static F fresh(void){F f={0};f.own=true;f.next=100;return f;}
static MarvelComponentStatus run(F*f,MarvelCharacterShadowPhase m){MarvelOriginalAnimatorInitOps anim={.ctx=f,.owns_body=sh_animator_uninit};
 MarvelShadowLifecycleOps shadow={&anim,sh_own,sh_store_type,sh_source,sh_get_visible,sh_set_visible,sh_state,sh_nullable,sh_force,sh_setup_visit,sh_setup,sh_blob,sh_blob_visit,sh_blob_store};
 MarvelCharacterShadowOps o={&shadow,sh_phase,sh_field,sh_type,sh_visit,sh_character_animator,sh_overlay,sh_overlay_visit,sh_overlay_animator,sh_has,sh_toggle};const A a={1,10};return marvel_original_character_shadow_lifecycle(&o,f,&a,m);}
#define MI "QmavSsmyvTtmvIcPpo"
#define EI "eeojavSseyvTtevIcPp"
#define MR "QmyvTtmvRznfmhvVwke"
#define ER "eyvTtevRznfemvGgvVw"
#define U0 "QmvUbe"
#define CHK(m,w,t) do{MarvelComponentStatus r=run(&f,m);if(r!=(w)||strcmp(f.trace,(t)))fprintf(stderr,"actual %s %d expected %s %d\n",f.trace,(int)r,(t),(int)(w));assert(r==(w)&&!strcmp(f.trace,(t)));++count;}while(0)
int main(void){unsigned count=0;F f=fresh();CHK(5363,D,MI);assert(f.source_main==31);
 f=fresh();f.overlay=true;CHK(5363,D,MI "e");
 f=fresh();f.overlay=true;f.equipment=true;CHK(5363,D,MI EI);assert(f.source_equip==33);
 f=fresh();f.fail_setup=true;CHK(5363,I,"QmavSsmyvTtmvIcPp");
 f=fresh();f.bad_setup=true;CHK(5363,I,"QmavSsmyvTtmvIc");
 f=fresh();f.has=true;CHK(5379,D,MR);assert(f.visible_main);
 f=fresh();f.equipment=true;f.has=true;CHK(5379,D,MR ER);assert(f.visible_main&&f.visible_equip);
 f=fresh();f.equipment=true;f.visible_equip=true;CHK(5379,D,MR ER);assert(!f.visible_main&&!f.visible_equip);
 f=fresh();f.fail='n';CHK(5379,I,"QmyvTtmvRzn");
 f=fresh();f.bad_visit=true;CHK(5379,I,"Qmyv");
 f=fresh();CHK(5364,D,U0);
 f=fresh();f.equipment=true;CHK(5364,D,U0 "vUb");
 f=fresh();f.blob_main=41;CHK(5364,D,"QmvUbbjuce");assert(!f.blob_main);
 f=fresh();f.blob_main=41;f.fail='u';CHK(5364,I,"QmvUbbju");assert(f.blob_main==41);
 f=fresh();f.own=false;CHK(5379,NS,"");
 printf("PASS %u original Character shadow lifecycle checks\n",count);return 0;}
