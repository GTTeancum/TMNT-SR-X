#include "marvel_original_player_info_ctor_prefix.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct{char trace[32];unsigned n,fail,method,local_writes;bool local;uint8_t id;int32_t input;MOOriginalPlayerInfoStringRef empty,context;} F;
static bool hit(F*f,char ch){assert(f->n<sizeof(f->trace)-1);f->trace[f->n++]=ch;return f->n!=f->fail;}
static void check(const MOOriginalPlayerInfoLifecycleCall*c){assert(c->info==7&&c->source_visit==8);}
static bool own(void*v,const MOOriginalPlayerInfoLifecycleCall*c,unsigned m){F*f=v;check(c);assert(m==f->method);return hit(f,'Q');}
static bool wl(void*v,const MOOriginalPlayerInfoLifecycleCall*c,bool x){F*f=v;check(c);assert(x==(f->local_writes==0||f->input!=8));if(!hit(f,'L'))return false;f->local=x;++f->local_writes;return true;}
static bool rl(void*v,const MOOriginalPlayerInfoLifecycleCall*c,bool*out){F*f=v;check(c);*out=f->local;return hit(f,'l');}
static bool wi(void*v,const MOOriginalPlayerInfoLifecycleCall*c,uint8_t x){F*f=v;check(c);if(!hit(f,'I'))return false;f->id=x;return true;}
static bool ri(void*v,const MOOriginalPlayerInfoLifecycleCall*c,uint8_t*out){F*f=v;check(c);*out=f->id;return hit(f,'i');}
static bool empty(void*v,const MOOriginalPlayerInfoLifecycleCall*c,MOOriginalPlayerInfoStringRef*out){F*f=v;check(c);assert(f->local&&f->local_writes==1);*out=f->empty;return hit(f,'E');}
static bool context(void*v,const MOOriginalPlayerInfoLifecycleCall*c,MOOriginalPlayerInfoStringRef x){F*f=v;check(c);assert(x==f->empty&&x&&f->local&&f->local_writes==1);if(!hit(f,'W'))return false;f->context=x;return true;}
static bool base(void*v,const MOOriginalPlayerInfoLifecycleCall*c){F*f=v;check(c);assert(f->context==f->empty&&f->local&&f->local_writes==1);return hit(f,'B');}
static MOOriginalPlayerInfoCtorPrefixOps ops(F*f,MOOriginalPlayerInfoLifecycleOps*l){*l=(MOOriginalPlayerInfoLifecycleOps){.ctx=f,.owns_body=own,.interned_empty_string=empty,.write_ready_context_field=context};return (MOOriginalPlayerInfoCtorPrefixOps){l,wl,rl,wi,ri,base};}
static bool run(F*f,uint8_t id){const MOOriginalPlayerInfoLifecycleCall c={7,8};MOOriginalPlayerInfoLifecycleOps l;MOOriginalPlayerInfoCtorPrefixOps o=ops(f,&l);return mo_original_player_info_ctor_prefix(&o,&c,f->input,id);}
int main(void){const char*t="QLEWBLI";const F b={.method=10245,.empty=20,.input=8,.id=3};F f=b;assert(run(&f,UINT8_MAX)&&!strcmp(f.trace,t)&&!f.local&&f.context==20&&f.id==UINT8_MAX&&f.local_writes==2);
 for(unsigned i=1;i<=strlen(t);i++){f=b;f.fail=i;assert(!run(&f,UINT8_MAX)&&f.n==i&&!strncmp(f.trace,t,i)&&f.id==3);}
 f=b;f.input=0;assert(run(&f,0)&&f.local&&!f.id&&!strcmp(f.trace,t));f=b;f.input=INT32_MIN;assert(run(&f,5)&&f.local&&f.id==5);f=b;f.empty=0;assert(!run(&f,5)&&!strcmp(f.trace,"QLE")&&f.local&&f.local_writes==1);
 const MOOriginalPlayerInfoLifecycleCall c={7,8};MOOriginalPlayerInfoLifecycleOps l;MOOriginalPlayerInfoCtorPrefixOps o;
 f=(F){.method=10263,.local=true};o=ops(&f,&l);bool x=false;assert(mo_original_player_info_get_is_local(&o,&c,&x)&&x&&!strcmp(f.trace,"Ql"));f=(F){.method=10264,.local=true};x=true;assert(mo_original_player_info_get_is_network(&o,&c,&x)&&!x&&!strcmp(f.trace,"Ql"));f=(F){.method=10264};assert(mo_original_player_info_get_is_network(&o,&c,&x)&&x&&!strcmp(f.trace,"Ql"));
 f=(F){.method=10258,.id=UINT8_MAX};uint8_t id=0;assert(mo_original_player_info_get_player_id(&o,&c,&id)&&id==UINT8_MAX&&!strcmp(f.trace,"Qi"));f=(F){.method=10278,.id=2};assert(mo_original_player_info_force_player_id(&o,&c,UINT8_MAX)&&f.id==UINT8_MAX&&!strcmp(f.trace,"QI"));f=(F){.method=10258,.id=2,.fail=2};id=77;assert(!mo_original_player_info_get_player_id(&o,&c,&id)&&id==77&&!strcmp(f.trace,"Qi"));puts("PASS 17 original PlayerInfo logical constructor prefix and scalar metadata methods (abstract only)");return 0;}
