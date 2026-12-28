#include "marvel_original_character_component_lifecycle.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define CHARACTER UINT64_C(10)
#define COMPONENT UINT64_C(20)
#define LIST UINT64_C(30)
#define NS MARVEL_COMPONENT_NOT_STARTED
#define INC MARVEL_COMPONENT_INCOMPLETE
#define DONE MARVEL_COMPONENT_COMPLETE
#define ADD MARVEL_CHARACTER_ADD_COMPONENT
#define REMOVE MARVEL_CHARACTER_REMOVE_COMPONENT
static unsigned cases;
typedef struct Fixture{MarvelComponentMethod method,child_method;MarvelOriginalAnimatorRef component,owner_value,last_owner;uint64_t child_visit,next_visit;bool null_list,remove_bool,wrong_child,zero_visit,wrong_event;unsigned n,fail,adds,removes,writes;char trace[32];}Fixture;
static Fixture fresh(MarvelComponentMethod m){Fixture f={0};f.method=m;f.component=COMPONENT;f.owner_value=CHARACTER;f.remove_bool=true;f.next_visit=200;return f;}
static bool step(Fixture*f,char ch){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=ch;f->trace[f->n]=0;return f->n!=f->fail;}
static bool owns_character(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelComponentMethod m,MarvelOriginalAnimatorRef component){Fixture*f=c;assert(a->object==CHARACTER&&a->source_visit==100&&m==f->method&&component==f->component);return step(f,'Q');}
static bool owns_component(void*c,const MarvelOriginalComponentCall*a,MarvelComponentMethod m){Fixture*f=c;assert(a->component==COMPONENT&&a->source_visit==f->child_visit&&m==f->child_method);return step(f,'C');}
static bool field(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*v){Fixture*f=c;assert(a->object==CHARACTER&&a->source_visit==100);if(!step(f,'L'))return false;*v=f->null_list?0:LIST;return true;}
static bool add(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef l,MarvelOriginalAnimatorRef v){Fixture*f=c;assert(a->object==CHARACTER&&l==LIST&&v==f->component);if(!step(f,'A'))return false;++f->adds;return true;}
static bool remove_row(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef l,MarvelOriginalAnimatorRef v,bool*removed){Fixture*f=c;assert(a->object==CHARACTER&&l==LIST&&v==f->component);if(!step(f,'R'))return false;++f->removes;*removed=f->remove_bool;return true;}
static bool setter_visit(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef component,MarvelOriginalComponentCall*v){Fixture*f=c;assert(a->object==CHARACTER&&component==COMPONENT);if(!step(f,'S'))return false;f->child_method=MARVEL_COMPONENT_SET_OWNER;f->child_visit=++f->next_visit;*v=(MarvelOriginalComponentCall){f->wrong_child?COMPONENT+1:COMPONENT,f->zero_visit?0:f->child_visit};return true;}
static bool event_visit(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef component,MarvelComponentMethod expected,MarvelComponentMethod*m,MarvelOriginalComponentCall*v){Fixture*f=c;assert(a->object==CHARACTER&&component==COMPONENT&&expected==(f->method==ADD?MARVEL_COMPONENT_ON_ADD:MARVEL_COMPONENT_ON_REMOVE));if(!step(f,'E'))return false;f->child_method=expected;f->child_visit=++f->next_visit;*m=f->wrong_event?MARVEL_COMPONENT_GET_OWNER:expected;*v=(MarvelOriginalComponentCall){COMPONENT,f->child_visit};return true;}
static bool owner_get(void*c,const MarvelOriginalComponentCall*a,MarvelOriginalAnimatorRef*v){Fixture*f=c;assert(a->component==COMPONENT&&a->source_visit==f->child_visit);if(!step(f,'G'))return false;*v=f->owner_value;return true;}
static bool owner_set(void*c,const MarvelOriginalComponentCall*a,MarvelOriginalAnimatorRef v){Fixture*f=c;assert(a->component==COMPONENT&&a->source_visit==f->child_visit);if(!step(f,'W'))return false;f->last_owner=v;++f->writes;return true;}
static const MarvelComponentLifecycleOps ops={owns_character,owns_component,field,add,remove_row,setter_visit,event_visit,owner_get,owner_set};
static void check(Fixture*f,const char*t,MarvelComponentStatus actual,MarvelComponentStatus want){if(actual!=want||strcmp(t,f->trace))fprintf(stderr,"actual %s %d expected %s %d\n",f->trace,(int)actual,t,(int)want);assert(actual==want&&!strcmp(t,f->trace));++cases;}
static void lifecycle(Fixture*f,const char*t,MarvelComponentStatus want){const MarvelOriginalAnimatedObjectCall a={CHARACTER,100};MarvelComponentStatus r=marvel_original_character_component_lifecycle(&ops,f,&a,f->method,f->component);check(f,t,r,want);}
static void standalone(Fixture*f,const char*t,MarvelComponentStatus want,MarvelOriginalAnimatorRef *out){const MarvelOriginalComponentCall a={COMPONENT,200};f->child_visit=200;f->child_method=f->method;MarvelComponentStatus r;
 switch(f->method){case MARVEL_COMPONENT_GET_OWNER:r=marvel_original_component_get_owner(&ops,f,&a,out);break;case MARVEL_COMPONENT_SET_OWNER:r=marvel_original_component_set_owner(&ops,f,&a,f->owner_value);break;default:r=marvel_original_component_event(&ops,f,&a,f->method);break;}check(f,t,r,want);}
