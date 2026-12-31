#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Read level data from the player's own Teenage Mutant Ninja Turtles: Turtles in Time (Konami, 1991) arcade ROM set.

Only the UK four-player set is supported ("tmnt2.zip"). As in tmnt_rom.py, only addresses and formats are here.
What it returns is in the terms of the first game's: Shredder's Revenge's side is the same for both.

  python xbox/arcade/tmnt2_rom.py tmnt2.zip --render <dir>     draw every area's two layers to PNG
"""
import argparse
from functools import cached_property
from pathlib import Path
import zipfile

import numpy as np

from tmnt_rom import FAR, NEAR, Spawn

AREAS = 9
SURFERS = 0x18, 0x1A     # a Foot Soldier on a surfboard, or a hover board: its setting is which kind of soldier he is
SEQUEL = 0x100           # added to its object kinds, so none is taken for the first game's (arcade.h)
LEVEL_OF = 0x5642        # per area: a word pair, its level the second byte
FAR_LAYERS, NEAR_LAYERS = 0x46BA2, 0x46C56  # per area, 18 bytes: map, blocks, how it scrolls, what changes in it
TILE_BANKS = 0x63FC      # per level, 8 bytes: the tilemap chip's four banks are in the sixth and seventh
LEVEL_PALETTES = 0xA74C  # per level: eight group lists
PALETTE_GROUPS = ((32, 8), (48, 8), (64, 8), (0, 16), (16, 16), (96, 16), (80, 16), (112, 16))
FAR_COLORS, NEAR_COLORS = 48, 64
LATER_COLORS = {3: (640, 96)}  # an area's near layer has other colors from this column on: the cave's and the desert's
ENCOUNTERS = 0x35B40     # per area: its spawn list, ended by ffff
WALLS = 0x465D2          # by the word after a block's color: which of its 4x4 tiles are walls
ENTRY = 0x47904          # per kind: how far off the screen it comes in, how far up and down it's still on it
CROWDS = 0x46E72         # per level, 16 bytes by rank: with so many in, the screen waits
HURT_SIZES = 0x472C0     # a half width and a height, words
MAP_ROWS = 8


class Tmnt2Rom:
    end = 0x80000

    def __init__(self, path):
        with zipfile.ZipFile(path) as z:
            names = {Path(n).name.lower().split(".")[0]: n for n in z.namelist()}

            def read(name, size):
                if name not in names:
                    raise ValueError(f"{path}: no {name}. The UK 4-player set is needed.")
                data = z.read(names[name])
                if len(data) != size:
                    raise ValueError(f"{path}: {name} has the wrong size")
                return np.frombuffer(data, np.uint8)

            pair = lambda even, odd: np.stack([read(even, 0x20000), read(odd, 0x20000)], 1).tobytes()
            self.program = pair("063uaa02", "063uaa03") + pair("063uaa04", "063uaa05")
            words = lambda first, second, size=0x80000: np.concatenate([read(n, size).reshape(-1, 2) for n in (first, second)], 1)
            self.tiles = self._cells(words("063b12", "063b11"))
            self._sprites = np.concatenate([self._cells(words("063b09", "063b07", 0x100000)), self._cells(words("063b10", "063b08"))])

    @staticmethod
    def _cells(rows):
        """8x8 cells as 4-bit pens: a row is four bytes, one for each bit of the pen, lowest first"""
        bits = np.unpackbits(rows, axis=1).reshape(-1, 4, 8)
        return (bits[:, 0] | bits[:, 1] << 1 | bits[:, 2] << 2 | bits[:, 3] << 3).reshape(-1, 8, 8)

    def n(self, address, size):
        if address < 0 or address + size > len(self.program):
            raise ValueError(f"address {address:x} is outside the program")
        return int.from_bytes(self.program[address:address + size], "big")

    @cached_property
    def sprites(self):
        """Every 16x16 sprite cell as 4-bit pens: [cell, y, x]"""
        cells = self._sprites.reshape(-1, 2, 2, 8, 8)
        return cells.swapaxes(2, 3).reshape(-1, 16, 16)

    @staticmethod
    def cell(code, column, row):
        """A sprite's cell: eight to a row in the ROMs, their number's bits taken in turn by the chip"""
        first = code & 1 | code >> 1 & 2 | code >> 2 & 4 | code << 2 & 8 | code << 1 & 16 | code & 32
        return code & ~63 | first + column + 8 * row & 63

    def level(self, area):
        return self.n(LEVEL_OF + 2 * area + 1, 1)

    def palette(self, area):
        """The 2048 colors the area's level loads, as RGB"""
        colors, groups = np.zeros((128, 16, 3), np.uint8), self.n(LEVEL_PALETTES + 4 * self.level(area), 4)
        for group, (base, count) in enumerate(PALETTE_GROUPS):
            for i in range(count):
                source = self.n(self.n(groups + 4 * group, 4) + 4 * i, 4)
                for pen in range(16):
                    value = self.n(source + 2 * pen, 2)
                    colors[base + i, pen] = [(value >> s & 31) * 255 // 31 for s in (0, 5, 10)]
        return colors.reshape(-1, 3)

    def scenery_cycles(self, area):
        return {}

    def layer(self, area, which, source=None):
        """One tilemap's whole map as RGBA, pen 0 clear: the area's first, or the one at `source`"""
        n = self.n
        record = (FAR_LAYERS if which == FAR else NEAR_LAYERS) + 18 * area
        source, blocks = source or n(record, 4), n(record + 4, 4)
        stride, base = n(source + 2, 2), FAR_COLORS if which == FAR else NEAR_COLORS
        pair = [n(TILE_BANKS + 8 * self.level(area) + i, 1) for i in (5, 6)]
        banks = [pair[0] & 15, pair[0] >> 4, pair[1] & 15, pair[1] >> 4]
        colors = np.concatenate([self.palette(area), np.full((2048, 1), 255, np.uint8)], 1)
        out, cache = np.zeros((MAP_ROWS * 32, stride // 2 * 32, 4), np.uint8), {}
        change, later = LATER_COLORS.get(area, (0, base)) if which == NEAR else (0, base)
        for row in range(MAP_ROWS):
            for column in range(stride // 2):
                offset = n(source + 4 + row * stride + 2 * column, 2)
                key = offset, later if column * 32 >= change else base
                if key not in cache:
                    cache[key] = self._block(blocks + offset, banks, key[1], colors)
                out[row * 32:row * 32 + 32, column * 32:column * 32 + 32] = cache[key]
        return out

    def walls(self, area):
        """The near tilemap's walls, by 8x8 tile: 0 floor, the others closed (32772)"""
        n, record = self.n, NEAR_LAYERS + 18 * area
        source, blocks = n(record, 4), n(record + 4, 4)
        stride = n(source + 2, 2)
        out = np.zeros((MAP_ROWS * 4, stride // 2 * 4), np.uint8)
        for row in range(MAP_ROWS):
            for column in range(stride // 2):
                at = WALLS + n(blocks + n(source + 4 + row * stride + 2 * column, 2) + 18, 2)
                out[row * 4:row * 4 + 4, column * 4:column * 4 + 4] = np.frombuffer(bytes(self.program[at:at + 16]), np.uint8).reshape(4, 4)
        return out

    def tile(self, color, code, banks):
        """A tile's pens, by its color byte and its code"""
        bank = banks[color >> 2 & 3]
        high = (color & 3) << 8 | (color & 0x10) << 6 | (bank & 3) << 11 | bank >> 2 << 13
        return self.tiles[(code | high) % len(self.tiles)]

    def _block(self, address, banks, base, colors):
        """A 4x4 block of tiles: sixteen codes, then their color and the rest of their number"""
        block = np.zeros((32, 32, 4), np.uint8)
        if address + 18 > len(self.program):
            return block
        color = self.n(address + 17, 1)
        for i in range(16):
            pens = self.tile(color, self.n(address + i, 1), banks)
            pixels = colors[(base + (color >> 5)) * 16 + pens.astype(int)]
            pixels[pens == 0] = 0
            block[i // 4 * 8:i // 4 * 8 + 8, i % 4 * 8:i % 4 * 8 + 8] = pixels
        return block

    def spawns(self, area):
        """The area's enemy list. Its scroll is the first game's: the screen's right edge, 32 before what's counted here;
        its rank one of the first's eight, for four of this game's"""
        address, found = self.n(ENCOUNTERS + 4 * area, 4), []
        while self.n(address, 2) != 0xFFFF:
            flags, kind, parameter = (self.n(address + i, 1) for i in (5, 6, 7))
            rank = -(-(flags & 0x1F) // 4)
            if kind in SURFERS:
                kind, parameter = parameter & 0x7F, 0
            found.append(Spawn(self.n(address, 2) - 32, self.n(address + 2, 2), self.n(address + 4, 1),
                               rank | (flags & 0x60) >> 1 | (flags & 0x80) >> 1, SEQUEL | kind, parameter))
            address += 8
            if len(found) > 1024:
                raise ValueError("unterminated spawn list")
        return found

    def offset(self, kind):
        """How far from the scroll above an object of this kind comes in"""
        return self.n(ENTRY + 4 * (kind & 0xFF), 2) + 32

    def crowds(self, area):
        """How many can be in before the screen waits, for each of the first game's ranks (32B26)"""
        row = CROWDS + 16 * self.level(area)
        return [self.n(row + min(4 * rank, 15), 1) for rank in range(8)]


def main():
    from PIL import Image
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("rom", type=Path)
    p.add_argument("--render", type=Path, required=True)
    a = p.parse_args()
    rom = Tmnt2Rom(a.rom)
    a.render.mkdir(parents=True, exist_ok=True)
    for area in range(AREAS):
        for which, name in ((FAR, "far"), (NEAR, "near")):
            pixels = rom.layer(area, which)
            Image.fromarray(pixels, "RGBA").save(a.render / f"area{area}-{name}.png")
            print(f"area {area} {name}: {pixels.shape[1]}x{pixels.shape[0]}, {len(rom.spawns(area))} spawns")


if __name__ == "__main__":
    main()
