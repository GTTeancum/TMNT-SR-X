#ifndef MARVEL_WEB_PULL_TIP_NATIVE_PIECE_H
#define MARVEL_WEB_PULL_TIP_NATIVE_PIECE_H

#include "marvel_team_prompt_frame_backing.h"
#include "marvel_web_pull_point_footprint.h"

typedef struct {
    uint32_t image_ordinal, first_piece;
    uint16_t piece_count;
    TanmPiece piece; /* writer's seven physical fields, reserved zero */
} MarvelWebPullEmittedTipPiece;

/* Positive ordinary one-piece retained-tip subset only. Held inputs
 * are the same accepted native blob/parsed view and the independently
 * authenticated writer ledger row for this real matched authored/native
 * occurrence. Provide the actual native frame and selected fallback
 * variant, not a guessed name or a reassociated writer row. Output is
 * disjoint and only written on success. No sheet decode, residency,
 * point address, source winner, or geometry for empty/multipiece frames. */
static inline bool marvel_web_pull_tip_native_piece(
    const AnimSet *set, size_t verified_blob_size, uint16_t selected_variant,
    uint32_t native_frame, const MarvelWebPullEmittedTipPiece *writer, TanmPiece *out)
{
    MarvelFramePieceSpan span;
    if (!writer || !out || writer->piece_count != 1 || writer->piece.reserved ||
        !marvel_tanm_bound_frame_piece_span(set, verified_blob_size,
                                           selected_variant, native_frame, &span) ||
        span.image.pieceCount != writer->piece_count || span.image.reserved ||
        span.image.pieceFirst != writer->first_piece)
        return false;

    const size_t actual_image = (size_t)selected_variant * span.header.frameCount + native_frame;
    if (actual_image != writer->image_ordinal)
        return false;

    TanmPiece piece;
    memcpy(&piece, span.pieces + (size_t)span.image.pieceFirst * sizeof(piece), sizeof(piece));
    if (piece.reserved || piece.sheet >= span.header.sheetCount || !piece.w || !piece.h ||
        piece.sheet != writer->piece.sheet || piece.x != writer->piece.x ||
        piece.y != writer->piece.y || piece.w != writer->piece.w ||
        piece.h != writer->piece.h || piece.offX != writer->piece.offX ||
        piece.offY != writer->piece.offY)
        return false;

    *out = piece;
    return true;
}

/* Point-geometry join for the actual ordinary PLACE_PIXEL visit of the
 * verified whole piece, with no clip or stretch. Caller authenticates
 * same piece/sheet and actual submitted call, endpoint/scale snapshot,
 * and real flips. The guard compares exact submitted crop/direction;
 * it does not re-create placement, assume the authored anchor, prove
 * texture residency, or assert an original FNA pose/sample. */
static inline bool marvel_web_pull_tip_piece_matches_point_submission(
    const TanmPiece *piece, bool actual_flip_x, bool actual_flip_y,
    const MarvelWebPointSubmission *submission)
{
    if (!piece || !submission || !piece->w || !piece->h ||
        submission->actual_call != MARVEL_WEB_POINT_IMAGE_AT ||
        submission->scale_x != 1.0f ||
        submission->scale_y != (actual_flip_y ? -1.0f : 1.0f) ||
        submission->sub_width != piece->w || submission->sub_height != piece->h ||
        submission->backing_width < 8 || submission->backing_height < 8)
        return false;

    MarvelWebPointUVCrop crop;
    if (!marvel_web_pull_point_uv_crop(
            submission->uv_left, submission->uv_right, submission->uv_top,
            submission->uv_bottom, submission->scale_x, submission->scale_y,
            submission->backing_width, submission->backing_height,
            submission->sub_width, submission->sub_height, &crop))
        return false;

    return crop.x.first == piece->x && crop.x.end == (uint32_t)piece->x + piece->w &&
           crop.y.first == piece->y && crop.y.end == (uint32_t)piece->y + piece->h &&
           crop.orientation.x_reversed == actual_flip_x &&
           crop.orientation.y_reversed == actual_flip_y;
}

#endif
