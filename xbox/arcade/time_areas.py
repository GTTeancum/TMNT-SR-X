"""Turtles in Time's areas as Shredder's Revenge levels, as areas.py has the first game's: which are here so far."""
from types import SimpleNamespace

import numpy as np

from areas import HALF_W, TOP, below, with_top
from tmnt_rom import FAR, NEAR

AREA = 0x40              # added to an area's number: the campaign's side knows the sequel's by it (arcade.c)
SEEN = 240               # the pictures' last row: the arcade shows no more, this game 16 more
VIEW_W = 400


def seen_below(art, slant=0, start=0):
    """The rows under the arcade's screen, which its maps don't have: the last ones again, `slant` pixels further on. The
    picture begins at column `start`"""
    more = art[SEEN - 16:SEEN]
    art[SEEN:] = np.concatenate([more[:, :start + slant], more[:, start:more.shape[1] - slant]], 1)
    return art


def big_apple(rom):
    """The steel deck over the city, which goes by at half its speed"""
    width = 2464
    deck, city = seen_below(rom.layer(0, NEAR)[:, :width].copy(), 16, 32), seen_below(rom.layer(0, FAR)[:, :1440].copy())
    city[:, :32] = city[:, 32:64][:, ::-1]
    city = np.concatenate([city, city[:, -64:][:, ::-1]], 1)  # (this screen's wider than the arcade's: more of the bay)
    level = below([(32, 162), (2304, 162), (2318, 146), (2464, 292)])
    return SimpleNamespace(area=0, art=deck, floor=level, music="Episode07_Malls_Rooftop_Loop", depth0=256,
                           path=[(HALF_W, 128), (width - HALF_W, 128)], back=(city, 0.5, 16))


def alleycat(rom):
    """The back streets. What's behind them goes by as fast as they do, so it's one picture"""
    width = 2464
    near, art = rom.layer(1, NEAR)[:, :width], rom.layer(1, FAR)[:, :width].copy()
    seen = near[..., 3] > 0
    art[seen] = near[seen]
    art[art[..., 3] == 0] = 0, 0, 0, 255    # (the doors: dark)
    art[:, :32] = art[:, 32:64][:, ::-1]
    level = below([(32, 189), (545, 189), (560, 214), (745, 214), (758, 189), (2050, 189), (2080, 134), (2370, 134), (2464, 230)])
    return SimpleNamespace(area=1, art=art, floor=level, music="Episode10_Streets_of_NYC_Alley_Loop", depth0=256,
                           path=[(HALF_W, 128), (width - HALF_W, 128)], back=None)


def sewer(rom):
    """The sewer goes by on its own, the same 4096 pixels again and again, until it slows to a stop. Shredder's Revenge has
    hover boards for the turtles and the Foot: they ride those here"""
    water = rom.layer(2, NEAR).copy()
    return SimpleNamespace(area=2, art=np.zeros((256, 480, 4), np.uint8), floor=below([(0, 150), (480, 150)]), depth0=256,
                           music="Episode05_Sewers_and_Subway_Loop", path=[(HALF_W, 128), (HALF_W + 1, 128)], back=None,
                           layers=[("Sewer", water, 1, "BG/Main Ground", 0, water.shape[1])], rate=4, length=0x8000 - 32, ride="HoverCheapskate")


def prehistoric(rom):
    """Out of the jungle, through a cave, into the desert. One picture again"""
    width = 2464
    near, art = rom.layer(3, NEAR)[:, :width], rom.layer(3, FAR)[:, :width].copy()
    seen = near[..., 3] > 0
    art[seen] = near[seen]
    seen_below(art, 0, 32)
    art[:, :32] = art[:, 32:64][:, ::-1]
    level = below([(32, 131), (850, 131), (880, 137), (1780, 137), (1800, 133), (2380, 133), (2390, 149), (2464, 149)])
    return SimpleNamespace(area=3, art=art, floor=level, music="Episode11_Museum_Loop", depth0=256,
                           path=[(HALF_W, 128), (width - HALF_W, 128)], back=None)


