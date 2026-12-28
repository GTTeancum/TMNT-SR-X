#include "marvel_original_cutscene_cast_instance.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct{char trace[16];unsigned n,fail,wrong;bool null_map,found,null_hit;}F;
static bool hit(F*f,char ch){assert(f->n<sizeof(f->trace)-1);f->trace[f->n++]=ch;return f->n!=f->fail;}
static bool equal(MOOriginalGenericValue a,MOOriginalGenericValue b){return a.type_identity==b.type_identity&&a.carrier==b.carrier&&a.null_reference==b.null_reference;}
static bool own(void*v,const MOOriginalCutsceneCastInstanceCall*c,unsigned m){F*f=v;assert(c->cutscene==10&&c->source_visit==11&&c->guid.type_identity==12&&c->guid.carrier==13&&!c->guid.null_reference&&m==18796);return hit(f,'P');}
static bool mapfield(void*v,const MOOriginalCutsceneCastInstanceCall*c,uint32_t field,MOOriginalDictionaryRef*out){F*f=v;assert(c->cutscene==10&&field==0x04002963u);*out=f->null_map?0:14;return hit(f,'M');}
static bool claim(void*v,const MOOriginalCutsceneCastInstanceCall*c,MOOriginalDictionaryRef map,unsigned il,uint32_t spec,uint32_t key,uint32_t val,MOOriginalDictionaryGetValueCall*out){F*f=v;assert(c->cutscene==10&&map==(f->null_map?0:14)&&il==8&&spec==0x2b000402u&&key==0x01000063u&&val==0x02000bdcu);*out=(MOOriginalDictionaryGetValueCall){map,15,spec,12,16,c->guid,{16,0,true}};
 switch(f->wrong){case 1:out->dictionary=99;break;case 2:out->method_spec=0;break;case 3:out->key.carrier=99;break;case 4:out->default_value=(MOOriginalGenericValue){16,99,false};break;case 5:out->default_value.type_identity=99;break;case 0:break;default:assert(0);}return hit(f,'C');}
static bool owndict(void*v,const MOOriginalDictionaryGetValueCall*c,unsigned m){F*f=v;assert(m==12246&&c->dictionary==(f->null_map?0:14)&&c->source_visit==15&&c->method_spec==0x2b000402u&&c->key_type==12&&c->value_type==16&&equal(c->key,(MOOriginalGenericValue){12,13,false})&&equal(c->default_value,(MOOriginalGenericValue){16,0,true}));return hit(f,'Q');}
static bool lookup(void*v,const MOOriginalDictionaryGetValueCall*c,uint32_t m,bool*found,MOOriginalGenericValue*out){F*f=v;assert(c->dictionary==14&&m==0x0a00075du);*found=f->found;*out=f->null_hit?(MOOriginalGenericValue){16,0,true}:(MOOriginalGenericValue){16,17,false};return hit(f,'T');}
static bool run(F*f,MOOriginalGenericValue*out){const MOOriginalDictionaryGetValueOps d={f,owndict,lookup};const MOOriginalCutsceneCastInstanceOps o={f,&d,own,mapfield,claim};const MOOriginalCutsceneCastInstanceCall c={10,11,{12,13,false}};return mo_original_cutscene_get_cast_instance(&o,&c,out);}
int main(void){const MOOriginalGenericValue sentinel={90,91,false},null={16,0,true};MOOriginalGenericValue out=sentinel;F f={.found=true};assert(run(&f,&out)&&equal(out,(MOOriginalGenericValue){16,17,false})&&!strcmp(f.trace,"PMCQT"));for(unsigned i=1;i<=5;i++){f=(F){.found=true,.fail=i};out=sentinel;assert(!run(&f,&out)&&equal(out,sentinel)&&f.n==i&&!strncmp(f.trace,"PMCQT",i));}
 f=(F){.found=true,.null_hit=true};assert(run(&f,&out)&&equal(out,null)&&!strcmp(f.trace,"PMCQT"));f=(F){.found=false};assert(run(&f,&out)&&equal(out,null)&&!strcmp(f.trace,"PMCQT"));f=(F){.null_map=true};out=sentinel;assert(!run(&f,&out)&&equal(out,sentinel)&&!strcmp(f.trace,"PMCQ"));
 for(unsigned i=1;i<=5;i++){f=(F){.found=true,.wrong=i};out=sentinel;assert(!run(&f,&out)&&equal(out,sentinel)&&!strcmp(f.trace,"PMC"));}
 puts("PASS 14 original Cutscene.GetCastInstance direct generic source checks; abstract only");return 0;}
