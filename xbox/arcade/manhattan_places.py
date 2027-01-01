"""The Manhattan Project's places from level 3 on, in the NES game's order and lengths: each a straight strip out of Shredder's
Revenge's own pieces and what's drawn here, then bent where the NES game's street or sewer runs downhill or up. As
manhattan_art.py's: the picture, what's far behind, the floor's back line and the view's way; and the floor's front line."""
import math
import random

import numpy as np
from PIL import Image, ImageDraw

from manhattan_art import INK, STEEL, clear, mirrored, put, rgb, sea, shadow
from manhattan_figures import door, tube

HIGH, EDGE, FRONT, VIEW = 264, 150, 256, 144     # a strip's height, its floor's back and front line, the view's middle
SHEET = "Level/Tileset/"


def solid(i, color):
    """(what Shredder's Revenge leaves open, closed)"""
    o = Image.new("RGBA", i.size, (*rgb(color), 255))
    o.alpha_composite(i)
    return o


def chain(images, overlap=28):
    """Pictures of one height side by side in this order, each pair joined where they differ least"""
    out = np.asarray(images[0]).astype(np.int16)
    for i in images[1:]:
        piece = np.asarray(i).astype(np.int16)
        gap = ((out[:, -overlap:, :3] - piece[:, :overlap, :3]) ** 2).sum(2).astype(np.int64)
        gap += 200000 * (out[:, -overlap:, 3] != piece[:, :overlap, 3])
        cost = gap.copy()
        for y in range(1, len(cost)):
            up = np.pad(cost[y - 1], 1, constant_values=1 << 60)
            cost[y] += np.minimum(np.minimum(up[:-2], up[1:-1]), up[2:])
        x, mask = int(cost[-1].argmin()), np.zeros(cost.shape, bool)
        for y in range(len(cost) - 1, -1, -1):
            mask[y, x:] = True
            if y:
                lo = max(0, x - 1)
                x = lo + int(cost[y - 1, lo:x + 2].argmin())
        seam = np.where(mask[..., None], piece[:, :overlap], out[:, -overlap:])
        out = np.concatenate([out[:, :-overlap], seam, piece[:, overlap:]], 1)
    return Image.fromarray(out.astype(np.uint8), "RGBA")


def filled(images, width, overlap=28):
    """...again and again until it's so wide"""
    row, n = [], 0
    while n < width + overlap:
        row.append(images[len(row) % len(images)])
        n += row[-1].width - (overlap if len(row) > 1 else 0)
    return chain(row, overlap).crop((0, 0, width, images[0].height))


def tinted(i, color, strength, dark=1.0):
    """Towards a colour by its brightness"""
    a = np.asarray(i).astype(np.float64).copy()
    light = a[..., :3] @ (.3, .59, .11) / 255
    a[..., :3] = (a[..., :3] * (1 - strength) + light[..., None] * np.array(rgb(color)) * strength * 1.25) * dark
    return Image.fromarray(np.clip(a, 0, 255).astype(np.uint8), "RGBA")


def bend(strip, line, above, below):
    """Each column as far down as the line has it, with what's over and under the strip there"""
    drop = max(d for _, d in line)
    o = np.zeros((strip.height + drop, strip.width, 4), np.uint8)
    source, over, under = np.asarray(strip), np.asarray(above), np.asarray(below)
    for x in range(strip.width):
        d = int(round(np.interp(x, *zip(*line))))
        o[d:d + strip.height, x] = source[:, x]
        if d:
            n = min(d, over.shape[0])
            o[d - n:d, x] = over[over.shape[0] - n:, x % over.shape[1]]
        n = drop - d
        if n:
            o[d + strip.height:, x] = under[np.arange(n) % under.shape[0], x % under.shape[1]]
    return Image.fromarray(o, "RGBA")


def along(base, line, width, points=()):
    """A level line of the strip, where it is once that's bent"""
    at = sorted({0, width, *(x for x, _ in line), *(x for x, _ in points)})
    offset = (lambda x: float(np.interp(x, *zip(*points)))) if points else (lambda x: base)
    return [(x, int(round(offset(x) + np.interp(x, *zip(*line))))) for x in at]


def way(line, width):
    return [(240, VIEW + line[0][1])] + [(x, VIEW + d) for x, d in line if 240 < x < width - 240] + [(width - 240, VIEW + line[-1][1])]


# ---- Level 3: the bridge, the street

ROAD = [rgb(c) for c in (0x5F5A74, 0x7D7B8E, 0x92949F, 0xA6A9B2, 0xBFC3CA)]


