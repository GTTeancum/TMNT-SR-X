"""The TMNT arcade's scenes without players, drawn from the ROM as its own code moves them (version X's 0x30996 and
0x2b728): the way into the burning building before the first area, and the picture after the second."""
import struct

import numpy as np

import sprites
import tmnt_rom

WIDTH, HEIGHT = 320, 224   # (the arcade's screen: sprites' X from 0x60, the tilemaps' rows from 16)
SCENE_1, SCENE_2, SCENE_3, STORY, SPLINTER, TECHNODROME = 0xA0EE, 0xA0FE, 0xA10E, 0xA13E, 0xA12E, 0xA15E   # their palettes
BUBBLES = 0x30350          # per speech bubble 5 bytes: its voice, first tile, attribute, width less one, time
PLAYER_ANIMATIONS = 0x208C0


class Figure:
    """An object with one of the ROM's animations"""
    def __init__(self, scene, x, y, animation, **more):
        self.scene, self.x, self.y, self.z, self.shown = scene, x, y, 0, True
        self.__dict__.update(more)
        self.play(animation)

    def play(self, address):
        art = self.scene.art
        self.step = art.known.get(address)
        if self.step is None:
            self.step = art.known[address] = art.animation(address)
        if self.step is None:
            raise ValueError(f"no animation at {address:x}")
        self.left = art.steps[self.step][0]

    def tick(self):
        if self.left:
            self.left -= 1
            if not self.left:
                after = self.step + 1
                steps = self.scene.art.steps
                if steps[after][0] == 0 and steps[after][7] < 0:
                    if steps[after][6] < 0:
                        return
                    after = steps[after][6]
                self.step, self.left = after, steps[after][0]


