"""The TMNT arcade's scenes without players, drawn from the ROM as its own code moves them (version X's 0x30996, 0x2b5f4
and 0x6be4): the way into the burning building, the pictures between the areas, and the ending.

A picture here is the number of each pixel's colour in the scene's palette: a fade only changes the palette."""
import struct

import numpy as np

import sprites
import tmnt_rom

WIDTH, HEIGHT = 320, 224   # (the arcade's screen: sprites' X from 0x60, the tilemaps' rows from 16)
SCENE_1, SCENE_2, SCENE_3, STORY, SPLINTER, TECHNODROME = 0xA0EE, 0xA0FE, 0xA10E, 0xA13E, 0xA12E, 0xA15E   # their palettes
VILLAINS, KISS, CRASH, ENDING, STAFF, LAST = 0xA16E, 0xA11E, 0xA14E, 0xA03E, 0xA0DE, 0xA01E
SAME, MOVED = 0x8000, 0x4000   # a run of pixels: all one colour; as they were some pixels on
MOVES = 1, 4 * WIDTH, -4 * WIDTH   # by how many, where scenes move as a whole
BLACK, NUMBERS = 1024, np.array([(i >> 8, i & 255, 0) for i in range(1024)], np.uint8)   # (a colour's number in a sprite's RGB)
SHADES = 0x1F1A            # the text's colours, one after another
BUBBLES = 0x30350          # per speech bubble 5 bytes: its voice, first tile, attribute, width less one, time
PLAYER_ANIMATIONS = 0x208C0
COLOURS, MUSIC, SOUND = 1, 2, 3   # what a film's frame may bring besides its pixels (film.c)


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
        self.rom = rom
        self.load(palette)
        self.banks = [banks[0] & 15, banks[0] >> 4, banks[1] & 15, banks[1] >> 4]
        self.far, self.near, self.text = (np.zeros((32, 64, 2), int) for _ in range(3))
        self.far_used, self.near_used, self.text_used = (np.zeros((32, 64), bool) for _ in range(3))
        self.art = sprites.Sprites(rom, 0)
        self.art.phases, self.art.cycled = [], None
        self.tiles, self.drawn = {}, {}   # (what's drawn already: a tile, a whole layer)
        self.art.colours, self.art.known, self.scroll, self.shake = NUMBERS, {}, 0, 0
        self.figures, self.bubble_time = [], 0
        self.events, self.heroes = [], {}   # what's heard from this picture on; colours that are the best player's own

    def load(self, palette):
        self.colours = np.concatenate([self.rom.palette_at(palette), np.zeros((1, 3), np.uint8)])

    def music(self, name):
        self.events.append((MUSIC, name))

    def sound(self, name):
        self.events.append((SOUND, name))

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

    def bubble(self, entry, x, y, left=False, tail=(2, 3, 4, 5)):
        """0x301d8, spoken from its right, or its left (0x30076 on); tail: the four columns that point at who speaks"""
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
            for c, code in zip(tail, (0xFE, 0xFF, 0xEE, 0xEF)):
                self.text[row + 3, column + c] = 0xBF, code
        self.text_used[row:row + 4, column:column + wide + 1] = True

    def write(self, at, attribute, code):
        """One of the text's tiles, by its address in the arcade's memory"""
        self.text[at >> 7 & 31, at >> 1 & 63] = attribute, code
        self.text_used[at >> 7 & 31, at >> 1 & 63] = True

    def message(self, at, attribute=None):
        """0x1eac, 0x22aa: lines of the text's tiles, each by where to (and its attribute, if it isn't given)"""
        n, code = self.rom.n, 0x2F
        while code == 0x2F:
            to, own, at = n(at, 4), attribute, at + 4
            if own is None:
                own, at = n(at, 1), at + 1
            while (code := n(at, 1)) not in (0x2F, 0x3F):
                self.write(to, own, code - 0x30 & 255)
                to, at = to + 2, at + 1
            at += 1

    def _tiles(self, layer, used, base):
        key = layer.tobytes(), used.tobytes()
        if self.drawn.get(base, (None,))[0] != key:
            out = np.zeros((256, 512, 4), np.uint8)
            for row, column in zip(*np.nonzero(used)):
                attribute, code = layer[row, column].tolist()
                spot = self.tiles.get((base, attribute, code))
                if spot is None:
                    pens = self.rom.tile(attribute, code, self.banks).astype(int)
                    spot = np.zeros((8, 8, 4), np.uint8)
                    spot[..., :3] = NUMBERS[16 * (base + (attribute >> 5)) + pens]
                    spot[..., 3] = np.where((pens > 0) | (base == 40), 255, 0)
                    self.tiles[base, attribute, code] = spot
                out[8 * row:8 * row + 8, 8 * column:8 * column + 8] = spot
            self.drawn[base] = key, out
        return self.drawn[base][1]

    def draw(self):
        """The screen now: each pixel's colour's number, the palette, and what's heard"""
        out = np.full((HEIGHT, WIDTH), BLACK)

        def over(art, x, y):
            x0, y0, x1, y1 = max(x, 0), max(y, 0), min(x + art.shape[1], WIDTH), min(y + art.shape[0], HEIGHT)
            if x0 < x1 and y0 < y1:
                part = art[y0 - y:y1 - y, x0 - x:x1 - x]
                solid = part[..., 3] > 0
                out[y0:y1, x0:x1][solid] = part[solid] @ (256, 1, 0, 0)
        over(self._tiles(self.far, self.far_used, 40), -self.scroll, self.shake - 16)
        near = self._tiles(self.near, self.near_used, 32) if self.near_used.any() else None
        for behind in (True, False):
            for f in sorted(self.figures, key=lambda f: -f.y):
                if f.shown and getattr(f, "behind", False) == behind:
                    image, left, top, _ = self.art.frames[self.art.steps[f.step][7]]
                    over(image, f.x - 0x60 + left, 256 - f.y - (f.z >> 8) + top - 16)
            if behind and near is not None:
                over(near, -self.scroll, self.shake - 16)
        if self.text_used.any():
            over(self._tiles(self.text, self.text_used, 0), -0x60, -16)
        events, self.events = self.events, []
        return out, self.colours, events, self.heroes

    def tick(self):
        for f in self.figures:
            f.tick()
        self.quiet()

    def quiet(self):
        """The bubble's time"""
        if self.bubble_time:
            self.bubble_time -= 1
            if not self.bubble_time:
                self.text_used[:] = False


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
    for _ in range(0x108):
        yield s.draw()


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
        s.quiet()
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


