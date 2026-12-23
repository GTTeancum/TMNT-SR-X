"""Owned Stage01 static texture producer, never writes assets or classifies unknown rows.

The outer layout mirrors cooked_scene_read.c; a complete envelope is admitted
only for the exact cooked main/companion pair. A typed texture receipt is
not final material authority: final visibility/tint and native writer append
must still be observed, not inferred from these serialized fields.
"""
from collections import namedtuple
from pathlib import Path
import math
import struct
import uuid
import zlib

from marvel_level01_static_texture_writer_row import OriginalTexture

MAIN = "Level/Scene2d/Level01/Level01"
COMPANION = MAIN + "Art"
WRAPPER = "ParisSerializer.GameObjectDataReadWriter"
TEXTURE = "ParisSerializer.TextureGameObjectReadWriter"
PREFIX = "ParisSerializer."
Occurrence = namedtuple("Occurrence", "guid kind name position priority starts_active payload")
TextureReceipt = namedtuple("TextureReceipt", "occurrence original triggered_rgba image_extent effective_crop")
RoomCapture = namedtuple("RoomCapture", "main_order base_guids rows textures")
SceneGroup = namedtuple("SceneGroup", "difficulty members name group_type")
SourcePair = namedtuple("SourcePair", "main_order base_guids rows groups")

class Reader:
    def __init__(self, data):
        self.data, self.at = memoryview(data), 0

    def take(self, count):
        if count < 0 or self.at + count > len(self.data):
            raise ValueError("truncated cooked field")
        start = self.at
        self.at += count
        return bytes(self.data[start:self.at])

    def i32(self):
        return struct.unpack("<i", self.take(4))[0]

    def f32(self):
        result = struct.unpack("<f", self.take(4))[0]
        if not math.isfinite(result):
            raise ValueError("nonfinite authored field")
        return result

    def flag(self):
        value = self.take(1)[0]
        if value not in (0, 1):
            raise ValueError("unsupported nonboolean field")
        return bool(value)

    def text(self):
        size = 0
        for i in range(5):
            value = self.take(1)[0]
            if i == 4 and value > 7:
                raise ValueError("invalid string length")
            size |= (value & 127) << (7 * i)
            if value < 128:
                return self.take(size).decode("utf-8", "strict")
        raise ValueError("unterminated string length")

    def expect(self, expected):
        if self.text() != expected:
            raise ValueError("unexpected typed reader")

    def count(self):
        value = self.i32()
        if not 0 <= value <= len(self.data) - self.at:
            raise ValueError("invalid cooked count")
        return value

    def guid(self):
        value = self.text()
        if len(value) != 36 or any(value[i] != "-" for i in (8, 13, 18, 23)):
            raise ValueError("invalid textual GUID")
        return uuid.UUID(value).bytes

    def end(self):
        if self.at != len(self.data):
            raise ValueError("unconsumed typed payload")

def _ordinary_raw_deflate(path):
    raw = path.read_bytes()
    decoder = zlib.decompressobj(-15)
    data = decoder.decompress(raw, 16 * 1024 * 1024)
    if not decoder.eof or decoder.unused_data or decoder.unconsumed_tail:
        raise ValueError("incomplete or unbounded raw DEFLATE member")
    return data

def _scene(data, *, retain_metadata=False):
    r = Reader(data)
    r.expect(PREFIX + "Scene2dReadWriter")
    background = tuple(r.take(4))
    base = r.text()
    camera_type = r.i32()
    records = []
    for _ in range(r.count()):
        r.expect(WRAPPER)
        kind = r.text()
        p = Reader(r.take(r.i32() - 4))
        p.text()  # instance property metadata, not a template key
        if p.i32() != 0:
            raise ValueError("unsupported nonflat cooked occurrence")
        guid, name = p.guid(), p.text()
        pos = tuple(p.f32() for _ in range(3))
        p.expect(PREFIX + "RenderPriorityIDReadWriter")
        priority, active = p.text(), p.flag()
        payload = p.take(len(p.data) - p.at)
        if r.text() != "":  # outer serialized GameObjectData template key
            raise ValueError("unsupported cooked template")
        records.append(Occurrence(guid, kind, name, pos, priority, active, payload))
    groups = []
    for _ in range(r.count()):
        difficulty = r.i32()
        members = tuple(r.guid() for _ in range(r.count()))
        name = r.text()
        groups.append(SceneGroup(difficulty, members, name, r.i32()))
    hud = r.text()
    music = r.text()
    music_intro = r.text()
    offset = (r.f32(),r.f32())
    playfield = r.text()
    spawner = r.flag()
    r.end()
    guids = tuple(row.guid for row in records)
    if len(set(guids)) != len(guids) or any(not any(key) for key in guids):
        raise ValueError("ambiguous authored occurrence identity")
    result=(base, playfield, tuple(records), tuple(groups))
    if retain_metadata:
        return result+(dict(background=background,camera_type=camera_type,hud=hud,music=music,
            music_intro=music_intro,offset=offset,spawner=spawner),)
    return result

