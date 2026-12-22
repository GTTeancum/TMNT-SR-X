#ifndef MARVEL_WEB_PULL_TIP_DIRECT_SHEET_H
#define MARVEL_WEB_PULL_TIP_DIRECT_SHEET_H

#include "marvel_prompt_sheet_install_receipt.h"
#include "marvel_web_pull_point_rgba8_borrow.h"

/* This subset needs the actual already-installed direct RGBA8 sheet
 * for the verified live tip piece. Caller retains the exact parsed
 * owner and its same real sheet receipt and independently reads its
 * current mount/install origin; never manufacture WebPull receipt data
 * from a prompt, a ready flag, or a descriptor address. No loading or
 * use-stamp changes; no shader, target, pose, or frame lifetime inferred. */
static inline bool marvel_web_pull_tip_direct_sheet_matches(
    const AnimSet *owner, const TanmPiece *piece, const C3D_Tex *actual_descriptor,
    const MarvelPromptSheetInstallReceipt *installed, MarvelPromptSheetOrigin current_origin)
{
    if (!piece || !piece->w || !piece->h ||
        !marvel_prompt_sheet_match_install(installed, owner, piece->sheet,
                                          actual_descriptor, current_origin))
        return false;

    /* Preserve the explicit no-palette subset; do not look up or install
     * a palette, discard a palette row, or accept a same-named texture. */
    if (owner->hdr->paletteGroups || owner->palettes ||
        actual_descriptor->filter != GPU_NEAREST ||
        !marvel_web_pull_rgba8_backing_matches(actual_descriptor,
                                              installed->backing, installed->size))
        return false;

    return (uint32_t)piece->x + piece->w <= actual_descriptor->width &&
           (uint32_t)piece->y + piece->h <= actual_descriptor->height;
}

#endif
