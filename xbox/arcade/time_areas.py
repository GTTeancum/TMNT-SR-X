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
                           layers=[("Sewer", water, 1, "BG/Main Ground")], rate=4, length=0x8000 - 32, ride="HoverCheapskate")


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


def areas(rom):
    out = [big_apple(rom), alleycat(rom), sewer(rom), prehistoric(rom), skull_and_crossbones(rom)]
    for a in out:
        a.art = with_top(a.art)
        a.height, a.width = a.art.shape[:2]
        a.floor_base = a.depth0 + TOP
        a.path = [(x, y + TOP - 8) for x, y in a.path]
        a.front = a.last = None
        a.layers = getattr(a, "layers", None)
        a.exit = 0
        # The far layer's picture, how it moves with the view and where it is: at the arcade's place when the view starts
        # at its left (`at`, its column there)
        if not a.back:
            continue
        art, rate, at = a.back
        a.back = with_top(art), rate - 1, ((1 - rate) * -(VIEW_W / 2) - at) / rate
    return out
