"""The arcade objects' animations for one area: read from the ROM, by where actors.c's calls say each is.

hazards.c and bosses.c name them: A(address) is an animation, P(address) where the pointer to one is, PT(address, i, n)
such a pointer in a table of n, S(address) one sprite by itself, T(address) one of PICTURES, COL(one of those, colour) the same in another palette. "//@ kinds > kinds" lines say
which of the arcade's object kinds the code after them is for, and which more they make. The sequel's are in time.c: its
hurt boxes are the object's, not the animation's, so a kind's line can give its size's number ("//@ kinds = size > kinds").
"""
import os
import re
import struct
from pathlib import Path

import numpy as np

import tmnt2_rom
import tmnt_rom

HERE = Path(__file__).resolve().parent
POINTER, SPRITE, BAND, PICTURE = 0x100000, 0x200000, 0x400000, 0x800000
# Scenery that moves by itself, which the arcade's code writes into the near layer: by where its tiles' codes (the
# platform's: its layer's record) are, the function of Sprites that draws it
PICTURES = {0x1F0D8: "april", 0x1F118: "shredder", 0x1FAA8: "car", 0x1E6C0: "platform"}
SIZES = 0x53756   # the hurt boxes: a half width and a height, words
MAX_STEPS = 256
CYCLES = {0: (0xD134, 14), 9: (0xD27A, 8)}   # an area's list of colours that change, in the sprite palette they're in: its fires burn by them
LOADED = {0x2E11A: (13, 0xCA04), 0x2E134: (13, 0xCA04)}   # animations with a palette of their own, loaded over the area's
CELL_X, CELL_Y = (0, 1, 4, 5, 16, 17, 20, 21), (0, 2, 8, 10, 32, 34, 40, 42)
SPRITE_SIZES = ((1, 1), (2, 1), (1, 2), (2, 2), (4, 2), (2, 4), (4, 4), (8, 8))


def arguments(text, at):
    """The arguments of the call whose opening bracket is at `at`, and where it ends"""
    depth, out, start = 0, [], at + 1
    for i in range(at, len(text)):
        depth += (text[i] == "(") - (text[i] == ")")
        if (text[i] == "," and depth == 1) or not depth:
            out.append(text[start:i].strip())
            start = i + 1
            if not depth:
                return out, i + 1
    raise ValueError("unbalanced brackets")


def keys_in(text):
    keys, at = set(), 0
    while found := re.compile(r"\b(A|P|PT|S|L|T|COL)\(").search(text, at):
        call, (args, end) = found[1], arguments(text, found.end() - 1)
        at = end
        if call == "COL":
            keys |= {k | (int(args[1], 0) + 1) << 24 for k in keys_in(args[0])}
        elif call == "PT":
            keys |= {(int(args[0], 0) + 4 * i) | POINTER for i in range(int(args[2], 0))}
        else:
            keys.add(int(args[0], 0) | {"P": POINTER, "S": SPRITE, "L": BAND, "T": PICTURE}.get(call, 0))
    return keys


def sounds_in(text):
    return {n.replace("\\\\", "\\") for call in re.findall(r"\bsound\((.*?)\);", text, re.S) for n in re.findall(r'"([^"]+)"', call)}


def sections():
    """For each kind: (the animations it uses, the kinds it makes, the soldiers it makes, its sounds, its hurt box's number)"""
    found = {}
    for name in ("hazards.c", "bosses.c", "time.c"):
        head, *parts = (HERE / name).read_text(encoding="utf-8").split("//@ ")
        shared = sounds_in(head) | {"Object_Explosion_01"}
        for part in parts:
            line, body = part.split("\n", 1)
            own, _, made = line.partition(">")
            own, _, size = own.partition("=")
            soldiers = {int(k, 0) for k in re.findall(r"arc(?:Become)?Soldier\((?:o, )?(0x[0-9A-Fa-f]+|\d+)\b", body)}
            entry = keys_in(body), {int(k, 16) for k in made.split()}, soldiers, sounds_in(body) | shared, int(size or "0", 16)
            for kind in own.split():
                found[int(kind, 16)] = entry
    return found


