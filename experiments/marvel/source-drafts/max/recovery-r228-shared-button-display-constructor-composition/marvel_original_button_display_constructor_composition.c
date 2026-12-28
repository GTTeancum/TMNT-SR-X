#include "marvel_original_button_display_constructor_composition.h"
#define CALL(o,m,...) ((o)->m && (o)->m((o)->ctx,__VA_ARGS__))
static const unsigned offsets[]={0x45,0xd4,0xec,0x150,0x1ca,0x212};
static bool same_call(const MarvelOriginalAnimatedObjectCall *a,const MarvelOriginalAnimatedObjectCall *b)
{return a->object && a->source_visit && a->object==b->object && a->source_visit==b->source_visit;}
static bool one_matches(const MarvelOriginalButtonDisplayCtorLease *l,unsigned i,uint64_t predecessor,const MarvelOriginalButtonDisplayCtorReceipt *r)
{
    return l && r && i<6 && l->chain && l->entry_receipt && predecessor &&
        same_call(&l->call,&r->call) && r->chain==l->chain && r->method==14581 &&
        r->next_offset==offsets[i] && r->predecessor==predecessor &&
        r->receipt && r->receipt!=predecessor && r->receipt!=l->entry_receipt;
}
bool marvel_original_button_display_ctor_receipt_matches(const MarvelOriginalButtonDisplayCtorLease *l,const MarvelOriginalButtonDisplayCtorReceipt *seen,unsigned n,const MarvelOriginalButtonDisplayCtorReceipt *next)
{
    if (!l || !next || n>=6 || (n&&!seen)) return false;
    uint64_t prev=l->entry_receipt;
    for (unsigned i=0;i<n;++i) {
        if (!one_matches(l,i,prev,&seen[i])) return false;
        for (unsigned j=0;j<i;++j) if (seen[i].receipt==seen[j].receipt) return false;
        prev=seen[i].receipt;
    }
    if (!one_matches(l,n,prev,next)) return false;
    for (unsigned i=0;i<n;++i) if (next->receipt==seen[i].receipt) return false;
    return true;
}
static bool completed(const MarvelOriginalButtonDisplayCtorCompositionOps *o,const MarvelOriginalButtonDisplayCtorLease *l,MarvelOriginalButtonDisplayCtorReceipt *seen,unsigned n)
{
    MarvelOriginalButtonDisplayCtorReceipt r={0};
    uint64_t prev=n?seen[n-1].receipt:l->entry_receipt;
    if (!CALL(o,read_actual_phase_receipt,l,o,offsets[n],prev,&r) ||
        !marvel_original_button_display_ctor_receipt_matches(l,seen,n,&r)) return false;
    seen[n]=r;return true;
}
bool marvel_original_button_display_constructor_compose(const MarvelOriginalButtonDisplayCtorCompositionOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalButtonStyleVec2 supplied_origin,MarvelOriginalButtonDisplayCtorReceipt *out)
{
    if (!out) return false;
    *out=(MarvelOriginalButtonDisplayCtorReceipt){0};
    MarvelOriginalButtonDisplayCtorLease l={0};
    MarvelOriginalButtonDisplayCtorReceipt seen[6]={0};
    if (!o || !a || !a->object || !a->source_visit ||
        !o->prefix || !o->defaults || !o->icons || !o->style || !o->arrays || !o->ids ||
        !o->read_actual_phase_receipt ||
        !CALL(o,claim_actual_constructor_chain,a,supplied_origin,o,&l) ||
        !same_call(a,&l.call) || !l.chain || !l.entry_receipt) return false;
    /* Every actual frozen canonical source segment called directly,
     * independently retains its own completed-prerequisite gate.
     * Callback receipt proof is separate from successful source return. */
    if (!marvel_original_button_display_constructor_prefix(o->prefix,a) || !completed(o,&l,seen,0) ||
        !marvel_original_button_display_constructor_defaults(o->defaults,a) || !completed(o,&l,seen,1) ||
        !marvel_original_button_display_constructor_icons(o->icons,a,supplied_origin) || !completed(o,&l,seen,2) ||
        !marvel_original_button_display_constructor_style_settings(o->style,a) || !completed(o,&l,seen,3) ||
        !marvel_original_button_display_constructor_arrays(o->arrays,a) || !completed(o,&l,seen,4) ||
        !marvel_original_button_display_constructor_id_loop(o->ids,a) || !completed(o,&l,seen,5)) return false;
    *out=seen[5];return true;
}
#undef CALL
