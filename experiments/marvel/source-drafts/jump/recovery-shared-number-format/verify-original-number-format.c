#include "marvel_original_number_format.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct{char trace[24];unsigned n,fail,reads,sets;bool null_culture,null_format,null_cast,null_literal;MOOriginalNumberFormatRef cache,after_store,final_value,set_target;}F;
static bool hit(F*f,char ch){assert(f->n<sizeof(f->trace)-1);f->trace[f->n++]=ch;return f->n!=f->fail;}
static void ck(const MOOriginalNumberFormatCall*c){assert(c->source_visit==7);}
static bool own(void*v,const MOOriginalNumberFormatCall*c,unsigned m){ck(c);assert(m==12236);return hit(v,'Q');}
static bool readcache(void*v,const MOOriginalNumberFormatCall*c,uint32_t field,MOOriginalNumberFormatRef*out){F*f=v;ck(c);assert(field==0x04001de7u);if(f->reads==1&&f->after_store)f->cache=f->after_store;if(f->reads>=2&&f->final_value)f->cache=f->final_value;++f->reads;*out=f->cache;return hit(f,'R');}
static bool culture(void*v,const MOOriginalNumberFormatCall*c,MOOriginalNumberFormatRef*out){F*f=v;ck(c);*out=f->null_culture?0:11;return hit(f,'C');}
static bool number(void*v,MOOriginalNumberFormatRef r,MOOriginalNumberFormatRef*out){F*f=v;assert(r==11);*out=f->null_format?0:12;return hit(f,'N');}
static bool clone(void*v,MOOriginalNumberFormatRef r,MOOriginalNumberFormatRef*out){assert(r==12);*out=13;return hit(v,'L');}
static bool cast(void*v,MOOriginalNumberFormatRef r,MOOriginalNumberFormatRef*out){F*f=v;assert(r==13);*out=f->null_cast?0:14;return hit(f,'T');}
static bool writecache(void*v,const MOOriginalNumberFormatCall*c,uint32_t field,MOOriginalNumberFormatRef r){F*f=v;ck(c);assert(field==0x04001de7u&&r==(f->null_cast?0:14));if(!hit(f,'W'))return false;f->cache=r;return true;}
static bool literal(void*v,const MOOriginalNumberFormatCall*c,uint32_t token,MOOriginalNumberFormatRef*out){F*f=v;ck(c);assert(token==0x70001b5bu);*out=f->null_literal?0:15;return hit(f,'D');}
static bool sep(void*v,MOOriginalNumberFormatRef r,MOOriginalNumberFormatRef s){F*f=v;assert(r&&r==f->cache&&s==15);if(!hit(f,'S'))return false;f->set_target=r;++f->sets;return true;}
static bool run(F*f,MOOriginalNumberFormatRef*out){MOOriginalNumberFormatOps o={f,own,readcache,culture,number,clone,cast,writecache,literal,sep};const MOOriginalNumberFormatCall c={7};return mo_original_helpers_get_number_format(&o,&c,out);}
int main(void){const char*t="QRCNLTWRDSR";F f={0};MOOriginalNumberFormatRef r=77;assert(run(&f,&r)&&r==14&&!strcmp(f.trace,t)&&f.sets==1&&f.set_target==14&&f.reads==3);for(unsigned i=1;i<=strlen(t);i++){f=(F){.fail=i};r=77;assert(!run(&f,&r)&&r==77&&f.n==i&&!strncmp(f.trace,t,i));}
 f=(F){.cache=20,.after_store=21};assert(run(&f,&r)&&r==21&&!strcmp(f.trace,"QRR")&&!f.sets&&f.reads==2);for(unsigned i=1;i<=3;i++){f=(F){.cache=20,.fail=i};r=77;assert(!run(&f,&r)&&r==77&&f.n==i&&!strncmp(f.trace,"QRR",i));}
 f=(F){.after_store=22,.final_value=23};assert(run(&f,&r)&&r==23&&f.set_target==22&&f.sets==1&&!strcmp(f.trace,t));f=(F){.null_culture=true};r=77;assert(!run(&f,&r)&&r==77&&!strcmp(f.trace,"QRC"));f=(F){.null_format=true};assert(!run(&f,&r)&&r==77&&!strcmp(f.trace,"QRCN"));f=(F){.null_cast=true};assert(!run(&f,&r)&&r==77&&!strcmp(f.trace,"QRCNLTWRD")&&!f.sets&&!f.cache);f=(F){.null_literal=true};assert(!run(&f,&r)&&r==77&&!strcmp(f.trace,"QRCNLTWRD")&&!f.sets&&f.cache==14);puts("PASS 21 original Helpers.NumberFormat lazy metadata cache checks, abstract only");return 0;}
