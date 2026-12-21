"""Read only first-scene art, scroll metadata and spawn data from an owner's World 4P X set.
Table locations/field layouts: GTTeancum/tmnt-port-x at 762dec8, symbols.txt.
No instructions, actor AI, ROM bytes, or shipped art are embedded here.
"""
from dataclasses import dataclass
from functools import lru_cache
import struct

from PIL import Image

LAYERS = 0x01E5A0
SEGMENTS = 0x0205F2
ENCOUNTERS = 0x04796A
SPAWN_START = 0x0479E2
TILE_BANKS = 0x00676E
AREA_PALETTES = 0x009F56
BANK_COUNTS = 0x0095D2
BANK_TARGETS = 0x0095D6


class ImageData:
    def __init__(self, data):
        self.data = data

    def take(self, address, count):
        if address < 0 or count < 0 or count > len(self.data) - address:
            raise ValueError(f"ROM table out of bounds at {address:x}")
        return self.data[address:address + count]

    def n(self, address, size):
        return int.from_bytes(self.take(address, size), "big")


@dataclass(frozen=True)
class Spawn:
    scroll: int
    y: int
    height: int
    flags: int
    kind: int
    parameter: int


def spawn_records(program, area):
    start = program.n(ENCOUNTERS + 4 * area, 4)
    for index in range(512):
        addr = start + 8 * index
        if program.n(addr, 2) == 0xffff:
            return
        yield Spawn(*struct.unpack(">HHBBBB", program.take(addr, 8)))
    raise ValueError("Missing encounter list terminator")


def scroll_bounds(program, area):
    table = program.n(SEGMENTS + area * 4, 4)
    segments = []
    for i in range(64):
        p = program.n(table + i * 4, 4)
        mode = program.n(p, 1)
        if not mode:
            if not segments:
                raise ValueError("An empty area has no playable horizontal range")
            return segments
        if mode & 0x80:
            raise ValueError("Autoscrolling is not implemented by the Scene 1 adapter")
        segments.append((program.n(p + 0x22, 4) >> 8, program.n(p + 0x12, 4) >> 8))
    raise ValueError("Missing scroll terminator")


def palette(program, area):
    table = program.n(AREA_PALETTES + 4 * area, 4)
    rgb = [(0, 0, 0)] * 1024
    for bank in range(4):
        entries = program.n(table + bank * 4, 4)
        if not entries:
            continue
        start = (program.n(BANK_TARGETS + bank * 4, 4) - 0x80000) // 4
        count = (1 + program.n(BANK_COUNTS + bank, 1)) * (2 if bank == 3 else 1)
        if not 0 <= start < len(rgb):
            raise ValueError("Palette bank exceeds palette RAM")
        for i in range(count):
            src = program.n(entries + i * 4, 4)
            for j in range(16):
                if start + i * 16 + j >= len(rgb):
                    break
                color = program.n(src + 2 * j, 2)
                components = [(color >> shift) & 31 for shift in (0, 5, 10)]
                rgb[start + i * 16 + j] = tuple((v << 3) | (v >> 2) for v in components)
    return rgb


def art_and_route(program, tiles, graphics, area):
    """Both opening areas use K052109 layer B's plain 17-byte metatiles.
    Crop to the playable scroll, not the unshown prefix or repeated boss-room tiles.
    """
    rec = LAYERS + 36 * area
    tile_map, blocks = program.n(rec + 0x18, 4), program.n(rec + 0x1c, 4)
    stride = program.n(rec + 0x22, 2)
    if not stride or stride % 2 or stride > 2048:
        raise ValueError("Unexpected map stride")
    width = stride * 16
    sx, sy = program.n(rec + 8, 4) >> 8, program.n(rec + 12, 4) >> 8
    segs = scroll_bounds(program, area)
    # The map layer is offset six pixels from the fixed layer; the cabinet
    # bezel hides the initial six. Never reveal the blank or duplicated prefix.
    left = max(0, sx)
    right = min(width, max([sx] + [hi for _, hi in segs]) + 320)
    if not 256 <= right - left <= 8192:
        raise ValueError(f"Unrecognized area {area} bounds: {left}..{right}")
    colors = palette(program, area)
    r0, r1 = program.take(TILE_BANKS + 2 * area, 2)
    banks = [r0 & 15, r0 >> 4, r1 & 15, r1 >> 4]

    @lru_cache(maxsize=2048)
    def block_image(base, offset, layer):
        if offset % 17:
            raise ValueError("Unexpected terrain or misaligned block in opening area")
        raw = program.take(base + offset, 17)
        attr = raw[0]
        bank = banks[(attr >> 2) & 3]
        attr = (attr & 0xf3) | ((bank & 3) << 2)
        high = ((attr & 3) << 8) | ((attr & 0x10) << 6) | ((attr & 12) << 9) | ((bank >> 2) << 13)
        swatch = ((32 if layer == 1 else 40) + (attr >> 5)) * 16
        out = Image.new("RGBA", (32, 32))
        for cell, code in enumerate(raw[1:]):
            tile = Image.new("RGBA", (8, 8))
            tile_id = (code | high) % (len(tiles) // 32)
            tile.putdata([(*colors[swatch + pen], 0 if layer == 1 and pen == 0 else 255)
                          for row in graphics.tile_pens(tiles, tile_id) for pen in row])
            out.paste(tile, ((cell % 4) * 8, (cell // 4) * 8))
        return out

    # Board map rows increase upwards, but the 4x4 tiles inside each block
    # are already stored top-down. Keep this distinction on conversion.
    top_row = (sy - 8) // 32
    if top_row < 7:
        raise ValueError(f"Unrecognized layer B Y-origin {sy} in area {area}")
    img = Image.new("RGB", (right - left, 256))
    for y in range(8):
        for x in range(left // 32, (right + 31) // 32):
            offset = program.n(tile_map + (top_row - y) * stride + x * 2, 2)
            img.paste(block_image(blocks, offset, 2), (x * 32 - left, y * 32))

    # Bake one authored animation frame, rather than guessing at the shape of
    # the flames. Four spot records specify positions in 64x32-tile ring RAM.
    # Area 0 uses four blocks per row; area 1 uses eight. No arcade code runs.
    locations, columns = ((0x0203d2, 4), (0x0200f2, 8))[area]
    ring_top = (((-((sy * 256 + 0x1800) & 0xe000)) & 0xffff) >> 4) // 0x80 * 8
    for spot in range(4):
        p = program.n(locations + 4 * spot, 4)
        origin, frame = program.n(p, 4), program.n(p + 4, 4)
        layer = (origin - 0x100000) // 0x2000
        if layer not in (1, 2):
            raise ValueError(f"Unrecognized flame layer at {origin:x}")
        for row in range(3):
            for col in range(columns):
                off = program.n(frame + 2 * (row * columns + col), 2)
                block = block_image(0x032312, off, layer)
                for ty in range(4):
                    for tx in range(4):
                        at = origin + (4 * row + ty) * 128 + (4 * col + tx) * 2
                        xx = ((at >> 1) % 64) * 8
                        yy = ((((at >> 7) % 32) * 8) - ring_top) % 256
                        tile = block.crop((tx*8,ty*8,(tx+1)*8,(ty+1)*8))
                        for wx in range(xx + ((left - xx)//512)*512, right, 512):
                            if wx + 8 > left:
                                img.paste(tile, (wx - left, yy), tile)
    return img, segs, program.n(SPAWN_START + 8 * area, 4) >> 8
