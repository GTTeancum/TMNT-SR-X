#include "marvel_original_assembly_attribute.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct {char trace[16];unsigned n,fail;bool missing,null_assembly,null_selector,null_invoke,null_empty,null_type;}F;
static bool hit(F*f,char ch){assert(f->n<sizeof(f->trace)-1);f->trace[f->n++]=ch;return f->n!=f->fail;}
static void check(F*f,const MOOriginalAssemblyAttributeCall*c){assert(c->source_visit==7&&c->type_handle==20&&c->assembly==(f->null_assembly?0:10)&&c->selector==(f->null_selector?0:30));}
static bool own(void*v,const MOOriginalAssemblyAttributeCall*c,unsigned m){F*f=v;check(f,c);assert(m==9909);return hit(f,'Q');}
static bool type(void*v,const MOOriginalAssemblyAttributeCall*c,MOOriginalAssemblyMetadataRef h,MOOriginalAssemblyMetadataRef*out){F*f=v;check(f,c);assert(h==20);*out=f->null_type?0:21;return hit(f,'T');}
static bool attr(void*v,const MOOriginalAssemblyAttributeCall*c,MOOriginalAssemblyMetadataRef a,MOOriginalAssemblyMetadataRef t,MOOriginalAssemblyMetadataRef*out){F*f=v;check(f,c);assert(a==c->assembly&&t==21);*out=f->missing?0:40;return hit(f,'A')&&!f->null_assembly;}
static bool unbox(void*v,const MOOriginalAssemblyAttributeCall*c,MOOriginalAssemblyMetadataRef a,MOOriginalAssemblyMetadataRef h,MOOriginalAssemblyMetadataRef*out){F*f=v;check(f,c);assert(a==(f->missing?0:40)&&h==20);*out=f->missing?0:41;return hit(f,'U');}
static bool box(void*v,const MOOriginalAssemblyAttributeCall*c,MOOriginalAssemblyMetadataRef typed,MOOriginalAssemblyMetadataRef h,MOOriginalAssemblyMetadataRef*out){F*f=v;check(f,c);assert(typed==(f->missing?0:41)&&h==20);*out=f->missing?0:42;return hit(f,'B');}
static bool invoke(void*v,const MOOriginalAssemblyAttributeCall*c,MOOriginalAssemblyMetadataRef selector,MOOriginalAssemblyMetadataRef typed,MOOriginalAssemblyMetadataRef*out){F*f=v;check(f,c);assert(selector==30&&typed==41&&!f->missing);*out=f->null_invoke?0:50;return hit(f,'I');}
static bool empty(void*v,const MOOriginalAssemblyAttributeCall*c,MOOriginalAssemblyMetadataRef*out){F*f=v;check(f,c);assert(f->missing);*out=f->null_empty?0:51;return hit(f,'E');}
static bool run(F*f,MOOriginalAssemblyMetadataRef*out){MOOriginalAssemblyAttributeOps o={f,own,type,attr,unbox,box,invoke,empty};MOOriginalAssemblyAttributeCall c={f->null_assembly?0:10,7,20,f->null_selector?0:30};return mo_original_assembly_info_get_assembly_attribute(&o,&c,out);}
int main(void){MOOriginalAssemblyMetadataRef r=77;F f={0};const char*t="QTAUBI";assert(run(&f,&r)&&r==50&&!strcmp(f.trace,t));for(unsigned i=1;i<=strlen(t);i++){f=(F){.fail=i};r=77;assert(!run(&f,&r)&&r==77&&f.n==i&&!strncmp(f.trace,t,i));}
 t="QTAUBE";f=(F){.missing=true};assert(run(&f,&r)&&r==51&&!strcmp(f.trace,t));for(unsigned i=1;i<=strlen(t);i++){f=(F){.missing=true,.fail=i};r=77;assert(!run(&f,&r)&&r==77&&f.n==i&&!strncmp(f.trace,t,i));}
 f=(F){.missing=true,.null_selector=true};assert(run(&f,&r)&&r==51&&!strcmp(f.trace,t));f=(F){.null_selector=true};r=77;assert(!run(&f,&r)&&r==77&&!strcmp(f.trace,"QTAUB"));f=(F){.null_invoke=true};assert(run(&f,&r)&&!r&&!strcmp(f.trace,"QTAUBI"));f=(F){.missing=true,.null_empty=true};r=77;assert(!run(&f,&r)&&r==77&&!strcmp(f.trace,"QTAUBE"));f=(F){.null_assembly=true};assert(!run(&f,&r)&&r==77&&!strcmp(f.trace,"QTA"));f=(F){.null_type=true};assert(!run(&f,&r)&&r==77&&!strcmp(f.trace,"QT"));puts("PASS 20 original shared AssemblyInfo.GetAssemblyAttribute generic query cases (abstract only)");return 0;}