def skull_and_crossbones(rom):
    """The pirate ship, the sea going by at half its speed. The floor's the arcade's own, but for the
    masts' feet: SR's soldiers can't find their way round something, and the fight would stop there. It starts
    with the ship's bow, where there's no deck to stand on: the view begins further on"""
    width, start = 2464, 560
    deck, sea = seen_below(rom.layer(4, NEAR)[:, :width].copy(), 0, 32), seen_below(rom.layer(4, FAR)[:, :1440].copy())
    sea[:, :32] = sea[:, 32:64][:, ::-1]
    sea = np.concatenate([sea, sea[:, -64:][:, ::-1]], 1)
    open_ = rom.walls(4) == 0
    for mast in 720, 1328, 1936:
        open_[SEEN // 8 - 9:SEEN // 8, (mast + 32) // 8:(mast + 112) // 8] = True
    open_[SEEN // 8:] = open_[SEEN // 8 - 1]
    level = lambda x, y: open_[np.minimum(y.astype(int) // 8, len(open_) - 1), np.minimum(x.astype(int) // 8, open_.shape[1] - 1)]
    return SimpleNamespace(area=4, art=deck, floor=level, music="Episode09_Coney_Island_Loop", depth0=256, start=start,
                           path=[(start + HALF_W, 128), (width - HALF_W, 128)], back=(sea, 0.5, 16))


def wounded_knee(rom):
    """The train: flat cars, the circus's and the mail's, up to the tender. The forest goes by behind it on its own, the
    same 4704 pixels again and again; under the arcade's screen are the rails, which the train hides there. The
    floor's between the arcade's own two edges (46DB4)"""
    width, forest = 3392, 4704
    train = rom.layer(5, NEAR)[:, :width].copy()
    train[:, :32] = train[:, 32:64][:, ::-1]
    train[SEEN:] = 0
    woods = rom.layer(5, FAR)[:, :forest].copy()
    woods[SEEN:] = woods[208:224]
    return SimpleNamespace(area=5, art=train, floor=lambda x, y: (y >= 136) & (y < 208), music="Episode08_Skyline_Loop", depth0=256,
                           path=[(HALF_W, 128), (width - HALF_W, 128)], back=(woods, 1, 0), passing=6)


def neon_night_riders(rom):
    """A road in the sky, going by on its own: four pieces of it, one after the other as the arcade's own list has them
    (32D7C), then all of them again. One's a gap: the hover boards go on over it. It has no end until Krang's beaten"""
    pieces, order, x, layers = {}, 0x32D7C, 0, []
    while (piece := rom.n(order, 1)) != 0xFF:
        if piece not in pieces:
            width, source = rom.n(0x32D64 + piece, 2), rom.n(0x32D66 + piece, 4)
            pieces[piece] = seen_below(rom.layer(6, NEAR, source)[:, :width].copy())
        road = pieces[piece]
        if road[..., 3].any():
            layers.append((f"Road{piece}", road, 1, "BG/Main Ground", x))
        x, order = x + road.shape[1], order + 1
    layers = [layer + (x,) for layer in layers]
    city = seen_below(rom.layer(6, FAR)[:, 32:352].copy())
    city = np.concatenate([city[:, :80][:, ::-1], city, city[:, -80:][:, ::-1]], 1)
    return SimpleNamespace(area=6, art=city, floor=below([(0, 120), (480, 120)]), depth0=256, music="Episode14_Dimm_X_Volcanic_Asteroid_Loop",
                           path=[(HALF_W, 128), (HALF_W + 1, 128)], back=None, layers=layers, rate=7, length=55488, endless=1,
                           ride="HoverCheapskate")


def starbase(rom):
    """Krang's base on the moon, up to its bridge; what's outside goes by at half its speed"""
    width = 4256
    base, moon = seen_below(rom.layer(7, NEAR)[:, :width].copy(), 0, 32), seen_below(rom.layer(7, FAR)[:, :2560].copy())
    base[:, :32], moon[:, :32] = base[:, 32:64][:, ::-1], moon[:, 32:64][:, ::-1]
    moon[moon[..., 3] == 0] = 0, 0, 0, 255    # (space)
    return SimpleNamespace(area=7, art=base, floor=below([(0, 146), (width, 146)]), music="Episode12_Secret_Laboratory_Loop", depth0=256,
                           path=[(HALF_W, 128), (width - HALF_W, 128)], back=(moon, 0.5, 16))


def technodrome(rom):
    """Shredder's room, and him in it"""
    width = 544
    room, wall = seen_below(rom.layer(8, NEAR)[:, :width].copy(), 0, 32), seen_below(rom.layer(8, FAR)[:, :width].copy(), 0, 32)
    room[:, :32], wall[:, :32] = room[:, 32:64][:, ::-1], wall[:, 32:64][:, ::-1]
    wall[wall[..., 3] == 0] = 0, 0, 0, 255
    return SimpleNamespace(area=8, art=room, floor=below([(0, 155), (width, 155)]), music="Episode13_Technodrome_Loop", depth0=256, start=128,
                           path=[(HALF_W, 128), (width - HALF_W, 128)], back=(wall, 0.5, 16))


def areas(rom):
    out = [big_apple(rom), alleycat(rom), sewer(rom), prehistoric(rom), skull_and_crossbones(rom), wounded_knee(rom),
           neon_night_riders(rom), starbase(rom), technodrome(rom)]
    for a in out:
        a.art = with_top(a.art)
        a.height, a.width = a.art.shape[:2]
        a.floor_base = a.depth0 + TOP
        a.path = [(x, y + TOP - 8) for x, y in a.path]
        a.front = a.last = None
        a.layers = getattr(a, "layers", None)
        a.exit = 0
        a.endless = getattr(a, "endless", 0)  # its road goes on past its list, until its boss is beaten
        a.passing = getattr(a, "passing", 0)  # how fast the far layer goes by on its own, in pixels a frame
        # The far layer's picture, how it moves with the view and where it is: at the arcade's place when the view starts
        # at its left (`at`, its column there)
        if not a.back:
            continue
        art, rate, at = a.back
        a.back = with_top(art), rate - 1, ((1 - rate) * -(VIEW_W / 2) - at) / rate
    return out
