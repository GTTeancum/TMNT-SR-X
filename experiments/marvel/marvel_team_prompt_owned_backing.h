#ifndef MARVEL_TEAM_PROMPT_OWNED_BACKING_H
#define MARVEL_TEAM_PROMPT_OWNED_BACKING_H

/* Product Xbox only: the provenance and private-sheet overlays are opt-in. */
#include "marvel_team_prompt_parse_adopt.h"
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
        !pack.resident_size || owner->retained_data != pack.set || owner->view.blob != pack.set->blob || owner->view.hdr != pack.set->hdr)
        return MARVEL_PROMPT_FRAME_UNQUALIFIED;
    return marvel_team_prompt_frame_backing(&owner->view,pack.resident_size,
                                             variant,frame,read_sheet,ctx);
#else
    (void)animator; (void)binding; (void)owner; (void)variant;
    (void)frame; (void)read_sheet; (void)ctx;
    return MARVEL_PROMPT_FRAME_UNQUALIFIED;
#endif
}

/* Private product route: the live Player owner supplies its exact adopted
 * set. The opened sheet view must still pin that set; its actual metadata
 * owner revalidates the pin and returns the verified allocation extent.
 * read_sheet must match the installs against independently observed live
 * descriptors. Keep these leases through the eventual draw and flush. */
static inline MarvelTeamPromptFrameBacking marvel_team_prompt_prepare_adopted_draw(
    const Animator *prompt, const AnimSet *set,
    uint32_t verified_clip_count, int32_t teamattack1, int32_t teamattack2,
    const MarvelPromptPrivateView *owner, uint16_t variant, uint8_t alpha,
    const MarvelTeamPromptAnchor *anchor, MarvelTeamPromptReadSheet read_sheet,
    void *sheet_ctx, MarvelTeamPromptDraw *out)
{
    if (!owner || !owner->opened || !owner->metadata_lease || !set ||
        owner->retained_data != set || !owner->ops.read_retained_extent || !out)
        return MARVEL_PROMPT_FRAME_UNQUALIFIED;
    size_t verified_blob_size = 0;
    if (!owner->ops.read_retained_extent(owner->ops.ctx,set,owner->metadata_lease,&verified_blob_size) ||
        verified_blob_size < sizeof(TanmHeader) ||
        owner->view.blob != set->blob || owner->view.hdr != set->hdr ||
        marvel_team_prompt_admit_adopted_animator(prompt,set,verified_clip_count,
                                                  teamattack1,teamattack2) != MARVEL_TEAM_PROMPT_READY)
        return MARVEL_PROMPT_FRAME_UNQUALIFIED;
    MarvelTeamPromptDraw draw;
    if (marvel_team_prompt_read_draw_admitted(prompt,alpha,anchor,&draw) != MARVEL_TEAM_PROMPT_READY)
        return MARVEL_PROMPT_FRAME_UNQUALIFIED;
    const MarvelTeamPromptFrameBacking backing = marvel_team_prompt_frame_backing(
        &owner->view,verified_blob_size,variant,draw.frame,read_sheet,sheet_ctx);
    if (backing == MARVEL_PROMPT_FRAME_READY)
        *out = draw;
    return backing;
}
#endif
