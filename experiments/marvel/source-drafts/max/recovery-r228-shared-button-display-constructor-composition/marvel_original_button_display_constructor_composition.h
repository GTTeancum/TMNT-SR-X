#ifndef MARVEL_ORIGINAL_BUTTON_DISPLAY_CONSTRUCTOR_COMPOSITION_H
#define MARVEL_ORIGINAL_BUTTON_DISPLAY_CONSTRUCTOR_COMPOSITION_H
#include "marvel_original_button_display_constructor_prefix.h"
#include "marvel_original_button_display_constructor_defaults.h"
#include "marvel_original_button_display_constructor_icons.h"
#include "marvel_original_button_display_constructor_style_settings.h"
#include "marvel_original_button_display_constructor_arrays.h"
#include "marvel_original_button_display_constructor_id_loop.h"

/* Same actual #14581 constructor occurrence, not local phase flags.
 * Genuine source provider must qualify all bound adapters and the
 * original supplied argument identity before entering any source body. */
typedef struct MarvelOriginalButtonDisplayCtorLease {
    MarvelOriginalAnimatedObjectCall call;
    uint64_t chain,entry_receipt;
} MarvelOriginalButtonDisplayCtorLease;
typedef struct MarvelOriginalButtonDisplayCtorReceipt {
    MarvelOriginalAnimatedObjectCall call;
    uint64_t chain,receipt,predecessor;
    unsigned method,next_offset;
} MarvelOriginalButtonDisplayCtorReceipt;
typedef struct MarvelOriginalButtonDisplayCtorCompositionOps {
    void *ctx;
    const MarvelOriginalButtonDisplayCtorPrefixOps *prefix;
    const MarvelOriginalButtonDisplayCtorDefaultsOps *defaults;
    const MarvelOriginalButtonDisplayCtorIconsOps *icons;
    const MarvelOriginalButtonDisplayCtorStyleSettingsOps *style;
    const MarvelOriginalButtonDisplayCtorArrayOps *arrays;
    const MarvelOriginalButtonDisplayCtorIdLoopOps *ids;
    bool (*claim_actual_constructor_chain)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleVec2,const struct MarvelOriginalButtonDisplayCtorCompositionOps *,MarvelOriginalButtonDisplayCtorLease *);
    /* Actual fresh source completion receipt after direct successful
     * segment return; same lease and predecessor mandatory. Must not
     * invent a completion or report historical source marker. */
    bool (*read_actual_phase_receipt)(void *,const MarvelOriginalButtonDisplayCtorLease *,const struct MarvelOriginalButtonDisplayCtorCompositionOps *,unsigned,uint64_t,MarvelOriginalButtonDisplayCtorReceipt *);
} MarvelOriginalButtonDisplayCtorCompositionOps;
/* Structural identity relation, NOT proof of source completion. */
bool marvel_original_button_display_ctor_receipt_matches(const MarvelOriginalButtonDisplayCtorLease *,const MarvelOriginalButtonDisplayCtorReceipt *,unsigned,const MarvelOriginalButtonDisplayCtorReceipt *);
bool marvel_original_button_display_constructor_compose(const MarvelOriginalButtonDisplayCtorCompositionOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleVec2,MarvelOriginalButtonDisplayCtorReceipt *);
#endif
