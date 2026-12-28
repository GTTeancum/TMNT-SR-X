#include "marvel_original_dictionary_value_or_default.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct{char trace[8];unsigned n,fail;bool found,null_key_fails;MOOriginalGenericValue result;} F;
static bool hit(F*f,char ch){assert(f->n<sizeof(f->trace)-1);f->trace[f->n++]=ch;return f->n!=f->fail;}
static bool own(void*v,const MOOriginalDictionaryGetValueCall*c,unsigned m){F*f=v;assert(m==12246&&c->source_visit==9&&c->method_spec==0x2b000402u&&c->key_type==11&&c->value_type==12);return hit(f,'Q');}
static bool lookup(void*v,const MOOriginalDictionaryGetValueCall*c,uint32_t method,bool*found,MOOriginalGenericValue*out){F*f=v;assert(c->dictionary==21&&method==0x0a00075du&&c->key.type_identity==11&&c->default_value.type_identity==12);*found=f->found;*out=f->result;return hit(f,'T')&&!(f->null_key_fails&&c->key.null_reference);}
static bool eq(MOOriginalGenericValue a,MOOriginalGenericValue b){return a.type_identity==b.type_identity&&a.carrier==b.carrier&&a.null_reference==b.null_reference;}
static bool run(F*f,const MOOriginalDictionaryGetValueCall*c,MOOriginalGenericValue*out){const MOOriginalDictionaryGetValueOps o={f,own,lookup};return mo_original_helpers_get_value_or_default(&o,c,out);}
int main(void){const MOOriginalDictionaryGetValueCall base={21,9,0x2b000402u,11,12,{11,101,false},{12,201,false}};MOOriginalDictionaryGetValueCall c=base;const MOOriginalGenericValue sentinel={97,98,false};MOOriginalGenericValue out=sentinel;F f={.found=true,.result={12,202,false}};assert(run(&f,&c,&out)&&eq(out,f.result)&&!strcmp(f.trace,"QT"));
 f=(F){.found=true,.result={12,0,true}};assert(run(&f,&c,&out)&&out.null_reference&&!out.carrier&&!strcmp(f.trace,"QT"));
 f=(F){.found=false,.result={99,0,false}};assert(run(&f,&c,&out)&&eq(out,c.default_value)&&!strcmp(f.trace,"QT"));c.default_value=(MOOriginalGenericValue){12,0,true};f=(F){0};assert(run(&f,&c,&out)&&eq(out,c.default_value));
 c=base;for(unsigned i=1;i<=2;i++){f=(F){.found=false,.fail=i};out=sentinel;assert(!run(&f,&c,&out)&&eq(out,sentinel)&&f.n==i&&!strncmp(f.trace,"QT",i));}
 f=(F){.found=true,.result={99,202,false}};out=sentinel;assert(!run(&f,&c,&out)&&eq(out,sentinel)&&!strcmp(f.trace,"QT"));f=(F){.found=true,.result={12,0,false}};assert(!run(&f,&c,&out)&&eq(out,sentinel));f=(F){.found=true,.result={12,202,true}};assert(!run(&f,&c,&out)&&eq(out,sentinel));
 c=base;c.dictionary=0;f=(F){0};assert(!run(&f,&c,&out)&&eq(out,sentinel)&&!strcmp(f.trace,"Q"));c=base;c.key.type_identity=99;f=(F){0};assert(!run(&f,&c,&out)&&eq(out,sentinel)&&!f.n);c=base;c.default_value.type_identity=99;f=(F){0};assert(!run(&f,&c,&out)&&eq(out,sentinel)&&!f.n);c=base;c.key.carrier=0;f=(F){0};assert(!run(&f,&c,&out)&&eq(out,sentinel)&&!f.n);
 c=base;c.key=(MOOriginalGenericValue){11,0,true};f=(F){.null_key_fails=true};assert(!run(&f,&c,&out)&&eq(out,sentinel)&&!strcmp(f.trace,"QT"));
 c=base;c.method_spec=0;f=(F){0};assert(!run(&f,&c,&out)&&eq(out,sentinel)&&!f.n);c=base;f=(F){0};assert(!run(&f,&c,0)&&!f.n);puts("PASS 16 original generic Dictionary.GetValueOrDefault source checks; abstract typed transport only");return 0;}