#define ADD_TRACE "QLASCWEC"
#define REMOVE_TRACE "QECLRSCW"
int main(void){Fixture f=fresh(ADD);lifecycle(&f,ADD_TRACE,DONE);assert(f.adds==1&&f.writes==1&&f.last_owner==CHARACTER);
 f=fresh(REMOVE);lifecycle(&f,REMOVE_TRACE,DONE);assert(f.removes==1&&f.writes==1&&!f.last_owner);f=fresh(REMOVE);f.remove_bool=false;lifecycle(&f,REMOVE_TRACE,DONE);assert(f.removes==1&&f.writes==1&&!f.last_owner);
 f=fresh(ADD);f.component=0;lifecycle(&f,"QLA",INC);assert(f.adds==1&&!f.writes);f=fresh(REMOVE);f.component=0;lifecycle(&f,"Q",DONE);assert(!f.removes&&!f.writes);
 f=fresh(ADD);f.null_list=true;lifecycle(&f,"QL",INC);assert(!f.adds);f=fresh(REMOVE);f.null_list=true;lifecycle(&f,"QECL",INC);assert(!f.removes);
 f=fresh(ADD);f.wrong_child=true;lifecycle(&f,"QLAS",INC);assert(f.adds==1&&!f.writes);f=fresh(ADD);f.zero_visit=true;lifecycle(&f,"QLAS",INC);f=fresh(ADD);f.wrong_event=true;lifecycle(&f,"QLASCWE",INC);assert(f.writes==1);f=fresh(REMOVE);f.wrong_event=true;lifecycle(&f,"QE",INC);assert(!f.removes);
 MarvelOriginalAnimatorRef out=999;f=fresh(MARVEL_COMPONENT_GET_OWNER);standalone(&f,"CG",DONE,&out);assert(out==CHARACTER);f=fresh(MARVEL_COMPONENT_GET_OWNER);f.owner_value=0;standalone(&f,"CG",DONE,&out);assert(!out);f=fresh(MARVEL_COMPONENT_SET_OWNER);standalone(&f,"CW",DONE,&out);assert(f.last_owner==CHARACTER);f=fresh(MARVEL_COMPONENT_ON_ADD);standalone(&f,"C",DONE,&out);f=fresh(MARVEL_COMPONENT_ON_REMOVE);standalone(&f,"C",DONE,&out);
 {const char*t=ADD_TRACE;char p[32];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(p,t,i);p[i]=0;f=fresh(ADD);f.fail=i;lifecycle(&f,p,i==1?NS:INC);assert(f.adds==(i>3?1u:0u)&&f.writes==(i>6?1u:0u));}}
 {const char*t=REMOVE_TRACE;char p[32];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(p,t,i);p[i]=0;f=fresh(REMOVE);f.fail=i;lifecycle(&f,p,i==1?NS:INC);assert(f.removes==(i>5?1u:0u)&&!f.writes);}}
 printf("PASS %u original Character component lifecycle cases\n",cases);return 0;}