class Scene:
    def __init__(self, rom, palette, banks):
        self.rom, self.colours = rom, rom.palette_at(palette)
        self.banks = [banks[0] & 15, banks[0] >> 4, banks[1] & 15, banks[1] >> 4]
        self.far, self.near, self.text = (np.zeros((32, 64, 2), int) for _ in range(3))
        self.far_used, self.near_used, self.text_used = (np.zeros((32, 64), bool) for _ in range(3))
        self.art = sprites.Sprites(rom, 0)
        self.art.colours, self.art.known, self.scroll = self.colours, {}, 0
        self.figures, self.bubble_time = [], 0

    def put(self, layer, offset, attribute, code, columns, rows, after=lambda a: a):
        """Tiles by their numbers, one after another, `offset` bytes into a tilemap"""
        if layer is self.far:
            self.far_used[offset >> 7:(offset >> 7) + rows, (offset >> 1 & 63):(offset >> 1 & 63) + columns] = True
        for row in range(rows):
            for column in range(columns):
                layer[(offset >> 7) + row, (offset >> 1 & 63) + column] = attribute, code
                code += 1
                if code == 256:
                    code, attribute = 0, after(attribute + 1)

    def tint(self, offset, attribute, columns, rows):
        self.far[offset >> 7:(offset >> 7) + rows, (offset >> 1 & 63):(offset >> 1 & 63) + columns, 0] = attribute

    def blocks(self, layer, table):
        """0x1e11e: a whole picture of 4x4 blocks: where each is, then an attribute and sixteen tiles apiece"""
        n, used = self.rom.n, {id(self.far): self.far_used, id(self.near): self.near_used}[id(layer)]
        used[:] = True
        for row in range(8):
            for column in range(16):
                block = table + 0x100 + n(table + 0x20 * (7 - row) + 2 * column, 2)
                for i in range(16):
                    layer[4 * row + i // 4, 4 * column + i % 4] = n(block, 1), n(block + 1 + i, 1)

    def bubble(self, entry, x, y, left=False):
        """0x301d8, spoken from its right, or its left (0x30076 on)"""
        n = self.rom.n
        _, code, attribute, wide, self.bubble_time = (n(BUBBLES + entry + i, 1) for i in range(5))
        x += 0x20 if left else -0x20
        side = (0x18 if x < 0xB0 else (x - 0x50 & 0x1F8) >> 2) if left else 0x50 if x >= 0x130 else (x + 0x10 & 0x1F8) >> 2
        at = side + (0x400 if y >= 0x70 else (-y - 0x50 & 0xF8) << 4)
        self.text_used[:] = False
        row, column = at >> 7, at >> 1 & 63
        for r in range(4):
            for c in range(wide + 1):
                self.text[row + r, column + c] = attribute, (code + 16 * r + c) & 255
        if not left:
            self.text[row + 3, column + 2:column + 6] = (0xBF, 0xFE), (0xBF, 0xFF), (0xBF, 0xEE), (0xBF, 0xEF)
        self.text_used[row:row + 4, column:column + wide + 1] = True

    def _tiles(self, layer, used, base):
        out = np.zeros((256, 512, 4), np.uint8)
        for row, column in zip(*np.nonzero(used)):
            attribute, code = layer[row, column]
            bank = self.banks[attribute >> 2 & 3]
            number = code | (attribute & 3) << 8 | (attribute & 0x10) << 6 | (bank & 3) << 11 | (bank >> 2) << 13
            pens = self.rom.tiles[number % len(self.rom.tiles)]
            spot = out[8 * row:8 * row + 8, 8 * column:8 * column + 8]
            spot[..., :3] = self.colours[16 * (base + (attribute >> 5)) + pens.astype(int)]
            spot[..., 3] = np.where((pens > 0) | (base == 40), 255, 0)
        return out

    def draw(self):
        """The screen now: [y, x, RGB]"""
        out = np.zeros((HEIGHT, WIDTH, 3), np.uint8)

        def over(art, x, y):
            x0, y0, x1, y1 = max(x, 0), max(y, 0), min(x + art.shape[1], WIDTH), min(y + art.shape[0], HEIGHT)
            if x0 < x1 and y0 < y1:
                part = art[y0 - y:y1 - y, x0 - x:x1 - x]
                solid = part[..., 3] > 0
                out[y0:y1, x0:x1][solid] = part[solid][:, :3]
        over(self._tiles(self.far, self.far_used, 40), -self.scroll, -16)
        near = self._tiles(self.near, self.near_used, 32) if self.near_used.any() else None
        for behind in (True, False):
            for f in sorted(self.figures, key=lambda f: -f.y):
                if f.shown and getattr(f, "behind", False) == behind:
                    image, left, top, _ = self.art.frames[self.art.steps[f.step][7]]
                    over(image, f.x - 0x60 + left, 256 - f.y - (f.z >> 8) + top - 16)
            if behind and near is not None:
                over(near, -self.scroll, -16)
        if self.bubble_time:
            over(self._tiles(self.text, self.text_used, 0), -0x60, -16)
        return out

    def tick(self):
        for f in self.figures:
            f.tick()
        self.bubble_time = max(0, self.bubble_time - 1)


def player_animation(rom, kind, state, sub):
    n = rom.n
    return n(n(n(PLAYER_ANIMATIONS + 4 * kind, 4) + 4 * state, 4) + 4 * sub, 4)


def rooftop(rom):
    """0x309ae: Splinter sends the turtles down to the fire"""
    n, s = rom.n, Scene(rom, SCENE_1, (0xF0, 0x21))
    s.put(s.far, 8, 0x24, 0, 32, 32)
    for offset, attribute, columns, rows in ((0x38, 4, 8, 8), (0x438, 5, 8, 8), (0x838, 6, 8, 8), (0xC40, 7, 4, 4), (0x630, 5, 4, 4),
                                             (0x828, 6, 8, 4), (0xA28, 0x46, 4, 4), (0xA30, 6, 4, 4), (0xC30, 0x47, 8, 4)):
        s.tint(offset, attribute, columns, rows)
    for i in range(160):
        s.near[22 + i // 16, 20 + i % 16] = 0x3B, n(0x30B26 + i, 1)
    s.near_used[22:32, 20:36] = True
    s.figures = [Figure(s, 0xA0, 0x58, 0x2DB4C)]
    turtles = [Figure(s, 0xC0, 0x70, n(0x30B16 + 4 * i, 4), wait=0x70 + 0x14 * i, speed=0x500, down=False, leap=n(0x30D7E + 4 * i, 4))
               for i in range(4)]
    s.figures += turtles
    time, frame, smoke = 0x100, 0, 0
    while any(t.shown for t in turtles):
        if frame % 8 == 0:   # (0x3101c: the smoke, three pictures)
            smoke = (smoke + 1) % 3
            if smoke:
                s.put(s.far, 0x38, 0x1A, 0x80 * (smoke - 1), 8, 16)
                s.put(s.far, 0x838, 0x1B, 0x20 * (smoke - 1), 8, 4)
            else:
                for row in range(20):
                    s.put(s.far, 0x38 + 128 * row, 4 + row // 8, (0x18 + 0x20 * row) & 255, 8, 1)
        for t in turtles:
            if t.wait:
                t.wait -= 1
                if not t.wait:
                    t.play(t.leap)
            elif t.shown:
                t.x, t.y = t.x + 1, t.y - 1
                t.z += 0x100 + (-t.speed if t.down else t.speed)
                if t.down:
                    t.behind = True
                    t.shown = t.z >= 0
                    t.speed = min(t.speed + 0x20, 0x500)
                else:
                    t.speed -= 0x20
                    if t.speed < 0:
                        t.speed, t.down = -t.speed, True
        time = max(1, time - 1)
        if time == 0xD0:
            s.bubble(0x41, 0x108, 0x28)
        elif time == 0x70:
            s.bubble(0, 0xA8, 0x28)
        yield s.draw()
        s.tick()
        frame += 1


def leap(rom):
    """0x30d8e: down between the towers"""
    n, s = rom.n, Scene(rom, SCENE_2, (0xF0, 0x21))
    s.put(s.far, 8, 0x14, 0, 32, 32)
    s.figures = [Figure(s, 0xF8, 0xB8, n(0x30DFC + 6 * i, 4), side=(0, -3, -6, 3)[i]) for i in range(4)]
    while any(f.shown for f in s.figures):
        for f in s.figures:
            if not f.left and f.shown:
                f.y, f.x = f.y - 8, f.x + f.side
                f.shown = f.y >= 0x80
        yield s.draw()
        s.tick()


def hallway(rom):
    """0x30e8e: in, and off to the first area"""
    n, s = rom.n, Scene(rom, SCENE_3, (0x30, 0x21))
    s.blocks(s.far, 0x4618C)

    def player(*which):
        return player_animation(rom, *which)
    s.figures = [Figure(s, 0xB0 - 12 * i, 0x50, player(i, 2, 3), kind=i, wait=0x20 + 0x10 * i) for i in range(4)]
    for f in s.figures:
        f.z = 0xB000
    while any(f.shown for f in s.figures):
        for f in s.figures:
            if not f.shown:
                continue
            if f.wait:
                f.wait -= 1
                if not f.wait and not f.z:
                    f.play(player(f.kind, 1, 0))
            elif f.z:
                f.x, f.z = f.x + 3, max(0, f.z - 0x600)
                if not f.z:
                    f.wait = 0x40 if f.kind == 1 else 12
                    f.play(0x2DF32 if f.kind == 1 else player(f.kind, 2, 0))
            else:
                f.x += 2
                f.shown = f.x < 0x158
        yield s.draw()
        s.tick()


def april_taken(rom):
    """0x2b986: out of the window after Shredder"""
    n, s = rom.n, Scene(rom, STORY, (0xE0, 0x2D))
    s.put(s.far, 8, 0x34, 0, 32, 32)
    s.put(s.near, 0x418, 0x0B, 0, 24, 24, lambda a: 0x18 if a == 0x0C else a)
    s.near_used[8:32, 12:36] = True
    s.figures = [Figure(s, 0x78, 0x80, n(0x2BA9A + 4 * i, 4)) for i in range(4)] + [Figure(s, 0xA7, 0x40, 0x2DC36)]
    picture = s.draw()
    for _ in range(0x108):
        yield picture


def splinter_speaks(rom):
    """0x2d0ae: where April is, he tells them"""
    n, s = rom.n, Scene(rom, SPLINTER, (0x70, 0x21))
    s.blocks(s.far, 0x31280)
    for i in range(128):
        s.far[4 + i // 16, 4 + i % 16] = 0x37, n(0x2D164 + i, 1)
    mouth = Figure(s, 0x100, 0x80, 0x2DEE6, shown=False)
    s.figures = [mouth]
    for time in range(0xB0, 0, -1):
        mouth.shown = 0x30 < time <= 0x80
        yield s.draw()
        if mouth.shown:
            s.tick()


def underground(rom):
    """0x2d25e: down by the Technodrome, and off into it"""
    n, s = rom.n, Scene(rom, TECHNODROME, (0xC0, 0x2C))
    s.blocks(s.far, 0x458F8)
    s.blocks(s.near, 0x45D4A)
    s.scroll = 0x20
    signed = lambda at: (n(at, 2) ^ 0x8000) - 0x8000
    s.figures = [Figure(s, n(0x2D304 + 8 * i, 2), 0, player_animation(rom, i, 2, 3), kind=i, wait=0,
                        side=signed(0x2D30A + 8 * i), away=n(0x2D4F4 + 4 * i, 4)) for i in range(4)]
    for f in s.figures:
        f.z = n(0x2D308 + 8 * f.kind, 2)

    def pose(state, sub):
        for f in s.figures:
            f.play(player_animation(rom, f.kind, state, sub))
    landed = 0
    while landed < 4:   # (0x2d324)
        for f in s.figures:
            if f.z:
                f.x, f.z = f.x + 3, max(0, f.z - 0x600)
                if not f.z:
                    f.wait = 8
                    f.play(player_animation(rom, f.kind, 2, 0))
            elif f.wait:
                f.wait -= 1
                if not f.wait:
                    f.play(player_animation(rom, f.kind, 1, 1))
                    landed += 1
        yield s.draw()
        s.tick()
    pose(1, 1)
    for time in range(0xA0, 0, -1):   # (0x2d3d2)
        if time == 0x70:
            s.bubble(0x0F, s.figures[0].x, 8, s.figures[0].x >= 0x100)
        elif time == 8:
            pose(2, 0)
        yield s.draw()
        s.bubble_time = max(0, s.bubble_time - 1)
    pose(2, 1)
    while any(f.y < 0x100 for f in s.figures):   # (0x2d48a: up)
        for f in s.figures:
            f.y += 6
        yield s.draw()
        s.tick()
    for f in s.figures:   # (0x2d504: and down again far off, smaller and smaller)
        f.play(f.away)
        f.at = f.x << 8
    while any(f.shown for f in s.figures):
        for f in s.figures:
            f.at += f.side
            f.x, f.y = f.at >> 8, f.y - 1
        yield s.draw()
        s.tick()
        for f in s.figures:
            f.shown = f.left > 0


SCENES = {0: ("CS_Action_or_Speed", (rooftop, leap, hallway)), 2: ("CS_Shredder", (april_taken,)),
          8: ("CS_Technodrome", (splinter_speaks, underground))}   # before which area


def film(rom, area):
    """The scenes before an area as film.c plays them: each frame's changes, in one palette"""
    music, scenes = SCENES[area]
    known, before, out, count = {}, np.full(WIDTH * HEIGHT, -1, int), [], 0
    last = data = None
    for scene in scenes:
        for picture in scene(rom):
            count += 1
            if picture is last:
                out.append(bytes(4))
                continue
            last, rgb = picture, picture.reshape(-1, 3).astype(int) >> 3
            colours, places = np.unique(rgb[:, 0] << 11 | rgb[:, 1] << 6 | rgb[:, 2], return_inverse=True)
            now = np.array([known.setdefault(int(c), len(known)) for c in colours])[places.ravel()]
            out.append(changes(before, now))
            before = now
    if len(known) > 256:
        raise ValueError(f"{len(known)} colours in a film")
    palette = list(known) + [0] * (256 - len(known))
    return struct.pack("<4sHHHHI32s256H", b"TFLM", 1, WIDTH, HEIGHT, 60, count, music.encode(), *palette) + b"".join(out)


def changes(before, now):
    """The runs of pixels that differ, those of one colour as one"""
    out, done, at = [], 0, np.flatnonzero(before != now)
    if at.size:
        groups = np.split(at, np.flatnonzero(np.diff(at) > 4) + 1)
        for group in groups:
            start, end = int(group[0]), int(group[-1]) + 1
            edges = [start, *(np.flatnonzero(np.diff(now[start:end])) + start + 1).tolist(), end]
            plain = start   # (from where the pixels not in a long run of one colour wait)
            pieces = []
            for a, b in zip(edges, edges[1:]):
                if b - a >= 8:
                    if a > plain:
                        pieces.append((plain, a, False))
                    pieces.append((a, b, True))
                    plain = b
            if end > plain:
                pieces.append((plain, end, False))
            for a, b, same in pieces:
                while a < b:
                    n = min(b - a, 0x7FFF)
                    skip = a - done
                    while skip > 0xFFFF:
                        out.append(struct.pack("<HH", 0xFFFF, 0))
                        skip -= 0xFFFF
                    out.append(struct.pack("<HH", skip, n | (0x8000 if same else 0)))
                    out.append(now[a:a + (1 if same else n)].astype(np.uint8).tobytes())
                    a += n
                    done = a
    body = b"".join(out)
    return struct.pack("<I", len(body)) + body
