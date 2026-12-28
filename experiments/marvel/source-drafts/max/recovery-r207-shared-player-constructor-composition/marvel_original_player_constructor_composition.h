#ifndef MARVEL_ORIGINAL_PLAYER_CONSTRUCTOR_COMPOSITION_H
#define MARVEL_ORIGINAL_PLAYER_CONSTRUCTOR_COMPOSITION_H
#include "marvel_original_player_constructor_prefix.h"
#include "marvel_original_player_constructor_fields_tail.h"
#include "marvel_original_player_constructor_postbase.h"

/* Optional adapter source occurrence identities. Actual source owner
 * must provide genuine receipts; these are never synthetic flags. */
typedef struct MarvelOriginalPlayerCtorLease {
    MarvelOriginalAnimatedObjectCall player_call;
    uint64_t chain;
    uint64_t entry_receipt;
} MarvelOriginalPlayerCtorLease;
typedef struct MarvelOriginalPlayerCtorReceipt {
    MarvelOriginalAnimatedObjectCall player_call;
    MarvelOriginalAnimatedObjectCall body_call;
    uint64_t chain;
    uint64_t receipt;
    uint64_t predecessor;
    unsigned method;
    unsigned body_end;
    unsigned player_next;
} MarvelOriginalPlayerCtorReceipt;
typedef struct MarvelOriginalPlayerCtorCompositionOps {
    void *ctx;
    const MarvelOriginalPlayerCtorPrefixOps *prefix;
    const MarvelOriginalPlayerCtorFieldsTailOps *fields;
    const MarvelOriginalPlayerCtorPostbaseOps *postbase;
    bool (*claim_actual_ctor_chain)(void *,const MarvelOriginalAnimatedObjectCall *,const struct MarvelOriginalPlayerCtorCompositionOps *,MarvelOriginalPlayerCtorLease *);
    /* Real reached #4989 nonvirtual child at Player IL01fd, same actual
     * allocation, distinct child source occurrence. No fake completed
     * source or partial Character ctor proof. */
    bool (*claim_character_ctor)(void *,const MarvelOriginalPlayerCtorLease *,uint64_t,MarvelOriginalAnimatedObjectCall *);
    bool (*run_complete_character_ctor)(void *,const MarvelOriginalPlayerCtorLease *,const MarvelOriginalAnimatedObjectCall *);
    /* Actual completion of direct body, external source occurrence
     * proof; called only after actual successful body return. */
    bool (*read_actual_receipt)(void *,const MarvelOriginalPlayerCtorLease *,const struct MarvelOriginalPlayerCtorCompositionOps *,const MarvelOriginalAnimatedObjectCall *,unsigned,unsigned,unsigned,uint64_t,MarvelOriginalPlayerCtorReceipt *);
} MarvelOriginalPlayerCtorCompositionOps;
/* Structural relationship only, never proof of completed source. */
bool marvel_original_player_ctor_receipt_chain_matches(const MarvelOriginalPlayerCtorLease *,const MarvelOriginalAnimatedObjectCall *,const MarvelOriginalPlayerCtorReceipt *,unsigned,const MarvelOriginalPlayerCtorReceipt *);
bool marvel_original_player_constructor_compose(const MarvelOriginalPlayerCtorCompositionOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalPlayerCtorReceipt *);
#endif
