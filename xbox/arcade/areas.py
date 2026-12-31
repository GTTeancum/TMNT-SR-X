"""The TMNT arcade's ten areas as Shredder's Revenge levels: their pictures, floors and camera paths.

The ROM's pictures are 256 rows at a time, the camera's frame here 270: TOP rows are added over them. An arcade depth d is
at the level's y `floor` less d.
"""
from types import SimpleNamespace

import numpy as np

from tmnt_rom import FAR, NEAR, Spawn

TILE, TOP = 8, 16
HEIGHT = 256 + TOP
HALF_W, MIDDLE = 240, HEIGHT // 2  # (the camera's frame, 480 wide)

ROAD, ROAD_LENGTH, ROAD_RATE = 6, 32513, 6  # the skateboards' area: how far it runs, at how many pixels a frame
FIRE_EDGE = 216   # the fire along the front hides what's under this row: no one walks lower (the arcade lets them)
SHAFT = SimpleNamespace(low=1168, high=1389, cut=1500, longer=1024, period=128, width=4688, height=2816, dock=1408)


def below(corners):
    """The floor under a line through these corners (in the picture's rows), from the first to the last"""
    xs, ys = zip(*corners)
    return lambda x, y: (x >= xs[0]) & (x < xs[-1]) & (y >= np.interp(x, xs, ys))


def before_fire(corners):
    floor = below(corners)
    return lambda x, y: floor(x, y) & (y < FIRE_EDGE)


