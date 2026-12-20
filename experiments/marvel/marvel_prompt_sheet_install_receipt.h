#ifndef MARVEL_PROMPT_SHEET_INSTALL_RECEIPT_H
#define MARVEL_PROMPT_SHEET_INSTALL_RECEIPT_H
/* Xbox only: these are the actual descriptor fields queued by C2D. */
#include <citro3d.h>
#include "animdata.h"

typedef struct {
    uint64_t verified_anm_key, mount_epoch, anm_generation;
    uint64_t verified_t3x_origin, install_generation;
} MarvelPromptSheetOrigin;

typedef struct {
    MarvelPromptSheetOrigin origin;
    const AnimSet *owner;
    const C3D_Tex *descriptor;
    const void *backing;
    uint32_t size;
    uint16_t width, height, sheet;
    GPU_TEXCOLOR format;
    uint8_t filter;
} MarvelPromptSheetInstallReceipt;

static inline bool marvel_prompt_sheet_origin_available(MarvelPromptSheetOrigin origin)
{
    return origin.verified_anm_key && origin.mount_epoch && origin.anm_generation &&
        origin.verified_t3x_origin && origin.install_generation;
}

static inline bool marvel_prompt_sheet_origin_same(MarvelPromptSheetOrigin a,
                                                    MarvelPromptSheetOrigin b)
{
    return a.verified_anm_key == b.verified_anm_key && a.mount_epoch == b.mount_epoch &&
        a.anm_generation == b.anm_generation && a.verified_t3x_origin == b.verified_t3x_origin &&
        a.install_generation == b.install_generation;
}

static inline const C3D_Tex *marvel_prompt_sheet_ready_descriptor(const AnimSet *owner, unsigned sheet)
{
    if (!owner || !owner->hdr || owner->sharesSheets || !owner->sheets || !owner->sheetState ||
        sheet >= owner->hdr->sheetCount || owner->sheetState[sheet] != 1)
        return NULL;
    return &((const C3D_Tex *)owner->sheets)[sheet];
}

/* Only capture after the selected owner successfully imported the exact
 * verified bytes. The install generation belongs to that resource owner.
 * It must change before eviction, replacement, remount or in-place upload. */
static inline bool marvel_prompt_sheet_capture_install(const AnimSet *owner, uint16_t sheet,
    MarvelPromptSheetOrigin origin, MarvelPromptSheetInstallReceipt *out)
{
    if (!out || !marvel_prompt_sheet_origin_available(origin))
        return false;
    const C3D_Tex *tex = marvel_prompt_sheet_ready_descriptor(owner,sheet);
    if (!tex || !tex->data || !tex->width || !tex->height || !tex->size)
        return false;
    *out = (MarvelPromptSheetInstallReceipt){
        .origin=origin,.owner=owner,.descriptor=tex,.backing=tex->data,.size=tex->size,
        .width=tex->width,.height=tex->height,.sheet=sheet,.format=tex->fmt,.filter=tex->filter
    };
    return true;
}

/* 'live' is read independently from the actual selected resource owner, not
 * copied from this receipt. The accepted owner and verified bytes must stay
 * retained through the caller's synchronous native draw and flush. */
static inline bool marvel_prompt_sheet_match_install(const MarvelPromptSheetInstallReceipt *r,
    const AnimSet *owner, unsigned sheet, const C3D_Tex *descriptor, MarvelPromptSheetOrigin live)
{
    if (!r || !descriptor || r->owner != owner || r->sheet != sheet || r->descriptor != descriptor ||
        !marvel_prompt_sheet_origin_available(live) || !marvel_prompt_sheet_origin_same(r->origin,live) ||
        marvel_prompt_sheet_ready_descriptor(owner,sheet) != descriptor)
        return false;
    return r->backing && descriptor->data == r->backing && descriptor->size == r->size &&
        descriptor->width == r->width && descriptor->height == r->height &&
        descriptor->fmt == r->format && descriptor->filter == r->filter;
}
#endif
