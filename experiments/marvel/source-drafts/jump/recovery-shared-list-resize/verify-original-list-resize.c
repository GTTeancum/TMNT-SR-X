#include "marvel_original_list_resize.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct{char trace[48];unsigned n,fail,reads,adds,removes;int32_t count,last_remove,second_value;bool override_second,negative_provider;}F;
static bool hit(F*f,char ch){assert(f->n<sizeof(f->trace)-1);f->trace[f->n++]=ch;return f->n!=f->fail;}
static bool eq(MOOriginalGenericValue a,MOOriginalGenericValue b){return a.type_identity==b.type_identity&&a.carrier==b.carrier&&a.null_reference==b.null_reference;}
static bool own(void*v,const MOOriginalListResizeCall*c,unsigned m){F*f=v;assert(c->source_visit==7&&c->method_spec==0x2b0003d4u&&c->element_type==12&&m==12248);return hit(f,'Q');}
static bool count(void*v,const MOOriginalListResizeCall*c,uint32_t m,int32_t*out){F*f=v;assert(c->list==10&&m==0x0a00075eu);if(f->reads++==1&&f->override_second)f->count=f->second_value;*out=f->negative_provider?-1:f->count;return hit(f,'C');}
static bool removeat(void*v,const MOOriginalListResizeCall*c,uint32_t m,int32_t index){F*f=v;assert(c->list==10&&m==0x0a000761u&&index==f->count-1);f->last_remove=index;if(!hit(f,'R')||index<0)return false;--f->count;++f->removes;return true;}
static bool add(void*v,const MOOriginalListResizeCall*c,uint32_t m,MOOriginalGenericValue fill){F*f=v;assert(c->list==10&&m==0x0a000762u&&eq(fill,c->fill));if(!hit(f,'A'))return false;++f->count;++f->adds;return true;}
static bool run(F*f,const MOOriginalListResizeCall*c){const MOOriginalListResizeOps o={f,own,count,removeat,add};return mo_original_helpers_resize(&o,c);}
int main(void){const MOOriginalListResizeCall b={10,7,0x2b0003d4u,12,1,{12,20,false}};MOOriginalListResizeCall c=b;F f={.count=3};const char*shrink="QCCRCCRCC";assert(run(&f,&c)&&f.count==1&&f.removes==2&&!f.adds&&!strcmp(f.trace,shrink));for(unsigned i=1;i<=strlen(shrink);i++){f=(F){.count=3,.fail=i};assert(!run(&f,&c)&&f.n==i&&!strncmp(f.trace,shrink,i));}
 c.requested_count=3;const char*grow="QCCACAC";f=(F){.count=1};assert(run(&f,&c)&&f.count==3&&f.adds==2&&!f.removes&&!strcmp(f.trace,grow));for(unsigned i=1;i<=strlen(grow);i++){f=(F){.count=1,.fail=i};assert(!run(&f,&c)&&f.n==i&&!strncmp(f.trace,grow,i));}
 c.requested_count=2;f=(F){.count=2};assert(run(&f,&c)&&!f.adds&&!f.removes&&!strcmp(f.trace,"QCC"));c.requested_count=INT32_MIN;f=(F){.count=2};assert(run(&f,&c)&&!f.count&&f.removes==2&&!strcmp(f.trace,shrink));f=(F){0};assert(run(&f,&c)&&!f.count&&!strcmp(f.trace,"QCC"));
 c=b;f=(F){.count=3,.override_second=true,.second_value=2};assert(run(&f,&c)&&f.count==1&&f.last_remove==1&&f.removes==1&&!strcmp(f.trace,"QCCRCC"));f=(F){.count=3,.override_second=true,.second_value=0};assert(!run(&f,&c)&&f.last_remove==-1&&!strcmp(f.trace,"QCCR"));
 c=b;c.fill=(MOOriginalGenericValue){12,0,true};f=(F){0};assert(run(&f,&c)&&f.count==1&&f.adds==1&&!strcmp(f.trace,"QCCAC"));c.fill.type_identity=99;f=(F){0};assert(!run(&f,&c)&&!f.n);c=b;c.fill.carrier=0;assert(!run(&f,&c)&&!f.n);c=b;c.list=0;assert(!run(&f,&c)&&!strcmp(f.trace,"Q"));c=b;f=(F){.negative_provider=true};assert(!run(&f,&c)&&!strcmp(f.trace,"QC"));puts("PASS 28 original shared Helpers.Resize<T> typed source checks; abstract only");return 0;}