def needed(kinds):
    """Of a list's kinds: (the objects that come of them, their animations, the soldiers they make, their sounds)"""
    known = sections()
    objects, more, keys, soldiers, sounds = set(), {k for k in kinds if k in known}, set(), set(), set()
    if min(more, default=0x100) < 0x100:
        more |= {0x32}  # (explodeAt)
    while more:
        kind = more.pop()
        objects.add(kind)
        keys |= known[kind][0]
        soldiers |= known[kind][2]
        sounds |= known[kind][3]
        more |= known[kind][1] - objects
    return objects, keys, soldiers, sounds


# The arcade's own soldiers' clothes, each color's shade in Shredder's Revenge's three (light, main, dark; -1: lighter
# still, 3: near black)
PURPLE = {(164, 0, 213): 1, (205, 131, 255): 0, (230, 156, 255): -1}
MAGENTA = {(148, 0, 180): 1, (222, 74, 213): 0, (230, 123, 205): -1}   # (the sequel's)
YELLOW = {(148, 115, 0): 2, (238, 156, 0): 1, (255, 222, 0): 0}
WHITE = {(255, 255, 255): 0, (222, 246, 255): 0, (148, 180, 205): 1, (98, 115, 164): 2, (82, 90, 131): 2, (0, 0, 106): 3}
# The kinds that show a soldier who then becomes one of Shredder's Revenge's: what he wears, and which he becomes
HIDING = {0x12: (PURPLE, 0), 0x14: (PURPLE, 0), 0x15: (PURPLE, 0), 0x16: (PURPLE, 0), 0x19: (PURPLE, 0), 0x6A: (PURPLE, 0),
          0x56: (PURPLE, 0), 0x18: (PURPLE, 0x18), 0x2A: (YELLOW, 0x0B), 0x17: (WHITE, 5), 0x4B: (WHITE, 3), 0x17B: (MAGENTA, 0x100),
          0x153: (MAGENTA, 0x100), 0x17E: (MAGENTA, 0x100)}


