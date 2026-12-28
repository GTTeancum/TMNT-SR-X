#include "marvel_original_player_init_composition.h"
#define CALL(o,n,...) ((o)->n && (o)->n((o)->ctx,__VA_ARGS__))
static bool same(const MarvelOriginalAnimatedObjectCall *a,const MarvelOriginalAnimatedObjectCall *b)
{return a->object && a->source_visit && a->object==b->object && a->source_visit==b->source_visit;}
bool marvel_original_player_init_receipt_matches(const MarvelOriginalPlayerInitLease *l,unsigned offset,uint64_t predecessor,const MarvelOriginalPlayerInitReceipt *r)
{
    if (!l || !r || !l->chain || !l->entry_receipt || !predecessor ||
        !same(&l->call,&r->call) || l->chain!=r->chain || r->method!=9592 ||
        r->next_offset!=offset || r->predecessor!=predecessor ||
        !r->receipt || r->receipt==predecessor || r->receipt==l->entry_receipt) return false;
    return offset==0x88 || offset==0x119 || offset==0x232 || offset==0x2ce;
}
bool marvel_original_player_init_receipt_chain_matches(const MarvelOriginalPlayerInitLease *l,const MarvelOriginalPlayerInitReceipt *seen,unsigned n,const MarvelOriginalPlayerInitReceipt *next)
{
    static const unsigned offsets[]={0x88,0x119,0x232,0x2ce};
    if (!l || !next || n>=4 || (n&&!seen)) return false;
    uint64_t predecessor=l->entry_receipt;
    for(unsigned i=0;i<n;++i){
        if (!marvel_original_player_init_receipt_matches(l,offsets[i],predecessor,&seen[i])) return false;
        for(unsigned j=0;j<i;++j) if (seen[j].receipt==seen[i].receipt) return false;
        predecessor=seen[i].receipt;
    }
    if (!marvel_original_player_init_receipt_matches(l,offsets[n],predecessor,next)) return false;
    for(unsigned i=0;i<n;++i) if (seen[i].receipt==next->receipt) return false;
    return true;
}
static bool completed(const MarvelOriginalPlayerInitCompositionOps *o,const MarvelOriginalPlayerInitLease *l,unsigned offset,MarvelOriginalPlayerInitReceipt seen[4],unsigned n)
{
    const uint64_t predecessor=n?seen[n-1].receipt:l->entry_receipt;
    MarvelOriginalPlayerInitReceipt r={0};
    if (!CALL(o,read_actual_phase_receipt,l,o,offset,predecessor,&r) ||
        !marvel_original_player_init_receipt_chain_matches(l,seen,n,&r)) return false;
    seen[n]=r;
    return true;
}
bool marvel_original_player_init_compose(const MarvelOriginalPlayerInitCompositionOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalPlayerInitReceipt *out)
{
    if (!out) return false;
    *out=(MarvelOriginalPlayerInitReceipt){0};
    MarvelOriginalPlayerInitLease l={0};
    MarvelOriginalPlayerInitReceipt seen[4]={0};
    if (!o || !a || !a->object || !a->source_visit || !o->prefix || !o->animators || !o->flash || !o->tail ||
        !o->read_actual_phase_receipt ||
        !CALL(o,claim_actual_init_chain,a,o,&l) || !same(a,&l.call) || !l.chain || !l.entry_receipt) return false;
    /* Direct exact shared source segments, no transport callback can
     * stand in for one. Existing segment predecessor gates also remain
     * mandatory: completed_prefix / completed_animators /
     * completed_flash_definitions. True is only necessary, not sufficient:
     * separately read actual source completion for this occurrence. */
    if (!marvel_original_player_init_prefix(o->prefix,a) || !completed(o,&l,0x88,seen,0) ||
        !marvel_original_player_init_animators(o->animators,a) || !completed(o,&l,0x119,seen,1) ||
        !marvel_original_player_init_flash_definitions(o->flash,a) || !completed(o,&l,0x232,seen,2) ||
        !marvel_original_player_init_tail(o->tail,a) || !completed(o,&l,0x2ce,seen,3)) return false;
    *out=seen[3];
    return true;
}
#undef CALL
