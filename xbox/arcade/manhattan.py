"""TMNT III: The Manhattan Project (NES) as a campaign: who comes when, from the player's own ROM (USA), over places drawn
anew in Shredder's Revenge's manner (manhattan_art.py), one and a half times the NES's size. As tmnt_rom.py, only addresses
and formats are here. Its enemies come in waves, a few at a time, and the screen waits for them: arcade.c's `most`.
"""
import re
from pathlib import Path
from types import SimpleNamespace

import numpy as np
from PIL import Image

import manhattan_art
import manhattan_figures
import manhattan_places
from areas import HALF_W, TOP, below, with_top
from sprites import Sprites, sounds_in
from tmnt_rom import Spawn

HERE = Path(__file__).resolve().parent
THIRD = 0x200            # added to its object kinds (arcade.h's ARC_THIRD)
AREA = 0x80              # and to its stages' numbers
SIZE = 0x40010
BANK = 0x2000
STAGE_LISTS, WAVES, LATER_WAVES = 0xA61A, 0xAEDF, 0xAFDF  # in bank 0, mapped at A000
SCALE = 1.5
AT_ONCE = 3              # enemies in, for one player
VIEW_W, VIEW_H = 400, 240
SURF_START = 480         # how far the surfing has gone as its list begins: the first 128 frames without anyone
REACH = 289              # the screen's left edge, in this game's pixels, to arcade.c's scroll then: its player is as far on
EDGE = 176               # from there to this view's right edge, by which objects come in
WAITS, FROM_LEFT = 0x80, 0x40
HARD = 4                 # the rank from which those come who only come on the harder settings
PLAIN = THIRD | 5        # who comes out of something
ROCKSTEADY = THIRD | 0x81
GROUNDCHUCK, DIVER = THIRD | 0x82, THIRD | 0x94
SIGN, POSTS, DOOR, BURST = (THIRD | k for k in (0xC0, 0xC3, 0xC5, 0xC6))
DOME, GUN, MINES, DIVERS, HATCH, GATE, SIGHTED = (THIRD | k for k in (0xC1, 0xC2, 0xC8, 0xCC, 0xD1, 0xD6, 0xD7))
FIRST_LATER = 3          # from this stage on manhattan_places.py and the rest of manhattan_*
UNSEEN = THIRD | 0x7D    # two more at the end of the surfing, whom the screen there stops short of


FUGITOID_COLOURS = np.array([(240, 188, 60, 255), (216, 48, 24, 255), (80, 56, 12, 255)], np.uint8)


