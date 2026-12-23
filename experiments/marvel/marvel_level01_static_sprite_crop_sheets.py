"""Bounded static crop and atlas-piece coverage for canonical room art."""

import math


def _tuple(value, count):
    return type(value) is tuple and len(value) == count


def _exact_int(value):
    return type(value) is int or (
        type(value) is float and math.isfinite(value) and value.is_integer()
    )


def level01_static_sprite_crop_and_sheets(raw_crop, authored_effective_crop,
                                         source_texture_extent, native_image_extent,
                                         real_sheet_count, native_pieces):
    """Admit an already authenticated, visible, required static placement.

    The actual typed original crop and effective crop, original decoded
    texture extent, and exact paired native image/complete piece slice
    are from the same held writer/loader transaction; matching integers
    don't prove identity or transparency. Each piece is (sheet, x, y,
    width, height) with actual trim offset relative to the full image.
    This only guards representable crop and complete native sheet visits.
    """
    if (not _tuple(raw_crop, 4) or not _tuple(authored_effective_crop, 4) or
            not _tuple(source_texture_extent, 2) or not _tuple(native_image_extent, 2) or
            not all(_exact_int(n) for n in raw_crop + authored_effective_crop) or
            any(type(n) is not int or n <= 0 for n in source_texture_extent + native_image_extent) or
            type(real_sheet_count) is not int or not 0 < real_sheet_count <= 65535 or
            type(native_pieces) is not tuple or not 0 < len(native_pieces) <= 65535):
        return False

    x, y, w, h = map(int, raw_crop)
    if w < 0 or h < 0:
        return False
    tw, th = source_texture_extent
    if w == 0 or h == 0:
        x, y, w, h = 0, 0, tw, th
    if (x < 0 or y < 0 or not 0 < w <= 65535 or not 0 < h <= 65535 or
            x + w > tw or y + h > th or
            authored_effective_crop != (x, y, w, h) or native_image_extent != (w, h)):
        return False

    sheets = set()
    for piece in native_pieces:
        if not _tuple(piece, 5) or any(type(n) is not int for n in piece):
            return False
        sheet, dx, dy, pw, ph = piece
        if (not 0 <= sheet < real_sheet_count or dx < 0 or dy < 0 or
                pw <= 0 or ph <= 0 or dx + pw > w or dy + ph > h):
            return False
        sheets.add(sheet)
        if len(sheets) > 32:
            return False  # native stage draw silently omits the later distinct sheets
    return True
