#ifndef MARVEL_ORIGINAL_PLAYER_INIT_COMPOSITION_H
#define MARVEL_ORIGINAL_PLAYER_INIT_COMPOSITION_H
#include "marvel_original_player_init_prefix.h"
#include "marvel_original_player_init_animators.h"
#include "marvel_original_player_init_flash_definitions.h"
#include "marvel_original_player_init_tail.h"

/* External genuine source occurrence identities, not local phase-complete
 * flags. Same actual Player and original #9592 source visit throughout. */
typedef struct MarvelOriginalPlayerInitLease {
    MarvelOriginalAnimatedObjectCall call;
    uint64_t chain;
    uint64_t entry_receipt;
} MarvelOriginalPlayerInitLease;
typedef struct MarvelOriginalPlayerInitReceipt {
    MarvelOriginalAnimatedObjectCall call;
    uint64_t chain;
    uint64_t receipt;
    uint64_t predecessor;
    unsigned method;
    unsigned next_offset;
} MarvelOriginalPlayerInitReceipt;

typedef struct MarvelOriginalPlayerInitCompositionOps {
    void *ctx;
    const MarvelOriginalPlayerInitPrefixOps *prefix; /* R198; complete exact Character.Init callback */
    const MarvelOriginalPlayerInitAnimatorsOps *animators; /* R199 */
    const MarvelOriginalPlayerFlashDefinitionOps *flash; /* R200 */
    const MarvelOriginalPlayerInitTailOps *tail; /* R202 */
    /* Does not issue fabricated owner tokens. Actual existing source root
     * occurrence must identify all bound adapters for this specific visit. */
    bool (*claim_actual_init_chain)(void *,const MarvelOriginalAnimatedObjectCall *,const struct MarvelOriginalPlayerInitCompositionOps *,MarvelOriginalPlayerInitLease *);
    /* Read genuine source-completed occurrence for the exact phase AFTER
     * successful direct source body return. Must prove active same source
     * lease, actual completion, fresh receipt and its predecessor. No
     * synthetic phase flag, omission, or historical receipt accepted. */
    bool (*read_actual_phase_receipt)(void *,const MarvelOriginalPlayerInitLease *,const struct MarvelOriginalPlayerInitCompositionOps *,unsigned,uint64_t,MarvelOriginalPlayerInitReceipt *);
} MarvelOriginalPlayerInitCompositionOps;
/* Pure structural relation, NOT a source-completion proof by itself. */
bool marvel_original_player_init_receipt_matches(const MarvelOriginalPlayerInitLease *,unsigned,uint64_t,const MarvelOriginalPlayerInitReceipt *);
bool marvel_original_player_init_receipt_chain_matches(const MarvelOriginalPlayerInitLease *,const MarvelOriginalPlayerInitReceipt *,unsigned,const MarvelOriginalPlayerInitReceipt *);
/* Optional direct source composition. Returns true only after all direct
 * original segments and genuine matching receipts. No active root binding. */
bool marvel_original_player_init_compose(const MarvelOriginalPlayerInitCompositionOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalPlayerInitReceipt *);
#endif
