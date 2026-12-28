#include <assert.h>
#include <stdio.h>
#include "marvel_original_button_display_constructor_composition.h"
typedef struct F {unsigned claim,owner,first,receipts;bool bad_lease,bad_chain,deny_claim;} F;
static bool claim(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalButtonStyleVec2 p,const MarvelOriginalButtonDisplayCtorCompositionOps*o,MarvelOriginalButtonDisplayCtorLease*out)
{
    F*f=v;assert(a->object==20&&a->source_visit==21&&p.x==-4&&p.y==9.5f&&o->prefix&&o->defaults&&o->icons&&o->style&&o->arrays&&o->ids);
    ++f->claim;*out=(MarvelOriginalButtonDisplayCtorLease){{f->bad_lease?99:a->object,a->source_visit},f->bad_chain?0:30,31};return !f->deny_claim;
}
static bool actual_receipt(void*v,const MarvelOriginalButtonDisplayCtorLease*l,const MarvelOriginalButtonDisplayCtorCompositionOps*o,unsigned offset,uint64_t previous,MarvelOriginalButtonDisplayCtorReceipt*out)
{F*f=v;(void)l;(void)o;(void)offset;(void)previous;(void)out;++f->receipts;return false;}
static bool own(void*v,const MarvelOriginalAnimatedObjectCall*a,unsigned m){F*f=v;assert(a->object==20&&a->source_visit==21&&m==14581);++f->owner;return true;}
static bool first(void*v,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalButtonStyleVec2*out){F*f=v;assert(a->object==20&&a->source_visit==21);(void)out;++f->first;return false;}
static bool run(F*f,bool missing,MarvelOriginalButtonDisplayCtorReceipt*out){
    MarvelOriginalButtonDisplayCtorPrefixOps p={.ctx=f,.owns_method=own,.vector2_zero=first};
    MarvelOriginalButtonDisplayCtorDefaultsOps d={0};
    MarvelOriginalButtonDisplayCtorIconsOps i={0};
    MarvelOriginalButtonDisplayCtorStyleSettingsOps s={0};
    MarvelOriginalButtonDisplayCtorArrayOps ar={0};
    MarvelOriginalButtonDisplayCtorIdLoopOps ids={0};
    MarvelOriginalButtonDisplayCtorCompositionOps o={f,&p,&d,&i,&s,&ar,missing?NULL:&ids,claim,actual_receipt};
    return marvel_original_button_display_constructor_compose(&o,&(MarvelOriginalAnimatedObjectCall){20,21},(MarvelOriginalButtonStyleVec2){-4,9.5f},out);
}
int main(void){
    const MarvelOriginalButtonDisplayCtorLease l={{20,21},30,31};
    const unsigned ends[]={0x45,0xd4,0xec,0x150,0x1ca,0x212};
    MarvelOriginalButtonDisplayCtorReceipt r[6]={0},bad={0};
    unsigned n=0;
    /* Pure structural positive tokens only; never supplied by live
     * read_actual_phase_receipt callback or used to simulate completion. */
    for(unsigned i=0;i<6;++i){r[i]=(MarvelOriginalButtonDisplayCtorReceipt){{20,21},30,32+i,31+i,14581,ends[i]};assert(marvel_original_button_display_ctor_receipt_matches(&l,r,i,&r[i]));++n;}
    for(unsigned i=0;i<6;++i){
#define BAD(field,value) do{bad=r[i];bad.field=(value);assert(!marvel_original_button_display_ctor_receipt_matches(&l,r,i,&bad));++n;}while(0)
        BAD(call.object,99);BAD(call.source_visit,99);BAD(chain,99);BAD(receipt,0);BAD(receipt,31);BAD(receipt,r[i].predecessor);BAD(predecessor,99);BAD(method,13895);BAD(next_offset,0);
        if(i>1){BAD(receipt,32);}
#undef BAD
    }
    for(unsigned i=0;i<5;++i){MarvelOriginalButtonDisplayCtorReceipt broken[6];for(unsigned j=0;j<6;++j)broken[j]=r[j];broken[i].predecessor=99;assert(!marvel_original_button_display_ctor_receipt_matches(&l,broken,5,&r[5]));++n;}
    assert(!marvel_original_button_display_ctor_receipt_matches(&l,r,6,&r[5]));++n;
    assert(!marvel_original_button_display_ctor_receipt_matches(&l,NULL,1,&r[1]));++n;
    F f={0};bad=r[5];assert(!run(&f,false,&bad)&&f.claim==1&&f.owner==1&&f.first==1&&!f.receipts&&!bad.receipt);++n;
    f=(F){.bad_lease=true};bad=r[5];assert(!run(&f,false,&bad)&&f.claim==1&&!f.owner&&!f.first&&!f.receipts&&!bad.receipt);++n;
    f=(F){.bad_chain=true};bad=r[5];assert(!run(&f,false,&bad)&&f.claim==1&&!f.owner&&!f.receipts&&!bad.receipt);++n;
    f=(F){.deny_claim=true};bad=r[5];assert(!run(&f,false,&bad)&&f.claim==1&&!f.owner&&!f.receipts&&!bad.receipt);++n;
    f=(F){0};bad=r[5];assert(!run(&f,true,&bad)&&!f.claim&&!f.owner&&!f.receipts&&!bad.receipt);++n;
    printf("PASS %u structural original ButtonDisplay constructor composition checks; no actual completed constructor fixture\n",n);
}