def rom_floor(rom, area, rows):
    """The ROM's own walls, where the area's tiles have them"""
    cells = rom.walls(area)
    open_ = np.zeros_like(cells, bool)
    open_[rows:] = cells[rows:] == 1
    return lambda x, y: open_[np.minimum(y.astype(int) // 8, len(cells) - 1), np.minimum(x.astype(int) // 8, cells.shape[1] - 1)] & (x >= 32)


def shaft(rom):
    """The Technodrome: a corridor, the shaft down at 45 degrees and the room at its end. The game runs the shaft's art on by
    drawing 128 pixels of it again and again; here it's drawn out whole."""
    source, s = rom.picture(8), SHAFT
    y, x = np.mgrid[0:s.height, 0:s.width]
    along = (x + y) // 2
    # (the art repeats every 128 pixels along the shaft: up to the cut as it is, then one period again and again)
    back = np.where(along < s.cut, 0, np.where(along >= s.cut + s.longer, s.longer, (along - s.cut) // s.period * s.period))
    fy, fx = y - back, x - back
    inside = (fy >= 0) & (fy < source.shape[0]) & (fx >= 0) & (fx < source.shape[1])
    # (the map's unused corners: only what's near the camera's way)
    near = np.where(y < 256, x < 2100, (x - y > 700) & (x - y < 2100))
    out = np.zeros((s.height, s.width, 4), np.uint8)
    out[..., 3] = 255
    keep = inside & near
    out[keep] = source[fy[keep], fx[keep]]
    wall = rom.layer(8, NEAR)[:, 1024:1088]   # (the last room's: 1f690)
    spot = out[-256:, 4608:4672]
    spot[wall[..., 3] > 0] = wall[wall[..., 3] > 0]
    # (wider than the arcade's screen, the frame sees past the shaft's shadow: more of it)
    beyond = (x - y < s.low) & (x - y > 900) & (y >= 256) & ~out[..., :3].any(2)
    out[beyond, :3] = source[500, 1440, :3]

    def floor(x, y):
        corridor = (y >= 145) & (x >= 48) & (x - y < s.high) & (y < 256)
        way = (x - y >= s.low) & (x - y < s.high) & (y >= 145)
        room = (y >= s.height - 108) & (x - y >= s.low) & (x < s.width - 1 - np.maximum(0, 128 - (y - (s.height - 108))))
        return corridor | way | room
    return out, floor


def areas(rom):
    """Each area: its picture, whether a cell is floor, the camera's way (the ROM's, at the 256 rows' middle), its music and
    more it has"""
    street, room = "Episode02_Streets_Of_NYC_Loop", "BOSS_Main_Loop_A"

    def flat(area, width, corners, music, rows=0, **more):
        art = rom.picture(area)[rows:rows + 256, :width]
        return SimpleNamespace(area=area, art=art, floor=corners if callable(corners) else below(corners), music=music,
                               path=[(HALF_W, 128), (max(HALF_W + 1, width - HALF_W), 128)], depth0=256, **more)

    out = [flat(0, 1408, before_fire([(32, 144), (1320, 144), (1408, 236)]), street),
           flat(1, 480, before_fire([(32, 226), (90, 176), (424, 176), (480, 236)]), room, last=0xF1, exit=0xF4)]
    path, walls = [(240, 128), (1440, 128), (1824, 512), (2320, 512)], rom_floor(rom, 2, 0)
    out.append(SimpleNamespace(area=2, art=rom.picture(2)[:, :2560], depth0=768, music="Episode10_Streets_of_NYC_Alley_Loop", path=path,
                               extra=[Spawn(0x120 + 320, 0, 0, 0, 0xF8, 0)],
                               floor=lambda x, y: walls(x, y) & (y < np.interp(x, *zip(*path)) + 128)))  # (no lower than the screen)
    sewer = flat(3, 1280, [(32, 130), (1160, 130), (1225, 192), (1280, 192)], "Episode05_Sewers_and_Subway_Loop", exit=0xEE)
    sewer.art, sewer.front = rom.layer(3, FAR)[:256, :1280], rom.layer(3, NEAR)[:256, :1280]  # (its pipes)
    out.append(sewer)
    out.append(flat(4, 1328, [(16, 138), (1328, 138)], "Episode06_Crystal_Palace_Mall_Loop", exit=0xFB,
                    extra=[Spawn(0x330 + 320, 0, 0, 0, 0xFE, 0)]))
    out.append(flat(5, 2080, [(0, 130), (2080, 130)], "Episode03_Broadway_Loop", rows=96,
                    extra=[Spawn(at + 320, 0, 0, 0, 0xF9, i) for i, at in enumerate((0x100, 0x300, 0x500))]))
    city, road = rom.layer(6, FAR), [rom.layer(6, NEAR)[:, 256 * i:256 * i + 256] for i in range(6)]
    out.append(SimpleNamespace(area=ROAD, art=np.zeros((256, 480, 4), np.uint8), floor=below([(0, 136), (480, 136)]), depth0=256,
                               music="Episode08_Skyline_Loop", path=[(HALF_W, 128), (HALF_W + 1, 128)],
                               layers=[("City", city, 0.25, "BG/Background 05", 0, city.shape[1]), ("Road0", road[0], 1, "BG/Main Ground", 0, 256)],
                               pieces={f"Road{i}": piece for i, piece in enumerate(road)},   # (arcade.c's roadAhead)
                               rate=ROAD_RATE, length=ROAD_LENGTH, ride="Cheapskate"))
    # The girders in front (1f314) go by at 1.25 times the rest's speed; from 0x600 on the next one's taken away
    girders = rom.layer(7, NEAR)
    girders = np.concatenate([girders] * 5, 1)[:, :4 * 512 + 176]
    out.append(flat(7, 2080, rom_floor(rom, 7, 16), "Episode12_Secret_Laboratory_Loop", exit=0xF7, front=girders, front_rate=1.25, front_at=-8,
                    extra=[Spawn(0, 0, 0, 0, 0xF5, 0), Spawn(0x4B0, 0, 0, 0, 0xF1, 1), Spawn(0x7A0, 0, 0, 0, 0xF6, 0)]))
    art, floor = shaft(rom)
    out.append(SimpleNamespace(area=8, art=art, floor=floor, depth0=256, music="Episode13_Technodrome_Loop", extra=[Spawn(SHAFT.dock, 0, 0, 0, 0xFA, 0)],
                               path=[(240, 128), (1568, 128), (4128, 2688), (4448, 2688)]))
    out.append(flat(9, 512, [(16, 150), (56, 130), (470, 130), (512, 168)], "BOSS_Krang_Loop", exit=0xFD))
    for a in out:
        a.art = with_top(a.art)
        a.height, a.width = a.art.shape[:2]
        a.floor_base = a.depth0 + TOP
        a.path = [(x, y + TOP - 8) for x, y in a.path]
        for name in ("front", "last", "layers"):
            if not hasattr(a, name):
                setattr(a, name, None)
        a.front_rate = getattr(a, "front_rate", 1)
        a.front_at = getattr(a, "front_at", 0)
        a.exit = getattr(a, "exit", 0)   # (what plays out once it's clear)
        a.extra = getattr(a, "extra", [])   # (what comes from the arcade's own code for the area, not off its list)
    return out


def with_top(art):
    return np.concatenate([art[:1].repeat(TOP, 0), art]).copy()


def heightmap(a):
    columns, rows = a.width // TILE, a.height // TILE
    y, x = np.mgrid[0:rows, 0:columns] * TILE + TILE / 2
    floor = np.where(y >= TOP, a.floor(x, np.maximum(y - TOP, 0)), False)
    # The ways in at both ends: who runs in starts past the edge, where the outermost column's floor goes on
    ends = np.flatnonzero(floor.sum(0) >= 3)
    floor[:, :ends[0]], floor[:, ends[-1] + 1:] = floor[:, ends[:1]], floor[:, ends[-1:]]
    floor = floor.ravel()
    pick = lambda wall, open_: np.where(floor, open_, wall).tolist()
    # Hover boards go over a pit, as in Shredder's Revenge: whoever is beaten on one never lands, but falls out of sight
    pit = (getattr(a, "ride", None) or "").startswith("Hover")
    masks = pick(128, 0x200 if pit else 0)
    return {"width": columns, "height": rows, "tileSize": TILE, "heights": pick(32767, -128 if pit else 0),
            "flags": pick(0x100, 0x200 if pit else 0x100),
            "pitHeights": [0] * len(masks), "tileMasks": masks, "tileMasksFlipped": masks, "tileIds": pick(5, 13 if pit else 0)}
