#ifndef MARVEL_TEAM_PROMPT_FRAME_BACKING_H
#define MARVEL_TEAM_PROMPT_FRAME_BACKING_H
#include "animdata.h"
#include <string.h>

typedef enum {
    MARVEL_PROMPT_SHEET_UNKNOWN,
    MARVEL_PROMPT_SHEET_DIRECT,
    MARVEL_PROMPT_SHEET_L4,
    MARVEL_PROMPT_SHEET_L8
} MarvelTeamPromptSheetFormat;

typedef struct {
    uint16_t width, height;
    MarvelTeamPromptSheetFormat format;
} MarvelTeamPromptSheetShape;

/* Non-loading read of the exact completed sheet in this native view.
 * The caller must qualify its source, owner and backing through draw flush. */
typedef bool (*MarvelTeamPromptReadSheet)(void *, const AnimSet *, uint16_t,
                                          MarvelTeamPromptSheetShape *);

typedef enum {
    MARVEL_PROMPT_FRAME_UNQUALIFIED,
    MARVEL_PROMPT_FRAME_EMPTY,
    MARVEL_PROMPT_FRAME_READY
} MarvelTeamPromptFrameBacking;

static inline bool marvel_prompt_backing_section(const uint8_t *base, size_t size,
                                                  size_t *at, size_t count, size_t stride,
                                                  const uint8_t **out)
{
    if (!stride || *at > size || count > (size - *at) / stride)
        return false;
    *out = base + *at;
    *at += count * stride;
    return true;
}

typedef struct {
    TanmHeader header;
    TanmFrameImage image;
    const uint8_t *pieces, *groups;
} MarvelFramePieceSpan;

/* Bounded geometry only: caller retains the exact already accepted
 * immutable native blob and matching parsed view, and supplies the
 * actual selected native frame/variant, not the requested fallback.
 * Output must be disjoint from these held inputs. True includes the
 * canonical empty image; it establishes no sheet residency, piece
 * material, palette, draw or asset lineage. Pointers remain borrowed. */
static inline bool marvel_tanm_bound_frame_piece_span(
    const AnimSet *set, size_t verified_blob_size, uint16_t variant, uint32_t frame,
    MarvelFramePieceSpan *out)
{
    if (!out || !set || !set->blob || (const void *)set->hdr != set->blob ||
        verified_blob_size < sizeof(TanmHeader))
        return false;

    const uint8_t *base = set->blob;
    TanmHeader h;
    memcpy(&h, base, sizeof(h));
    if (h.magic != TANM_MAGIC || h.version != TANM_VERSION || h.paletteRows != 0 ||
        variant >= h.variantCount || frame >= h.frameCount ||
        h.frameCount > SIZE_MAX / h.variantCount)
        return false;

    size_t at = sizeof(h);
    const uint8_t *sheets, *palettes=NULL, *groups=NULL, *images, *anims, *frames, *pieces;
    if (!marvel_prompt_backing_section(base,verified_blob_size,&at,h.sheetCount,sizeof(uint32_t),&sheets) ||
        (h.paletteGroups &&
         (!marvel_prompt_backing_section(base,verified_blob_size,&at,h.paletteGroups,1024u,&palettes) ||
          !marvel_prompt_backing_section(base,verified_blob_size,&at,
                                         ((size_t)h.sheetCount+3u)&~(size_t)3u,1,&groups))) ||
        !marvel_prompt_backing_section(base,verified_blob_size,&at,
                                       (size_t)h.variantCount*h.frameCount,sizeof(TanmFrameImage),&images) ||
        !marvel_prompt_backing_section(base,verified_blob_size,&at,h.animCount,sizeof(TanmAnim),&anims) ||
        !marvel_prompt_backing_section(base,verified_blob_size,&at,h.frameCount,sizeof(TanmFrame),&frames) ||
        !marvel_prompt_backing_section(base,verified_blob_size,&at,h.pieceCount,sizeof(TanmPiece),&pieces) ||
        (const void *)set->sheetNames != sheets || set->palettes != palettes || set->sheetGroups != groups ||
        (const void *)set->frameImages != images || (const void *)set->frames != frames ||
        (const void *)set->anims != anims || (const void *)set->pieces != pieces)
        return false;

    const size_t image_index = (size_t)variant*h.frameCount + frame;
    if (image_index > UINT32_MAX) return false;
    TanmFrameImage image;
    memcpy(&image, images + image_index*sizeof(image), sizeof(image));
    if (image.pieceFirst == TANM_NONE ? image.pieceCount != 0 :
        !image.pieceCount || image.pieceFirst >= h.pieceCount ||
        image.pieceCount > h.pieceCount-image.pieceFirst)
        return false;

    *out = (MarvelFramePieceSpan){h, image, pieces, groups};
    return true;
}