def signed(value):
    return (value ^ 0x8000) - 0x8000


def villains(rom):
    """0x2bdd4: April's still theirs"""
    s = Scene(rom, VILLAINS, (0x40, 0xD2))
    s.music("CS_Shredder")
    s.blocks(s.far, 0x314C4)
    s.blocks(s.near, 0x3163C)
    s.figures = [Figure(s, 0xD0, 0xA0, 0x2E162)]
    talk = Figure(s, 0x140, 0x58, 0x2E192, shown=False)
    s.figures.append(talk)
    for time in range(0x12F, 0, -1):
        if time == 0x110:
            talk.shown = True
            s.bubble(0x78, 0x130, 0x40, tail=(5, 6, 8, 9))
            s.sound("VO\\Rocksteady\\CalloutA")
        elif time == 0xA0:
            talk.shown = False
        elif time == 0x80:
            s.sound("VO\\Shredder\\OutroCutsceneA")
        yield s.draw()
        s.tick()


def kiss(rom):
    """0x2c44e: April's thanks, to whoever has the best score"""
    n, s = rom.n, Scene(rom, KISS, (0xD0, 0x25))
    s.music("CS_Ending")
    s.blocks(s.far, 0x46C52)

    def lean(closer):
        table = 0x46722 if closer else 0x46622
        s.near_used[:] = True
        for row in range(8):
            for column in range(16):
                block = 0x46822 + n(table + 0x20 * (7 - row) + 2 * column, 2)
                for i in range(16):
                    s.near[4 * row + i // 4, 4 * column + i % 4] = n(block, 1), n(block + 1 + i, 1)
        if not closer:   # (0x2c4c2)
            s.near[12:16, 20:24, 0] = 0xC4
    lean(False)
    turtle, blink, lips, heart = s.figures = [Figure(s, 0xB8, 0x80, n(0x2C640 + 4 * i, 4) | (9 << 24 if i < 2 else 0), shown=i == 0)
                                              for i in range(4)]
    blink.y = 0x78
    s.heroes = {16 * 24 + pen: [tuple(s.colours[16 * (24 + hero) + pen]) for hero in range(4)] for pen in range(16)}
    for time in range(0x100, 0, -1):
        if time == 0xD0:
            s.bubble(0x37, 0x110, 0x70)
            s.sound("VO\\April\\Reviving_ALT1")
        elif time == 0xB0:
            for row, code in enumerate((0xDD, 0xE1, 0xE5, 0xE8)):
                for column in range(4):
                    s.near[12 + row, 20 + column] = 0xA5, code + column
            s.near[15, 20] = 0xA5, 0x21
        elif time == 0x90:
            lean(True)
            blink.shown = True
        elif time == 0x70:
            heart.shown = True
        elif time == 0x50:
            lean(False)
            lips.shown = True
        if time < 0x70:
            heart.y += 1
            heart.shown = time >= 0x30
        yield s.draw()
        s.tick()


def crash(rom):
    """0x2cca0: through the wall in the van, one of them on fire"""
    n, s = rom.n, Scene(rom, CRASH, (0xE0, 0x25))
    s.music("CS_Action_or_Speed")
    s.sound("Object_Explosion_01")
    s.put(s.far, 8, 0x24, 0, 32, 32)
    s.put(s.near, 0x220, 0x13, 0, 16, 16)
    s.near_used[4:20, 16:32] = True
    s.figures = [Figure(s, 0xF8, 0x80, n(0x2CD74 + 4 * i, 4)) for i in range(4)]
    for _ in range(0xA0):
        yield s.draw()


def fading(s, which, step, palette):
    """0x961c: five groups of 128 colours, those of `which` a step nearer another palette's every few frames"""
    n, groups = s.rom.n, [i for i in range(5) if which >> i & 1]
    starts = 0, 512, 640, 256, 384
    calls = 3 * (len(groups) + (groups[-1] < 4))
    aims = {}
    for group in groups:
        lines = n(palette + 4 * min(group, 3), 4)
        aims[group] = np.array([[n(n(lines + 4 * line, 4) + 2 * pen, 2) >> shift & 31 for shift in (0, 5, 10)]
                                for line in range(8) for pen in range(16)])
    while True:
        for _ in range(calls - len(groups)):
            yield
        colours = s.colours.copy()
        for group in groups:
            part = colours[starts[group]:starts[group] + 128]
            now = (part.astype(int) * 31 + 254) // 255
            part[:] = (now + np.clip(aims[group] - now, -step, step)) * 255 // 31
        s.colours = colours
        for _ in groups:
            yield


def typed(s, lines, draw):
    """0x185b6: the same letters written over and over, a little apart, each time in the next colour. lines: how long
    each waits, and its (where, what, how long after the last) each"""
    writers = [[wait, list(letters)] for wait, letters in lines]
    while any(letters for _, letters in writers):
        for number, writer in reversed(list(enumerate(writers))):
            if not writer[1]:
                continue
            writer[0] -= 1
            if writer[0] < 0:
                at, letter = writer[1].pop(0)
                draw(number, at, letter)
                writer[0] = 4
        yield


def technodrome_falls(rom):
    """0x6c24 to 0x6e9e: it blows up, and what the turtles have to say"""
    n, s = rom.n, Scene(rom, ENDING, (0xC0, 0x2C))
    s.music("CS_Technodrome")
    s.blocks(s.far, 0x458F8)
    s.blocks(s.near, 0x45D4A)
    s.scroll = 0x20
    for wide in range(1, 21):   # (0x18682: the picture opens up from its middle)
        picture, *rest = s.draw()
        dark = np.ones((HEIGHT, WIDTH), bool)
        x, top, high = 8 * (32 - wide) - 0x60, 8 * max(1, 16 - wide) - 16, 8 * min(2 * wide, 30)
        dark[max(top, 0):max(top + high, 0), max(x, 0):x + 16 * wide] = False
        picture[dark] = BLACK
        yield picture, *rest
    for _ in range(0x28):
        yield s.draw()
    s.sound("Object_WarpPortalRumble")
    fade = fading(s, 0x02, 1, 0xA0BE)
    for _ in range(0x78):
        next(fade)
        yield s.draw()
    bursts = 0

    def burst():
        nonlocal bursts
        at = 0x72E2 + 4 * (bursts & 7)
        s.figures.append(Figure(s, 0x100 + signed(n(at, 2)), 0x60 + signed(n(at + 2, 2)), 0x14C8A))
        bursts += 1
    fade = None
    for time in range(0x96, -1, -1):   # (0x6d5c)
        s.figures = [f for f in s.figures if f.left]
        if time > 0x32:
            s.shake = 4 * (time >> 1 & 1)
            if time % 8 == 0:
                s.sound(f"Object_Explosion_0{1 + bursts % 4}")
                burst()
        elif time == 0x32:
            s.sound("ParadoxShredder_FinalExplosion")
            burst()
        if time in (0x96, 0x77):
            fade = fading(s, 0x06 if time > 0x77 else 0x16, 4, 0xA0CE)
        next(fade)
        yield s.draw()
        s.tick()
    s.shake = 0
    s.near_used[4:12] = False   # (0x7216; 0x722e: what's left of it)
    for at in (0x7276, 0x727E):
        to, attribute, columns, rows = n(at, 4) - 0x102000, n(at + 4, 1), n(at + 5, 1) + 1, n(at + 6, 1) + 1
        for row in range(rows):
            for column in range(columns):
                s.near[(to >> 7) + row, (to >> 1 & 63) + column] = attribute, 16 * row + column
                s.near_used[(to >> 7) + row, (to >> 1 & 63) + column] = True
    s.music("CS_Ending")
    fade = fading(s, 0x06, 1, ENDING)
    for _ in range(0x168):
        s.figures = [f for f in s.figures if f.left]
        next(fade)
        yield s.draw()
        s.tick()
    s.figures = []
    for _ in range(0x1E):
        yield s.draw()
    letters, at = [], 0x199A4
    while True:   # (each line: where to, how fast, then its letters)
        to, at = n(at, 4), at + 6
        while (code := n(at, 1)) not in (0x21, 0x2F):
            letters.append((to, code - 0x30))
            to, at = to + 2, at + 1
        at += 1
        if code == 0x21:
            break
    for _ in typed(s, [(4 * i, letters) for i in range(8)], lambda i, to, code: s.write(to, n(SHADES + i, 1), code)):
        yield s.draw()
    fade = fading(s, 0x07, 2, 0xA08E)
    for _ in range(0xB4):
        next(fade)
        yield s.draw()


def staff(rom):
    """0x6ed0: who made the arcade game, as the ROM has it"""
    n, s = rom.n, Scene(rom, STAFF, (0xF0, 0x07))
    s.music("Credits_Medley")
    s.put(s.far, 0x18, 0x14, 0, 32, 32)
    s.scroll, frame = 0x48, 0
    s.figures = [Figure(s, n(0x738C + 4 * i, 2), n(0x738E + 4 * i, 2), n(0x15764 + 4 * i, 4)) for i in range(4)]

    def title(at):
        for i in range(16):
            s.write(0x324 + 2 * i, 0, n(at + i, 1) - 0x30)

    def draw(number, to, letter):
        attribute = n(SHADES + number, 1) + (0x18 if letter != 0x40 else 0)
        for i, off in enumerate((0, 2, 0x80, 0x82)):
            s.write(to + off, attribute, n(0x7592 + 4 * (letter - 0x40) + i, 1))

    def name(at):
        letters = []
        while (letter := n(at, 1)) != 0x21:
            letters.append((0x42A + 4 * len(letters), letter))
            at += 1
        return letters

    def on():
        nonlocal frame
        for f in s.figures:
            f.x = f.x - (frame & 1) if f.x else 0x300
        frame += 1
        picture = s.draw()
        s.tick()
        return picture
    for who in range(14):
        title(0x7612 + 16 * who)
        letters = name(0x76F2 + 16 * who)
        for _ in typed(s, [(0, [])] + [(8 * i, letters) for i in range(7)], draw):
            yield on()
        for _ in range(0x15):
            yield on()
        writers = [(8 * (8 - i), letters if i else name(0x77D2)) for i in range(8)]
        for _ in typed(s, writers, lambda i, to, letter: draw(max(i, 1), to, letter)):
            yield on()
    title(0x2F26)
    s.message(0x2CBC, 0)
    for _ in range(0xB4):
        yield on()


def over(rom):
    """0x70a8"""
    n, s = rom.n, Scene(rom, LAST, (0xF0, 0x07))
    s.message(n(0x2F3A, 4))
    turning = [(colour, [value for time, value in steps for _ in range(time)]) for colour, steps in rom.cycle(0xD2C4).items()]
    for time in range(0xFA):
        s.colours = s.colours.copy()
        for colour, values in turning:
            s.colours[colour] = [(values[time % len(values)] >> shift & 31) * 255 // 31 for shift in (0, 5, 10)]
        yield s.draw()


# before which area (ENDS: after the last), and the area whose sounds it has
ENDS = 10
SCENES = {0: ("CS_Action_or_Speed", (rooftop, leap, hallway)), 2: ("CS_Shredder", (april_taken,)), 4: (None, (villains,)), 5: (None, (kiss,)),
          7: (None, (crash,)), 8: ("CS_Technodrome", (splinter_speaks, underground)), ENDS: (None, (technodrome_falls, staff, over))}


def film(rom, area, bank):
    """The scenes before an area as film.c plays them, each frame's changes, in 256 colours at a time; and the sounds in them"""
    music, scenes = SCENES[area]
    heard, places, shown = set(), {}, {}   # each of the scene's colours' place in the film's, and what's there now
    before, out, count, last = np.full(WIDTH * HEIGHT, -1, int), [], 0, None
    first = [(MUSIC, music)] if music else []
    for number, scene in enumerate(scenes):
        for picture, colours, events, heroes in scene(rom):
            count += 1
            heard |= {name for kind, name in events if kind == SOUND}
            events, first = [event(kind, 255, name.encode() + b"\0") for kind, name in first + events], []
            same = last is not None and np.array_equal(picture, last)
            used, spots = (used, None) if same else np.unique(picture, return_inverse=True)
            free = None
            for colour in used.tolist():
                if colour not in places:
                    if free is None:
                        keep = {places[c] for c in used.tolist() if c in places}
                        free = [i for i in range(256) if i not in keep]
                        taken = set(places.values())
                        free.sort(key=lambda i: i in taken)
                    if not free:
                        raise ValueError(f"more than 256 colours in a picture of {scene.__name__}")
                    place = free.pop(0)
                    for other in [c for c, at in places.items() if at == place]:
                        del places[other]
                    places[colour] = place
            new = {places[c]: rgb565(colours[c]) for c in used.tolist()}
            changed = {at: value for at, value in new.items() if shown.get(at) != value}
            shown.update(changed)
            if changed:
                events.append(event(COLOURS, 255, b"".join(struct.pack("<HH", *c) for c in changed.items())))
                for hero in range(4):   # (his own instead, if he's the best)
                    own = [(places[c], rgb565(heroes[c][hero])) for c in used.tolist() if c in heroes and places[c] in changed]
                    if own:
                        events.append(event(COLOURS, hero, b"".join(struct.pack("<HH", *c) for c in own)))
            if same:
                runs = bytes(8)
            else:
                now = np.array([places[c] for c in used.tolist()])[spots.ravel()]
                runs, before, last = changes(before, now), now, picture
            out.append(struct.pack("<I", len(events)) + b"".join(events) + runs)
    return struct.pack("<4sHHHHI16s", b"TFLM", 2, WIDTH, HEIGHT, 60, count, bank.encode()) + b"".join(out), heard


def event(kind, hero, data):
    return struct.pack("<BBH", kind, hero, len(data)) + data


def rgb565(colour):
    red, green, blue = (int(v) >> 3 for v in colour)
    return red << 11 | green << 6 | blue


def changes(before, now):
    """The runs of pixels that differ, those of one colour as one, and those that have only moved, by as much as fits best"""
    out, done, at = [], 0, np.flatnonzero(before != now)

    def run(a, b, kind):
        nonlocal done
        while a < b:
            n = min(b - a, 0x3FFF)
            skip = a - done
            while skip > 0xFFFF:
                out.append(struct.pack("<HH", 0xFFFF, 0))
                skip -= 0xFFFF
            out.append(struct.pack("<HH", skip, n | kind))
            if kind != MOVED:
                out.append(now[a:a + (1 if kind == SAME else n)].astype(np.uint8).tobytes())
            a += n
            done = a

    def drawn(at):
        for group in np.split(at, np.flatnonzero(np.diff(at) > 4) + 1):
            start, end = int(group[0]), int(group[-1]) + 1
            edges = [start, *(np.flatnonzero(np.diff(now[start:end])) + start + 1).tolist(), end]
            plain = start   # (from where the pixels not in a long run of one colour wait)
            for a, b in zip(edges, edges[1:]):
                if b - a >= 8:
                    run(plain, a, 0)
                    run(a, b, SAME)
                    plain = b
            run(plain, end, 0)
    by, fits = 0, None
    if at.size > 400 and before[0] >= 0:
        for shift in MOVES:
            source = at + shift
            inside = (source >= 0) & (source < now.size)
            good = int((now[at[inside]] == before[source[inside]]).sum())
            if good > (fits or at.size // 4):
                by, fits = shift, good
    if by:
        index = np.arange(now.size) + by
        moved = (index >= 0) & (index < now.size)
        moved[moved] = now[moved] == before[index[moved]]
        stops = np.append(np.flatnonzero(~moved), now.size)
        ends = stops[np.searchsorted(stops, at)]   # (how far it goes on from each)
        long, i = ends - at >= 8, 0
        while i < at.size:
            if long[i]:
                run(int(at[i]), int(ends[i]), MOVED)
                i = int(np.searchsorted(at, ends[i]))
            else:
                ahead = np.flatnonzero(long[i:i + 512])
                to = i + int(ahead[0]) if ahead.size else min(i + 512, at.size)
                drawn(at[i:to])
                i = to
    elif at.size:
        drawn(at)
    body = b"".join(out)
    return struct.pack("<iI", by, len(body)) + body