class Tmnt3Rom:
    def __init__(self, path):
        data = Path(path).read_bytes()
        if data[:4] != b"NES\x1a" or len(data) != SIZE + 0x40000:
            raise ValueError(f"{path}: not Teenage Mutant Ninja Turtles III (USA)")
        self.program, self.graphics = data[16:SIZE], data[16 + 0x40000:]
        if self.n(STAGE_LISTS, 2) != 0xA638:
            raise ValueError(f"{path}: another version. The USA one is needed.")

    def n(self, at, size=1):
        return int.from_bytes(self.program[at - 0xA000:at - 0xA000 + size], "little")

    def bytes_(self, at, size):
        return self.program[at - 0xA000:at - 0xA000 + size]

    def wave(self, number):
        """Its groups: (kind, how many, from which sides, where, whether the next comes with it)"""
        at = self.n(WAVES + 2 * number if number < 128 else LATER_WAVES + 2 * (number - 128), 2)
        out = []
        while (kind := self.n(at)) != 0xFF and len(out) < 30:
            _, count, *place = self.bytes_(at, 6)
            together = self.n(at + 6) == 0xFE
            out.append(SimpleNamespace(kind=kind, count=count & 7, sides=count >> 3, place=place, together=together))
            at += 7 if together else 6
        return out

    def events(self, stage):
        """Its list: where the screen's left edge is when each comes, and what"""
        at = self.n(STAGE_LISTS + 2 * stage, 2)
        while (flags := self.n(at)) != 0xFF:
            size = 12 if flags & 0x44 else 4
            _, screen, x, kind, *rest = self.bytes_(at, size)
            word = lambda i: int.from_bytes(bytes(rest[i:i + 2]), "big", signed=True)
            what = "object" if flags & 0x40 else "boss" if flags & 0x24 == 0x24 else "wave" if flags & 0x20 else "stop"
            yield SimpleNamespace(at=256 * screen + x, what=what, kind=kind, hard=bool(flags & 2), stops=bool(flags & 8),
                                  **({"x": word(0), "y": word(2), "height": word(4), "param": rest[7]} if size > 4 else {"x": 0}))
            at += size

    def sprite(self, number):
        """A picture of Fugitoid's set (10:BFD0): itself, and its left and top from where he stands"""
        code = lambda at, size=1: int.from_bytes(self.program[at:at + size], "little")
        at = 0x20000 + code(0x21FD0 + 2 * number, 2) - 0xA000
        out = np.zeros((128, 128, 4), np.uint8)
        for k in reversed(range(code(at))):
            y, tile, how, x = self.program[at + 1 + 4 * k:at + 5 + 4 * k]
            y, x = y - 256 * (y > 127) + 96, x - 256 * (x > 127) + 64
            first = (0x3A if tile < 0xC0 else 0x3F) * 1024 + (tile & 0x3E) * 16
            bits = np.unpackbits(np.frombuffer(self.graphics[first:first + 32], np.uint8)).reshape(2, 2, 8, 8)
            piece = (bits[:, 0] + 2 * bits[:, 1]).reshape(16, 8)
            piece = piece[::-1 if how & 0x80 else 1, ::-1 if how & 0x40 else 1]
            seen = piece > 0
            out[y:y + 16, x:x + 8][seen] = FUGITOID_COLOURS[piece[seen] - 1]
        rows, columns = np.nonzero(out[..., 3])
        top, left = rows.min(), columns.min()
        return Image.fromarray(out[top:rows.max() + 1, left:columns.max() + 1]), int(left) - 64, int(top) - 96

    def scenery_cycles(self, area):
        return {}

    def offset(self, kind):
        return 0


# A kind of NES soldier: Shredder's Revenge's who does what he does
SOLDIERS = {**dict.fromkeys((0x05, 0x16, 0x17, 0x1A, 0x1D, 0x20, 0x21, 0x22, 0x29, 0x2E, 0x33, 0x39, 0x3A, 0x3B, 0x46), "FootSoldier"),
            **dict.fromkeys((0x02, 0x07, 0x12, 0x1F, 0x2F), "FootKunai"), **dict.fromkeys((0x06, 0x0E), "FootKatana"),
            **dict.fromkeys((0x08, 0x09, 0x10), "FootSpear"), 0x18: "FootBoomerang",
            **dict.fromkeys((0x50, 0x52, 0x53, 0x54, 0x57), "StoneWarrior"), **dict.fromkeys((0x51, 0x55), "StoneWarriorGrenadier"),
            0x71: "Mouser", 0x7D: "FootJetpack"}
# Who isn't one of Shredder's Revenge's: manhattan_levels.c has him. Those in the second line have a soldier's body of its
FIGHTERS = {0x0A, 0x0B, 0x0C, 0x0D, 0x0F, 0x13, 0x35, 0x40, 0x43, 0x45, 0x7A, 0x7C, 0x72, 0x73, 0x74, 0x76}
WITH_BODIES = {0x0A, 0x0B, 0x0C, 0x0D, 0x0F, 0x13, 0x35, 0x43, 0x45, 0x7A, 0x7C}
ONE_COMES, MANHOLE, EGG, FUGITOID = THIRD | 0xE7, 0xED, THIRD | 0x72, THIRD | 0x40
ONLY_LOOKS = {0xD3, 0xD7, 0xDF, 0xE9, 0xF1}        # (README: the gaps)
ONCE_EACH = {0xD5, 0xE2}                           # (the list names them again as the screen stops)


