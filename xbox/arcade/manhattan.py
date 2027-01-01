"""TMNT III: The Manhattan Project (NES) as a campaign: who comes when, from the player's own ROM (USA), over places drawn
anew in Shredder's Revenge's manner (manhattan_art.py), one and a half times the NES's size. As tmnt_rom.py, only addresses
and formats are here. Its enemies come in waves, a few at a time, and the screen waits for them: arcade.c's `most`.
"""
import re
from pathlib import Path
from types import SimpleNamespace

import numpy as np

import manhattan_art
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
UNSEEN = THIRD | 0x7D    # two more at the end of the surfing, whom the screen there stops short of


class Tmnt3Rom:
    def __init__(self, path):
        data = Path(path).read_bytes()
        if data[:4] != b"NES\x1a" or len(data) != SIZE + 0x40000:
            raise ValueError(f"{path}: not Teenage Mutant Ninja Turtles III (USA)")
        self.program = data[16:SIZE]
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
                                  x=word(0) if size > 4 else 0)
            at += size

    def scenery_cycles(self, area):
        return {}

    def offset(self, kind):
        return 0


# A kind of NES soldier: Shredder's Revenge's who does what he does
SOLDIERS = {0x05: "FootSoldier", 0x1A: "FootSoldier", 0x17: "FootSoldier", 0x1D: "FootSoldier", 0x1F: "FootKunai", 0x21: "FootSoldier",
            0x0E: "FootKatana", 0x12: "FootKunai", 0x07: "FootKunai", 0x18: "FootBoomerang", 0x06: "FootKatana", 0x08: "FootSpear"}


def spawns(rom, area):
    """The stage's list in arcade.c's terms. Soldiers come in at the screen's edge; what's in the scenery has its place as its
    height (arcade.c: a third campaign's object is where its list says)"""
    out, several = [], 0
    for e in rom.events(area.stage):
        scroll = int((e.at - 256) * SCALE) + SURF_START if area.layers else int(e.at * SCALE) + REACH
        here = scroll - 64        # (the player)
        top = float(np.interp(here, *zip(*area.edge)))
        if e.what == "boss":
            out.append(Spawn(scroll + EDGE, depth(area, *area.boss), area.boss[0], 0, THIRD | 0x80 | e.kind, 0))
        if e.what != "wave":
            continue
        for g in rom.wave(e.kind):
            flags = (WAITS if e.stops else 0) | (HARD if e.hard else 0)
            if g.kind & 0x80 or THIRD | g.kind == UNSEEN:
                continue           # (area.things: where they're drawn)
            for _ in range(g.count):
                left = g.sides & 3 == 2 or (g.sides & 3 == 3 and several % 2 == 0)
                left = left or bool(area.slope and area.slope[0] < here < area.slope[1])   # (up the slope there's only the sea)
                lane = 24 + several * 41 % 80
                at = here + (-200 if left else 200)     # (where there's floor as they come in)
                line = lambda corners: float(np.interp(at, *zip(*corners)))
                y = max(min(top + lane, line(area.front_edge) - 10), line(area.edge) + 10)
                out.append(Spawn(scroll, depth(area, 0, y), 0, flags | (FROM_LEFT if left else 0), THIRD | g.kind, 0))
                several += 1
    for kind, at, x, y, param in area.things:
        out.append(Spawn(at, depth(area, x, y), x, 0, kind, param))
    return sorted(out, key=lambda s: s.scroll)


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


def figures(area):
    import struct
    f = Figures(manhattan_art.figures(area.piece, area.area))
    blob = b"".join(struct.pack("<II", *t) for t in f.table) + b"".join(struct.pack("<6B4h", *s) for s in f.steps)
    return f, blob, (len(f.table), len(f.steps)), sounds_in((HERE / "manhattan.c").read_text(encoding="utf-8"))


def areas(rom, load_texture, game):
    piece = manhattan_art.Pieces(load_texture, game)
    out = [beach(piece), surfing(piece), battleship(piece)]
    for a in out:
        a.piece = piece
        a.art = with_top(np.asarray(a.art))
        a.height, a.width = a.art.shape[:2]
        a.depth0 = a.height - TOP
        a.floor_base = a.depth0 + TOP
        a.path = [(x, y + TOP - 8) for x, y in a.path]
        a.front = a.last = None
        a.layers = getattr(a, "layers", None)
        a.exit = a.endless = a.passing = 0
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
