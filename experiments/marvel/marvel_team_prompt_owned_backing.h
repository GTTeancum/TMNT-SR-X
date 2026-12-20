#ifndef MARVEL_TEAM_PROMPT_OWNED_BACKING_H
#define MARVEL_TEAM_PROMPT_OWNED_BACKING_H

/* Product Xbox only: the provenance and private-sheet overlays are opt-in. */
#include "marvel_team_special_prompt_overlay.h"
#include "marvel_team_prompt_frame_backing.h"
#include "marvel_prompt_private_view.h"

/* Check the exact retained draw view before submitting any sprites. The
 * caller holds its real metadata pin and sheet installs through the eventual
 * synchronous draw/flush, and supplies a non-reentrant read-only sheet
 * verifier. This borrow does not extend either lifetime. */
static inline MarvelTeamPromptFrameBacking marvel_team_prompt_owned_backing(
    const Animator *animator, const MarvelTeamPromptBinding *binding,
    const MarvelPromptPrivateView *owner, uint16_t variant, uint32_t frame,
    MarvelTeamPromptReadSheet read_sheet, void *ctx)
{
#ifdef TMNX_MARVEL_PACK_PROVENANCE
    if (!owner || !owner->opened || !owner->metadata_lease ||
        marvel_team_prompt_owning_pack(animator,binding) != MARVEL_TEAM_PROMPT_READY ||
        !animator->visible || animatorFrame(animator) != frame)
        return MARVEL_PROMPT_FRAME_UNQUALIFIED;
    MarvelPackBorrow pack;
    if (!marvelNativeBorrowPack(binding->pack_lease,&pack) ||
        !pack.set || pack.set != animator->set || pack.verified_manifest_key != binding->expected_manifest_key ||
        !pack.resident_size || owner->view.blob != pack.set->blob || owner->view.hdr != pack.set->hdr)
        return MARVEL_PROMPT_FRAME_UNQUALIFIED;
    return marvel_team_prompt_frame_backing(&owner->view,pack.resident_size,
                                             variant,frame,read_sheet,ctx);
#else
    (void)animator; (void)binding; (void)owner; (void)variant;
    (void)frame; (void)read_sheet; (void)ctx;
    return MARVEL_PROMPT_FRAME_UNQUALIFIED;
#endif
}
#endif