def spawns(rom, area):
    """The stage's list in arcade.c's terms. Soldiers come in at the screen's edge; what's in the scenery has its place as its
    height (arcade.c: a third campaign's object is where its list says)"""
    out, several, latest, later = [], 0, 0, area.area >= FIRST_LATER

    def comes(kind, sides, scroll, here, flags):
        nonlocal several
        top = float(np.interp(here, *zip(*area.edge)))
        left = sides == 2 or (sides == 3 and several % 2 == 0)
        left = left or bool(area.slope and area.slope[0] < here < area.slope[1])   # (up the slope there's only the sea)
        lane = 24 + several * 41 % 80
        at = here + (-200 if left else 200)     # (where there's floor as they come in)
        line = lambda corners: float(np.interp(at, *zip(*corners)))
        y = max(min(top + lane, line(area.front_edge) - 10), line(area.edge) + 10)
        out.append(Spawn(scroll, depth(area, 0, y), 0, flags | (FROM_LEFT if left else 0), THIRD | kind, 0))
        several += 1

    for e in rom.events(area.stage):
        latest = max(latest, e.at)
        scroll = int((e.at - 256) * SCALE) + SURF_START if area.layers else int(latest * SCALE) + REACH
        here = scroll - 64        # (the player)
        if e.what == "boss":
            x, y = area.boss[e.kind] if isinstance(area.boss, dict) else area.boss
            kind = 0x8E if e.kind == 6 and area.area > 6 else 0x80 | e.kind    # (the second of her is another colour)
            out.append(Spawn(scroll + EDGE, depth(area, x, y), x, 0, THIRD | kind, 0))
        if later and e.what == "object" and e.kind != 0x39 and (e.kind in SOLDIERS or e.kind in (0x35, 0x43)):
            comes(e.kind, 2 if e.x < 0 else 1, scroll, here, 0)
        if e.what != "wave":
            continue
        for g in rom.wave(e.kind):
            flags = (WAITS if e.stops else 0) | (HARD if e.hard else 0)
            if g.kind & 0x80 or (THIRD | g.kind == UNSEEN and not later):
                continue           # (area.things: where they're drawn)
            if later and not g.sides & 3 and g.place[0] < 216:
                continue           # (and so are these)
            for _ in range(g.count):
                comes(g.kind, g.sides & 3 or 1, scroll, here, flags)
    for kind, at, x, y, param in area.things:
        out.append(Spawn(at, depth(area, x, y), x, 0, kind, param))
    return sorted(out, key=lambda s: s.scroll)


def scenery(rom, area):
    """From level 3 on: what the list has at a place of its own, be it an object or in a wave; area.things in its terms. Who is
    drawn shut in the wall (manhattan_figures.SHUT) is at its foot"""
    alone = area.width < 600
    level_x = lambda at, x: SCALE * x + (area.width - 256 * SCALE) / 2 if alone else SCALE * (at + x)
    line = lambda corners, x: float(np.interp(x, *zip(*corners)))
    wall = area.wall or area.edge
    out, holes, latest = [], [], 0

    def add(kind, at, x, y, height, param, scroll):
        x = int(min(max(level_x(at, x), 30), area.width - 30))
        if kind in ONLY_LOOKS or (kind in ONCE_EACH and any(t[0] == THIRD | kind for t in out)):
            return
        back, front = line(area.edge, x), line(area.front_edge, x)
        row = int(min(max(back + (y - 104) / 86 * (front - back), back + 8), front - 8))
        if kind in manhattan_figures.SHUT:
            row = int(line(area.edge if kind == 0xE2 else wall, x)) + 1     # (the wires stand on the floor: they're to touch)
            if kind == 0xDB:                # (an arch wants level ground: it goes on up or down the slope to there)
                while line(area.edge, x - 40) != line(area.edge, x + 40):
                    x += 4 if line(area.edge, x + 40) < line(area.edge, x - 40) else -4
                row = int(line(wall, x)) + 1
        if kind == 0xE3:
            row = int(back) - 2
        if kind in SOLDIERS or kind == 0x0D:
            if kind == 0x0D and not any(abs(x - h) < 40 for h in holes):
                holes.append(x)
                out.append((THIRD | MANHOLE, scroll, x, row + 1, 0))
            if kind != 0x0D:
                wet = area.water and area.water[0] < x < area.water[1]
                kind, param = ONE_COMES & 0xFF, 1 if wet else int(max(0, height) * SCALE / 2)
        elif kind in FIGHTERS:
            param = int(max(0, height) * SCALE / 2)
        elif kind == MANHOLE:
            if any(abs(x - h) < 40 for h in holes):
                return
            holes.append(x)
        elif kind == 0xD5:
            x, row = area.sign, int(back) + 4
        out.append((THIRD | kind, scroll, x, row, param))

    for e in rom.events(area.stage):
        latest = max(latest, e.at)
        scroll = int(latest * SCALE) + REACH
        if e.what == "object" and (e.kind == 0x39 or not (e.kind in SOLDIERS or e.kind in (0x35, 0x43))):
            add(e.kind, e.at, e.x, e.y, e.height, e.param, scroll + (0 if e.kind in FIGHTERS or area.endless else EDGE))
        elif e.what == "wave":
            for g in rom.wave(e.kind):
                if g.kind & 0x80 or (not g.sides & 3 and g.place[0] < 216):
                    for _ in range(g.count):
                        add(g.kind, e.at, *g.place[:3], 0, scroll + (0 if g.kind in FIGHTERS or area.endless else 120))
    return out


