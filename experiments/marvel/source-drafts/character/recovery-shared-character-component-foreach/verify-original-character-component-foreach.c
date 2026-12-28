#include "marvel_original_character_component_foreach.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define ACTOR UINT64_C(10)
#define LIST UINT64_C(20)
#define CURSOR UINT64_C(30)
#define COMPONENT1 UINT64_C(41)
#define COMPONENT2 UINT64_C(42)
#define ANIMATOR UINT64_C(50)
#define NS MARVEL_COMPONENT_NOT_STARTED
#define INC MARVEL_COMPONENT_INCOMPLETE
#define DONE MARVEL_COMPONENT_COMPLETE
#define INIT MARVEL_CHAR_INIT_FOREACH
#define RESET MARVEL_CHAR_RESET_FOREACH
#define UNINIT MARVEL_CHAR_UNINIT_FOREACH
static unsigned cases;
typedef struct Fixture{MarvelCharacterComponentForeachMethod method;MarvelOriginalAnimatorRef refs[3],child_ref;unsigned methods[3],child_method,len,index,at,n,fail,dispose_calls;bool phase_ready,null_list,null_cursor,bad_child,same_visit;uint64_t next,child_visit,anim_visit;char trace[48];}Fixture;
static Fixture fresh(MarvelCharacterComponentForeachMethod m){Fixture f={0};f.method=m;f.phase_ready=true;f.next=200;return f;}
static bool step(Fixture*f,char ch){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=ch;f->trace[f->n]=0;return f->n!=f->fail;}
static MarvelComponentMethod slot(Fixture*f){return f->method==INIT?MARVEL_COMPONENT_INIT:f->method==RESET?MARVEL_COMPONENT_RESET:MARVEL_COMPONENT_UNINIT;}
static bool owns_foreach(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelCharacterComponentForeachMethod m,unsigned entry,unsigned cont){Fixture*f=c;assert(a->object==ACTOR&&a->source_visit==100&&m==f->method);assert((m==INIT&&entry==0x443&&cont==0x476)||(m==RESET&&entry==6&&cont==0x39)||(m==UNINIT&&entry==0&&cont==0x33));return step(f,'Q')&&f->phase_ready;}
static bool field(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*v){Fixture*f=c;assert(a->object==ACTOR&&a->source_visit==100);if(!step(f,'L'))return false;*v=f->null_list?0:LIST;return true;}
static bool get_enum(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef l,MarvelOriginalAnimatorRef*v){Fixture*f=c;assert(a->object==ACTOR&&l==LIST);if(!step(f,'E'))return false;*v=f->null_cursor?0:CURSOR;return true;}
static bool move(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef e,bool*v){Fixture*f=c;assert(a->object==ACTOR&&e==CURSOR);if(!step(f,'N'))return false;*v=f->index<f->len;if(*v)f->at=f->index++;return true;}
static bool current(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef e,MarvelOriginalAnimatorRef*v){Fixture*f=c;assert(a->object==ACTOR&&e==CURSOR&&f->at<f->len);if(!step(f,'C'))return false;*v=f->refs[f->at];return true;}
static bool dispose(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef e){Fixture*f=c;assert(a->object==ACTOR&&e==CURSOR&&f->dispose_calls==0);++f->dispose_calls;return step(f,'D');}
static bool resolve(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef ref,MarvelComponentMethod expected,unsigned*m,MarvelOriginalComponentCall*v){Fixture*f=c;assert(a->object==ACTOR&&ref==f->refs[f->at]&&expected==slot(f));if(!step(f,'V'))return false;f->child_ref=ref;f->child_method=f->methods[f->at];f->child_visit=++f->next;*m=f->child_method;*v=(MarvelOriginalComponentCall){f->bad_child?ref+1:ref,f->same_visit?a->source_visit:f->child_visit};return true;}
static bool base_own(void*c,const MarvelOriginalComponentCall*a,MarvelComponentMethod m){Fixture*f=c;assert(a->component==f->child_ref&&a->source_visit==f->child_visit&&m==slot(f));return step(f,'B');}
static bool overlay_own(void*c,const MarvelOriginalComponentCall*a,MarvelOverlayLifecycleMethod m){Fixture*f=c;assert(a->component==f->child_ref&&a->source_visit==f->child_visit&&(unsigned)m==f->child_method);return step(f,'O');}
static bool animator_field(void*c,const MarvelOriginalComponentCall*a,MarvelOriginalAnimatorRef*v){Fixture*f=c;assert(a->component==f->child_ref&&a->source_visit==f->child_visit);if(!step(f,'A'))return false;*v=ANIMATOR;return true;}
static bool anim_visit(void*c,const MarvelOriginalComponentCall*a,MarvelOriginalAnimatorRef r,unsigned m,MarvelOriginalAnimatorCall*v){Fixture*f=c;assert(a->component==f->child_ref&&r==ANIMATOR&&m==(f->method==UNINIT?16899u:f->method==INIT?16898u:16900u));if(!step(f,'Z'))return false;f->anim_visit=++f->next;*v=(MarvelOriginalAnimatorCall){r,f->anim_visit};return true;}
static bool animator_own(void*c,const MarvelOriginalAnimatorCall*a,unsigned m){Fixture*f=c;assert(a->animator==ANIMATOR&&a->source_visit==f->anim_visit&&m==16899);return step(f,'U');}
static void check(Fixture*f,const char*t,MarvelComponentStatus want,bool retired){
 const MarvelComponentLifecycleOps component={.owns_component_body=base_own,.components_field=field};
 const MarvelOriginalAnimatorInitOps anim={.ctx=f,.owns_body=animator_own};
 const MarvelOverlayLifecycleOps overlay={.animator=&anim,.owns_body=overlay_own,.animator_field=animator_field,.animator_visit=anim_visit};
 const MarvelCharacterComponentForeachOps o={&component,&overlay,owns_foreach,get_enum,move,current,dispose,resolve};
 const MarvelOriginalAnimatedObjectCall a={ACTOR,100};MarvelComponentStatus r=marvel_original_character_component_foreach(&o,f,&a,f->method);
 if(r!=want||strcmp(t,f->trace))fprintf(stderr,"actual %s %d expected %s %d\n",f->trace,(int)r,t,(int)want);
 assert(r==want&&!strcmp(t,f->trace)&&f->dispose_calls==(retired?1u:0u));++cases;
}
static void one_base(Fixture*f){f->len=1;f->refs[0]=COMPONENT1;f->methods[0]=(unsigned)slot(f);}
#define BASE "QLENCVBND"
int main(void){Fixture f=fresh(INIT);check(&f,"QLEND",DONE,true);f=fresh(INIT);one_base(&f);check(&f,BASE,DONE,true);f=fresh(RESET);one_base(&f);check(&f,BASE,DONE,true);f=fresh(UNINIT);one_base(&f);check(&f,BASE,DONE,true);
 f=fresh(UNINIT);f.len=1;f.refs[0]=COMPONENT1;f.methods[0]=MARVEL_OVERLAY_UNINIT;check(&f,"QLENCVOAZUND",DONE,true);f=fresh(UNINIT);one_base(&f);f.len=2;f.refs[1]=COMPONENT2;f.methods[1]=MARVEL_OVERLAY_UNINIT;check(&f,"QLENCVBNCVOAZUND",DONE,true);
 f=fresh(UNINIT);f.len=1;f.refs[0]=COMPONENT1;f.methods[0]=1274;check(&f,"QLENCVD",INC,true);f=fresh(RESET);f.len=1;f.refs[0]=COMPONENT1;f.methods[0]=1209;check(&f,"QLENCVD",INC,true);f=fresh(RESET);one_base(&f);f.phase_ready=false;check(&f,"Q",NS,false);f=fresh(INIT);one_base(&f);f.null_list=true;check(&f,"QL",INC,false);f=fresh(INIT);one_base(&f);f.null_cursor=true;check(&f,"QLE",INC,false);f=fresh(INIT);one_base(&f);f.refs[0]=0;check(&f,"QLENCD",INC,true);f=fresh(INIT);one_base(&f);f.bad_child=true;check(&f,"QLENCVD",INC,true);f=fresh(INIT);one_base(&f);f.same_visit=true;check(&f,"QLENCVD",INC,true);
 {const char*t=BASE;char p[48];unsigned i,n=(unsigned)strlen(t);for(i=1;i<=n;++i){memcpy(p,t,i);p[i]=0;if(i>=4&&i<n){p[i]='D';p[i+1]=0;}f=fresh(INIT);one_base(&f);f.fail=i;check(&f,p,i==1?NS:INC,i>=4);}}
 printf("PASS %u original Character component foreach cases\n",cases);return 0;}
