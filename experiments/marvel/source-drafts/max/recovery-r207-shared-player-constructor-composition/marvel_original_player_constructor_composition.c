#include "marvel_original_player_constructor_composition.h"
#define CALL(o,n,...) ((o)->n && (o)->n((o)->ctx,__VA_ARGS__))
static bool same(const MarvelOriginalAnimatedObjectCall *a,const MarvelOriginalAnimatedObjectCall *b)
{return a && b && a->object && a->source_visit && a->object==b->object && a->source_visit==b->source_visit;}
static bool parent(const MarvelOriginalPlayerCtorLease *l,const MarvelOriginalAnimatedObjectCall *b)
{return b && b->object==l->player_call.object && b->source_visit && b->source_visit!=l->player_call.source_visit;}
static const struct Phase {unsigned method,body_end,player_next;} phases[]={
    {9581,0x00f4,0x00f4},{9581,0x01fc,0x01fc},{4989,0x0401,0x0202},{9581,0x0221,0x0221}
};
static bool receipt(const MarvelOriginalPlayerCtorLease *l,const MarvelOriginalAnimatedObjectCall *b,unsigned n,uint64_t predecessor,const MarvelOriginalPlayerCtorReceipt *r)
{
    const struct Phase *p=&phases[n];
    const MarvelOriginalAnimatedObjectCall *body=n==2?b:&l->player_call;
    return l->chain && l->entry_receipt && predecessor && r && r->receipt &&
        r->receipt!=l->entry_receipt && r->receipt!=predecessor && r->predecessor==predecessor &&
        same(&l->player_call,&r->player_call) && same(body,&r->body_call) &&
        (n!=2 || parent(l,b)) && r->chain==l->chain && r->method==p->method &&
        r->body_end==p->body_end && r->player_next==p->player_next;
}
bool marvel_original_player_ctor_receipt_chain_matches(const MarvelOriginalPlayerCtorLease *l,const MarvelOriginalAnimatedObjectCall *b,const MarvelOriginalPlayerCtorReceipt *seen,unsigned n,const MarvelOriginalPlayerCtorReceipt *next)
{
    if (!l || !next || n>=4 || (n&&!seen)) return false;
    uint64_t predecessor=l->entry_receipt;
    for(unsigned i=0;i<n;++i){
        if (!receipt(l,b,i,predecessor,&seen[i])) return false;
        for(unsigned j=0;j<i;++j)if(seen[j].receipt==seen[i].receipt)return false;
        predecessor=seen[i].receipt;
    }
    if (!receipt(l,b,n,predecessor,next)) return false;
    for(unsigned i=0;i<n;++i)if(seen[i].receipt==next->receipt)return false;
    return true;
}
static bool completed(const MarvelOriginalPlayerCtorCompositionOps *o,const MarvelOriginalPlayerCtorLease *l,const MarvelOriginalAnimatedObjectCall *b,MarvelOriginalPlayerCtorReceipt seen[4],unsigned n)
{
    const struct Phase *p=&phases[n];
    const MarvelOriginalAnimatedObjectCall *body=n==2?b:&l->player_call;
    const uint64_t predecessor=n?seen[n-1].receipt:l->entry_receipt;
    MarvelOriginalPlayerCtorReceipt r={0};
    if (!CALL(o,read_actual_receipt,l,o,body,p->method,p->body_end,p->player_next,predecessor,&r) ||
        !marvel_original_player_ctor_receipt_chain_matches(l,b,seen,n,&r)) return false;
    seen[n]=r;return true;
}
bool marvel_original_player_constructor_compose(const MarvelOriginalPlayerCtorCompositionOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalPlayerCtorReceipt *out)
{
    if (!out) return false;
    *out=(MarvelOriginalPlayerCtorReceipt){0};
    MarvelOriginalPlayerCtorLease l={0};
    MarvelOriginalPlayerCtorReceipt seen[4]={0};
    MarvelOriginalAnimatedObjectCall b={0};
    if (!o || !a || !a->object || !a->source_visit || !o->prefix || !o->fields || !o->postbase || !o->read_actual_receipt ||
        !CALL(o,claim_actual_ctor_chain,a,o,&l) || !same(a,&l.player_call) || !l.chain || !l.entry_receipt) return false;
    if (!marvel_original_player_constructor_prefix(o->prefix,a) || !completed(o,&l,0,seen,0) ||
        !marvel_original_player_constructor_fields_tail(o->fields,a) || !completed(o,&l,0,seen,1)) return false;
    /* Only after actual pre-base fields: require real complete #4989
     * source owner at exact nonvirtual call. Missing owner stops here. */
    if (!o->run_complete_character_ctor ||
        !CALL(o,claim_character_ctor,&l,seen[1].receipt,&b) || !parent(&l,&b) ||
        !CALL(o,run_complete_character_ctor,&l,&b) || !completed(o,&l,&b,seen,2)) return false;
    /* R206 independently requalifies actual full parent receipt on
     * same original Player visit; nothing here writes a synthetic flag. */
    if (!marvel_original_player_constructor_postbase(o->postbase,a) ||
        !completed(o,&l,&b,seen,3)) return false;
    *out=seen[3];return true;
}
#undef CALL