/* Narrow preflight for a verified generated-palette or direct-color prompt
 * animation set. The caller supplies the same retained blob extent and
 * exact selected frame/variant that will be used by the stock draw.
 * Does not load, bind palettes, draw or prove the lifetime of a receipt. */
static inline MarvelTeamPromptFrameBacking marvel_team_prompt_frame_backing(
    const AnimSet *set, size_t verified_blob_size, uint16_t variant, uint32_t frame,
    MarvelTeamPromptReadSheet read_sheet, void *ctx)
{
    MarvelFramePieceSpan span;
    if (!marvel_tanm_bound_frame_piece_span(set, verified_blob_size, variant, frame, &span))
        return MARVEL_PROMPT_FRAME_UNQUALIFIED;
    const TanmHeader h = span.header;
    const TanmFrameImage image = span.image;
    const uint8_t *pieces = span.pieces, *groups = span.groups;
    if (image.pieceFirst == TANM_NONE)
        return MARVEL_PROMPT_FRAME_EMPTY;
    if (!read_sheet)
        return MARVEL_PROMPT_FRAME_UNQUALIFIED;

    /* Stock frameSheets admits at most 32 distinct sheets. Refuse rather
     * than let it silently omit part of the verified frame. */
    uint16_t used[32];
    MarvelTeamPromptSheetShape shape[32];
    unsigned used_count = 0;
    for (unsigned i = 0; i < image.pieceCount; ++i) {
        TanmPiece p;
        memcpy(&p, pieces + ((size_t)image.pieceFirst+i)*sizeof(p), sizeof(p));
        if (p.sheet >= h.sheetCount || !p.w || !p.h)
            return MARVEL_PROMPT_FRAME_UNQUALIFIED;
        unsigned k = 0;
        while (k < used_count && used[k] != p.sheet)
            ++k;
        if (k == used_count) {
            if (used_count == 32) return MARVEL_PROMPT_FRAME_UNQUALIFIED;
            const unsigned group = groups ? groups[p.sheet] : TANM_DIRECT;
            if (group != TANM_DIRECT && group >= h.paletteGroups)
                return MARVEL_PROMPT_FRAME_UNQUALIFIED;
            shape[k] = (MarvelTeamPromptSheetShape){0};
            if (!read_sheet(ctx,set,p.sheet,&shape[k]))
                return MARVEL_PROMPT_FRAME_UNQUALIFIED;
            const MarvelTeamPromptSheetFormat format = shape[k].format;
            if (group == TANM_DIRECT ? format != MARVEL_PROMPT_SHEET_DIRECT :
                format != MARVEL_PROMPT_SHEET_L4 && format != MARVEL_PROMPT_SHEET_L8)
                return MARVEL_PROMPT_FRAME_UNQUALIFIED;
            used[used_count++] = p.sheet;
        }
        if ((uint32_t)p.x+p.w > shape[k].width || (uint32_t)p.y+p.h > shape[k].height)
            return MARVEL_PROMPT_FRAME_UNQUALIFIED;
    }
    return MARVEL_PROMPT_FRAME_READY;
}
#endif