def between(back, front):
    """The floor from the one line down to the other"""
    floor = below(back)
    return lambda x, y: floor(x, y) & (y < np.interp(x, *zip(*front)))


def depth(area, _, y):
    return int(area.floor_base - TOP - y) & 0xFFFF


class Figures(Sprites):
    """What moves that isn't Shredder's Revenge's, as sprites.py's has it: drawn by manhattan_art.py, under manhattan.c's keys"""

    def __init__(self, animations):
        self.frames, self.steps, self.table = [], [], []
        for key, (again, steps) in sorted(animations.items()):
            first = len(self.steps)
            self.table.append((key, first))
            for time, picture, attack in steps:
                frame = -1
                if picture is not None:
                    frame = len(self.frames)
                    self.frames.append((np.asarray(picture[0]), picture[1], picture[2], picture[3] if len(picture) > 3 else (0, 0)))
                across, up, back, half, high = attack or (0,) * 5
                self.steps.append((time, 0, 0, back, half, high, 0, frame, across, up))
            self.steps.append((0, 0, 0, 0, 0, 0, first if again else -1, -1, 0, 0))


def figures(area, pack=None):
    """pack: a modpack.Pack, whose pictures come instead (the later levels')"""
    import struct
    later_, table = area.area >= FIRST_LATER, (manhattan_figures if area.area >= FIRST_LATER else manhattan_art).figures(area.piece, area.area)
    f = Figures(pack.onto(table, manhattan_figures.keys()) if pack and later_ else table)
    blob = b"".join(struct.pack("<II", *t) for t in f.table) + b"".join(struct.pack("<6B4h", *s) for s in f.steps)
    return f, blob, (len(f.table), len(f.steps)), heard(area)


def heard(area):
    """The sounds of a stage's own objects and its bosses"""
    source = lambda name: (HERE / name).read_text(encoding="utf-8")
    if area.area < FIRST_LATER:
        return sounds_in(source("manhattan.c"))
    named = lambda text: {n.replace("\\\\", "\\") for n in re.findall(r'"((?:VO\\\\)?\w*[_\\][^"]*)"', text)}
    parts = re.split(r"^// ---- (\d+): .*$", source("manhattan_bosses.c"), flags=re.M)    # (by their numbers)
    bosses = {int(n): named(text) for n, text in zip(parts[1::2], parts[2::2])}
    return (named(source("manhattan_levels.c")) | named(parts[0]) | {"Boss_Land", "Object_Explosion_01", "Object_Explosion_02"} |
            set().union(*(bosses[12 if b == 13 else 11 if b == 14 else b] for b in manhattan_figures.BOSSES_IN.get(area.area, ()))))


