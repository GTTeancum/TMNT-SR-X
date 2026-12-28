#include "marvel_original_trail_lifecycle.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalAnimatorRef R;typedef MarvelOriginalTrailCall A;typedef MarvelOriginalMotionTrailCall M;
#define DONE MARVEL_COMPONENT_COMPLETE
#define INC MARVEL_COMPONENT_INCOMPLETE
#define NS MARVEL_COMPONENT_NOT_STARTED
typedef struct F{char trace[64];unsigned n,ctor,getter,effect_reads,filter_reads,clears;bool own,shader_null,bad_visit,null_effect,null_second_effect,null_items,late_index_null,constructor_fail;char fail;R index_filter,standard_filter,target,applied_filter,reset_effect,filter_effect;}F;
static bool st(F*f,char ch){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=ch;return f->fail!=ch;}
static bool trail_own(void*c,const A*a,MarvelTrailMethod m){F*f=c;return f->own&&a->trail==10&&a->source_visit==100&&st(f,m==MARVEL_TRAIL_INIT?'I':m==MARVEL_TRAIL_SETUP?'U':'R');}
static bool context(void*c,const A*a,R*r){F*f=c;(void)a;*r=11;return st(f,'M');}
static bool shader(void*c,const A*a,R manager,unsigned m,R*r){F*f=c;(void)a;assert(manager==11&&(m==138||m==139));f->getter=m;*r=f->shader_null?0:12;return st(f,'S');}
static bool construct(void*c,const A*a,unsigned m,R shader,R*r){F*f=c;(void)a;assert(m==(f->getter==139?17905u:18006u)&&shader==(f->shader_null?0u:12u));f->ctor=m;*r=13;return st(f,'C')&&!f->constructor_fail&&!f->shader_null;}
static bool store_filter(void*c,const A*a,bool indexed,R r){F*f=c;(void)a;if(!st(f,indexed?'i':'s'))return false;if(indexed)f->index_filter=r;else f->standard_filter=r;return true;}
static bool filter_field(void*c,const A*a,bool indexed,R*r){F*f=c;(void)a;++f->filter_reads;*r=indexed?(f->late_index_null&&f->filter_reads>1?0:f->index_filter):f->standard_filter;return st(f,indexed?'i':'s');}
static bool effect(void*c,const A*a,R*r){F*f=c;(void)a;++f->effect_reads;*r=f->null_effect||(f->effect_reads>1&&f->null_second_effect)?0:20+f->effect_reads;return st(f,'E');}
static bool visit(void*c,const A*a,R r,MarvelMotionTrailMethod m,M*v){F*f=c;(void)a;assert(m==17950||m==17952||m==17955);*v=(M){f->bad_visit?r+1:r,200+f->effect_reads};return st(f,'V');}
static bool motion_own(void*c,const M*a,MarvelMotionTrailMethod m){F*f=c;assert(a->effect==20+f->effect_reads&&a->source_visit==200+f->effect_reads);return st(f,m==17952?'t':m==17950?'f':'r');}
static bool target(void*c,const M*a,R r){F*f=c;(void)a;f->target=r;return st(f,'T');}
static bool filter(void*c,const M*a,R r){F*f=c;f->filter_effect=a->effect;f->applied_filter=r;return st(f,'F');}
static bool interval(void*c,const M*a,float n){F*f=c;f->reset_effect=a->effect;return n==0.0f&&st(f,'n');}
static bool following(void*c,const M*a,bool b){F*f=c;(void)a;return !b&&st(f,'f');}
static bool items(void*c,const M*a,R*r){F*f=c;(void)a;*r=f->null_items?0:30;return st(f,'L');}
static bool clear(void*c,const M*a,R r){F*f=c;(void)a;if(r!=30||!st(f,'C'))return false;++f->clears;return true;}
static bool active(void*c,const A*a,bool b){F*f=c;(void)a;return !b&&st(f,'a');}
static bool timer(void*c,const A*a,float n){F*f=c;(void)a;return n==0.0f&&st(f,'z');}
static F fresh(void){F f={0};f.own=true;return f;}
static MarvelComponentStatus run(F*f,MarvelTrailMethod m,R arg){MarvelMotionTrailLifecycleOps mo={motion_own,target,filter,interval,following,items,clear};MarvelTrailLifecycleOps o={&mo,trail_own,context,shader,construct,filter_field,store_filter,effect,visit,active,timer};const A a={10,100};switch(m){case MARVEL_TRAIL_INIT:return marvel_original_trail_init(&o,f,&a,arg!=0);case MARVEL_TRAIL_SETUP:return marvel_original_trail_setup(&o,f,&a,arg);case MARVEL_TRAIL_RESET:return marvel_original_trail_reset(&o,f,&a);}return NS;}
#define RESET_INDEXED "RazEVrnfLCiEiVfF"
#define RESET_STANDARD "RazEVrnfLCiEsVfF"
#define CK(m,arg,w,t) do{MarvelComponentStatus r=run(&f,m,arg);if(r!=(w)||strcmp(f.trace,(t)))fprintf(stderr,"actual %s %d expected %s %d\n",f.trace,(int)r,(t),(int)(w));assert(r==(w)&&!strcmp(f.trace,(t)));++count;}while(0)
int main(void){unsigned count=0;F f=fresh();f.standard_filter=40;CK(MARVEL_TRAIL_INIT,1,DONE,"IMSCi");assert(f.ctor==17905&&f.index_filter==13&&f.standard_filter==40&&!f.effect_reads);
 f=fresh();f.index_filter=41;CK(MARVEL_TRAIL_INIT,0,DONE,"IMSCs");assert(f.ctor==18006&&f.standard_filter==13&&f.index_filter==41);
 f=fresh();f.shader_null=true;CK(MARVEL_TRAIL_INIT,1,INC,"IMSC");assert(f.ctor==17905&&!f.index_filter);
 f=fresh();f.constructor_fail=true;CK(MARVEL_TRAIL_INIT,0,INC,"IMSC");assert(!f.standard_filter);
 f=fresh();CK(MARVEL_TRAIL_SETUP,31,DONE,"UEVtT");assert(f.target==31&&f.effect_reads==1);
 f=fresh();f.target=31;CK(MARVEL_TRAIL_SETUP,0,DONE,"UEVtT");assert(!f.target);
 f=fresh();f.null_effect=true;CK(MARVEL_TRAIL_SETUP,31,INC,"UE");
 f=fresh();f.bad_visit=true;CK(MARVEL_TRAIL_SETUP,31,INC,"UEV");
 f=fresh();f.index_filter=41;f.standard_filter=40;CK(MARVEL_TRAIL_RESET,0,DONE,RESET_INDEXED);assert(f.applied_filter==41&&f.clears==1&&f.reset_effect==21&&f.filter_effect==22);
 f=fresh();f.standard_filter=40;CK(MARVEL_TRAIL_RESET,0,DONE,RESET_STANDARD);assert(f.applied_filter==40);
 f=fresh();f.index_filter=41;f.standard_filter=40;f.late_index_null=true;CK(MARVEL_TRAIL_RESET,0,DONE,RESET_INDEXED);assert(!f.applied_filter);
 f=fresh();CK(MARVEL_TRAIL_RESET,0,DONE,RESET_STANDARD);assert(!f.applied_filter);
 f=fresh();f.fail='C';CK(MARVEL_TRAIL_RESET,0,INC,"RazEVrnfLC");assert(!f.filter_reads);
 f=fresh();f.null_items=true;CK(MARVEL_TRAIL_RESET,0,INC,"RazEVrnfL");
 f=fresh();f.null_second_effect=true;CK(MARVEL_TRAIL_RESET,0,INC,"RazEVrnfLCiEs");assert(f.clears==1&&f.filter_reads==2);
 printf("PASS %u original Trail/MotionTrail lifecycle checks\n",count);return 0;}
