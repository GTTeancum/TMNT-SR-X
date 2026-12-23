"""Supported Level01 original texture row to existing native Stage writer."""

from collections import namedtuple
import math

OriginalTexture = namedtuple(
    "OriginalTexture",
    "guid name texture position crop origin parallax rotation base_rgba "
    "horizontal_flip vertical_flip translucent start_active start_visible"
)
WriterTexture = namedtuple("WriterTexture", "guid row")


def _tuple(value, n):
    return type(value) is tuple and len(value) == n


def _real(n):
    return type(n) in (float, int) and abs(n) <= 3.4028234663852886e38 and math.isfinite(n)


def _asset_path(value):
    if type(value) is not str or not value or "\x00" in value or ":" in value:
        return False
    parts = value.replace("\\", "/").split("/")
    return all(p and p not in (".", "..") for p in parts)


def level01_static_texture_writer_row(source, layer_name, resolved_texture_key,
                                     authored_crop, texture_extent,
                                     observed_neutral_tint):
    """Project an already authenticated typed TextureGameObject.

    All facts describe the same retained required placement. The original
    winning texture and original final layer name are provided by their
    actual owners; matching names alone aren't proof. The existing draw
    only admits true zero rotation and proved neutral color throughout
    this covered visit. This first subset claims neither live tint
    completion nor any coverage outside the authenticated draw scope.
    """
    if (type(source) is not OriginalTexture or type(source.guid) is not bytes or
            len(source.guid) != 16 or not any(source.guid) or type(source.name) is not str or
            type(layer_name) is not str or not layer_name or "\x00" in layer_name or
            not _asset_path(source.texture) or source.texture != resolved_texture_key or
            observed_neutral_tint is not True or
            not _tuple(source.base_rgba, 4) or
            not all(type(n) is int and n == 255 for n in source.base_rgba) or
            not _real(source.rotation) or source.rotation != 0 or
            not all(type(v) is bool for v in (source.horizontal_flip, source.vertical_flip,
                source.translucent, source.start_active, source.start_visible))):
        return None
    for value, width in ((source.position, 3), (source.crop, 4),
                         (source.origin, 2), (source.parallax, 2)):
        if not _tuple(value, width) or not all(_real(n) for n in value):
            return None

    if (not all(int(n) == n for n in source.crop) or
            not _tuple(authored_crop, 4) or not all(type(n) is int for n in authored_crop) or
            not _tuple(texture_extent, 2) or not all(type(n) is int and n > 0 for n in texture_extent)):
        return None
    x, y, w, h = map(int, source.crop)
    tw, th = texture_extent
    if w < 0 or h < 0:
        return None
    if not w or not h:
        x, y, w, h = 0, 0, tw, th
    if (x < 0 or y < 0 or not 0 < w <= 65535 or not 0 < h <= 65535 or
            x + w > tw or y + h > th or authored_crop != (x, y, w, h)):
        return None

    return WriterTexture(source.guid, {
        "common": {
            "type": "TextureGameObject", "name": source.name, "pos": source.position,
            "priority": layer_name, "startActive": source.start_active,
        },
        "texture": source.texture, "crop": authored_crop, "origin": source.origin,
        "parallax": source.parallax, "flipH": source.horizontal_flip,
        "flipV": source.vertical_flip, "rotation": source.rotation,
        "color": source.base_rgba, "translucent": source.translucent,
        "startVisible": source.start_visible,
    })
