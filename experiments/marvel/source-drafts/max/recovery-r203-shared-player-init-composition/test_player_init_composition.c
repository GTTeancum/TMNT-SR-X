#include "marvel_original_player_init_composition.h"
#include <assert.h>
#include <stdio.h>

typedef struct T {unsigned claim,owns,parent,receipt;bool badlease;} T;
static bool claim(void*v,const MarvelOriginalAnimatedObjectCall*a,const MarvelOriginalPlayerInitCompositionOps*o,MarvelOriginalPlayerInitLease*l)
{
    T*t=v;assert(a->object==11&&a->source_visit==12&&o->prefix&&o->animators&&o->flash&&o->tail);++t->claim;
    *l=(MarvelOriginalPlayerInitLease){{a->object+(t->badlease?1:0),a->source_visit},13,14};
    return true;
}
static bool receipt(void*v,const MarvelOriginalPlayerInitLease*l,const MarvelOriginalPlayerInitCompositionOps*o,unsigned offset,uint64_t prev,MarvelOriginalPlayerInitReceipt*r)
{T*t=v;(void)l;(void)o;(void)offset;(void)prev;(void)r;++t->receipt;return false;}
static bool owns(void*v,const MarvelOriginalAnimatedObjectCall*a,unsigned m)
{T*t=v;assert(a->object==11&&a->source_visit==12&&m==9592);++t->owns;return true;}
static bool parent(void*v,const MarvelOriginalAnimatedObjectCall*a)
{T*t=v;assert(a->object==11&&a->source_visit==12);++t->parent;return false;}
static bool compose(T*t,bool missing,MarvelOriginalPlayerInitReceipt*out)
{
    MarvelOriginalPlayerInitPrefixOps p={.ctx=t,.owns_method=owns,.character_init_complete=parent};
    MarvelOriginalPlayerInitAnimatorsOps n={0};
    MarvelOriginalPlayerFlashDefinitionOps f={0};
    MarvelOriginalPlayerInitTailOps x={0};
    MarvelOriginalPlayerInitCompositionOps o={t,&p,&n,&f,missing?0:&x,claim,receipt};
    return marvel_original_player_init_compose(&o,&(MarvelOriginalAnimatedObjectCall){11,12},out);
}
int main(void)
{
    unsigned cases=0;
    /* These are algebraic identity tokens only, not source-completed
     * receipts; no producer callback creates them during composition. */
    const MarvelOriginalPlayerInitLease l={{11,12},13,14};
    const MarvelOriginalPlayerInitReceipt good[4]={
        {{11,12},13,15,14,9592,0x88},{{11,12},13,16,15,9592,0x119},
        {{11,12},13,17,16,9592,0x232},{{11,12},13,18,17,9592,0x2ce}};
    for(unsigned i=0;i<4;++i){assert(marvel_original_player_init_receipt_chain_matches(&l,good,i,&good[i]));++cases;}
    MarvelOriginalPlayerInitReceipt r=good[2];
#define BAD(field,value) do{r=good[2];r.field=(value);assert(!marvel_original_player_init_receipt_chain_matches(&l,good,2,&r));++cases;}while(0)
    BAD(call.object,99);BAD(call.source_visit,99);BAD(chain,99);BAD(method,9595);
    BAD(next_offset,0x119);BAD(next_offset,0x2ce);BAD(predecessor,14);BAD(predecessor,0);
    BAD(receipt,14);BAD(receipt,16);BAD(receipt,15);BAD(receipt,0);
#undef BAD
    MarvelOriginalPlayerInitReceipt prev[2]={good[0],good[1]};
    prev[0].method=9594;assert(!marvel_original_player_init_receipt_chain_matches(&l,prev,2,&good[2]));++cases;
    prev[0]=good[0];prev[1].predecessor=99;assert(!marvel_original_player_init_receipt_chain_matches(&l,prev,2,&good[2]));++cases;
    assert(!marvel_original_player_init_receipt_chain_matches(&l,good,4,&good[3]));++cases;
    assert(!marvel_original_player_init_receipt_chain_matches(&l,0,1,&good[1]));++cases;
    assert(!marvel_original_player_init_receipt_chain_matches(0,good,0,&good[0]));++cases;
    T t={0};r=good[3];assert(!compose(&t,false,&r)&&t.claim==1&&t.owns==1&&t.parent==1&&!t.receipt&&!r.receipt);++cases;
    t=(T){.badlease=true};r=good[3];assert(!compose(&t,false,&r)&&t.claim==1&&!t.owns&&!t.parent&&!t.receipt&&!r.receipt);++cases;
    t=(T){0};r=good[3];assert(!compose(&t,true,&r)&&!t.claim&&!t.owns&&!t.parent&&!t.receipt&&!r.receipt);++cases;
    printf("PASS %u structural Player.Init composition/receipt checks; no full-source success fixture\n",cases);
}