def _texture_receipt(row, extent_for_key):
    p = Reader(row.payload)
    crop = tuple(p.f32() for _ in range(4))
    flip_x = p.flag()
    origin = tuple(p.f32() for _ in range(2))
    parallax = tuple(p.f32() for _ in range(2))
    rotation = p.f32()
    rgba = tuple(p.take(4))
    key = p.text()
    translucent = p.flag()
    triggered = tuple(p.take(4))
    flip_y = p.flag()
    p.end()
    extent = extent_for_key(key)
    if (type(extent) is not tuple or len(extent) != 2 or
            any(type(i) is not int or i <= 0 for i in extent) or
            any(not x.is_integer() for x in crop)):
        raise ValueError("unsupported texture extent/crop")
    x,y,w,h = map(int,crop)
    tw,th = extent
    if w < 0 or h < 0:
        raise ValueError("negative crop")
    if not w or not h:
        x,y,w,h = 0,0,tw,th
    if x < 0 or y < 0 or x+w > tw or y+h > th:
        raise ValueError("crop exceeds original decoded texture")
    # TextureGameObject's serialized prefix is StartActive, not a separate
    # StartVisible. That effective state is a real owner result and must
    # be supplied before projecting into native writer rows.
    fields = dict(guid=row.guid, name=row.name, texture=key,
                  position=row.position, crop=crop, origin=origin, parallax=parallax,
                  rotation=rotation, base_rgba=rgba, horizontal_flip=flip_x,
                  vertical_flip=flip_y, translucent=translucent, start_active=row.starts_active)
    return TextureReceipt(row, fields, triggered, extent, (x,y,w,h))

def capture_level01_source_pair(content_root):
    """Capture the genuine main source plus companion membership and groups.

    No companion flattening, runtime activation or ownership classification.
    """
    root = Path(content_root)
    base, playfield, main, groups = _scene(_ordinary_raw_deflate(root / (MAIN + ".zpbn")))
    base_base, _, companion, _ = _scene(_ordinary_raw_deflate(root / (COMPANION + ".zpbn")))
    main_by_id = {row.guid: row for row in main}
    if (base != COMPANION.replace("/", "\\") or base_base != "" or
            playfield != "Level\\Playfield\\Level01\\Level01" or
            len(main) != 417 or len(companion) != 14 or
            not all(row.guid in main_by_id and row.kind == main_by_id[row.guid].kind
                    for row in companion)):
        raise ValueError("not the authentic already-flattened New York pair")
    return SourcePair(tuple(main_by_id), tuple(row.guid for row in companion), main, groups)

def capture_level01_static_textures(content_root, extent_for_key):
    """Decode actual cooked source, yielding all rows and known typed texture fields.

    Caller owns extent_for_key: resolve exact original key to actual decoded
    supported image dimensions, never an alias or inventory-only observation.
    No companion flattening, field projection or native file production.
    """
    source = capture_level01_source_pair(content_root)
    textures = tuple(_texture_receipt(row, extent_for_key)
                     for row in source.rows if row.kind == TEXTURE)
    return RoomCapture(source.main_order, source.base_guids, source.rows, textures)

def project_static_writer_row(receipt, authored_winning_layer, authored_winning_texture,
                              actual_start_visible, observed_neutral_tint):
    """Call only for actual original material/visibility decision and matching receipt."""
    from marvel_level01_static_texture_writer_row import level01_static_texture_writer_row
    if type(actual_start_visible) is not bool:
        return None
    native_input = OriginalTexture(**receipt.original, start_visible=actual_start_visible)
    return level01_static_texture_writer_row(native_input, authored_winning_layer,
        authored_winning_texture, receipt.effective_crop, receipt.image_extent,
        observed_neutral_tint)

