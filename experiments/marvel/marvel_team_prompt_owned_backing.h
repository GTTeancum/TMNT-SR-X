#ifndef MARVEL_TEAM_PROMPT_OWNED_BACKING_H
#define MARVEL_TEAM_PROMPT_OWNED_BACKING_H

/* Product Xbox only: the provenance and private-sheet overlays are opt-in. */
#include "marvel_team_prompt_parse_adopt.h"
#include "marvel_team_prompt_frame_backing.h"
#include "marvel_prompt_private_view.h"

typedef struct {
    const MarvelPromptPrivateView *owner;
    const MarvelPromptAnimationImport *adopted; /* same retained parent as installation */
    void *ctx;
    /* Resolve the exact currently installed slot in the already-held view.
     * live_origin is observed from the live product owner, not echoed from
     * the returned receipt. Both observations are non-reentrant and borrowed
     * until this synchronous draw drains; this adapter mints no lifetime. */
    bool (*read_live)(void *,const AnimSet *,unsigned,
                      const MarvelPromptSheetInstallReceipt **,MarvelPromptSheetOrigin *);
} MarvelTeamPromptLiveBacking;

static inline bool marvel_team_prompt_live_sheet_matches(
    const MarvelTeamPromptLiveBacking *live, const AnimSet *view,
    unsigned sheet, const C3D_Tex *descriptor)
{
    if (!live || !live->owner || !live->owner->opened || !live->owner->metadata_lease ||
        !live->adopted || !live->adopted->set || live->adopted->set != live->owner->retained_data ||
        !live->adopted->selected_occurrence || !live->read_live ||
        view != &live->owner->view || !descriptor ||
        marvel_prompt_sheet_ready_descriptor(view,sheet) != descriptor)
        return false;
    const MarvelPromptSheetInstallReceipt *receipt = NULL;
    MarvelPromptSheetOrigin origin = {0};
    return live->read_live(live->ctx,view,sheet,&receipt,&origin) &&
        origin.verified_anm_key == live->adopted->verified_anm_key &&
        origin.mount_epoch == live->adopted->mount_epoch &&
        origin.anm_generation == live->adopted->anm_generation &&
        marvel_prompt_sheet_match_install(receipt,view,sheet,descriptor,origin);
}

/* Shape read for the existing frame/group/crop preflight. Do not call the
 * lazy native sheet lookup, reload a source, or publish partial outputs. */
static inline bool marvel_team_prompt_read_live_sheet(void *ctx, const AnimSet *view,
    uint16_t sheet, MarvelTeamPromptSheetShape *out)
{
    if (!out)
        return false;
    const C3D_Tex *tex = marvel_prompt_sheet_ready_descriptor(view,sheet);
    if (!marvel_team_prompt_live_sheet_matches(ctx,view,sheet,tex) || tex->filter != GPU_NEAREST)
        return false;
    MarvelTeamPromptSheetFormat format;
    switch (tex->fmt) {
    case GPU_RGBA8: case GPU_RGBA5551: format = MARVEL_PROMPT_SHEET_DIRECT; break;
    case GPU_L4: format = MARVEL_PROMPT_SHEET_L4; break;
    case GPU_L8: format = MARVEL_PROMPT_SHEET_L8; break;
    default: return false;
    }
    *out = (MarvelTeamPromptSheetShape){tex->width,tex->height,format};
    return true;
}

/* Callback for the final native draw. The frame preflight must already have
 * checked all pieces of this same draw; the caller holds the same view pin
 * and installs through flush. Validate the exact descriptor passed by the
 * native submit wrapper, not a newly discovered or substituted texture. */
static inline bool marvel_team_prompt_verify_live_draw_sheet(void *ctx, const AnimSet *view,
    unsigned sheet, const C3D_Tex *descriptor)
{
    return marvel_team_prompt_live_sheet_matches(ctx,view,sheet,descriptor) &&
        descriptor->filter == GPU_NEAREST;
}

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

/* Private product route: revalidate the Player's actual adopted ANM and
 * the latest installed descriptors under one live context. Pass that same
 * context to the final draw verifier; keep its leases through flush. */
static inline MarvelTeamPromptFrameBacking marvel_team_prompt_prepare_adopted_draw(
    const Animator *prompt, uint32_t verified_clip_count, int32_t teamattack1, int32_t teamattack2,
    MarvelTeamPromptLiveBacking *live, uint16_t variant, uint8_t alpha,
    const MarvelTeamPromptAnchor *anchor, MarvelTeamPromptDraw *out)
{
    if (!live || !live->adopted || !live->read_live || !out)
        return MARVEL_PROMPT_FRAME_UNQUALIFIED;
    const MarvelPromptPrivateView *owner = live->owner;
    const AnimSet *set = live->adopted->set;
    if (!owner || !owner->opened || !owner->metadata_lease || !set ||
        owner->retained_data != set || !owner->ops.read_retained_extent)
        return MARVEL_PROMPT_FRAME_UNQUALIFIED;
    size_t verified_blob_size = 0;
    if (!owner->ops.read_retained_extent(owner->ops.ctx,set,owner->metadata_lease,&verified_blob_size) ||
        verified_blob_size < sizeof(TanmHeader) ||
        verified_blob_size != live->adopted->resident_size ||
        owner->view.blob != set->blob || owner->view.hdr != set->hdr ||
        marvel_team_prompt_admit_adopted_animator(prompt,set,verified_clip_count,
                                                  teamattack1,teamattack2) != MARVEL_TEAM_PROMPT_READY)
        return MARVEL_PROMPT_FRAME_UNQUALIFIED;
    MarvelTeamPromptDraw draw;
    if (marvel_team_prompt_read_draw_admitted(prompt,alpha,anchor,&draw) != MARVEL_TEAM_PROMPT_READY)
        return MARVEL_PROMPT_FRAME_UNQUALIFIED;
    const MarvelTeamPromptFrameBacking backing = marvel_team_prompt_frame_backing(
        &owner->view,verified_blob_size,variant,draw.frame,marvel_team_prompt_read_live_sheet,live);
    if (backing == MARVEL_PROMPT_FRAME_READY)
        *out = draw;
    return backing;
}
#endif
