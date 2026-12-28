#include "marvel_original_character_post_reset.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalAnimatorRef R;typedef MarvelOriginalAnimatedObjectCall A;typedef MarvelOriginalComponentCall C;
#define DONE MARVEL_COMPONENT_COMPLETE
#define INC MARVEL_COMPONENT_INCOMPLETE
typedef struct F{char trace[64],fail;unsigned n,len,at,methods[3],dispose_count,base_visits,overlay_visits;bool ready,bad_base,bad_foreach,bad_ref,bad_component_visit;R refs[3];}F;
static bool st(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->fail!=c;}
static F fresh(void){F f={0};f.ready=true;return f;}
static bool root_own(void*c,const A*a){F*f=c;return f->ready&&a->object==1&&a->source_visit==10&&st(f,'P');}
static bool base_visit(void*c,const A*a,A*v){F*f=c;*v=(A){a->object,f->bad_base?a->source_visit:11};return st(f,'b');}
static bool base_own(void*c,const A*a,unsigned m){F*f=c;return a->object==1&&a->source_visit==11&&m==9458&&st(f,'B');}
static bool foreach_visit(void*c,const A*a,A*v){F*f=c;*v=(A){a->object,f->bad_foreach?11:12};return st(f,'f');}
static bool foreach_own(void*c,const A*a,MarvelCharacterComponentForeachMethod m,unsigned first,unsigned last){F*f=c;return a->object==1&&a->source_visit==12&&m==5380&&first==6&&last==0x39&&st(f,'Q');}
static bool field(void*c,const A*a,R*r){F*f=c;assert(a->source_visit==12);*r=50;return st(f,'L');}
static bool enumerator(void*c,const A*a,R list,R*r){F*f=c;(void)a;*r=51;return list==50&&st(f,'E');}
static bool move(void*c,const A*a,R cursor,bool*b){F*f=c;(void)a;assert(cursor==51);*b=f->at<f->len;if(*b)++f->at;return st(f,'N');}
static bool current(void*c,const A*a,R cursor,R*r){F*f=c;(void)a;assert(cursor==51&&f->at>0&&f->at<=f->len);*r=f->refs[f->at-1];return st(f,'C');}
static bool resolve(void*c,const A*a,R r,MarvelComponentMethod slot,unsigned*m,C*v){F*f=c;assert(r==f->refs[f->at-1]&&slot==1189);*m=f->methods[f->at-1];*v=(C){f->bad_ref?r+1:r,f->bad_component_visit?a->source_visit:20+f->at};return st(f,'V');}
static bool component_own(void*c,const C*a,MarvelComponentMethod m){F*f=c;assert(a->component==f->refs[f->at-1]&&a->source_visit==20+f->at&&m==1189);++f->base_visits;return st(f,'B');}
static bool overlay_own(void*c,const C*a,MarvelOverlayLifecycleMethod m){F*f=c;assert(a->component==f->refs[f->at-1]&&a->source_visit==20+f->at&&m==1249);++f->overlay_visits;return st(f,'O');}
static bool dispose(void*c,const A*a,R cursor){F*f=c;(void)a;assert(cursor==51&&f->dispose_count==0);++f->dispose_count;return st(f,'D');}
static void one(F*f,unsigned m){f->len=1;f->refs[0]=101;f->methods[0]=m;}
static MarvelComponentStatus run(F*f){MarvelOriginalGameObjectLifecycleOps base={.ctx=f,.owns_body=base_own};MarvelComponentLifecycleOps component={.owns_component_body=component_own,.components_field=field};MarvelOverlayLifecycleOps overlay={.owns_body=overlay_own};MarvelCharacterComponentForeachOps list={.component=&component,.overlay=&overlay,.owns_foreach=foreach_own,.get_enumerator=enumerator,.move_next=move,.current=current,.dispose=dispose,.resolve_virtual_visit=resolve};MarvelCharacterPostResetOps o={&base,&list,root_own,base_visit,foreach_visit};const A a={1,10};return marvel_original_character_post_reset(&o,f,&a);}
#define PRE "PbBfQLE"
#define CK(w,t,d) do{MarvelComponentStatus r=run(&f);if(r!=(w)||strcmp(f.trace,(t)))fprintf(stderr,"actual %s %d expected %s %d\n",f.trace,(int)r,(t),(int)(w));assert(r==(w)&&!strcmp(f.trace,(t))&&f.dispose_count==(d));++count;}while(0)
int main(void){unsigned count=0;F f=fresh();CK(DONE,PRE "ND",1);
 f=fresh();f.len=3;f.refs[0]=101;f.refs[1]=102;f.refs[2]=103;f.methods[0]=1189;f.methods[1]=1249;f.methods[2]=1249;CK(DONE,PRE "NCVBNCVONCVOND",1);assert(f.base_visits==1&&f.overlay_visits==2);
 f=fresh();one(&f,1249);CK(DONE,PRE "NCVOND",1);assert(f.overlay_visits==1);
 f=fresh();one(&f,1275);CK(INC,PRE "NCVD",1);assert(!f.overlay_visits);
 f=fresh();one(&f,1189);f.bad_ref=true;CK(INC,PRE "NCVD",1);
 f=fresh();one(&f,1249);f.bad_component_visit=true;CK(INC,PRE "NCVD",1);
 f=fresh();f.bad_base=true;CK(INC,"Pb",0);
 f=fresh();f.fail='B';CK(INC,"PbB",0);
 f=fresh();f.bad_foreach=true;CK(INC,"PbBf",0);
 f=fresh();f.fail='E';CK(INC,PRE,0);
 f=fresh();one(&f,1189);f.fail='C';CK(INC,PRE "NCD",1);
 f=fresh();f.fail='D';CK(INC,PRE "ND",1);
 printf("PASS %u original Character.PostReset source cases\n",count);return 0;}
