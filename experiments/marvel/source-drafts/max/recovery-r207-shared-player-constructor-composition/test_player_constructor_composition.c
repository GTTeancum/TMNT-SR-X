#include "marvel_original_player_constructor_composition.h"
#include <assert.h>
#include <stdio.h>
typedef struct T {unsigned claim,owns,receipts,parent;bool badlease;} T;
static bool claim(void*v,const MarvelOriginalAnimatedObjectCall*a,const MarvelOriginalPlayerCtorCompositionOps*o,MarvelOriginalPlayerCtorLease*l){
    T*t=v;assert(a->object==11&&a->source_visit==12&&o->prefix&&o->fields&&o->postbase);++t->claim;
    *l=(MarvelOriginalPlayerCtorLease){{a->object+(t->badlease?1:0),a->source_visit},13,14};return true;
}
static bool unavailable_prefix(void*v,const MarvelOriginalAnimatedObjectCall*a,unsigned m){T*t=v;assert(a->object==11&&a->source_visit==12&&m==9581);++t->owns;return false;}
static bool receipt_unavailable(void*v,const MarvelOriginalPlayerCtorLease*l,const MarvelOriginalPlayerCtorCompositionOps*o,const MarvelOriginalAnimatedObjectCall*b,unsigned m,unsigned end,unsigned next,uint64_t prev,MarvelOriginalPlayerCtorReceipt*r)
{T*t=v;(void)l;(void)o;(void)b;(void)m;(void)end;(void)next;(void)prev;(void)r;++t->receipts;return false;}
static bool unavailable_parent(void*v,const MarvelOriginalPlayerCtorLease*l,const MarvelOriginalAnimatedObjectCall*b)
{T*t=v;(void)l;(void)b;++t->parent;return false;}
static bool run(T*t,bool missing,MarvelOriginalPlayerCtorReceipt*out){
    MarvelOriginalPlayerCtorPrefixOps p={.ctx=t,.owns_method=unavailable_prefix};
    MarvelOriginalPlayerCtorFieldsTailOps f={0};MarvelOriginalPlayerCtorPostbaseOps b={0};
    MarvelOriginalPlayerCtorCompositionOps o={t,&p,&f,missing?0:&b,claim,0,unavailable_parent,receipt_unavailable};
    return marvel_original_player_constructor_compose(&o,&(MarvelOriginalAnimatedObjectCall){11,12},out);
}
int main(void){
    unsigned cases=0;
    /* Algebraic opaque token relations only: never return one of these
     * as genuine source completion in the actual composition fixture. */
    const MarvelOriginalPlayerCtorLease l={{11,12},13,14};
    const MarvelOriginalAnimatedObjectCall parent={11,99};
    const MarvelOriginalPlayerCtorReceipt chain[4]={
        {{11,12},{11,12},13,15,14,9581,0xf4,0xf4},
        {{11,12},{11,12},13,16,15,9581,0x1fc,0x1fc},
        {{11,12},{11,99},13,17,16,4989,0x401,0x202},
        {{11,12},{11,12},13,18,17,9581,0x221,0x221}};
    for(unsigned i=0;i<4;++i){assert(marvel_original_player_ctor_receipt_chain_matches(&l,i<2?0:&parent,chain,i,&chain[i]));++cases;}
    MarvelOriginalPlayerCtorReceipt r;
#define BAD(field,value) do{r=chain[2];r.field=(value);assert(!marvel_original_player_ctor_receipt_chain_matches(&l,&parent,chain,2,&r));++cases;}while(0)
    BAD(player_call.object,55);BAD(player_call.source_visit,99);
    BAD(body_call.object,55);BAD(body_call.source_visit,12);
    BAD(chain,99);BAD(receipt,0);BAD(receipt,14);BAD(receipt,15);BAD(receipt,16);
    BAD(predecessor,0);BAD(predecessor,15);BAD(method,9581);BAD(body_end,0x3ff);BAD(player_next,0x1fc);BAD(player_next,0x221);
#undef BAD
    const MarvelOriginalAnimatedObjectCall wrong1={12,99},wrong2={11,12};
    assert(!marvel_original_player_ctor_receipt_chain_matches(&l,&wrong1,chain,2,&chain[2]));++cases;
    assert(!marvel_original_player_ctor_receipt_chain_matches(&l,&wrong2,chain,2,&chain[2]));++cases;
    assert(!marvel_original_player_ctor_receipt_chain_matches(&l,0,chain,2,&chain[2]));++cases;
    assert(!marvel_original_player_ctor_receipt_chain_matches(&l,&parent,chain,2,&chain[3]));++cases;
    r=chain[3];r.body_call=parent;assert(!marvel_original_player_ctor_receipt_chain_matches(&l,&parent,chain,3,&r));++cases;
    MarvelOriginalPlayerCtorReceipt prior[3]={chain[0],chain[1],chain[2]};prior[2].body_end=0x400;
    assert(!marvel_original_player_ctor_receipt_chain_matches(&l,&parent,prior,3,&chain[3]));++cases;
    prior[2]=chain[2];prior[1].receipt=prior[0].receipt;assert(!marvel_original_player_ctor_receipt_chain_matches(&l,&parent,prior,3,&chain[3]));++cases;
    assert(!marvel_original_player_ctor_receipt_chain_matches(&l,&parent,chain,4,&chain[3]));++cases;
    T t={0};r=chain[3];assert(!run(&t,false,&r)&&t.claim==1&&t.owns==1&&!t.parent&&!t.receipts&&!r.receipt);++cases;
    t=(T){.badlease=true};r=chain[3];assert(!run(&t,false,&r)&&t.claim==1&&!t.owns&&!t.parent&&!t.receipts&&!r.receipt);++cases;
    t=(T){0};r=chain[3];assert(!run(&t,true,&r)&&!t.claim&&!t.owns&&!t.parent&&!t.receipts&&!r.receipt);++cases;
    printf("PASS %u structural Player constructor composition/receipt cases; no complete parent fixture\n",cases);
}
