#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Read level data from the player's own Teenage Mutant Ninja Turtles (Konami, 1989) arcade ROM set.

Only the World four-player version X set is supported ("tmnt.zip"). Nothing from the ROMs is stored here: this
file has addresses and formats, and everything it returns comes from the player's copy.

  python xbox/arcade/tmnt_rom.py tmnt.zip --render <dir>     draw every area's background to PNG
"""
import argparse
from dataclasses import dataclass
from functools import cached_property
from pathlib import Path
import zipfile

import numpy as np

# Where version X keeps its level tables.
AREAS = 10
LAYERS = 0x1E5A0         # per area, 36 bytes: scroll origins, then map and block pointers and strides per layer
SEGMENTS = 0x205F2       # per area: pointer to its list of scroll segment pointers
ENCOUNTERS = 0x4796A     # per area: pointer to 8-byte spawn records, ended by ffff
ENTRY = 0x53A5E          # per kind: how far off the screen it comes in
SPAWN_START = 0x479E2    # per area: 8 bytes, the scroll and Y the records count from (16.8 fixed point)
TILE_BANKS = 0x676E      # per area: the K052109's four 4-bit character banks
AREA_PALETTES = 0x9F56   # per area: pointer to four palette group lists
GROUP_COUNTS = 0x95D2
AREA_CYCLES = 0x9B28      # per area: pointer to its lists of colors that change, ended by 0
CYCLE_TARGETS = 0x98F2    # the palette groups again, as those lists number them
GROUP_TARGETS = 0x95D6
# The sprite ROMs' address lines are swapped around, eight ways, the way picked by PROM 963a30 from the address's top
# bits: for each of the low ten lines, the line it's really wired to in each way.
SPRITE_LINES = ((3, 3, 3, 3, 3, 3, 3, 3), (0, 0, 5, 5, 5, 5, 5, 5), (1, 1, 0, 0, 0, 7, 7, 7), (2, 2, 1, 1, 1, 0, 0, 9),
                (4, 4, 2, 2, 2, 1, 1, 0), (5, 6, 4, 4, 4, 2, 2, 1), (6, 5, 6, 6, 6, 4, 4, 2), (7, 7, 7, 7, 8, 6, 6, 4),
                (8, 8, 8, 8, 7, 8, 8, 6), (9, 9, 9, 9, 9, 9, 9, 8))
SPRITE_SIZES = ((1, 1), (2, 1), (1, 2), (2, 2), (4, 2), (2, 4), (4, 4), (8, 8))  # in cells
CELL_COLUMNS = (0, 1, 4, 5, 16, 17, 20, 21)  # a sprite's cells go by the interleaved bits of their column and row
FAR, NEAR = 0, 1         # the two scrolling tilemaps, back to front as this module returns them


@dataclass(frozen=True)
class Spawn:
    scroll: int
    y: int
    height: int
    flags: int
    kind: int
    parameter: int


class TmntRom:
    def __init__(self, path):
        with zipfile.ZipFile(path) as z:
            names = {n.lower(): n for n in z.namelist()}

            def read(name, size):
                if name not in names:
                    raise ValueError(f"{path}: no {name}. The World 4-player version X set is needed.")
                data = z.read(names[name])
                if len(data) != size:
                    raise ValueError(f"{path}: {name} has the wrong size")
                return np.frombuffer(data, np.uint8)

            def pair(even, odd, size):
                return np.stack([read(even, size), read(odd, size)], 1).tobytes()

            self.program = pair("963-x23.j17", "963-x24.k17", 0x20000) + pair("963-x21.j15", "963-x22.k15", 0x10000)
            # Each 32-bit row of eight pixels: a word from one ROM, then a word from the other.
            self.tile_rows = np.concatenate([read("963a28.h27", 0x80000).reshape(-1, 2),
                                             read("963a29.k27", 0x80000).reshape(-1, 2)], 1)
            words = [read(name, 0x80000).reshape(-1, 2) for name in ("963a17.h4", "963a15.k4", "963a18.h6", "963a16.k6")]
            wired = np.concatenate([np.concatenate(words[:2], 1), np.concatenate(words[2:], 1)])
            address = np.arange(len(wired))
            way = read("963a30.g7", 0x100)[(address & 0x7F800) >> 11] & 7
            real = address & 0x7FC00
            for line, lines in enumerate(SPRITE_LINES):
                real |= (address >> np.array(lines)[way] & 1) << line
            self.sprite_rows = wired[real]

    def n(self, address, size):
        if address < 0 or address + size > len(self.program):
            raise ValueError(f"address {address:x} is outside the program")
        return int.from_bytes(self.program[address:address + size], "big")

    @cached_property
    def tiles(self):
        """Every 8x8 background tile as 4-bit pens: [tile, y, x]"""
        # (four bytes a row, two pixels a byte: the last byte's high nibble is the leftmost)
        rows = self.tile_rows[:, ::-1]
        pens = np.stack([rows >> 4, rows & 15], 2)
        return pens.reshape(-1, 8, 8)

    @cached_property
    def sprites(self):
        """Every 16x16 sprite cell as 4-bit pens: [cell, y, x]"""
        rows = self.sprite_rows[:, ::-1]
        cells = np.stack([rows >> 4, rows & 15], 2).reshape(-1, 2, 2, 8, 8)
        return cells.swapaxes(2, 3).reshape(-1, 16, 16)

    def figure(self, start, end):
        """The sprites of one animation frame, 8 bytes each: [(cell, columns, rows, x, y up, colour)], front to back"""
        out = []
        for at in range(start, end, 8):
            code, colour = self.n(at, 2), self.n(at + 2, 1)
            x, y = (int.from_bytes(self.program[at + i:at + i + 2], "big", signed=True) for i in (4, 6))
            out.append((code & 0x1FFF | (colour & 0x10) << 9, *SPRITE_SIZES[code >> 13], x, y, colour & 0x0F))
        return out

    def draw_figure(self, start, end, size=(192, 160), origin=(96, 120)):
        """One animation frame as (pens, colours), each [y, x], its object at `origin`"""
        pens, colours = np.zeros(size[::-1], np.uint8), np.zeros(size[::-1], np.uint8)
        for cell, columns, rows, left, up, colour in reversed(self.figure(start, end)):
            for row in range(rows):
                for column in range(columns):
                    art = self.sprites[(cell + CELL_COLUMNS[column] + 2 * CELL_COLUMNS[row]) % len(self.sprites)]
                    x, y = origin[0] + left + 16 * column, origin[1] - up + 16 * row
                    if 0 <= x <= size[0] - 16 and 0 <= y <= size[1] - 16:
                        solid = art > 0
                        pens[y:y + 16, x:x + 16][solid] = art[solid]
                        colours[y:y + 16, x:x + 16][solid] = colour
        return pens, colours

    def palette(self, area):
        """The 1024 colors the area loads, as RGB"""
        return self.palette_at(self.n(AREA_PALETTES + 4 * area, 4))

    def cycle(self, table):
        """A list of colors that change by themselves (0x987e, 0x9908): {color: [(frames shown, value)...]}, each over and
        over"""
        n, out = self.n, {}
        for i in range(n(table, 2)):
            at = n(table + 2 + 4 * i, 4)
            word, back, seen, steps = n(at, 2), False, {}, []
            at += 2
            while True:
                flags = n(at, 2)
                if flags & 0x8000:
                    raise ValueError(f"the colors at {table:x} stop changing")
                if flags & 0x4000:  # (on from there)
                    at = n(at + 2, 4)
                    continue
                back = bool(flags & 0x2000) or back and not flags & 0x1000
                if (at, back) in seen:
                    steps = steps[seen[at, back]:]
                    break
                seen[at, back] = len(steps)
                steps.append((flags & 0xFF, n(at + 2, 2)))
                at += -4 if back else 4
            out[(n(CYCLE_TARGETS + 4 * (word >> 8 & 3), 4) - 0x80000) // 4 + (word & 0xFF)] = steps
        return out

    def scenery_cycles(self, area):
        """The colors that change in the area's pictures: {color: (the RGB it alone has in them, its steps)}"""
        colors, at, steps = self.palette(area), self.n(AREA_CYCLES + 4 * area, 4), {}
        while table := self.n(at, 4):
            steps.update({color: s for color, s in self.cycle(table).items() if color >= 512})
            at += 4
        # (the converter keeps five bits of each channel, as the arcade does: the marks are colors the area doesn't have)
        used, out = {tuple(c) for c in (colors >> 3).tolist()}, {}
        every = np.stack(np.meshgrid(*[np.arange(32)] * 3, indexing="ij"), -1).reshape(-1, 3)
        for color in steps:
            order = np.argsort(((every - (colors[color] >> 3).astype(int)) ** 2).sum(1), kind="stable")
            mark = next(m for m in map(tuple, every[order].tolist()) if m not in used)
            used.add(mark)
            out[color] = tuple(v << 3 | v >> 2 for v in mark), steps[color]
        return out

    def palette_at(self, table):
        """The colors of one list of four palette groups"""
        colors = np.zeros((1024, 3), np.uint8)
        for group in range(4):
            entries = self.n(table + 4 * group, 4)
            if not entries:
                continue
            start = (self.n(GROUP_TARGETS + 4 * group, 4) - 0x80000) // 4
            count = (1 + self.n(GROUP_COUNTS + group, 1)) * (2 if group == 3 else 1)
            for i in range(count):
                source = self.n(entries + 4 * i, 4)
                for pen in range(16):
                    at = start + 16 * i + pen
                    if at < 1024:
                        value = self.n(source + 2 * pen, 2)
                        colors[at] = [(value >> s & 31) * 255 // 31 for s in (0, 5, 10)]
        return colors

    def spawns(self, area):
        address, found = self.n(ENCOUNTERS + 4 * area, 4), []
        while self.n(address, 2) != 0xFFFF:
            n = lambda at, size: self.n(address + at, size)
            found.append(Spawn(n(0, 2), n(2, 2), n(4, 1), n(5, 1), n(6, 1), n(7, 1)))
            address += 8
            if len(found) > 1024:
                raise ValueError("unterminated spawn list")
        return found

    def offset(self, kind):
        """How far off the screen what's of this kind comes in"""
        return self.n(ENTRY + 4 * (kind & 0x7F), 2)

    def has_near(self, area):
        """Whether the near layer is its own picture (otherwise it repeats the far layer's)"""
        record = LAYERS + 36 * area
        return self.n(record + 16, 4) != self.n(record + 24, 4)

    def picture(self, area):
        """The far layer with the near one over it, where both scroll together and are the same size"""
        far = self.layer(area, FAR)
        if self.has_near(area):
            near = self.layer(area, NEAR)
            if near.shape == far.shape:
                solid = near[:, :, 3] > 0
                far[solid] = near[solid]
        return far

    def layer(self, area, which):
        """One tilemap's whole map as RGBA. Pen 0 of the near layer is clear; colors that change are as scenery_cycles
        marks them."""
        offsets, blocks, size = self._map(area, which)
        rows, columns = offsets.shape
        banks = [self.n(TILE_BANKS + 2 * area + (i >> 1), 1) >> (4 * (i & 1)) & 15 for i in range(4)]
        colors = self.palette(area)
        for color, (mark, _) in self.scenery_cycles(area).items():
            colors[color] = mark
        rgba = np.concatenate([colors, np.full((1024, 1), 255, np.uint8)], 1)
        out = np.zeros((rows * 32, columns * 32, 4), np.uint8)
        cache = {}
        for row in range(rows):
            for column in range(columns):
                offset = int(offsets[row, column])
                if offset not in cache:
                    codes = size - 16
                    cache[offset] = self._block(blocks + offset, codes, banks, rgba, which)
                # (the map's first row is the lowest)
                y = (rows - 1 - row) * 32
                out[y:y + 32, column * 32:column * 32 + 32] = cache[offset]
        return out

    def walls(self, area):
        """The area's walls as [y, x] bytes, one for each 8x8 tile (0xff: a wall, 1: open floor), or None where its
        blocks don't have them"""
        offsets, blocks, size = self._map(area, FAR)
        if size != 33:
            return None
        cells = np.array([[list(self.program[blocks + int(o) + 1:blocks + int(o) + 17]) for o in row] for row in offsets[::-1]])
        rows, columns = offsets.shape
        return cells.reshape(rows, columns, 4, 4).swapaxes(1, 2).reshape(rows * 4, columns * 4).astype(np.uint8)

    def _map(self, area, which):
        """The layer's map of block offsets [row, column], its blocks' address and their size: 17 bytes, or 33 where
        the walls come with the tiles"""
        record = LAYERS + 36 * area
        pointers = [self.n(record + 16 + 4 * i, 4) for i in range(4)]
        start, blocks = pointers[2 * (which == FAR):][:2]
        stride = self.n(record + 32 + 2 * (which == FAR), 2)
        rows = (min(p for p in pointers if p > start) - start) // stride
        offsets = np.frombuffer(self.program, ">u2", rows * stride // 2, start).reshape(rows, -1)
        size = next((s for s in (17, 33) if not (offsets % s).any()), None)
        if size is None:
            raise ValueError(f"area {area}: unrecognized block map")
        return offsets, blocks, size

    def tile(self, attribute, code, banks):
        """A tile's pens, as the tilemap chip finds it from its attribute byte and its code"""
        bank = banks[attribute >> 2 & 3]
        return self.tiles[(code | (attribute & 3) << 8 | (attribute & 0x10) << 6 | (bank & 3) << 11 | (bank >> 2) << 13) % len(self.tiles)]

    def _block(self, address, codes, banks, rgba, which):
        """A 4x4 block of tiles: an attribute byte, sixteen bytes of walls in some areas, then sixteen tile codes"""
        attribute = self.n(address, 1)
        color = (40 if which == FAR else 32) + (attribute >> 5)
        block = np.zeros((32, 32, 4), np.uint8)
        for i in range(16):
            pens = self.tile(attribute, self.n(address + codes + i, 1), banks)
            pixels = rgba[color * 16 + pens.astype(int)]
            if which == NEAR:
                pixels[pens == 0] = 0
            y, x = i // 4 * 8, i % 4 * 8
            block[y:y + 8, x:x + 8] = pixels
        return block


def main():
    from PIL import Image
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("rom", type=Path)
    p.add_argument("--render", type=Path, required=True)
    a = p.parse_args()
    rom = TmntRom(a.rom)
    a.render.mkdir(parents=True, exist_ok=True)
    for area in range(AREAS):
        for which, name in ((FAR, "far"), (NEAR, "near")):
            if which == NEAR and not rom.has_near(area):
                continue
            try:
                pixels = rom.layer(area, which)
            except (ValueError, IndexError) as error:
                print(f"area {area} {name}: {error}")
                continue
            Image.fromarray(pixels, "RGBA").save(a.render / f"area{area}-{name}.png")
            print(f"area {area} {name}: {pixels.shape[1]}x{pixels.shape[0]}, {len(rom.spawns(area))} spawns")


if __name__ == "__main__":
    main()
