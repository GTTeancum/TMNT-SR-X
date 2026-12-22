#ifndef MARVEL_WEB_PULL_TIP_NATIVE_PIECE_H
#define MARVEL_WEB_PULL_TIP_NATIVE_PIECE_H

#include "marvel_team_prompt_frame_backing.h"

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

#endif