def road(o, x0, x1, y0, y1, seed=1, lines=True):
    """Worn asphalt: patches, cracks, joints that lean as everything does"""
    d, r = ImageDraw.Draw(o), random.Random(seed)
    d.rectangle((x0, y0, x1, y1), fill=ROAD[2])
    for _ in range((x1 - x0) // 60):
        x, y, w, h = r.randrange(x0, x1), r.randrange(y0 + 6, y1 - 6), r.randint(20, 70), r.randint(4, 10)
        d.polygon([(x, y), (x + w, y), (x + w + h, y + h), (x + h, y + h)], fill=ROAD[3] if r.random() < .5 else rgb(0x8A8B98))
    for _ in range((x1 - x0) // 7):
        x, y = r.randrange(x0, x1), r.randrange(y0, y1)
        d.line((x, y, x + r.randint(0, 3), y), fill=ROAD[r.choice((1, 1, 3, 4))])
    for _ in range((x1 - x0) // 150):
        x, y = r.randrange(x0, x1), r.randrange(y0 + 4, y1 - 30)
        for _ in range(r.randint(3, 7)):
            nx, ny = x + r.randint(-3, 12), y + r.randint(1, 7)
            d.line((x, y, nx, ny), fill=ROAD[0])
            d.line((x + 1, y, nx + 1, ny), fill=ROAD[3])
            x, y = nx, ny
    for x in range(x0 - (y1 - y0), x1, 288):
        d.line((x, y0, x + y1 - y0, y1), fill=ROAD[0])
        d.line((x + 1, y0, x + 1 + y1 - y0, y1), fill=ROAD[4])
    if lines:
        for x in range(x0 + 30, x1, 150):
            y = y0 + (y1 - y0) * 3 // 5
            d.polygon([(x, y), (x + 74, y), (x + 79, y + 5), (x + 5, y + 5)], fill=rgb(0xE9EBDD))


BRIDGE = [rgb(c) for c in (0x4A1838, 0x86264A, 0xB83A52, 0xD9605C, 0xF29A80)]


def beam(d, x0, y0, x1, y1):
    d.rectangle((x0, y0, x1, y1), fill=BRIDGE[2], outline=BRIDGE[0])
    d.rectangle((x0 + 1, y0 + 1, x1 - 1, y0 + 2), fill=BRIDGE[4])
    d.rectangle((x0 + 1, y1 - 3, x1 - 1, y1 - 1), fill=BRIDGE[1])


def jagged(r, x0, y0, x1, y1, step=9, rough=5):
    """A broken edge from the one point to the other"""
    n = max(2, int(max(abs(x1 - x0), abs(y1 - y0)) / step))
    return [(x0 + (x1 - x0) * k / n + (r.randint(-rough, rough) if 0 < k < n else 0),
             y0 + (y1 - y0) * k / n + (r.randint(-rough, rough) if 0 < k < n else 0)) for k in range(n + 1)]


def broken(d, points, thick=9):
    """The torn road's side, under its edge: stone, with bent iron in it"""
    for k, (a, b) in enumerate(zip(points, points[1:])):
        d.polygon([a, b, (b[0] + 1, b[1] + thick), (a[0] + 1, a[1] + thick)], fill=ROAD[0 if k % 2 else 1])
        d.line((*a, *b), fill=rgb(0xE6E4DA), width=2)
        if k % 3 == 1:
            d.line((a[0], a[1] + 4, a[0] + 5, a[1] + thick + 5), fill=BRIDGE[1], width=2)


# (the holes along the front, and where the road's gone and only the girders are left: their ends at the back)
BRIDGE_HOLES, BRIDGE_GAPS = ((300, 950), (4130, 4780)), ((1690, 2370), (3320, 3760))


def skyline(piece, width, high, horizon, seed=3):
    """The bay with the city behind it"""
    far = Image.new("RGBA", (width, high), (0, 0, 0, 255))
    sky = piece("Animations/BG/Level08/Level08Texture", (1172, 1219, 1172 + 589, 1219 + 288)).crop((0, 0, 589, 110))
    for k, x in enumerate(range(0, width, 589)):
        put(far, mirrored(sky) if k % 2 else sky, x, horizon - 110)
    city = piece(SHEET + "Level07_Scene01_Buildings02")
    city = city.resize((city.width * 2 // 3, city.height * 2 // 3), Image.Resampling.NEAREST)
    for x in range(0, width, city.width):
        put(far, city, x, horizon - city.height + 2)
    if horizon > 110:
        high_sky, plain = far.crop((0, horizon - 110, width, horizon)).transpose(Image.Transpose.FLIP_TOP_BOTTOM), Image.new("RGBA", (width, 110), (*rgb(0x66C6EC), 255))
        fade = Image.linear_gradient("L").resize((width, 110))     # (plain blue at the top, the sky's own first row where they meet)
        above = Image.composite(high_sky, plain, fade)
        put(far, above, 0, horizon - 220)
        d = ImageDraw.Draw(far)
        d.rectangle((0, 0, width, max(0, horizon - 220)), fill=rgb(0x66C6EC))
    sea(far, horizon, high, rgb(0x3F8FD6), rgb(0x2FA9DC), rgb(0xBDF2F4), seed)
    return far


def bridge(piece):
    width, r = 5760, random.Random(9)
    o = clear(width, HIGH)
    road(o, 0, width, EDGE - 2, HIGH, 3)
    d = ImageDraw.Draw(o)
    d.rectangle((0, EDGE - 8, width, EDGE + 3), fill=rgb(0xCFC9BE))
    d.line((0, EDGE - 8, width, EDGE - 8), fill=INK)
    d.line((0, EDGE - 7, width, EDGE - 7), fill=rgb(0xF2EEE2))
    d.rectangle((0, EDGE + 1, width, EDGE + 4), fill=ROAD[0])
    a = np.asarray(o).copy()
    hole = Image.new("L", o.size, 0)
    m, edges = ImageDraw.Draw(hole), []
    for x0, x1 in BRIDGE_HOLES:
        top = 196
        p = jagged(r, x0, HIGH, x0 + 130, top) + jagged(r, x0 + 130, top, x1 - 150, top)[1:] + jagged(r, x1 - 150, top, x1, HIGH)[1:]
        m.polygon(p, fill=255)
        edges.append(p)
    for x0, x1 in BRIDGE_GAPS:
        p, q = jagged(r, x0 - 110, HIGH, x0, EDGE - 9), jagged(r, x1, EDGE - 9, x1 + 110, HIGH)
        m.polygon(p + q, fill=255)
        edges += [p, q]
    a[np.asarray(hole) > 0] = 0
    o = Image.fromarray(a, "RGBA")
    d = ImageDraw.Draw(o)
    for x0, x1 in BRIDGE_GAPS:                     # the girders under the road, close enough to walk on
        under = clear(width, HIGH)
        u = ImageDraw.Draw(under)
        for x in range(x0 - 300, x1 + 120, 24):
            u.polygon([(x, EDGE - 8), (x + 15, EDGE - 8), (x + 15 + HIGH - EDGE, HIGH), (x + HIGH - EDGE, HIGH)], fill=rgb(0x54618E))
            u.line((x, EDGE - 8, x + HIGH - EDGE + 8, HIGH), fill=rgb(0x8FA2CE))
            u.line((x + 15, EDGE - 8, x + 15 + HIGH - EDGE + 8, HIGH), fill=rgb(0x2E3560))
        for x in range(x0 - 200, x1 + 60, 150):
            for k, c in ((0, 0), (1, 4), (3, 3), (6, 2), (20, 2), (22, 1), (26, 0)):
                u.line((x + k, EDGE - 8, x + k + HIGH - EDGE + 8, HIGH), fill=BRIDGE[c], width=3 if k < 26 else 1)
            u.polygon([(x + 6, EDGE - 8), (x + 22, EDGE - 8), (x + 22 + HIGH - EDGE + 8, HIGH), (x + 6 + HIGH - EDGE + 8, HIGH)], fill=BRIDGE[2])
            for y in range(EDGE, HIGH, 12):
                u.point((x + 10 + y - EDGE + 8, y), fill=BRIDGE[4])
                u.point((x + 19 + y - EDGE + 8, y), fill=BRIDGE[0])
        for y in (EDGE - 6, 200, 244):
            beam(u, x0 - 200, y, x1 + 200, y + 9)
        b = np.asarray(under).copy()
        b[np.asarray(hole) == 0] = 0
        o.alpha_composite(Image.fromarray(b, "RGBA"))
    d = ImageDraw.Draw(o)
    for p in edges:
        broken(d, [(int(x), int(y)) for x, y in p])
    # the railing, the cables, two towers
    for x0, x1 in ((0, BRIDGE_GAPS[0][0] - 20), (BRIDGE_GAPS[0][1], BRIDGE_GAPS[1][0] - 20), (BRIDGE_GAPS[1][1], width)):
        for x in range(x0 + 20, x1, 72):
            for k, c in ((0, 0), (1, 4), (2, 2), (3, 1), (4, 0)):
                d.line((x + k, 0, x + k, EDGE - 40), fill=BRIDGE[c])
        d.rectangle((x0, EDGE - 41, x1, EDGE - 9), fill=BRIDGE[2])
        for y, c in ((-42, 0), (-41, 4), (-40, 4), (-39, 3), (-16, 1), (-15, 3), (-10, 1), (-9, 0)):
            d.line((x0, EDGE + y, x1, EDGE + y), fill=BRIDGE[c])
        for x in range(x0 + 4, x1 - 8, 144):
            beam(d, x, EDGE - 44, x + 14, EDGE - 9)
            for y in range(EDGE - 38, EDGE - 12, 7):
                d.point((x + 3, y), fill=BRIDGE[4])
                d.point((x + 11, y), fill=BRIDGE[0])
        for x in range(x0 + 30, x1 - 20, 24):
            d.point((x, EDGE - 34), fill=BRIDGE[4])
            d.point((x, EDGE - 20), fill=BRIDGE[0])
    for x in (540, 4400):
        for at, w in ((x, 46), (x + 176, 46)):
            beam(d, at, -6, at + w, EDGE - 5)
            for y in range(6, EDGE - 14, 30):
                d.line((at + 6, y, at + w - 6, y + 24), fill=BRIDGE[1], width=4)
                d.line((at + w - 6, y, at + 6, y + 24), fill=BRIDGE[3], width=4)
        beam(d, x + 46, 26, x + 176, 56)
    shadow(o, [(0, EDGE + 4), (width, EDGE + 4), (width, EDGE + 11), (0, EDGE + 11)], .22)
    far = skyline(piece, 2200, 300, 96)
    front = [(0, FRONT), (300, FRONT), (440, 196), (790, 196), (950, FRONT), (4130, FRONT), (4270, 196), (4620, 196), (4780, FRONT), (width, FRONT)]
    return o, far, [(0, EDGE), (width, EDGE)], [(240, VIEW), (width - 240, VIEW)], front


def cornice(o, x0, x1, y=0):
    d = ImageDraw.Draw(o)
    d.rectangle((x0, y, x1, y + 9), fill=rgb(0xC9BFB4))
    for at, c in ((0, 0xF4EEDF), (1, 0xF4EEDF), (6, 0x8E8296), (9, 0x4A3F5C)):
        d.line((x0, y + at, x1, y + at), fill=rgb(c))
    for x in range(x0 + 4, x1 - 4, 10):
        d.rectangle((x, y + 6, x + 4, y + 9), fill=rgb(0x8E8296))


STREET = [(0, 0), (1160, 0), (1480, 320), (4992, 320)]
STAIRS = 4700                     # the way down to the subway


def statue(d, x, foot):
    d.rectangle((x - 15, foot - 26, x + 15, foot), fill=rgb(0x9A94AC), outline=INK)
    d.line((x - 14, foot - 25, x + 14, foot - 25), fill=rgb(0xE6E4F0), width=2)
    c, l, k = rgb(0x6FA08E), rgb(0xA9D8BE), rgb(0x3D6468)
    for box in ((x - 7, foot - 52, x - 1, foot - 26), (x + 1, foot - 52, x + 7, foot - 26), (x - 9, foot - 74, x + 9, foot - 48)):
        d.rectangle(box, fill=c, outline=INK)
        d.line((box[0] + 1, box[1] + 1, box[0] + 1, box[3] - 1), fill=l)
        d.line((box[2] - 1, box[1] + 1, box[2] - 1, box[3] - 1), fill=k)
    d.ellipse((x - 6, foot - 87, x + 6, foot - 73), fill=c, outline=INK)
    d.arc((x - 5, foot - 86, x + 4, foot - 75), 150, 290, fill=l)
    d.line((x + 9, foot - 70, x + 19, foot - 86), fill=INK, width=5)
    d.line((x + 9, foot - 70, x + 18, foot - 85), fill=c, width=3)
    d.line((x + 15, foot - 90, x + 24, foot - 104), fill=rgb(0xD5D2E4), width=2)


def street(piece):
    """Manhattan, adrift: where the street breaks off, shops, downhill round the corner, the park, garages, the subway's stairs"""
    width, sheet, r = STREET[-1][0], SHEET + "Level02_Ground01", random.Random(6)
    o = clear(width, HIGH)
    road(o, 0, width, EDGE + 24, HIGH, 11)
    wall = lambda x0, x1, base: piece(sheet, (x0, base - EDGE, x1, base + 36))
    upper = [wall(700, 1030, 545), wall(1030, 1375, 545), wall(1375, 1710, 545), wall(2100, 2400, 545)]
    brick = piece(sheet, (2570, 395, 2650, 500))
    x = 0
    at = {}
    def add(name, i, where=None):
        nonlocal x
        x = x if where is None else where
        at[name] = x
        put(o, i, x, 0)
        x += i.width
    add("sushi", upper[1])
    add("tv", upper[2])
    add("pizza", upper[0])
    add("house", wall(2100, 2270, 545))
    # the corner: plain brick, doors and windows that lean with it
    d = ImageDraw.Draw(o)
    lower = lambda x0, x1, base=826: piece(sheet, (x0, base - EDGE, x1, base + 34))
    corner = filled([lower(3040, 3140)], 480, 8)
    blank = filled([piece(sheet, (2560, 425, 2640, 520))], 520, 10)
    start = x
    wide = 1500 - start
    for y in range(0, EDGE, 90):
        put(o, filled([piece(sheet, (2545, 396, 2640, 496))], wide, 16).crop((0, 0, wide, min(95, EDGE - y))), start, y)
    d = ImageDraw.Draw(o)
    for k in range(start + 24, start + wide - 60, 100):
        d.rectangle((k - 3, 18, k + 45, 84), fill=rgb(0xD9CBB8), outline=INK)
        d.rectangle((k, 21, k + 42, 81), fill=rgb(0x241B38))
        d.polygon([(k, 60), (k + 30, 21), (k + 42, 21), (k + 12, 81), (k, 81)], fill=rgb(0x4A4672))
        d.line((k + 21, 21, k + 21, 81), fill=rgb(0xB5A79A), width=3)
        d.line((k, 51, k + 42, 51), fill=rgb(0xB5A79A), width=3)
        d.rectangle((k - 6, 84, k + 48, 90), fill=rgb(0xF0E6D2), outline=INK)
    d.rectangle((start, 128, start + wide, EDGE), fill=rgb(0x8D8A99))
    for y, c in ((127, 0x4A3F5C), (128, 0xC7C4CC), (EDGE, 0x4A3F5C)):
        d.line((start, y, start + wide, y), fill=rgb(c))
    walk = piece(sheet, (1100, 546, 1340, 580))
    pavement = filled([walk, mirrored(walk)], width, 20)
    put(o, pavement.crop((0, 0, width, 34)), 0, EDGE)
    for name, i in (("sushi", upper[1]), ("tv", upper[2]), ("pizza", upper[0])):
        put(o, i, at[name], 0)
    # downhill: a shop, a wall, the park, a wall, garages, a house
    flats = clear(700, EDGE + 2)                 # (their windows are manhattan.py's: someone's behind them)
    for y in range(0, EDGE, 90):
        put(flats, filled([piece(sheet, (2545, 396, 2640, 496))], 700, 16).crop((0, 0, 700, min(95, EDGE - y))), 0, y)
    f = ImageDraw.Draw(flats)
    f.rectangle((0, 128, 700, EDGE), fill=rgb(0x8D8A99))
    for y, c in ((127, 0x4A3F5C), (128, 0xC7C4CC), (EDGE, 0x4A3F5C)):
        f.line((0, y, 700, y), fill=rgb(c))
    for k in (0, 350, 692):                      # (pilasters)
        f.rectangle((k, 8, k + 7, 127), fill=rgb(0xD9CBB8), outline=INK)
    for k in (262, 610):
        f.rectangle((k - 4, 22, k + 46, 84), fill=rgb(0xD9CBB8), outline=INK)
        f.rectangle((k, 26, k + 42, 80), fill=rgb(0x241B38))
        f.polygon([(k, 62), (k + 28, 26), (k + 42, 26), (k + 8, 80), (k, 80)], fill=rgb(0x4A4672))
        f.line((k + 21, 26, k + 21, 80), fill=rgb(0xB5A79A), width=3)
        f.rectangle((k - 7, 84, k + 49, 90), fill=rgb(0xF0E6D2), outline=INK)
    put(flats, door(0), 200, EDGE - 83)
    put(flats, door(0), 300, EDGE - 83)
    add("flats", flats, 1500)
    add("plain", lower(3040, 3140), x)
    park = x
    for _ in range(5):
        add("fence", lower(3776, 3926), x)
    trees = x
    add("garage", lower(3140, 3770), x)
    add("house2", wall(2100, 2400, 545), x)
    pawn = piece(SHEET + "Level02_Ground02", (1480, 0, 1960, 170))
    add("pawn", pawn.crop((0, 170 - EDGE - 4, 480, 166)), x)
    add("red", lower(2780, 3040), x)
    while x < width:
        add("end", lower(3040, 3140), x)
    d = ImageDraw.Draw(o)
    for k in range(park + 90, trees - 40, 190):
        statue(d, k, EDGE - 2)
    a = np.asarray(o).copy()                     # (the pavement goes on past the pieces with a street of their own)
    gap = a[:EDGE + 30, :, 3] == 0
    fill = np.zeros_like(a[:EDGE + 30])
    fill[:] = (36, 27, 56, 255)
    a[:EDGE + 30][gap] = fill[gap]
    o = Image.fromarray(a, "RGBA")
    d = ImageDraw.Draw(o)
    d.rectangle((0, EDGE + 33, width, EDGE + 37), fill=rgb(0xB9B2A6))
    d.line((0, EDGE + 33, width, EDGE + 33), fill=rgb(0xF2EEE2))
    d.line((0, EDGE + 37, width, EDGE + 37), fill=ROAD[0])
    for _ in range(26):                          # (papers, lids, bricks)
        k, y = r.randrange(300, width), r.randrange(EDGE + 44, HIGH - 14)
        d.polygon([(k, y), (k + 12, y - 2), (k + 16, y + 4), (k + 3, y + 6)], fill=rgb(0xF0EEF6), outline=ROAD[1])
    for k in (700, 2010, 2390, 2760, 3130, 3900, 4330):
        lid(d, k, EDGE + 64)
    # the stairs down
    s = STAIRS
    d.polygon([(s, EDGE + 4), (width, EDGE + 4), (width, HIGH), (s + 110, HIGH)], fill=rgb(0x1B1630))
    for k in range(9):
        y = EDGE + 8 + k * 12
        d.polygon([(s + 8 + k * 12 + 12 * k // 2, y), (width, y), (width, y + 11), (s + 8 + k * 12 + 12 * k // 2, y + 11)], fill=tuple(int(c * (1 - k * .085)) for c in rgb(0xB8B4C4)))
        d.line((s + 8 + k * 18, y, width, y), fill=tuple(int(c * (1 - k * .08)) for c in rgb(0xF0EEF6)))
    for k in (0, 1):
        x0 = s + 2 + 110 * k
        y0 = EDGE - 34 + (HIGH - EDGE) * k
        d.rectangle((x0, y0, x0 + 5, y0 + 40), fill=rgb(0x3E8A52), outline=INK)
    d.line((s + 4, EDGE - 32, s + 114, HIGH - 32), fill=INK, width=7)
    d.line((s + 4, EDGE - 32, s + 114, HIGH - 32), fill=rgb(0x63C26E), width=4)
    d.rectangle((s + 30, 38, s + 196, 72), fill=rgb(0x2C7A48), outline=INK)
    d.rectangle((s + 33, 41, s + 193, 69), outline=rgb(0xE9F5DC))
    from manhattan_art import LETTERS
    LETTERS.setdefault("U", "101101101101111")
    from manhattan_art import words
    words(d, s + 48, 46, "SUBWAY", 5, rgb(0xF6FBEA))
    cornice(o, 0, 1500)
    cornice(o, 1500, width)

    # where it breaks off: the sky under it
    a, m = np.asarray(o).copy(), Image.new("L", o.size, 0)
    edge = [(0, 214)] + jagged(r, 0, 214, 300, 210) + jagged(r, 300, 210, 360, HIGH)[1:]
    ImageDraw.Draw(m).polygon(edge + [(0, HIGH)], fill=255)
    a[np.asarray(m) > 0] = 0
    o = Image.fromarray(a, "RGBA")
    broken(ImageDraw.Draw(o), [(int(x), int(y)) for x, y in edge], 13)
    over = clear(64, 1)
    under = clear(512, 120)
    road(under, 0, 511, 0, 119, 5, False)
    far = skyline(piece, 2200, 560, 200)
    line = STREET
    front = [(0, 206), (300, 206), (350, FRONT), (width, FRONT)]
    return bend(o, line, over, under), far, along(EDGE + 2, line, width), way(line, width), along(0, line, width, front)


def lid(d, x, y):
    d.ellipse((x - 24, y - 7, x + 24, y + 8), fill=ROAD[0])
    d.ellipse((x - 22, y - 6, x + 22, y + 6), fill=rgb(0x74769A))
    d.arc((x - 22, y - 6, x + 22, y + 6), 170, 340, fill=rgb(0xBFC5D8))
    for k in (-3, 0, 3):
        d.line((x - 14, y + k, x + 14, y + k), fill=ROAD[0])


# ---- Level 5: the subway, the sewer

def subway(piece):
    """The platform Dirtbag's line runs along"""
    width, sheet = 1152, SHEET + "Level05_Ground01"
    wall = solid(piece(sheet, (1000, 200, 1390, 354)), 0x1B2236)
    o = clear(width, HIGH)
    put(o, filled([wall, mirrored(wall)], width, 20), 0, -30)
    floor = piece(sheet, (318, 354, 660, 438))
    low = filled([mirrored(floor), floor], width, 40)
    put(o, low, 0, 184)
    put(o, low.crop((0, 0, width, 40)), 0, 153)
    d = ImageDraw.Draw(o)
    d.rectangle((0, 121, width, 153), fill=rgb(0x141226))       # the line, behind the platform
    for x in range(-20, width, 26):
        d.polygon([(x, 136), (x + 14, 136), (x + 20, 148), (x + 4, 148)], fill=rgb(0x4A3640))
    for y in (131, 143):
        d.rectangle((0, y, width, y + 3), fill=STEEL[2])
        d.line((0, y, width, y), fill=STEEL[5])
    d.line((0, 120, width, 120), fill=INK)
    d.rectangle((0, 150, width, 157), fill=rgb(0xE8C25A), outline=INK)
    for x in range(0, width, 14):
        d.polygon([(x, 151), (x + 7, 151), (x + 13, 156), (x + 6, 156)], fill=rgb(0x2C2946))
    return o, None, [(0, EDGE + 4), (width, EDGE + 4)], [(240, VIEW), (width - 240, VIEW)], [(0, HIGH - 6), (width, HIGH - 6)]


SEWER = [(0, 480), (690, 480), (930, 240), (1450, 240), (1690, 0), (3840, 0)]
DEEP = [rgb(c) for c in (0x16323A, 0x1D4A48, 0x2C7458, 0x6FCB7E)]


def sludge(o, x0, x1, y0, y1, seed=2, all_over=False):
    d, r = ImageDraw.Draw(o), random.Random(seed)
    d.rectangle((x0, y0, x1, y1), fill=DEEP[1])
    for _ in range((x1 - x0) * (y1 - y0) // 420):
        x, y, n = r.randrange(x0, x1), r.randrange(y0, y1 + 1), r.randint(5, 34)
        d.line((x, y, min(x1, x + n), y), fill=DEEP[r.choice((0, 0, 2))])
    for _ in range((x1 - x0) // 40):
        x, y, n = r.randrange(x0, x1), r.randrange(y0, y1 + 1), r.randint(6, 18)
        d.line((x, y, min(x1, x + n), y), fill=DEEP[3])
    if not all_over:
        for k, c in ((0, 3), (1, 2), (2, 2)):
            d.line((x0, y0 + k, x1, y0 + k), fill=DEEP[c])


def sewer(piece):
    """Up along the ledge, across the water before the grating, along the far ledge"""
    width, sheet = SEWER[-1][0], SHEET + "Level05_Ground02"
    part = lambda x0, x1: solid(piece(sheet, (x0, 0, x1, 222)), 0x120E22)
    strip = chain([part(1190, 1620), part(1640, 1940), part(240, 560), part(1640, 1940), part(1190, 1940), part(600, 830), part(900, 1130), part(900, 1130),
                   part(1190, 1940), part(600, 830), part(1190, 1940), part(480, 830)], 30)
    strip = filled([strip], width, 30) if strip.width < width else strip.crop((0, 0, width, 222))
    o = clear(width, HIGH)
    put(o, strip, 0, 20)                          # (its ledge begins at 128 + 20, its front at 170 + 20)
    a = np.asarray(o).copy()
    a[:20] = a[20:40][::-1]
    o = Image.fromarray(a, "RGBA")
    # a wider ledge than the sheet's: its stones again, further out
    stone = piece(sheet, (520, 133, 640, 163)), piece(sheet, (1300, 133, 1420, 163))
    stones = filled([solid(s, 0x8D8790) for s in stone], width, 24)
    put(o, stones, 0, 152)
    put(o, mirrored(stones), 0, 178)
    brim = solid(piece(sheet, (1210, 166, 1900, 222)), 0x1D4A48)
    put(o, filled([brim], width, 30), 0, 206)
    sludge(o, 0, width, 248, HIGH, 3)
    gap = 2010, 2490                              # the water before the grating
    wet = clear(width, HIGH)
    sludge(wet, gap[0], gap[1], EDGE + 2, HIGH, 7)
    m = Image.new("L", o.size, 0)
    ImageDraw.Draw(m).polygon([(gap[0] + 54, EDGE + 2), (gap[1], EDGE + 2), (gap[1] + 62, 214), (gap[1] + 62, HIGH), (gap[0], HIGH), (gap[0], 214)], fill=255)
    sludge(wet, gap[0], gap[1] + 70, EDGE + 2, HIGH, 7)
    o.paste(wet, (0, 0), m)
    d = ImageDraw.Draw(o)
    for x0, x1 in ((gap[0] + 60, gap[1] - 10),):
        d.rectangle((x0, 0, x1, EDGE + 2), fill=rgb(0x0E0B1C))
        for x in range(x0 + 6, x1, 16):
            d.rectangle((x, 0, x + 4, EDGE + 4), fill=rgb(0x54618E))
            d.line((x, 0, x, EDGE + 4), fill=rgb(0x9FB3D6))
        for y in (26, 88):
            d.rectangle((x0, y, x1, y + 7), fill=rgb(0x54618E))
            d.line((x0, y, x1, y), fill=rgb(0x9FB3D6))
        for x in (x0 - 8, x1):
            d.rectangle((x, 0, x + 10, EDGE + 4), fill=rgb(0x3D4468), outline=INK)
    brick = solid(piece(SHEET + "Level12_BGWall01"), 0x171A2C)
    over = clear(360, 480)
    for y in range(0, 480, 64):
        put(over, brick, 0, y)
    under = clear(512, 128)
    sludge(under, 0, 511, 0, 127, 5, True)
    line = SEWER
    front = [(0, 224), (gap[0], 224), (gap[0] + 10, FRONT), (gap[1] + 50, FRONT), (gap[1] + 70, 224), (width, 224)]
    return bend(o, line, over, under), None, along(EDGE + 2, line, width), way(line, width), along(0, line, width, front)


def raft(piece):
    """The end of it: stones with water on both sides, where Leatherhead lives"""
    width, sheet = 768, SHEET + "Level05_Ground02"
    o = clear(width, HIGH)
    put(o, solid(piece(sheet, (900, 0, 1140, 130)), 0x120E22), 0, 0)
    for x in range(200, width, 228):
        put(o, tinted(solid(piece(sheet, (895, 0, 1130, 130)), 0x120E22), 0x54618E, .5, .62), x, 0)
    sludge(o, 0, width, 124, HIGH, 3)
    stone = [solid(piece(sheet, (x0, 133, x1, 163)), 0x8D8790) for x0, x1 in ((520, 640), (1300, 1420))]
    rows = filled(stone, width, 24), filled(stone[::-1], width, 24)
    for k, y in enumerate((152, 180, 202)):
        put(o, mirrored(rows[k % 2]) if k == 2 else rows[k % 2], 0, y)
    brim = solid(piece(sheet, (1210, 166, 1900, 222)), 0x1D4A48)
    put(o, filled([brim], width, 30).crop((0, 0, width, 30)), 0, 230)
    d = ImageDraw.Draw(o)
    d.line((0, 151, width, 151), fill=rgb(0xE8E2CC))
    d.line((0, 150, width, 150), fill=INK)
    return o, None, [(0, 154), (width, 154)], [(240, VIEW), (width - 240, VIEW)], [(0, 246), (width, 246)]


# ---- Level 6: the Technodrome; its control room

TUBES = tuple(range(1488, 1789, 60))              # the soldiers behind glass: their middles


def technodrome(piece):
    width = 5760
    g1 = lambda x0, x1: solid(piece(SHEET + "Level13_Ground01", (x0, 0, x1, HIGH)), 0x1C1A34)
    g2 = lambda x0, x1: solid(piece(SHEET + "Level13_Ground02", (x0, 0, x1, HIGH)), 0x1C1A34)
    a, b, c, e, f = g1(2760, 3180), g2(720, 1150), g2(210, 700), g1(2280, 2760), g2(1880, 2230)
    o = chain([a, b, c, e, f, a, c, b, f, b, a, e, e, f, c, a, b], 40)
    o = o.crop((0, 0, width, HIGH)) if o.width >= width else filled([o], width, 40)
    d = ImageDraw.Draw(o)
    x0, x1 = TUBES[0] - 50, TUBES[-1] + 50
    d.rectangle((x0, 0, x1, 149), fill=rgb(0xB9B6DC))
    d.line((x0, 0, x0, 149), fill=INK)
    d.line((x1, 0, x1, 149), fill=INK)
    for x in TUBES:
        put(o, tube(False), x - 24, 28)
    return o, None, [(0, EDGE + 2), (width, EDGE + 2)], [(240, VIEW), (width - 240, VIEW)], [(0, FRONT), (width, FRONT)]


def control_room(piece):
    """Where Shredder waits: one screen, a door in its middle"""
    sheet = SHEET + "Level15_Ground02"
    o = solid(piece(sheet, (510, 0, 990, HIGH)), 0x101428)
    return o, None, [(0, 186), (90, 186), (480, 186)], [(240, VIEW), (241, VIEW)], [(0, FRONT), (480, FRONT)]


# ---- Level 7: the lift and the roofs

def dusk(piece, width, high, horizon):
    far = Image.new("RGBA", (width, high), (0, 0, 0, 255))
    sky = piece(SHEET + "Level16_Part01_Sky")
    far.paste(sky.resize((width, horizon), Image.Resampling.NEAREST), (0, 0))
    city = piece(SHEET + "Level16_Part01_Buildings05")
    for x in range(0, width, city.width):
        put(far, city, x, horizon - city.height + 24)
    d = ImageDraw.Draw(far)
    d.rectangle((0, horizon + 24, width, high), fill=rgb(0x8A3A54))
    for k in range(6):
        y = horizon + 24 + k * k * 4
        d.rectangle((0, y, width, y + 3 + k), fill=rgb((0xB5525A, 0x9C4458)[k % 2]))
    return far


def lift(piece):
    """The lift up the outside of the base: its floor, the sunset round it"""
    o = clear(496, HIGH)
    floor = piece(SHEET + "Level13_ElevatorFloor")
    put(o, floor.crop((0, 8, 496, 224)), 0, HIGH - 182)
    return o, dusk(piece, 1100, 300, 150), [(0, EDGE + 2), (496, EDGE + 2)], [(240, VIEW), (241, VIEW)], [(0, FRONT), (496, FRONT)]


ROOFS = [(0, 0), (1876, 0), (1908, 32), (3840, 32)]
NEON = 2700                       # the Foot's sign: its left


def night(i):
    """Daylight pieces by night"""
    a = np.asarray(i).astype(np.float64).copy()
    a[..., 0], a[..., 1], a[..., 2] = a[..., 0] * .42 + 14, a[..., 1] * .42 + 12, a[..., 2] * .62 + 30
    return Image.fromarray(np.clip(a, 0, 255).astype(np.uint8), "RGBA")


def roofs(piece):
    width, sheet = ROOFS[-1][0], SHEET + "Level07_Scene01_Ground"
    part = lambda x0, x1: piece(sheet, (x0, 0, x1, 252))
    wall = piece(sheet, (130, 90, 290, 134))
    top = filled([wall, mirrored(wall)], width, 24)
    bare = solid(piece(sheet, (1262, 136, 1372, 280)), 0xB6C2C6)     # (a roof with nothing on it)
    ground = filled([bare, mirrored(bare), bare.transpose(Image.Transpose.FLIP_TOP_BOTTOM), mirrored(bare.transpose(Image.Transpose.FLIP_TOP_BOTTOM))], width, 24)
    o = clear(width, HIGH)
    a = np.asarray(solid(ground, 0xC9C7BA)).copy()
    o.paste(Image.fromarray(a[:130], "RGBA"), (0, HIGH - 130))
    put(o, top, 0, 106)
    o = night(o)
    r, d = random.Random(3), ImageDraw.Draw(o)
    for x in (300, 790, 1180, 1620, 2240, 3390):  # where the wall is shot away
        m = jagged(r, x, 104, x + 14, 146, 7, 4) + jagged(r, x + 40, 146, x + 56, 104, 7, 4)
        a, k = np.asarray(o).copy(), Image.new("L", o.size, 0)
        ImageDraw.Draw(k).polygon(m, fill=255)
        a[np.asarray(k) > 0] = 0
        o = Image.fromarray(a, "RGBA")
        d = ImageDraw.Draw(o)
        for _ in range(9):
            bx, by = x + r.randint(-20, 70), r.randint(150, 170)
            d.rectangle((bx, by, bx + r.randint(4, 9), by + 4), fill=rgb(0x6C6A8C), outline=INK)
    vent = night(piece(sheet, (272, 172, 414, 226)))
    a = np.asarray(vent).copy()
    yy, xx = np.mgrid[:a.shape[0], :a.shape[1]]
    lean = 44 - yy * .84                                             # (its own slant: what's round it stays out)
    a[(xx < lean) | (xx > lean + 92) | (yy < 3) | (yy > 52)] = 0
    for x, y in ((520, 184), (1040, 196), (1420, 178), (2150, 190), (2560, 182), (3200, 192)):
        put(o, Image.fromarray(a, "RGBA"), x, y)
    d = ImageDraw.Draw(o)
    # the sign
    x, w = NEON, 330
    for at in range(x + 10, x + w, 62):
        d.rectangle((at, 112, at + 6, EDGE + 8), fill=rgb(0x4D4B6E), outline=INK)
    d.rounded_rectangle((x, 20, x + w, 116), 6, fill=rgb(0x191430), outline=INK)
    for box in ((x + 8, 27, x + 118, 109), (x + 126, 27, x + 206, 109), (x + 214, 27, x + w - 8, 109)):
        d.rounded_rectangle(box, 5, outline=rgb(0x7A2A9C), width=5)
        d.rounded_rectangle((box[0] + 1, box[1] + 1, box[2] - 1, box[3] - 1), 4, outline=rgb(0xF06CF0), width=2)
    for y in (46, 66, 88):
        for x0, x1 in ((x + 18, x + 108), (x + 224, x + w - 18)):
            d.line((x0, y, x1, y), fill=rgb(0x7A2A9C), width=5)
            d.line((x0, y, x1, y), fill=rgb(0xF06CF0), width=2)
    cx = x + 166
    d.polygon([(cx - 4, 40), (cx + 10, 46), (cx + 7, 62), (cx + 3, 72), (cx + 1, 82), (cx - 9, 82), (cx - 8, 70), (cx - 3, 58), (cx - 11, 48)], fill=rgb(0xFF8CF4))
    for k in range(4):
        d.ellipse((cx - 13 + k * 6, 31 + k, cx - 8 + k * 6, 37 + k), fill=rgb(0xFF8CF4))
    from manhattan_art import LETTERS, words
    LETTERS.update({"F": "111100110100100", "O": "111101101101111"})
    words(d, x + 138, 88, "FOOT", 3, rgb(0xFFFFFF))
    # the next building's side at the end, with its door
    s = 3470
    d.polygon([(s, 0), (width, 0), (width, HIGH), (s + 190, HIGH), (s, 74)], fill=rgb(0x54527A))
    for y in range(-190, HIGH, 15):
        d.line((s, y, s + 190, y + 190), fill=rgb(0x3E3A60))
        d.line((s, y + 1, s + 190, y + 191), fill=rgb(0x6C6A92))
    d.rectangle((s + 190, 0, width, HIGH), fill=rgb(0x2C2946))
    d.line((s, 0, s, 74, s + 190, HIGH), fill=INK, width=2)
    d.line((s + 190, 0, s + 190, HIGH), fill=rgb(0x8A88B4), width=3)
    d.polygon([(s + 66, 52), (s + 116, 102), (s + 116, 188), (s + 66, 138)], fill=rgb(0x191430), outline=INK)
    d.polygon([(s + 71, 64), (s + 111, 104), (s + 111, 180), (s + 71, 140)], fill=rgb(0xB8863C), outline=INK)
    city = Image.new("RGBA", (1800, 340), (0, 0, 0, 255))
    d = ImageDraw.Draw(city)
    for y in range(200):
        t = y / 200
        d.line((0, y, 1800, y), fill=tuple(int(p + (q - p) * t) for p, q in zip(rgb(0x120E2C), rgb(0x3A2E6C))))
    for _ in range(160):
        x, y = r.randrange(1800), r.randrange(120)
        d.point((x, y), fill=rgb(r.choice((0xFFFFFF, 0xC9C4F0, 0xFFC7A0))))
    d.ellipse((1204, 20, 1264, 80), fill=rgb(0xF4ECFF))
    for x, y, q in ((1216, 34, 7), (1238, 52, 9), (1228, 64, 4)):
        d.ellipse((x, y, x + q, y + q), fill=rgb(0xD8C8F0))
    for depth, color, lit in ((0, 0x2C2456, 0x5A4C8C), (1, 0x1C1738, 0xFFB45A)):
        x = -10
        while x < 1800:
            w, h = r.randint(34, 78), r.randint(60, 150) - depth * 26
            y = 190 - h
            d.rectangle((x, y, x + w, 339), fill=rgb(color))
            d.line((x, y, x, 339), fill=rgb(0x4A3F7C if not depth else 0x352B60))
            if r.random() < .3:
                d.polygon([(x + w // 2 - 6, y), (x + w // 2, y - 30), (x + w // 2 + 6, y)], fill=rgb(color))
            for wy in range(y + 7, 300, 8):
                for wx in range(x + 5, x + w - 5, 6):
                    if r.random() < (.28 if depth else .2):
                        d.rectangle((wx, wy, wx + 2, wy + 3), fill=rgb(lit if r.random() < .8 else 0xFFE6A8))
            x += w + (r.randint(4, 40) if depth else 0)
    line = ROOFS
    under = clear(200, 40)
    under.paste(night(solid(ground.crop((0, 90, 200, 130)), 0xC9C7BA)), (0, 0))
    front = [(0, FRONT), (width, FRONT)]
    return bend(o, line, clear(8, 1), under), city, along(EDGE + 2, line, width), way(line, width), along(0, line, width, front)


# ---- Level 8: Krang's ship, the throne room

def deck(piece, width, hue, strength, order):
    a = lambda x0, x1, dy=0: solid(piece(SHEET + "Level15_Ground02", (x0, dy, x1, dy + HIGH)), 0x101428)
    kinds = {"m": a(410, 590), "c": a(925, 1200), "p": a(590, 920), "l": a(262, 420)}
    row = [kinds[k] for k in order]
    i = filled(row, width, 34)
    walls, floor = i.crop((0, 0, width, 150)), i.crop((0, 150, width, HIGH))
    o = clear(width, HIGH)
    o.paste(tinted(walls, hue, strength), (0, 0))
    o.paste(tinted(floor, hue, strength * .35), (0, 150))
    return o, None, [(0, 186), (width, 186)], [(240, VIEW), (width - 240, VIEW)], [(0, FRONT), (width, FRONT)]


def upper_deck(piece):
    return deck(piece, 2304, 0xE8C040, .55, "pmcpmp")


def lower_deck(piece):
    return deck(piece, 2688, 0x58C870, .5, "cpmcpm")


def throne(piece):
    """Krang's own room: the way home behind him"""
    o = solid(piece(SHEET + "Level12_Ground02", (1880, 178, 2368, 178 + HIGH)), 0x0E0B1C)
    return o, None, [(0, EDGE + 8), (488, EDGE + 8)], [(240, VIEW), (241, VIEW)], [(0, FRONT), (488, FRONT)]


PLACES = [bridge, street, subway, sewer, raft, technodrome, control_room, lift, roofs, upper_deck, lower_deck, throne]