def areas(rom, load_texture, game):
    piece = manhattan_art.Pieces(load_texture, game)
    piece.rom = rom
    out = [beach(piece), surfing(piece), battleship(piece)] + [later(rom, piece, n) for n in range(FIRST_LATER, FIRST_LATER + len(LATER))]
    for a in out:
        a.piece = piece
        a.art = with_top(np.asarray(a.art))
        a.height, a.width = a.art.shape[:2]
        a.depth0 = a.height - TOP
        a.floor_base = a.depth0 + TOP
        a.path = [(x, y + TOP - 8) for x, y in a.path]
        a.front = a.last = None
        a.layers = getattr(a, "layers", None)
        a.exit = a.passing = 0
        a.endless = getattr(a, "endless", 0)
        a.floor = between(a.edge, a.front_edge)
        if a.back:
            far, rate, rise = a.back
            a.back = far_layer(with_top(np.asarray(far)), rate, rise, a.path)
    return out


def far_layer(art, rate, rise, path):
    """The far picture, how it moves with the view and where it is: its first column and row (but for TOP's) at the view's left
    and top when that's at the level's. The engine moves it by how far the view's middle is from it (stage.c), so from there"""
    at = [-(1 - r) * half / r for r, half in ((rate, VIEW_W / 2), (rise, VIEW_H / 2))]
    at[1] -= TOP * (1 - rise) / rise
    for middle in path:
        for name, c, r, x, half, size in zip("xy", middle, (rate, rise), at, (VIEW_W / 2, VIEW_H / 2), art.shape[1::-1]):
            start = r * x - r * c + half
            if start > 0 or start + size < 2 * half:
                raise ValueError(f"the far picture leaves a gap along {name} with the view at {middle}: {start:.0f} to {start + size:.0f}")
    return art, (rate - 1, rise - 1), at


def beach(piece):
    """Key West: the beach, its boardwalk and its pier"""
    art, far, edge, way = manhattan_art.beach(piece)
    line = lambda x: float(np.interp(x, *zip(*edge)))
    shown = lambda at: int(at * SCALE) + REACH + EDGE
    pieces = [(POSTS, shown(320), 630, 128, 0), (DOOR, shown(384), manhattan_art.DOOR_X, 133, 0)]
    pieces += [(SIGN, x - 40, x, int(line(x)) + 5, i) for i, x in enumerate(manhattan_art.SIGNS)]
    pieces += [(BURST, shown(2048), x, int(line(x)) + 42, i) for i, x in enumerate((3132, 3180, 3228))]
    pieces += [(BURST, shown(2304), x, y, 0x80 | i) for i, (x, y) in enumerate(((3661, 512), (3661, 545), (3709, 578), (3805, 512), (3757, 545),
                                                                               (3805, 578)))]
    return SimpleNamespace(area=0, stage=0, art=art, edge=edge, music="Episode09_Coney_Island_Loop", path=way, back=(far, .33, .12),
                           slope=(3100, 3560), front_edge=[(0, 234), (2262, 234), (2644, 616), (4224, 616)], boss=(4040, 560), things=pieces)