def dressed(colours, clothes, shades):
    """The colours, with a soldier's clothes in the shades of the enemy he becomes"""
    out = colours.copy()
    for old, shade in clothes.items():
        new = (32, 32, 40) if shade > 2 else [(int(c) + 255) // 2 for c in shades[0]] if shade < 0 else shades[shade]
        out[(colours == old).all(-1)] = new
    return out


class Sprites:
    cycles = CYCLES

    def __init__(self, rom, area, clothes=None):
        """clothes: each soldier kind's three shades (without them, the arcade's own colours)"""
        known = sections() if clothes else {}
        self.dress = {key: (HIDING[k][0], clothes[HIDING[k][1]]) for k in HIDING if k in known and (k >= 0x100) == hasattr(rom, "crowds")
                      for key in known[k][0]}
        self.area = area
        self.rom, self.colours = rom, rom.palette(area)
        self.figures, self.frames = {}, []   # (list, count, hurt box, colour): its number
        self.steps, self.drawn = [], True
        self.phases, self.cycled = self._phases(*(self.cycles.get(area) or (None, None)))

    def _phases(self, table, tint):
        """The colours at each step of an area's cycle, and how long each is shown (0x987e, 0x9908)"""
        if table is None:
            return [], None
        runs, out = [(color & 15, steps) for color, steps in self.rom.cycle(table).items()], []
        for step in range(len(runs[0][1])):
            colours = self.colours.copy()
            for pen, steps in runs:
                colours[16 * (16 + tint) + pen] = [(steps[step][1] >> s & 31) * 255 // 31 for s in (0, 5, 10)]
            out.append((runs[0][1][step][0], colours))
        return out, tint

    def word(self, at):
        value = self.rom.n(at, 2)
        return value - 0x10000 if value & 0x8000 else value

    def draw(self, start, count, colour):
        """One figure, front sprite first in the list: (its RGBA, its left, its top), from its object's own point"""
        n, parts = self.rom.n, []
        for at in range(start, start + 8 * count, 8):
            code, tint, flip = n(at, 2), n(at + 2, 1), n(at + 3, 1)
            if colour is not None:
                tint = tint & 0x90 | colour
            columns, rows = SPRITE_SIZES[code >> 13]
            parts.append((code & 0x1FFF | (tint & 0x10) << 9, columns, rows, flip, self.word(at + 4), -self.word(at + 6), tint & 15))
        left, top = min(p[4] for p in parts), min(p[5] for p in parts)
        right, bottom = max(p[4] + 16 * p[1] for p in parts), max(p[5] + 16 * p[2] for p in parts)
        image = np.zeros((bottom - top, right - left, 4), np.uint8)
        for cell, columns, rows, flip, x, y, tint in reversed(parts):
            art = np.zeros((16 * rows, 16 * columns), np.uint8)
            for row in range(rows):
                for column in range(columns):
                    number = (cell & ~(CELL_X[columns - 1] | CELL_Y[rows - 1])) + (
                        (cell + CELL_X[column]) & CELL_X[columns - 1] | (cell + CELL_Y[row]) & CELL_Y[rows - 1])
                    art[16 * row:16 * row + 16, 16 * column:16 * column + 16] = self.rom.sprites[number % len(self.rom.sprites)]
            if flip & 0x80:
                art = art[:, ::-1]
            if flip & 0x40:
                art = art[::-1]
            solid = art > 0
            spot = image[y - top:y - top + art.shape[0], x - left:x - left + art.shape[1]]
            spot[solid, :3] = self.colours[16 * (16 + tint) + art[solid].astype(int)]
            spot[solid, 3] = 255
        return image, left, top

    def frame(self, sprites, count, hurt, colour):
        if not self.drawn:
            return -1
        key = sprites, count, hurt, colour, self.colours.tobytes()
        if key not in self.figures:
            self.figures[key] = len(self.frames)
            self.frames.append((*self.draw(sprites, count, colour), hurt))
        return self.figures[key]

    def band(self, table):
        """256 pixels of the near layer's fire or smoke, eight frames, as the code at 0x1fe4e redraws it"""
        n, first, area = self.rom.n, len(self.steps), self.area
        banks = [n(tmnt_rom.TILE_BANKS + 2 * area + (i >> 1), 1) >> (4 * (i & 1)) & 15 for i in range(4)]
        rgba = np.concatenate([self.colours, np.full((1024, 1), 255, np.uint8)], 1)
        columns = 8 if area else 4
        top = (n(n(table, 4), 4) & 0x1FFF) >> 7 << 3
        rows = 3 if top >= 128 else 2   # (the smoke's third is empty)
        for frame in range(8):
            image = np.zeros((32 * rows, 256, 4), np.uint8)
            for column in range(8):
                part = n(table + 4 * (column // columns), 4)
                source = n(part + 4 + 4 * frame, 4) + 2 * (column % columns)
                for row in range(rows):
                    block = 0x32312 + n(source + 2 * columns * row, 2)
                    image[32 * row:32 * row + 32, 32 * column:32 * column + 32] = self.rom._block(block, 1, banks, rgba, tmnt_rom.NEAR)
            if rows == 3:   # (what's under the arcade's screen isn't art: the rows over it again)
                image[80:96] = image[64:80]
            self.steps.append((4, 0, 0, 0, 0, 0, 0, len(self.frames), 0, 0))
            above = 0 if rows == 3 else 32   # (the smoke goes on up past the arcade's screen: this view shows more)
            if above:
                image = np.concatenate([image[:above], image])
            self.frames.append((image, 0, top - 256 - above, (0, 0)))
        self.steps.append((0, 0, 0, 0, 0, 0, first, -1, 0, 0))
        return first

    def tiles(self, cells):
        """A picture of near layer tiles: rows of (attribute, code)"""
        n = self.rom.n
        banks = [n(tmnt_rom.TILE_BANKS + 2 * self.area + (i >> 1), 1) >> (4 * (i & 1)) & 15 for i in range(4)]
        image = np.zeros((8 * len(cells), 8 * len(cells[0]), 4), np.uint8)
        for y, row in enumerate(cells):
            for x, (attribute, code) in enumerate(row):
                pens = self.rom.tile(attribute, code, banks).astype(int)
                spot = image[8 * y:8 * y + 8, 8 * x:8 * x + 8]
                spot[..., :3] = self.colours[(32 + (attribute >> 5)) * 16 + pens]
                spot[..., 3] = (pens > 0) * 255
        return image

    def codes(self, at, attribute, columns, rows):
        return [[(attribute, self.rom.n(at + columns * y + x, 1)) for x in range(columns)] for y in range(rows)]

    def april(self, _):
        """1f0d8, 1f158: her face on the shop window's television, talking"""
        face, images = self.codes(0x1F0D8, 0x28, 8, 8), []
        for i in range(5):
            cells = [list(row) for row in face]
            for y in range(3 * (i > 0)):
                at = self.rom.n(0x1F158 + 4 * (i - 1), 4)
                cells[3 + y][2:5] = [(0x28, self.rom.n(at + 3 * y + x, 1)) for x in range(3)]
            images.append(self.tiles(cells))
        return [(0x10, images[0])] + [(8, image) for image in images[1:]], 1, 0, 0, (0,) * 5

    def shredder(self, _):
        """1f118: and his"""
        return [(1, self.tiles(self.codes(0x1F118, 8, 8, 8)))], 0, 0, 0, (0,) * 5

    def car(self, colour):
        """1f93c, 1f8b8: Foot soldiers in an open car, its wheels turning, and (4a95c) what it hits"""
        n, images = self.rom.n, []
        for turn, (front, rear) in enumerate(((0x1FBE0, 0x1FBF0), (0x1FC00, 0x1FC10))):
            cells = [[(n(0x1FAA8 + 24 * y + x, 1) + colour & 255, n(0x1F970 + 24 * y + x, 1)) for x in range(24)] for y in range(13)]
            for at, column in ((front, 3), (rear, 14)):
                for y, row in enumerate(self.codes(at, 0x34 + turn + colour & 255, 4, 4)):
                    cells[9 + y][column:column + 4] = row
            images.append(self.tiles(cells))
        return [(4, image) for image in images], 0, -96, -72, (0x11, 0x59, 0x0C, 0, 0x0C)

    def platform(self, _):
        """The near layer's only other picture there: the platform down the shaft"""
        image = self.rom.layer(self.area, tmnt_rom.NEAR)[128:256, 384:696].copy()
        for color, (mark, _) in self.rom.scenery_cycles(self.area).items():
            image[(image[..., :3] == mark).all(-1), :3] = self.colours[color]
        return [(1, image)], 0, 0, 0, (0,) * 5

    def picture(self, at, colour):
        images, again, left, top, attack = getattr(self, PICTURES[at])(colour or 0)
        first = len(self.steps)
        for time, image in images:
            self.steps.append((time, 0, 0, *attack[:3], 0, len(self.frames), *attack[3:]))
            self.frames.append((image, left, top, (0, 0)))
        self.steps.append((0, 0, 0, 0, 0, 0, first + again, -1, 0, 0))
        return first

    def animation(self, key):
        """An animation as steps() adds it, in the clothes it's to have"""
        plain = self.colours
        if key in self.dress:
            self.colours = dressed(plain, *self.dress[key])
        elif key in LOADED:
            tint, at = LOADED[key]
            self.colours = plain.copy()
            for pen in range(16):
                value = self.rom.n(at + 2 * pen, 2)
                self.colours[16 * (16 + tint) + pen] = [(value >> s & 31) * 255 // 31 for s in (0, 5, 10)]
        try:
            return self.add(key)
        finally:
            self.colours = plain

    def valid(self, at, size=18):
        return 0x1000 <= at < 0x60000 - size

    def boxes(self, at):
        """A step's hurt box and attack box (its depth, half width and height, x and z), and the step's own size"""
        n, box = self.rom.n, SIZES + self.rom.n(at + 6, 2)
        hurt = (n(box, 2), n(box + 2, 2)) if box < 0x60000 - 4 else (0, 0)
        if self.word(at + 8) < 0:
            return hurt, (0,) * 5, 10
        return hurt, (n(at + 8, 2), n(at + 14, 2), n(at + 16, 2), self.word(at + 10), self.word(at + 12)), 18

    def add(self, key):
        """Adds an animation's steps, its end after them. Returns its first's number, or None if there's none there"""
        n = self.rom.n
        colour, at = (key >> 24) - 1 if key >> 24 else None, key & 0xFFFFF
        if key & BAND:
            return self.band(at)
        if key & PICTURE:
            return self.picture(at, colour)
        if key & POINTER:
            at = n(at, 4)
        if not self.valid(at):
            return None
        if key & SPRITE:
            self.steps += [(0,) * 7 + (self.frame(at, 1, (0, 0), colour), 0, 0), (0,) * 6 + (-1, -1, 0, 0)]
            return len(self.steps) - 2
        first, places, steps, places_at = len(self.steps), {}, [], at
        end = -1
        while True:
            if not self.valid(at) or len(steps) > MAX_STEPS:
                return None
            time = n(at, 1)
            if not time and steps:   # (an animation of time 0 is one still figure)
                if n(at + 1, 1) not in (0, 0xFF):
                    end = places.get(n(at + 2, 4))
                    if end is None:       # (on into another: its steps follow)
                        at, end = n(at + 2, 4), -1
                        continue
                break
            if at in places:
                end = places[at]
                break
            places[at] = first + len(steps)
            count, sprites = n(at + 1, 1) + 1, n(at + 2, 4)
            if not self.valid(sprites, 8 * count) or count > 64:
                return None
            hurt, attack, size = self.boxes(at)
            sizes = [min(v, 255) for v in (*hurt, *attack[:3])]
            steps.append((time, *sizes, 0, self.frame(sprites, count, hurt, colour), attack[3], attack[4]))
            if not time:
                break
            at += size
        if not steps:
            return None
        if len(steps) == 1 and not steps[0][0] and self.phases and steps[0][7] >= 0:
            sprites, count = n(places_at + 2, 4), n(places_at + 1, 1) + 1
            if all((n(p + 2, 1) if colour is None else colour) & 15 == self.cycled for p in range(sprites, sprites + 8 * count, 8)):
                still, plain = steps[0], self.colours
                steps, end = [], first
                for time, self.colours in self.phases:
                    image, left, top = self.draw(sprites, count, colour)
                    steps.append((time, *still[1:7], len(self.frames), *still[8:]))
                    self.frames.append((image, left, top, self.frames[still[7]][3]))
                self.colours = plain
        self.steps += steps + [(0, 0, 0, 0, 0, 0, end, -1, 0, 0)]
        return first

    def pack(self, name, pack_anims, romfs, out):
        """Writes the figures as an animation set, each an animation of one frame"""
        source = f"2d/Animations/Arcade/{name}"
        cache, animations, names = {}, [], []
        for i, (image, left, top, (half, height)) in enumerate(self.frames):
            names.append(f"{name}_{i}")
            cache[os.path.join(os.path.dirname(os.path.join("arcade-art", source)), names[-1] + ".zxnb")] = image
            box = [{"name": "Body", "x": -half, "y": -height, "w": 2 * half, "h": height}] if half and height else []
            animations.append({"name": f"A{i}", "cycleOnLastFrame": False, "freezeOnAllowedFrames": False, "frames": [
                {"rect": [0, 0, image.shape[1], image.shape[0]], "pos": [left, top], "tex": i, "duration": 1.0, "freezable": False,
                 "anchors": [], "attack": [], "vulnerable": box, "messages": []}]})
        doc = {"source": source, "textures": names, "baseTextureCount": len(names), "palette": "", "animations": animations}
        return pack_anims.pack_set(doc, "arcade-art", str(romfs), out, cache)


# What the sequel stretches to the screen's height, and how far up its foot is then: the cable (where it was), the sewer's
# pillars in front (the ground)
TALL = {0x5473E: (4, None), 0x118034: (4, 0)}
# What it carries on past the arcade's screen, to this game's edges: how many more rows above and below, the last few again
# (the ship's ropes and masts)
LONGER = {0x118018: (32, 24), 0x11801C: (32, 0)}
AGAIN = 8


class TimeSprites(Sprites):
    """The sequel's: other sprites, and the attack box from its middle"""
    cycles = {}
    longer = 0, 0
    tall, foot = 1, None   # (how many times its height it's stretched to, and from where)
    size = 0   # (the hurt box's number, of the kind whose animation is being read)

    def valid(self, at, size=16):
        return 0x17000 <= at < self.rom.end - size and not at & 1

    def boxes(self, at):
        n, box = self.rom.n, tmnt2_rom.HURT_SIZES + 4 * self.size
        hurt = (n(box, 2), n(box + 2, 2)) if self.size else (0, 0)
        depth = self.word(at + 6)
        if depth < 0:
            return hurt, (0,) * 5, 8
        half = n(at + 14, 2)
        return hurt, (depth, n(at + 12, 2), 2 * half, self.word(at + 8), self.word(at + 10) - half), 16

    def draw(self, start, count, colour):
        n, parts = self.rom.n, []
        for at in range(start, start + 8 * count, 8):
            code, bits = n(at, 2), n(at + 2, 2)
            columns, rows = 1 << (bits >> 10 & 3), 1 << (bits >> 12 & 3)
            parts.append((code, columns, rows, bits, self.word(at + 4) - 8 * columns, -self.word(at + 6) - 8 * rows,
                          bits & 31 if colour is None else colour))
        left, top = min(p[4] for p in parts), min(p[5] for p in parts)
        right, bottom = max(p[4] + 16 * p[1] for p in parts), max(p[5] + 16 * p[2] for p in parts)
        image = np.zeros((bottom - top, right - left, 4), np.uint8)
        for code, columns, rows, bits, x, y, tint in reversed(parts):
            cells = [[self.rom.sprites[self.rom.cell(code, i, j) % len(self.rom.sprites)] for i in range(columns)] for j in range(rows)]
            art = np.concatenate([np.concatenate(line, 1) for line in cells])
            if bits & 0x100:    # (its right half is its left's mirror image)
                art[:, 8 * columns:] = art[:, :8 * columns][:, ::-1]
            if bits & 0x200:    # (its top half is its bottom's)
                art[:8 * rows] = art[8 * rows:][::-1]
            if bits & 0x4000:
                art = art[:, ::-1]
            if bits & 0x8000:
                art = art[::-1]
            solid = art > 0
            spot = image[y - top:y - top + art.shape[0], x - left:x - left + art.shape[1]]
            spot[solid, :3] = self.colours[16 * tint + art[solid].astype(int)]
            spot[solid, 3] = 255
        solid = np.argwhere(image[..., 3])   # (no more of it than there is)
        if len(solid):
            (up, near), (low, far) = solid.min(0), solid.max(0) + 1
            image, left, top = image[up:low, near:far], left + int(near), top + int(up)
        if self.tall > 1:
            top -= (self.tall - 1) * len(image)
            image = image.repeat(self.tall, 0)
            if self.foot is not None:
                top = -self.foot - len(image)
        more = [rows // AGAIN for rows in self.longer]
        image = np.concatenate([image[:AGAIN]] * more[0] + [image] + [image[-AGAIN:]] * more[1])
        return image, left, top - AGAIN * more[0]


def area_sprites(rom, area, kinds, redrawn=(), clothes=None):
    """(its sprites, the animations as bytes: keys then steps, how many of each, the soldiers its objects make, its sounds,
    the keys the ROM has nothing at). `redrawn` kinds have other art: only their steps are kept"""
    objects, keys, soldiers, sounds = needed(kinds)
    known = sections()
    drawn = set().union(*(known[k][0] for k in objects if k not in redrawn), set())
    sprites, table, missing = (TimeSprites if hasattr(rom, "crowds") else Sprites)(rom, area, clothes), [], []
    sizes = {key: known[k][4] for k in objects for key in known[k][0]}
    for key in sorted(keys):
        sprites.drawn, sprites.size = key in drawn, sizes[key]
        sprites.tall, sprites.foot = TALL.get(key, (1, None))
        sprites.longer = LONGER.get(key, (0, 0))
        first = sprites.animation(key)
        if first is None:
            missing.append(key)
        else:
            table.append((key, first))
    blob = b"".join(struct.pack("<II", *t) for t in table) + b"".join(struct.pack("<6B4h", *s) for s in sprites.steps)
    return sprites, blob, (len(table), len(sprites.steps)), objects, soldiers, sounds, missing