def surfing(piece):
    """Out to the battleship on hover boards: the sea goes by on its own. Its list counts a pixel a frame (1F:FE4B), the screen's
    edge three in two here, and only while no wave is on"""
    sky, far, near = (np.asarray(i) for i in manhattan_art.sea_road(piece))
    when = lambda screen, x: int((256 * screen + x - 256) * SCALE) + SURF_START
    pieces = [(DIVERS, when(1, 128), 0, 118, 0), (DIVERS, when(2, 0), 0, 118, 1), (MINES, when(2, 192), 0, 118, 0),
              (DIVERS, when(3, 0), 0, 118, 2), (MINES, when(3, 128), 0, 118, 1), (DIVERS, when(3, 192), 0, 118, 3),
              (MINES, when(4, 64), 0, 118, 0), (SIGHTED, when(4, 160), 460, 70, 0)]
    return SimpleNamespace(area=1, stage=1, art=np.zeros((256, 480, 4), np.uint8), edge=[(0, 118), (480, 118)], front_edge=[(0, 228), (480, 228)], back=None, slope=None,
                           music="Episode14_Dimm_X_Volcanic_Asteroid_Loop", path=[(VIEW_W // 2, 120), (VIEW_W // 2 + 1, 120)], things=pieces,
                           layers=[("Sky", sky, .06, "BG/Background 09", 0, sky.shape[1]), ("Water", far, .4, "BG/Background 09", 0, far.shape[1]),
                                   ("Sea", near, 1, "BG/Main Ground", 0, near.shape[1])],
                           rate=6, length=when(4, 160), ride="HoverCheapskate")


def battleship(piece):
    """The Foot's battleship: its deck, the tower, and the bay Groundchuck comes out of"""
    art, far, edge, way = manhattan_art.ship(piece)
    shown = lambda screen, x: min(int((256 * screen + x) * SCALE) + REACH + EDGE, art.width)
    pieces = [(DOME, shown(*at), x, 117, 0) for at, x in (((0, 224), 614), ((1, 224), 998), ((2, 32), 1094), ((2, 128), 1238), ((2, 192), 1334))]
    pieces += [(GUN, shown(*at), x, 166, 0) for at, x in (((0, 144), 600), ((1, 192), 1080), ((2, 96), 1320))]
    pieces += [(HATCH, shown(*at), x, 173, later) for at, x, later in (((0, 240), 406, 0), ((0, 240), 694, 1), ((2, 32), 1174, 1),
                                                                       ((2, 192), 1174, 0), ((3, 0), 1414, 0))]
    pieces += [(GATE, shown(3, 161), manhattan_art.SHIP_DOORS[0], 119, 0), (GATE, shown(4, 1), manhattan_art.SHIP_DOORS[1], 119, 0)]
    return SimpleNamespace(area=2, stage=2, art=art, edge=edge, music="Episode13_Technodrome_Loop", path=way, back=(far, .33, .12), slope=None,
                           boss=(1973, 113), front_edge=[(0, 211), (art.width, 211)], things=pieces)


# From level 3 on: its music, where its bosses come from, and what else it has of its own
LATER = [
    dict(music="Episode08_Skyline_Loop", boss={3: (2472, 205), 4: (5282, 205)}),
    dict(music="Episode02_Streets_Of_NYC_Loop"),
    dict(music="Episode05_Sewers_and_Subway_Loop", boss=(770, 210)),
    dict(music="Episode05_Sewers_and_Subway_Loop", boss=(2760, 153), water=(2010, 2490)),
    dict(music="Episode05_Sewers_and_Subway_Loop", boss=(560, 200)),
    dict(music="Episode13_Technodrome_Loop", boss=(5560, 153), torn=(0xEB, 5560)),
    dict(music="Episode13_Technodrome_Loop", boss=(240, 150)),
    dict(music="Episode07_Malls_Rooftop_Loop", endless=1, length=1700),
    dict(music="Episode10_Streets_of_NYC_Alley_Loop", boss=(2820, 240), sign=manhattan_places.NEON + manhattan_figures.NEON_W // 2),
    dict(music="Episode15_Dim_X_Hideout_Loop", boss=(2000, 187), wall=136),
    dict(music="Episode15_Dim_X_Hideout_Loop", boss=(2438, 215), wall=136),
    dict(music="Episode15_Dim_X_Hideout_Loop", boss=(230, 215)),
]


def later(rom, piece, number):
    """Level 3 on: manhattan_places.py has the place, the ROM's list what's in it; what opens is drawn shut into the picture"""
    own = dict(dict(boss=None, endless=0, length=0, water=None, wall=None, sign=0, torn=None), **LATER[number - FIRST_LATER])
    art, far, edge, way, front = manhattan_places.PLACES[number - FIRST_LATER](piece)
    a = SimpleNamespace(area=number, stage=number, art=art, edge=edge, front_edge=front, path=way, slope=None, width=art.width,
                        back=(far, .33, .12) if far else None, **own)
    a.wall = [(0, a.wall), (art.width, a.wall)] if a.wall else None
    a.things = scenery(rom, a)
    shut = [(kind & 0xFF, x, y) for kind, _, x, y, _ in a.things if kind & 0xFF in manhattan_figures.SHUT]
    if a.torn:
        shut.append((a.torn[0], a.torn[1], int(np.interp(a.torn[1], *zip(*edge))) + 1))
    for kind, x, y in sorted(set(shut)):
        picture, left, top = manhattan_figures.shut(kind)
        manhattan_art.put(art, picture, x + left, y + top)
    return a
