"""The Manhattan Project's places, drawn anew in Shredder's Revenge's manner: laid out as the NES game has them, one and a half times
as large, out of the player's own copy of Shredder's Revenge (sand, boards, railings, sky) and what's drawn here."""
import math
import random

import numpy as np
from PIL import Image, ImageDraw

INK = (38, 26, 56)
DOOR_X = 900 + 15         # the second hut's door, its middle
SIGNS = 2712, 2808, 2904  # the pier's boards


def rgb(c):
    return (c >> 16, c >> 8 & 255, c & 255)


class Pieces:
    """Shredder's Revenge's own pictures"""

    def __init__(self, load, game):
        self.load, self.game, self.seen = load, game, {}

    def __call__(self, name, box=None):
        if name not in self.seen:
            self.seen[name] = Image.fromarray(np.ascontiguousarray(self.load(str(self.game / "Content/2d" / f"{name}.zxnb"))), "RGBA")
        return self.seen[name].crop(box) if box else self.seen[name]


def clear(w, h):
    return Image.new("RGBA", (w, h), (0, 0, 0, 0))


def put(o, i, x, y):
    o.alpha_composite(i, (max(0, int(x)), max(0, int(y))), (max(0, -int(x)), max(0, -int(y)))) if x < o.width and y < o.height else None


def shadow(o, poly, strength=.34):
    """Darker and bluer, only over what's there"""
    m = Image.new("L", o.size, 0)
    ImageDraw.Draw(m).polygon(poly, fill=255)
    a = np.asarray(o).copy()
    at = (np.asarray(m) > 0) & (a[..., 3] > 0)
    a[at, :3] = (a[at, :3] * (1 - strength) + np.array((70, 40, 110)) * strength).astype(np.uint8)
    o.paste(Image.fromarray(a, "RGBA"))


def quilt(sources, width, seed=1, overlap=40):
    """A strip as long as wanted from a few short ones of the same height: pieces of them side by side, each pair joined along
    the line where they differ least"""
    r = random.Random(seed)
    sources = [np.asarray(s).astype(np.int16) for s in sources]
    out, last = None, None
    while out is None or out.shape[1] < width + overlap:
        best = None
        for _ in range(24):
            k = r.randrange(len(sources))
            s = sources[k]
            n = min(s.shape[1], r.randint(3 * overlap, 7 * overlap))
            x = r.randint(0, s.shape[1] - n)
            if last and abs(last[0] - x) < 2 * overlap and s.shape[1] > 5 * overlap:    # (not what was there just before)
                continue
            if last and last[1] + k == len(sources) - 1 and len(sources) > 1:    # (nor its own mirror image)
                continue
            piece = s[:, x:x + n]
            if out is None:
                best = 0, piece, (x + n, k), None
                break
            gap = ((out[:, -overlap:, :3] - piece[:, :overlap, :3]) ** 2).sum(2).astype(np.int64)
            gap += 200000 * (out[:, -overlap:, 3] != piece[:, :overlap, 3])
            cost = gap.copy()
            for y in range(1, len(cost)):
                up = np.pad(cost[y - 1], 1, constant_values=1 << 60)
                cost[y] += np.minimum(np.minimum(up[:-2], up[1:-1]), up[2:])
            if best is None or cost[-1].min() < best[0]:
                best = cost[-1].min(), piece, (x + n, k), cost
        _, piece, last, cost = best
        if out is None:
            out = piece
            continue
        x, mask = int(cost[-1].argmin()), np.zeros(cost.shape, bool)
        for y in range(len(cost) - 1, -1, -1):
            mask[y, x:] = True
            if y:
                lo = max(0, x - 1)
                x = lo + int(cost[y - 1, lo:x + 2].argmin())
        seam = np.where(mask[..., None], piece[:, :overlap], out[:, -overlap:])
        out = np.concatenate([out[:, :-overlap], seam, piece[:, overlap:]], 1)
    return Image.fromarray(out[:, :width].astype(np.uint8), "RGBA")


def mirrored(i):
    return i.transpose(Image.Transpose.FLIP_LEFT_RIGHT)


def sheared(i, slope):
    """Each column further down than the one before: a railing that comes towards the viewer, its posts upright"""
    o = clear(i.width, i.height + int(i.width * slope) + 1)
    for x in range(i.width):
        o.paste(i.crop((x, 0, x + 1, i.height)), (x, int(x * slope)))
    return o


def sea(o, y0, y1, far, near, foam, seed=1):
    """Flat bands from the horizon to the shore, and waves, longer the nearer"""
    d, r, n, steps = ImageDraw.Draw(o), random.Random(seed), y1 - y0, 7
    for y in range(y0, y1):
        k = min(steps - 1, int(((y - y0) / n) ** .7 * steps)) / (steps - 1)
        d.line((0, y, o.width, y), fill=tuple(int(a + (b - a) * k) for a, b in zip(far, near)))
    for y in range(y0 + 1, y1):
        t = (y - y0) / n
        for _ in range(int(o.width / 400 * (5 - 3.4 * t))):
            x, w = r.randrange(-20, o.width), int(5 + t * 30 * r.random())
            shade = foam if r.random() < .3 else tuple(int((a + (b - a) * t) * .87) for a, b in zip(far, near))
            d.line((x, y, x + w, y), fill=shade)
            if t > .2:
                d.line((x + w // 4, y - 1, x + w * 2 // 3, y - 1), fill=shade)


def surf(o, y0, width):
    """The sea's edge along the front: wet sand, foam, then shallow water all the way down"""
    a = np.asarray(o).copy()
    x = np.arange(width)
    line = (y0 + 2.6 * np.sin(x / 31) + 1.8 * np.sin(x / 11.3 + 1) + 1.2 * np.sin(x / 5.1)).astype(int)
    y = np.arange(a.shape[0])[:, None]
    for start, end, c in ((-4, 0, 0xCF9488), (0, 2, 0xFFFFFF), (2, 4, 0xBDF2F4), (4, 7, 0x7FD6E8), (7, 999, 0x4FB5E0)):
        a[:, :width][(y >= line + start) & (y < line + end)] = *rgb(c), 255
    o.paste(Image.fromarray(a, "RGBA"))
    d, r = ImageDraw.Draw(o), random.Random(5)
    for _ in range(width // 5):
        at, down, n = r.randrange(width), y0 + r.randint(13, 300), r.randint(6, 26)
        d.line((at, down, at + n, down), fill=rgb(0xBDF2F4) if r.random() < .5 else rgb(0x3F9FD2))


def palm(o, bx, by, height, lean, seed=0):
    """A ringed trunk, then fronds of leaflets, the dark ones first"""
    d, r = ImageDraw.Draw(o), random.Random(seed)
    bark = [rgb(c) for c in (0x4A2F45, 0x855A4F, 0xB98A62, 0xE3BD84)]
    leaf = [rgb(c) for c in (0x1F4A4A, 0x2F7A4E, 0x5FAE4C, 0xA6D45C)]
    points = [(bx + lean * (i / height) ** 1.7, by - i) for i in range(height)]
    for i, (x, y) in enumerate(points):
        w = 5.5 - 2.2 * i / height + (3 * (1 - i / 8) if i < 8 else 0) + (.9 if i % 6 in (4, 5) else 0)
        x0, x1 = round(x - w), round(x + w)
        d.line((x0, y, x1, y), fill=INK)
        d.line((x0 + 1, y, x1 - 1, y), fill=bark[1])
        d.line((x0 + 1, y, round(x - w * .05), y), fill=bark[2])
        d.line((x0 + 2, y, round(x - w * .45), y), fill=bark[3])
        if i % 6 == 3:
            d.line((x0 + 1, y, x1 - 1, y), fill=bark[0])
        elif i % 6 == 4:
            d.line((round(x), y, x1 - 1, y), fill=bark[0])
    cx, cy = points[-1]
    for k, (angle, length) in enumerate([(-165, 1), (-15, 1), (-120, .8), (-60, .8), (172, .95), (8, .95), (-145, 1.05), (-35, 1.05),
                                         (-92, .7), (150, .8), (30, .8)]):
        a, n, shade = math.radians(angle + r.randint(-6, 6)), length * (44 + r.randint(-4, 5)), 0 if k < 4 else 1
        x, y, dx, dy, spine = cx, cy, math.cos(a), math.sin(a), []
        for s in range(int(n)):
            spine.append((x, y, s / n))
            x, y = x + dx, y + dy + s / n * 1.25 * (1 if abs(dx) > .3 else .5)
        for side, tone in ((1, 0), (1, 1), (-1, 2)):
            for x, y, t in spine[::2]:
                n = (3 + 13 * math.sin(math.pi * min(1, t * .85 + .18))) * (1 if tone else 1.12)
                d.line((x, y, x + dx * .585 * n, y + n * (.8 if side > 0 else .07)), fill=leaf[min(3, tone + shade)], width=2 if t < .8 else 1)
        for x, y, t in spine:
            if t > .05:
                d.point((x, y - 1), fill=leaf[3])
    for ox, oy in ((-4, 3), (3, 4), (0, 1)):
        d.ellipse((cx + ox - 4, cy + oy - 3, cx + ox + 3, cy + oy + 4), fill=bark[0])
        d.ellipse((cx + ox - 3, cy + oy - 2, cx + ox + 1, cy + oy + 1), fill=bark[2])


WOOD = [rgb(c) for c in (0x5D4A63, 0x8F7A72, 0xB59C84, 0xD8C4A0, 0xEFE3C2)]
LETTERS = {"B": "110101110101110", "E": "111100110100111", "A": "010101111101101", "C": "011100100100011", "H": "101101111101101",
           "K": "101101110101101", "Y": "101101010010010", "W": "1000110001101011101110001", "S": "111100111001111", "T": "111010010010010",
           "I": "111010010010111", " ": "0" * 15}


def words(d, x, y, text, size, color, edge=None):
    for c in text:
        bits = LETTERS[c]
        w = len(bits) // 5
        for pad, fill in ((1, edge), (0, color)) if edge else ((0, color),):
            for i, b in enumerate(bits):
                if b == "1":
                    d.rectangle((x + i % w * size - pad, y + i // w * size - pad, x + i % w * size + size - 1 + pad, y + i // w * size + size - 1 + pad), fill=fill)
        x += (w + 1) * size


def post(d, x, y0, y1, w=6):
    d.rectangle((x - 1, y0 - 1, x + w, y1 + 1), fill=INK)
    d.rectangle((x, y0, x + w - 1, y1), fill=WOOD[2])
    d.line((x + 1, y0, x + 1, y1), fill=WOOD[4])
    d.line((x + w - 1, y0, x + w - 1, y1), fill=WOOD[1])


def scribble(d, box, color, seed, step=5):
    r = random.Random(seed)
    for y in range(box[1], box[3], step):
        x = box[0] + r.randint(0, 4)
        while x < box[2] - 4:
            n = r.randint(3, 8)
            d.line((x, y, min(x + n, box[2]), y), fill=color)
            x += n + 3


def notice(o, x, y, w, h, legs, board, edge, light, seed, ground=True):
    """A board on two posts; its feet at y + h + legs"""
    d, feet = ImageDraw.Draw(o), y + h + legs
    if ground:
        shadow(o, [(x - 16, feet - 12), (x + 2, feet - 16), (x + w + 4, feet - 2), (x + w - 4, feet + 3), (x - 4, feet + 1)])
    for at in (x, x + w - 6):
        post(d, at, y - 4, feet)
    d.rectangle((x + 4, y - 3, x + w - 5, y + h), fill=INK)
    d.rectangle((x + 5, y - 2, x + w - 6, y + h - 1), fill=edge)
    d.rectangle((x + 7, y, x + w - 8, y + h - 3), fill=board)
    d.line((x + 7, y, x + w - 8, y), fill=light)
    scribble(d, (x + 12, y + 6, x + w - 12, y + h - 5), rgb(0x5B3A3E), seed)


def cone(d, x, y, ground, ice):
    d.rectangle((x - 1, y - 1, x + 27, y + 22), fill=INK)
    d.rectangle((x, y, x + 26, y + 21), fill=rgb(0xFFFFFF))
    d.rectangle((x + 2, y + 2, x + 24, y + 19), fill=rgb(ground))
    d.polygon([(x + 8, y + 10), (x + 18, y + 10), (x + 13, y + 18)], fill=rgb(0xE0A050))
    d.line((x + 13, y + 18, x + 18, y + 10), fill=rgb(0x9A5A34))
    d.line((x + 10, y + 12, x + 13, y + 15), fill=rgb(0x9A5A34))
    d.ellipse((x + 7, y + 3, x + 19, y + 11), fill=rgb(ice))
    d.ellipse((x + 9, y + 4, x + 13, y + 7), fill=rgb(0xFFFFFF))


CONES = (0x4FB5E6, 0xFFE28A), (0xF4A05A, 0xFFFFFF), (0x6CC56B, 0xF49AC0)


def hut(o, hx, hy, w, door, trim, window=False, top=34, back=30):
    """A striped hut: its front, its side going back to the left, a door, ice cream for sale"""
    d = ImageDraw.Draw(o)
    light, mid, dark = (rgb(c) for c in trim)
    shadow(o, [(hx - back - 34, hy - 14), (hx - back, hy - 32), (hx, hy), (hx - 20, hy + 2)])
    d.polygon([(hx, hy), (hx - back, hy - back), (hx - back, top - back), (hx, top)], fill=rgb(0x9A86B4))
    for i in range(0, back, 5):
        x = hx - i
        d.line((x, hy - i, x, top - i), fill=rgb(0x6F5C92))
        d.line((x - 1, hy - i - 1, x - 1, top - i - 1), fill=rgb(0xB3A2C8))
    d.rectangle((hx, top, hx + w, hy), fill=rgb(0xFFF6EA))
    for x in range(hx, hx + w - 4, 12):
        d.rectangle((x + 6, top, x + 11, hy), fill=mid)
        for at, c in ((6, light), (11, dark), (5, rgb(0xD9CBE0))):
            d.line((x + at, top, x + at, hy), fill=c)
    d.rectangle((hx, hy - 7, hx + w, hy), fill=mid)
    d.line((hx, hy - 7, hx + w, hy - 7), fill=light)
    d.line((hx, hy - 1, hx + w, hy - 1), fill=dark)
    d.polygon([(hx, hy), (hx - back, hy - back), (hx - back, hy - back - 7), (hx, hy - 7)], fill=dark)
    x, (light, mid, dark), y = hx + 12, (rgb(c) for c in door), hy - 78
    d.rectangle((x - 3, y, x + 33, hy - 6), fill=INK)
    d.rectangle((x - 2, y + 1, x + 32, hy - 7), fill=rgb(0xFFE7D2))
    d.rectangle((x + 2, y + 5, x + 28, hy - 7), fill=mid)
    d.line((x + 2, hy - 7, x + 2, y + 5, x + 28, y + 5), fill=dark)
    for y0, y1 in ((y + 9, y + 34), (y + 40, y + 66)):
        d.rectangle((x + 7, y0, x + 23, y1), fill=dark)
        d.rectangle((x + 8, y0 + 1, x + 23, y1), fill=light)
    d.rectangle((x + 9, y + 11, x + 22, y + 32), fill=rgb(0x59B8DC))
    d.polygon([(x + 10, y + 30), (x + 20, y + 12), (x + 22, y + 12), (x + 22, y + 16), (x + 13, y + 32), (x + 10, y + 32)], fill=rgb(0xC9F4F8))
    d.ellipse((x + 23, y + 36, x + 27, y + 40), fill=rgb(0xFFD76A))
    d.point((x + 26, y + 39), fill=rgb(0xA8642C))
    if window:
        x0, x1, y0, y1 = hx + 54, hx + w - 10, hy - 78, hy - 40
        d.rectangle((x0 - 3, y0 - 3, x1 + 3, y1 + 3), fill=INK)
        d.rectangle((x0 - 2, y0 - 2, x1 + 2, y1 + 2), fill=rgb(0xFFE7D2))
        d.rectangle((x0 + 1, y0 + 1, x1 - 1, y1 - 1), fill=rgb(0x3A2C4E))
        d.polygon([(x0 + 1, y0 + 1), (x0 + 26, y0 + 1), (x0 + 1, y1 - 8)], fill=rgb(0x54446C))
        for k in range(3):    # (cups and a shelf inside)
            cx = x0 + 14 + k * 20
            d.rectangle((cx, y1 - 12, cx + 7, y1 - 3), fill=rgb((0xF49AC0, 0xFFE28A, 0x8FD8EA)[k]))
            d.line((cx, y1 - 12, cx, y1 - 3), fill=rgb(0xFFFFFF))
        d.rectangle((x0 - 6, y1, x1 + 6, y1 + 5), fill=INK)
        d.rectangle((x0 - 5, y1, x1 + 5, y1 + 3), fill=rgb(0xF4FBFF))
        d.line((x0 - 5, y1 + 4, x1 + 5, y1 + 4), fill=rgb(0xB3A2C8))
        for k, c in enumerate(CONES):
            if x0 + 4 + k * 32 + 27 < x1 + 4:
                cone(d, x0 - 2 + k * 32, y1 + 10, *c)
    else:
        for k, c in enumerate(CONES):
            cone(d, hx + w - 38, hy - 82 + k * 25, *c)
    y = top - 6
    for i, x in enumerate(range(hx - 6, hx + w, 12)):
        c, s = (rgb(0x4F8FD9), rgb(0x3560A8)) if i % 2 else (rgb(0xF4FBFF), rgb(0xC3CFE8))
        d.polygon([(x + 4, y - 18), (x + 16, y - 18), (x + 12, y + 10), (x, y + 10)], fill=c)
        d.pieslice((x, y + 5, x + 12, y + 16), 0, 180, fill=s)
    shadow(o, [(hx, y + 16), (hx + w, y + 16), (hx + w, y + 22), (hx, y + 22)])
    d = ImageDraw.Draw(o)
    d.line((hx, top, hx, hy, hx + w, hy, hx + w, top + 8), fill=INK)
    d.line((hx - back, 0, hx - back, hy - back, hx, hy), fill=INK)


def deck_chair(o, x, y):
    d = ImageDraw.Draw(o)
    shadow(o, [(x - 6, y), (x + 26, y - 3), (x + 44, y + 2), (x + 10, y + 6)])
    for line in ((x + 4, y, x + 30, y - 18), (x + 34, y + 1, x + 6, y - 30), (x + 12, y - 2, x + 38, y - 18)):
        d.line(line, fill=INK, width=5)
        d.line(line, fill=WOOD[3], width=3)
    cloth = [(x, y - 36), (x + 17, y - 39), (x + 29, y - 15), (x + 45, y - 19), (x + 47, y - 13), (x + 27, y - 7), (x + 12, y - 12)]
    d.polygon(cloth, fill=rgb(0x4F9FE0), outline=INK)
    for k in (.3, .62):
        p = [(x + 17 * k, y - 36 - 3 * k), (x + 12 + 16 * k, y - 12 - 2 * k)]
        d.line(p, fill=rgb(0xE6FAFF), width=3)
    d.line((x + 2, y - 35, x + 13, y - 13), fill=rgb(0xA4DDF8))


def fence(o, x0, x1, y0, y1):
    """Upright boards, a bit uneven"""
    d, r = ImageDraw.Draw(o), random.Random(4)
    shadow(o, [(x0 - 20, y1 - 6), (x1, y1 - 2), (x1, y1 + 7), (x0 - 8, y1 + 6)])
    d = ImageDraw.Draw(o)
    x = x0
    while x < x1:
        w, top, tone = r.randint(10, 13), y0 + r.randint(-2, 2), r.randint(0, 1)
        d.rectangle((x, top, x + w, y1), fill=INK)
        d.rectangle((x + 1, top + 1, x + w - 1, y1 - 1), fill=WOOD[1 + tone])
        d.line((x + 1, top + 1, x + 1, y1 - 1), fill=WOOD[3])
        d.line((x + 1, top + 1, x + w - 1, top + 1), fill=WOOD[4])
        for _ in range(2):
            at, y = x + r.randint(3, w - 3), r.randint(top + 4, y1 - 14)
            d.line((at, y, at, y + r.randint(4, 12)), fill=WOOD[tone])
        for y in (y0 + 9, y1 - 9):
            d.point((x + w // 2, y), fill=INK)
        x += w + 1


def beach(piece):
    """Key West: the sand with its huts, the boardwalk, the pier, and its far end further down. The picture, what's far behind, the
    floor's line and the view's way"""
    width, height = 4224, 616
    top, drop = 120, 288                         # where the sand begins; how much lower the pier's far end is
    ground, tiles = piece("Level/Tileset/Level09_Ground01"), "Level/Tileset/Level09_"
    o = clear(width, height)

    # the sand, up to the boardwalk; its back edge with dunes
    strips = [ground.crop((0, 166, 306, 284)), ground.crop((428, 166, 640, 284))]
    strips = [*strips, mirrored(strips[1]), mirrored(strips[0])]
    sand = quilt(strips, 2600, 3)
    put(o, sand, 0, top - 2)
    surf(o, top + 106, 2700)
    dune = ground.crop((296, 112, 428, 176))
    for x in range(-20, 2150, 118):
        put(o, dune if x // 118 % 2 else mirrored(dune), x, top - 46 + (x // 118 * 7 % 5))
    a = np.asarray(o).copy()                      # (behind the dunes' feet: the same sand, up to them)
    line = np.array([(a[:top, x, 3] > 0).argmax() if (a[:top, x, 3] > 0).any() else top for x in range(2400)])
    fill = np.asarray(quilt([s.crop((0, 0, s.width, 60)) for s in strips], 2400, 8))
    for x in range(2400):
        hole = a[line[x]:top + 2, x, 3] == 0
        a[line[x]:top + 2, x][hole] = fill[:top + 2 - line[x], x][hole]
    o = Image.fromarray(a, "RGBA")
    bush = ground.crop((424, 78, 520, 150))
    a = np.asarray(bush).copy()                   # (without the sand under it, and round where it's cut)
    green = (a[..., 1].astype(int) >= a[..., 0].astype(int) - 6) & (a[..., 3] > 0)
    yy, xx = np.mgrid[:72, :96]
    green &= xx < 96 - 10 * (1 - np.sqrt(np.clip(1 - ((yy - 40) / 34.0) ** 2, 0, 1))) - 3 * ((yy // 3) % 2)
    a[~green] = 0
    bush = Image.fromarray(a, "RGBA")
    for x, flip in ((-40, 0), (410, 1), (556, 0), (826, 1), (1214, 0), (1590, 1)):
        put(o, mirrored(bush) if flip else bush, x, top - 66)

    # the boards along the sand, and what stands behind them
    for x, h, lean, seed in ((464, 112, 16, 1), (648, 118, -18, 5), (1246, 108, 14, 2), (1392, 120, -14, 9), (1500, 104, 18, 12),
                             (1692, 118, 12, 7), (1880, 110, -20, 3)):
        palm(o, x, top - 8, h, lean, seed)
    d, y = ImageDraw.Draw(o), top + 1
    d.rectangle((0, y, 575, y + 13), fill=WOOD[2])
    for x in range(-20, 575, 9):
        q = [(x, y), (x + 8, y), (x + 16, y + 10), (x + 8, y + 10)]
        d.polygon([(min(px, 575), py) for px, py in q], fill=WOOD[2 + (x * 7 // 9) % 2])
        if x + 9 < 575:
            d.line((x, y, x + 8, y + 10), fill=WOOD[0])
            d.line((x + 1, y, x + 9, y + 10), fill=WOOD[4])
    d.line((0, y - 1, 575, y - 1), fill=WOOD[0])
    d.rectangle((0, y + 10, 575, y + 14), fill=WOOD[1])
    d.line((0, y + 10, 575, y + 10), fill=WOOD[4])
    d.line((0, y + 14, 575, y + 14), fill=INK)
    d.line((576, y - 1, 576, y + 14), fill=INK)
    for x in range(12, 575, 46):
        d.rectangle((x, y + 14, x + 5, y + 18), fill=WOOD[0])
    shadow(o, [(0, y + 15), (575, y + 15), (575, y + 20), (0, y + 20)])
    notice(o, 52, 66, 112, 42, 16, rgb(0xC9A24E), rgb(0x9A7A3C), rgb(0xF0D488), 2)
    red, blue = (0xFFB3A4, 0xF08A86, 0xC45A78), (0xA8DCFA, 0x5FA8E8, 0x3560A8)
    hut(o, 256, top - 2, 126, (0xF08A86, 0xE0697A, 0x9C3F68), red)
    for x in 622, 670:                            # (two tall ones, for a banner or for Foot Soldiers)
        shadow(o, [(x + 2, top + 12), (x - 34, top - 24), (x - 28, top - 24), (x + 8, top + 12)])
        post(ImageDraw.Draw(o), x, -2, top + 12, 7)
    notice(o, 722, 72, 92, 44, 18, rgb(0xFBF7F2), rgb(0xC3CFE8), rgb(0xFFFFFF), 6)
    hut(o, 888, top + 8, 156, blue, red, True)
    for x, y in ((1066, top - 14), (1074, top + 22), (1152, top - 18), (1146, top + 18)):
        deck_chair(o, x, y)
    for name, x, y in (("BG01Parasol01", 1098, top - 76), ("BG01Parasol02", 1834, top - 66)):
        p = piece(tiles + name)
        put(o, p, x, y)
    fence(o, 1206, 2112, top - 34, top + 6)

    # the pier: boards, in rows of four kinds as Coney Island's, railings where it ends
    deck = [ground.crop((1950, 160, 2330, 225)), ground.crop((1950, 225, 2330, 284))]
    rows = [quilt(deck[k % 2:k % 2 + 1], width - 2000, 20 + k, 24) for k in range(height // 63 + 2)]
    boards = clear(width, height)
    for k, row in enumerate(rows):
        boards.paste(row, (2000, k // 2 * 124 + k % 2 * 65 + 11))
    foot = 2424, 200                                # (where the slope from the sand reaches the pier's edge)
    bend, end = 3144, 3144 + drop
    edge = [(2424 - 260, -60), foot, (bend, foot[1]), (end, foot[1] + drop), (width, foot[1] + drop)]
    mask = Image.new("L", o.size, 0)
    near = 2070, 40                                 # the boardwalk's near edge comes down to the left
    ImageDraw.Draw(mask).polygon([*edge, (width, height), (near[0] + height - near[1], height), (near[0] - 100, near[1] - 100)], fill=255)
    beyond = Image.new("L", o.size, 0)              # (no beach on the far side of it)
    ImageDraw.Draw(beyond).polygon([*edge, (width, 0), (near[0] - 60, 0)], fill=255)
    o.paste(clear(width, height), (0, 0), beyond)
    o.paste(boards, (0, 0), mask)

    # the near edge: a beam, its shadow on the sand
    shadow(o, [(near[0] - 110, near[1] - 110), (near[0] + 570, near[1] + 570), (near[0] + 550, near[1] + 570), (near[0] - 132, near[1] - 110)])
    beam = ground.crop((1240, 200, 1240 + 360, 217))
    beam = sheared(Image.fromarray(np.concatenate([np.asarray(beam)] * 2, 1), "RGBA"), 1)
    put(o, beam, near[0] - 60, near[1] - 66)
    # the far edge: a beam and the railing, along, down and along again
    level = ground.crop((970, 118, 970 + 500, 130))
    long_beam = quilt([level], 1100, 5, 24)
    put(o, sheared(mirrored(long_beam.crop((0, 0, 300, 12))), 1), foot[0] - 300, foot[1] - 300 - 2)
    put(o, long_beam.crop((0, 0, bend - foot[0], 12)), foot[0], foot[1] - 2)
    put(o, sheared(long_beam.crop((0, 0, drop, 12)), 1), bend, foot[1] - 2)
    put(o, long_beam.crop((0, 0, width - end, 12)), end, foot[1] + drop - 2)
    rail = piece(tiles + "OLRails01", (0, 6, 172, 40))
    slope = sheared(rail, 1)
    for k in (1, 2):
        put(o, slope, foot[0] - 172 * k, foot[1] - 172 * k - 31)
    for x in range(foot[0], bend - 20, 172):
        put(o, rail.crop((0, 0, min(172, bend - x), 34)), x, foot[1] - 31)
    for k in range(2):
        put(o, slope.crop((0, 0, min(172, drop - 172 * k), slope.height)), bend + 172 * k, foot[1] + 172 * k - 31)
    for x in range(end, width, 172):
        put(o, rail, x, foot[1] + drop - 31)
    lamp = clear(44, 300)
    for y in range(0, 200, 40):                     # (its pole goes on up, out of the picture)
        lamp.paste(ground.crop((922, 4, 964, 44)), (0, y))
    lamp.paste(ground.crop((922, 4, 964, 126)), (0, 178))
    a = np.asarray(lamp).copy()
    a[266:, :5] = a[266:, 38:] = a[230:, 39:] = 0
    lamp = Image.fromarray(a, "RGBA")
    for x, y in ((2570, foot[1]), (end + 130, foot[1] + drop), (end + 560, foot[1] + drop)):
        put(o, lamp, x, y - 296)

    # its signs
    d = ImageDraw.Draw(o)
    for x in (2452, 3030):
        y = foot[1] - 108
        for at in (x + 14, x + 68):
            post(d, at, y + 60, foot[1] + 2)
        d.rectangle((x, y, x + 92, y + 84), fill=INK)
        d.rectangle((x + 1, y + 1, x + 91, y + 83), fill=rgb(0xC3CFE8))
        d.rectangle((x + 3, y + 3, x + 89, y + 81), fill=rgb(0xFFFBF0))
        words(d, x + 9, y + 10, "KEY", 5, rgb(0x4FB5E6), rgb(0x24508C))
        words(d, x + 9, y + 40, "WEST", 4, rgb(0xF48A5A), rgb(0x9C3F68))
        scribble(d, (x + 8, y + 68, x + 54, y + 80), rgb(0x8A7A9C), x)
        small = clear(90, 110)
        palm(small, 44, 100, 42, 6, 4)
        small = small.crop((0, 10, 90, 102)).resize((45, 46), Image.Resampling.NEAREST)
        put(o, small, x + 52, y + 36)
    for x in SIGNS:                               # (their boards come off: figures())
        for at in (x - 21, x + 15):
            post(d, at, foot[1] - 84, foot[1] + 2)

    # far behind: the sky and the sea. It goes by at a third of the speed, and hardly moves up
    far = Image.new("RGBA", (1760, 420), (0, 0, 0, 255))
    sky = piece("Animations/BG/Level08/Level08Texture", (1172, 1219, 1172 + 589, 1219 + 288)).crop((0, 0, 589, 110))
    for k, x in enumerate(range(0, far.width, 589)):
        put(far, mirrored(sky) if k % 2 else sky, x, -14)
    sea(far, 62, far.height, rgb(0x3F8FD6), rgb(0x2FA9DC), rgb(0xBDF2F4), 3)
    line = [(0, top), (2100, top), (2150, 90), (2314, 90), foot, (bend, foot[1]), (end, foot[1] + drop), (width, foot[1] + drop)]
    way = [(240, 120), (2120, 120), (2500, 192), (3080, 192), (3368, 480), (width - 240, 480)]
    return o, far, line, way


def sign():
    """One of the pier's boards"""
    o = clear(47, 55)
    d = ImageDraw.Draw(o)
    d.rectangle((0, 0, 46, 54), fill=INK)
    d.rectangle((1, 1, 45, 53), fill=rgb(0xE8A860))
    d.rectangle((3, 3, 43, 51), fill=rgb(0xFFE7C2))
    words(d, 4, 9, "BEACH", 2, rgb(0xE0585E))
    d.ellipse((14, 24, 32, 42), fill=rgb(0xFFB84A))
    d.rectangle((8, 34, 38, 46), fill=rgb(0x4FB5E6))
    d.line((8, 34, 38, 34), fill=rgb(0xE6FAFF))
    return o


def lying(i, high, lean):
    """It fallen towards the viewer, so high now, its near edge further right"""
    flat = i.resize((i.width, high), Image.Resampling.NEAREST)
    o = clear(i.width + lean, high + 3)
    for y in range(high):
        o.alpha_composite(flat.crop((0, y, i.width, y + 1)), (y * lean // high, y))
    shadow_ = clear(o.width, o.height)
    shadow_.paste(INK + (255,), (0, 3), o.getchannel("A").crop((0, 0, o.width, high)))
    shadow_.alpha_composite(o)
    return shadow_


def doorway():
    """The second hut's door, kicked in: what's behind it, and the door against the wall inside"""
    o = clear(31, 76)
    d = ImageDraw.Draw(o)
    d.rectangle((0, 0, 30, 75), fill=rgb(0x2A1E3C))
    d.polygon([(0, 75), (30, 75), (30, 62), (8, 62)], fill=rgb(0x54446C))
    d.polygon([(0, 0), (8, 6), (8, 62), (0, 75)], fill=rgb(0x5FA8E8), outline=rgb(0x3560A8))
    d.polygon([(2, 9), (6, 12), (6, 30), (2, 31)], fill=rgb(0xC9F4F8))
    d.line((8, 6, 8, 62), fill=INK)
    d.line((0, 75, 30, 75), fill=INK)
    return o


def hole(seed):
    """Broken planks, dark water under them"""
    r, o = random.Random(seed), clear(72, 28)
    d = ImageDraw.Draw(o)
    upper = [(4 + x, 3 + r.randint(-3, 3) + (x // 9 % 2) * 3) for x in range(0, 50, 9)]
    lower = [(18 + x, 24 + r.randint(-3, 3) - (x // 9 % 2) * 3) for x in range(45, -1, -9)]
    d.polygon(upper + lower, fill=rgb(0x1E1A3A))
    d.polygon([(x + 5, y + 7) for x, y in upper[:5]] + [(x - 1, y - 2) for x, y in lower[1:]], fill=rgb(0x2C4C8C))
    for _ in range(5):
        x, y = r.randint(18, 50), r.randint(12, 20)
        d.line((x, y, x + r.randint(3, 8), y), fill=rgb(0x6FB6E8))
    d.line(upper, fill=WOOD[0], width=2)
    d.line([(x, y + 1) for x, y in lower], fill=WOOD[4])
    for x, y in upper[1::2] + lower[1::2]:
        d.line((x - 3, y, x + 2, y - 4 if y < 14 else y + 3), fill=WOOD[3], width=2)
    return o


def burst(step):
    """Planks and splinters thrown up, in four pictures"""
    r, o = random.Random(7), clear(112, 112)
    d = ImageDraw.Draw(o)
    if step < 3:
        n = (16, 24, 18)[step]
        for size, c in ((n, 0xF0803C), (n * 3 // 4, 0xFFC84A), (n // 2, 0xFFF6C8)):
            for k in range(9):
                a = k * .698
                x, y, w = 56 + math.cos(a) * size * .8, 84 + math.sin(a) * size * .5, size * .45
                d.ellipse((x - w, y - w, x + w, y + w), fill=rgb(c))
    for _ in range(14):
        a, speed, turn = r.uniform(-2.8, -.35), r.uniform(18, 34), r.uniform(0, 3.1)
        t = step + 1
        x, y = 56 + math.cos(a) * speed * t * .48, 86 + math.sin(a) * speed * t * .8 + 3.4 * t * t
        dx, dy = math.cos(turn + step) * r.randint(3, 8), math.sin(turn + step) * 4
        d.line((x - dx, y - dy, x + dx, y + dy), fill=INK, width=5)
        d.line((x - dx, y - dy, x + dx, y + dy), fill=WOOD[r.randint(2, 4)], width=3)
    return o


def harpoon(up):
    o = clear(30, 9)
    d = ImageDraw.Draw(o)
    d.line((0, 4, 24, 4), fill=INK, width=5)
    d.line((1, 4, 24, 4), fill=rgb(0xC3CFE8), width=3)
    d.line((1, 3, 24, 3), fill=rgb(0xFFFFFF))
    d.polygon([(21, 0), (29, 4), (21, 8)], fill=rgb(0x8A9CC4), outline=INK)
    d.polygon([(0, 1), (6, 4), (0, 7)], fill=rgb(0xE0585E), outline=INK)
    o = mirrored(o)                               # (figures face left)
    return o.rotate(-39, Image.Resampling.NEAREST, expand=True) if up else o


def figures(piece, area):
    """manhattan.c's animations by their keys: whether it starts again, its steps (frames, picture with its left and top from the
    object's own point and where it can be hit: half width, height; attack: across, up, how far back, half width, height)"""
    return (beach_figures, sea_figures, ship_figures)[area](piece)


def nothing(frames):
    """(Shredder's Revenge has the picture)"""
    return [(frames, None, None)]


def beach_figures(piece):
    board, still = sign(), lambda *p: [(0, p, None)]
    flat = lying(board, 24, 14)
    level, up = harpoon(False), harpoon(True)
    return {
        1: (False, still(board, -23, -97)),
        2: (False, [(4, (lying(board, 46, 3), -23, -70), None), (4, (lying(board, 36, 8), -24, -34), None), (1, (flat, -25, 10), None)]),
        3: (False, still(doorway(), -15, -80)),
        4: (False, still(hole(1), -36, 0)),
        5: (False, [(4, (burst(k), -56, -74), None) for k in range(4)]),
        6: (False, [(0, (level, -15, -4), (0, 0, 6, 14, 6))]),
        7: (False, [(0, (up, -up.width // 2, -up.height // 2), (0, 0, 6, 12, 12))]),
        # Rocksteady's, whose pictures are Shredder's Revenge's: how long, and where a blow lands
        0x10: (False, nothing(0)),                # stands
        0x11: (True, nothing(16)),                # walks
        0x12: (False, [(8, None, None), (8, None, (-30, 10, 10, 26, 50)), (8, None, None)]),
        0x13: (False, nothing(14)),               # fires
        0x14: (False, nothing(32)),               # about to charge
        0x15: (True, [(8, None, (-22, 4, 12, 30, 60))]),
        0x16: (False, nothing(16)),               # hit
        0x17: (False, nothing(30)),               # falls
        0x18: (False, nothing(60)),               # lies there
        0x19: (False, nothing(0)),                # comes down
    }


STEEL = [rgb(c) for c in (0x2C2946, 0x4D4B6E, 0x74769A, 0x9A9EBD, 0xBFC5D8, 0xE6EBF2)]
SHIP_DOORS = 1608, 1800              # the tower's doors: their middles
RED = [rgb(c) for c in (0x7D2347, 0xC8404F, 0xF08A6C)]


def hatch(d, x, y, red=False, rx=23, ry=8):
    """A lid in the deck, seen from the side; the red ones have guns under them"""
    dark, mid, light = RED if red else (STEEL[1], STEEL[2], STEEL[4])
    d.ellipse((x - rx - 2, y - ry - 1, x + rx + 2, y + ry + 3), fill=STEEL[5])
    d.ellipse((x - rx - 2, y - ry - 2, x + rx + 2, y + ry + 2), fill=STEEL[0])
    d.ellipse((x - rx, y - ry, x + rx, y + ry), fill=mid)
    d.arc((x - rx, y - ry, x + rx, y + ry), 180, 330, fill=light)
    for k in (-3, 0, 3) if ry < 8 else (-4, 0, 4):
        d.line((x - rx + 5 + abs(k), y + k, x + rx - 5 - abs(k), y + k), fill=dark)
        d.line((x - rx + 5 + abs(k), y + k + 1, x + rx - 5 - abs(k), y + k + 1), fill=light)


def grate(d, x, y, w, h, lean):
    p = [(x, y), (x + w, y), (x + w + h * lean, y + h), (x + h * lean, y + h)]
    d.polygon(p, fill=STEEL[0])
    for k in range(3, w, 5):
        d.line((x + k, y + 1, x + k + h * lean, y + h - 1), fill=STEEL[2])
    for k in range(18, h - 6, 18):           # (the long ones in rows)
        d.line((x + k * lean, y + k, x + w + k * lean, y + k), fill=STEEL[4], width=2)
    d.line([*p, p[0]], fill=STEEL[1])
    d.line((p[3][0], p[3][1] + 1, p[2][0], p[2][1] + 1), fill=STEEL[5])


def steel_door(d, x, y, h):
    """Its left side at x, its foot at y"""
    d.rounded_rectangle((x - 3, y - h - 3, x + 47, y + 1), 6, fill=STEEL[0])
    d.rounded_rectangle((x - 1, y - h - 1, x + 45, y), 5, fill=STEEL[5])
    d.rounded_rectangle((x + 1, y - h + 1, x + 45, y), 5, fill=STEEL[2])
    d.rounded_rectangle((x + 3, y - h + 3, x + 42, y - 3), 4, fill=STEEL[3])
    d.line((x + 4, y - h + 7, x + 4, y - 7), fill=STEEL[4])
    d.rounded_rectangle((x + 14, y - h + 11, x + 31, y - h + 26), 2, fill=STEEL[0])
    d.rectangle((x + 16, y - h + 13, x + 29, y - h + 24), fill=rgb(0x58C7DC))
    d.line((x + 17, y - h + 22, x + 26, y - h + 13), fill=rgb(0xD5FBF8), width=2)
    cx, cy = x + 23, y - h // 2 + 4
    d.ellipse((cx - 9, cy - 9, cx + 9, cy + 9), outline=STEEL[0], width=2)
    d.line((cx, cy - 9, cx, cy + 9), fill=STEEL[0], width=2)
    d.line((cx - 9, cy, cx + 9, cy), fill=STEEL[0], width=2)
    d.arc((cx - 9, cy - 10, cx + 9, cy + 8), 180, 300, fill=STEEL[5])
    for q in (h - 18, 22):
        d.rectangle((x - 3, y - q, x + 4, y - q + 6), fill=STEEL[1])
        d.line((x - 3, y - q, x + 4, y - q), fill=STEEL[5])


def vents(d, x, n=3):
    for k in range(n):
        d.rounded_rectangle((x + k * 12, 30, x + 6 + k * 12, 70), 3, fill=STEEL[0])
        d.line((x + 7 + k * 12, 33, x + 7 + k * 12, 67), fill=STEEL[5])


def ship(piece):
    """The Foot's battleship: its deck in two levels, its hatches, the tower with its doors, the bay with the shutter. As beach()"""
    width, height, back, step, front = 2304, 256, 92, 118, 212
    o = clear(width, height)
    d, r, lean = ImageDraw.Draw(o), random.Random(4), .62
    across = lambda y, x: x + (y - step) * lean     # (the plates' seams)

    # the deck
    d.rectangle((0, back, width, step), fill=STEEL[3])
    for y, c in ((back - 1, 0), (back, 5), (back + 1, 4)):
        d.line((0, y, width, y), fill=STEEL[c])
    d.rectangle((0, step, width, front), fill=STEEL[4])
    d.rectangle((0, step - 4, width, step), fill=STEEL[2])
    d.line((0, step, width, step), fill=STEEL[1])
    d.line((0, step + 1, width, step + 1), fill=STEEL[5])
    seams = [x for x in range(-264, width, 240)]
    for i, x in enumerate(seams):
        if i % 2:
            d.polygon([(across(y, x + k), y) for y, k in ((step + 2, 0), (step + 2, 240), (front, 240), (front, 0))], fill=rgb(0xB4BAD1))
    for _ in range(width // 15):                    # (scratches, and rust)
        x, y = r.randrange(width), r.randrange(step + 8, front - 4)
        d.line((x, y, x + r.randint(3, 14), y), fill=STEEL[3])
    for _ in range(width // 130):
        x, y = r.randrange(width), r.randrange(step + 14, front - 12)
        for k in range(9):
            a = x + r.randrange(34)
            d.line((a, y + k % 5, a + r.randint(2, 9), y + k % 5), fill=rgb(0xC99A92))
    for x in seams:
        for a, b, k in ((step + 2, front, 0), (back + 2, step - 5, 0)):
            d.line((across(a, x + k), a, across(b, x + k), b), fill=STEEL[1])
            d.line((across(a, x + k) + 1, a, across(b, x + k) + 1, b), fill=STEEL[5])
            for y in range(a + 5, b - 2, 9):
                for side in (5, -4):
                    d.point((across(y, x + k) + side, y), fill=STEEL[1])
                d.point((across(y, x + k) + 5, y - 1), fill=STEEL[5])
    for x, w in ((86, 88), (206, 66), (2094, 50), (2176, 128)):
        grate(d, x, 97, w, 14, lean)
    for x, w, h in ((8, 190, 56), (244, 196, 20), (1446, 156, 20), (2272, 80, 20)):
        grate(d, x, 123, w, h, lean)
    for x in (22, 312, 504, 742, 838):
        hatch(d, x, 104, rx=18, ry=5)
    for x, y in ((818, 148), (842, 170), (914, 148), (938, 170), (1774, 148), (1798, 170), (1870, 148), (1894, 170), (2160, 148)):
        hatch(d, x, y, rx=18, ry=6)
    for x in (406, 694, 1174, 1414, 2184):
        hatch(d, x, 172, True)
    for x in (614, 998, 1094, 1238, 1334):          # (lamps)
        d.polygon([(x - 4, 106), (x + 4, 106), (x, 111)], fill=STEEL[0])
        d.polygon([(x - 2, 106), (x + 2, 106), (x, 109)], fill=rgb(0xFF6A5C))

    # the hull, and the sea against it
    d.rectangle((0, front, width, front + 14), fill=STEEL[2])
    d.line((0, front, width, front), fill=STEEL[5])
    d.line((0, front + 1, width, front + 1), fill=STEEL[4])
    d.rectangle((0, front + 9, width, front + 14), fill=STEEL[1])
    for x in seams:
        x = across(front, x)
        d.line((x, front + 1, x + 3, front + 14), fill=STEEL[0])
        d.rectangle((x + 40, front + 3, x + 50, front + 9), fill=STEEL[0])
        d.rectangle((x + 41, front + 4, x + 49, front + 8), fill=STEEL[3])
    for x in range(width):
        y = int(front + 14 + 2 * math.sin(x / 9) + 1.5 * math.sin(x / 4.3))
        for at, c in ((0, 0x2A78C4), (7, 0x2360A8)):
            d.line((x, y + at, x, height), fill=rgb(c))
        d.line((x, y, x, y + 1), fill=rgb(0xF4FFFF))
        d.point((x, y + 3), fill=rgb(0x86D2EE))

    # the tower: a round prow, plated walls
    left, bay, right = 1488, 1920, 2040
    for i in range(72):
        a = i / 71
        c = STEEL[1] if a < .14 else STEEL[2] if a < .36 else STEEL[3] if a < .7 else STEEL[4]
        d.line((left - 72 + i, 0, left - 72 + i, 106 + int(11 * math.sin(a * math.pi / 2))), fill=c)
    d.rectangle((left, 0, right, step), fill=STEEL[3])
    d.rectangle((left, 0, left + 4, step), fill=STEEL[4])
    foot = [(left - 72, 92), (left - 94, 108), (left - 84, 118), (left - 30, 122), (left, step), (left - 6, 108), (left - 40, 104)]
    d.polygon(foot, fill=STEEL[2], outline=STEEL[0])
    d.line((left - 88, 108, left - 34, 115, left - 8, 114), fill=STEEL[5])
    d.line((left - 73, 0, left - 73, 92), fill=STEEL[0])
    shadow(o, [(left - 84, 119), (right, 119), (right, 131), (left - 60, 131)])
    d = ImageDraw.Draw(o)
    for x, y0, y1 in ((1680, 0, 66), (1656, 66, step), (1896, 0, step)):
        d.line((x, y0, x, y1), fill=STEEL[1])
        d.line((x + 1, y0, x + 1, y1), fill=STEEL[5])
    d.line((1656, 66, 1680, 66), fill=STEEL[1])
    d.line((left, 14, bay, 14), fill=STEEL[1])
    d.line((left, 15, bay, 15), fill=STEEL[5])
    for x in range(left + 10, bay - 4, 14):
        for y in (7, 113):
            d.rectangle((x, y, x + 1, y + 1), fill=STEEL[1])
            d.point((x, y), fill=STEEL[5])
    for x in (1532, 1730, 1838):
        vents(d, x)
    for x in SHIP_DOORS:
        steel_door(d, x - 22, step, 76)
    for x in (1838,):                                # (a warning below the vents)
        d.rectangle((x - 2, 80, x + 36, 100), fill=STEEL[0])
        d.rectangle((x, 82, x + 34, 98), fill=rgb(0xD8A63C))
        for k in range(-16, 34, 13):
            d.polygon([(min(x + 34, max(x, x + k + at)), y) for at, y in ((0, 98), (6, 98), (22, 82), (16, 82))], fill=STEEL[0])

    # the bay, its shutter down; the red pipes; the tower's round end
    d.rectangle((bay - 2, 20, bay + 94, step), fill=STEEL[0])
    put(o, shutter(), bay, 22)
    d = ImageDraw.Draw(o)
    for x in (bay + 98, bay + 110):
        d.rectangle((x - 1, 0, x + 8, 124), fill=INK)
        for a, c in enumerate((0xF4A0A8, 0xFFD9D2, 0xE8697C, 0xE8697C, 0xE8697C, 0xC04468, 0xC04468, 0x86305E)):
            d.line((x + a, 0, x + a, 123), fill=rgb(c))
        for y in (30, 84):
            d.rectangle((x - 2, y, x + 9, y + 6), fill=INK)
            d.rectangle((x - 1, y + 1, x + 8, y + 5), fill=STEEL[3])
            d.line((x - 1, y + 1, x + 8, y + 1), fill=STEEL[5])
    for i in range(44):
        a = i / 43
        c = STEEL[4] if a < .2 else STEEL[3] if a < .5 else STEEL[2] if a < .82 else STEEL[1]
        d.line((right + i, 0, right + i, step - int(16 * a * a)), fill=c)
    d.line((right + 44, 0, right + 44, step - 17), fill=STEEL[0])
    d.line([(right + i, step - int(16 * (i / 43) ** 2)) for i in range(44)], fill=STEEL[0])
    d.line((left, step, right, step), fill=STEEL[0])

    far = Image.new("RGBA", (1120, 240), (0, 0, 0, 255))
    sky = piece("Animations/BG/Level08/Level08Texture", (1172, 1219, 1172 + 589, 1219 + 288)).crop((0, 0, 589, 110))
    for k, x in enumerate(range(0, far.width, 589)):
        put(far, mirrored(sky) if k % 2 else sky, x, -14)
    sea(far, 46, far.height, rgb(0x3F8FD6), rgb(0x2FA9DC), rgb(0xBDF2F4), 3)
    return o, far, [(0, step), (width, step)], [(240, 120), (width - 240, 120)]


def shutter(high=96):
    """The bay's, so much of it still down"""
    o = clear(94, 96)
    d = ImageDraw.Draw(o)
    d.rectangle((0, 0, 93, 95), fill=rgb(0x1B1730))
    for y in range(0, high - 3, 6):
        d.rectangle((0, y, 93, y + 4), fill=STEEL[3])
        d.line((0, y, 93, y), fill=STEEL[5])
        d.line((0, y + 4, 93, y + 4), fill=STEEL[2])
        d.line((0, y + 5, 93, y + 5), fill=STEEL[0])
    return o


def sea_road(piece):
    """The open sea, going by: the sky, the water far off and the water near, each a picture that comes again"""
    horizon, near, width = 66, 112, 1024
    sky = piece("Animations/BG/Level08/Level08Texture", (1172, 1219, 1172 + 589, 1219 + 288)).crop((0, 0, 589, 110))
    above = clear(1178, 256)
    put(above, sky, 0, horizon - 110)
    put(above, mirrored(sky), 589, horizon - 110)
    above.paste((0, 0, 0, 0), (0, horizon, above.width, 256))
    water = clear(width, 256)
    sea(water, horizon, 256, rgb(0x3F8FD6), rgb(0x2B86CE), rgb(0xBDF2F4), 8)
    d, r = ImageDraw.Draw(water), random.Random(12)
    d.line((0, horizon, width, horizon), fill=rgb(0xCDEFF8))
    for _ in range(46):                              # (crests, near by)
        x, y = r.randrange(width - 60), r.randrange(near + 8, 250)
        w = 14 + (y - near) // 4
        d.line((x, y, x + w, y), fill=rgb(0xF4FFFF))
        d.line((x + 3, y + 1, x + w + 6, y + 1), fill=rgb(0x86D2EE))
        d.line((x + 6, y + 2, x + w + 2, y + 2), fill=rgb(0x2360A8))
    far, close = water.copy(), water.copy()
    far.paste((0, 0, 0, 0), (0, near, width, 256))
    close.paste((0, 0, 0, 0), (0, 0, width, near))
    return above, far, close


def splash(step):
    o = clear(40, 34)
    d = ImageDraw.Draw(o)
    high, wide = ((10, 8), (24, 13), (18, 17), (6, 19))[step]
    for k in range(-3, 4):
        x, top = 20 + k * wide // 3, 31 - int(high * (1 - abs(k) / 4.5))
        d.line((20 + k * 2, 32, x, top), fill=rgb(0x5FB9E6), width=4)
        d.line((20 + k * 2, 32, x, top + 2), fill=rgb(0xF4FFFF), width=2)
        d.rectangle((x - 1, top - 4, x, top - 3), fill=rgb(0xF4FFFF))
    d.ellipse((20 - wide, 29, 20 + wide, 33), outline=rgb(0xBDF2F4))
    return o


def mine(spikes):
    """A floating mine, its spikes in or out"""
    o = clear(34, 34)
    d = ImageDraw.Draw(o)
    reach = 15 if spikes else 12
    for k in range(8):
        a = k * math.pi / 4 + .39
        x, y = 17 + math.cos(a) * reach, 17 + math.sin(a) * reach
        d.line((17, 17, x, y), fill=INK, width=5)
        d.line((17, 17, x, y), fill=STEEL[4], width=2)
    d.ellipse((6, 6, 28, 28), fill=INK)
    d.ellipse((7, 7, 27, 27), fill=rgb(0x5E4A78))
    d.ellipse((8, 8, 23, 21), fill=rgb(0x8A74A6))
    d.ellipse((10, 9, 17, 14), fill=rgb(0xD9CCEC))
    d.rectangle((7, 17, 27, 19), fill=rgb(0xF2C14A))
    d.line((7, 20, 27, 20), fill=rgb(0xA8702E))
    d.ellipse((14, 15, 20, 21), fill=INK)
    d.ellipse((15, 16, 19, 20), fill=rgb(0xFF5A4C if spikes else 0x8E2A3C))
    return o


def blast(step):
    """An explosion, in five pictures"""
    o = clear(84, 84)
    d, r = ImageDraw.Draw(o), random.Random(3)
    size = (13, 23, 29, 30, 26)[step]
    colors = ((0xF0803C, 0xFFC84A, 0xFFF6C8), (0xE0553A, 0xFFB03C, 0xFFF0A8), (0xB4443E, 0xF0803C, 0xFFD25A),
              (0x5A4A62, 0x9C4A44, 0xF0803C), (0x4D4558, 0x6E6478, 0))[step]
    for scale, c in zip((1, .74, .44), colors):
        if c and step < 4:
            d.ellipse((42 - size * .6 * scale, 42 - size * .6 * scale, 42 + size * .6 * scale, 42 + size * .6 * scale), fill=rgb(c))
        for k in range(9):
            a = k * .698 + step * .3
            far, w = size * (.56 + .2 * (k * 5 % 9) / 8) * scale, size * (.34 + .16 * (k * 7 % 9) / 8) * scale
            x, y = 42 + math.cos(a) * far, 42 + math.sin(a) * far * .9
            if c and not (step == 4 and k % 3 == 0):
                d.ellipse((x - w, y - w, x + w, y + w), fill=rgb(c))
    for _ in range(9):
        a, far = r.uniform(0, 6.28), size * r.uniform(1, 1.35)
        x, y = 42 + math.cos(a) * far, 42 + math.sin(a) * far
        d.rectangle((x - 1, y - 1, x + 1, y + 1), fill=rgb(0xFFD25A if step < 3 else 0x5A4A62))
    return o


def far_ship():
    """The battleship, still far off"""
    o = clear(104, 30)
    d = ImageDraw.Draw(o)
    hull, light, dark = STEEL[1], STEEL[2], STEEL[0]
    d.polygon([(0, 19), (103, 19), (97, 28), (9, 28)], fill=hull)
    d.line((0, 19, 103, 19), fill=light)
    d.polygon([(40, 19), (44, 9), (70, 9), (76, 19)], fill=hull)
    d.rectangle((50, 3, 62, 9), fill=hull)
    d.line((44, 9, 70, 9), fill=light)
    d.line((56, 0, 56, 3), fill=dark)
    for x in (20, 86):
        d.polygon([(x - 7, 19), (x - 4, 15), (x + 5, 15), (x + 8, 19)], fill=hull)
        d.line((x - 15, 15, x - 4, 16), fill=dark)
    d.rectangle((48, 12, 66, 13), fill=rgb(0xF2C14A))
    d.line((4, 28, 99, 28), fill=rgb(0xCDEFF8))
    return o


def sea_figures(piece):
    wet = [(4, (splash(k), -20, -31), None) for k in range(4)]
    closed, spiked = mine(False), mine(True)
    at = -17, -34, (12, 30)
    return {
        0x20: (False, wet),
        0x21: (False, [(0, (closed, *at), None)]),                              # a mine comes up
        0x22: (True, [(8, (closed, *at), (0, 2, 7, 12, 30)), (8, (spiked, *at), (0, 2, 7, 15, 30))]),
        0x23: (False, [(4, (blast(k), -42, -60), None) for k in range(5)]),
        0x24: (False, [(0, (far_ship(), -52, -28), None)]),
        # the divers', whose pictures are Shredder's Revenge's
        0x28: (False, [(18, None, (0, 20, 7, 14, 40))]),
        0x29: (False, [(0, None, (0, 20, 7, 16, 40))]),
        0x2A: (False, nothing(0)),
    }


def dome(step, lit=False):
    """A gun turret out of the deck's upper ledge: how far it's up, of three"""
    o = clear(68, 30)
    d = ImageDraw.Draw(o)
    d.polygon([(0, 22), (8, 15), (59, 15), (67, 22), (59, 29), (8, 29)], fill=STEEL[0])
    d.polygon([(4, 22), (10, 17), (57, 17), (63, 22), (57, 27), (10, 27)], fill=rgb(0x17142A))
    if step == 0:
        d.polygon([(6, 22), (11, 18), (56, 18), (61, 22)], fill=STEEL[2])
        return o
    top = (0, 12, 1)[step]
    d.polygon([(5, 23), (13, top + 5), (24, top), (43, top), (54, top + 5), (62, 23), (55, 27), (12, 27)], fill=RED[0], outline=INK)
    d.polygon([(24, top + 1), (43, top + 1), (46, 26), (21, 26)], fill=RED[1])
    d.polygon([(14, top + 6), (23, top + 2), (20, 25), (9, 23)], fill=rgb(0xA83050))
    d.line((25, top + 1, 42, top + 1), fill=RED[2], width=2)
    d.line((14, top + 6, 23, top + 2), fill=RED[2])
    if step == 2:
        for x, y, r in ((33, 14, 7), (15, 16, 5), (52, 16, 5)):
            d.ellipse((x - r, y - r, x + r, y + r), fill=INK)
            d.ellipse((x - r + 1, y - r + 1, x + r - 1, y + r - 1), outline=STEEL[3])
            d.ellipse((x - r + 3, y - r + 3, x + r - 3, y + r - 3), fill=rgb(0xFFC84A if lit else 0x0E0B1C))
    return o


def deck_gun(step, fires=False):
    """The gun under a trapdoor in the deck: shut, half up, up. It looks left"""
    o = clear(66, 46)
    d = ImageDraw.Draw(o)
    d.polygon([(18, 32), (54, 32), (63, 44), (27, 44)], fill=STEEL[0])
    d.polygon([(21, 34), (53, 34), (59, 42), (29, 42)], fill=rgb(0x17142A if step else 0x74769A))
    if not step:
        return o
    up = (0, 9, 19)[step]
    d.rectangle((37, 40 - up, 44, 39), fill=STEEL[1], outline=INK)
    d.line((39, 40 - up, 39, 38), fill=STEEL[4])
    top = 32 - up
    d.polygon([(18, top + 3), (24, top - 4), (54, top - 4), (58, top + 2), (54, top + 9), (24, top + 9)], fill=RED[1], outline=INK)
    d.line((25, top - 3, 53, top - 3), fill=RED[2], width=2)
    d.polygon([(25, top + 5), (54, top + 5), (53, top + 8), (25, top + 8)], fill=RED[0])
    for y in (top - 1, top + 4):
        d.rectangle((7, y, 22, y + 3), fill=STEEL[2], outline=INK)
        d.line((8, y + 1, 21, y + 1), fill=STEEL[5])
    if fires:
        for size, c in ((7, 0xFF9A3C), (4, 0xFFF0A8)):
            d.polygon([(7, top + 3 - size), (10, top + 3), (7, top + 3 + size), (7 - size, top + 3)], fill=rgb(c))
    return o


def red_hatch(open_):
    """A red hatch's lid up, what's under it dark"""
    o = clear(56, 50)
    d = ImageDraw.Draw(o)
    d.ellipse((3, 30, 53, 49), fill=STEEL[0])
    d.ellipse((5, 32, 51, 48), fill=rgb(0x0E0B1C))
    d.arc((5, 32, 51, 48), 20, 160, fill=STEEL[4])
    d.line((18, 35, 18, 46), fill=STEEL[2])
    d.line((36, 35, 36, 46), fill=STEEL[2])
    for y in (37, 41, 45):
        d.line((18, y, 36, y), fill=STEEL[2])
    high = 30 if open_ else 15
    d.ellipse((5, 36 - high, 51, 37), fill=INK)
    d.ellipse((7, 37 - high, 49, 36), fill=RED[0])
    d.ellipse((11, 39 - high, 45, 34), outline=RED[1], width=2)
    return o


def open_door(step):
    """A tower door sliding up out of the way"""
    o = clear(48, 80)
    d = ImageDraw.Draw(o)
    d.rounded_rectangle((0, 0, 47, 79), 6, fill=STEEL[0])
    d.rounded_rectangle((2, 2, 45, 79), 5, fill=rgb(0x120E22))
    d.polygon([(2, 79), (45, 79), (38, 66), (10, 66)], fill=rgb(0x2C2946))
    d.line((10, 20, 10, 66), fill=rgb(0x2C2946))
    d.line((38, 20, 38, 66), fill=rgb(0x2C2946))
    if step == 0:
        d.rounded_rectangle((3, 2, 44, 38), 4, fill=STEEL[3])
        d.line((4, 38, 43, 38), fill=STEEL[5])
    return o


def rolled(wall, high):
    """The bay's shutter, so much of it down, and the wall above it: both before whoever's behind"""
    o = clear(98, 118)
    o.paste(wall, (0, 0))
    if high:
        o.alpha_composite(shutter().crop((0, 96 - high, 94, 96)), (2, 22))
    d = ImageDraw.Draw(o)
    d.rectangle((2, 20 + high, 95, 23 + high), fill=STEEL[1])
    d.line((2, 20 + high, 95, 20 + high), fill=STEEL[5])
    return o


def bay_inside():
    o = clear(98, 98)
    d = ImageDraw.Draw(o)
    d.rectangle((0, 0, 97, 97), fill=rgb(0x120E22))
    d.polygon([(2, 97), (95, 97), (80, 80), (17, 80)], fill=rgb(0x332F50))
    for x in (17, 80):
        d.line((x, 8, x, 80), fill=rgb(0x2C2946))
    d.ellipse((38, 4, 59, 10), fill=rgb(0x8A7A4A))
    return o


def pipe(angle, length=78):
    """What Groundchuck pulls off the wall, leaning so; its middle is the picture's"""
    size = length + 14
    o, d = clear(size, size), None
    d = ImageDraw.Draw(o)
    c, s, m = math.cos(math.radians(angle)), math.sin(math.radians(angle)), size / 2
    for wide, color in ((11, INK), (9, rgb(0x86305E)), (7, rgb(0xC04468)), (5, rgb(0xE8697C)), (2, rgb(0xFFD9D2))):
        half, k = length / 2 - (0 if wide == 11 else 2), -2 if wide == 2 else -1 if wide == 5 else 0
        x, y = m + s * k, m + c * k
        d.line((x - c * half, y + s * half, x + c * half, y - s * half), fill=color, width=wide)
    for at in (-.28, .3):                            # (its rings)
        x, y = m + c * length * at, m - s * length * at
        d.line((x - s * 6, y - c * 6, x + s * 6, y + c * 6), fill=INK, width=7)
        d.line((x - s * 5, y - c * 5, x + s * 5, y + c * 5), fill=STEEL[3], width=4)
    return o


def swung():
    """It brought round before him, with what the eye sees of its way"""
    o = clear(150, 96)
    d = ImageDraw.Draw(o)
    for k, c in enumerate((0xFFD9D2, 0xFFFFFF, 0xFFC0C8)):
        d.arc((6 + k * 5, 4 + k * 4, 132 - k * 3, 92 - k * 5), 150, 285, fill=rgb(c), width=3)
    i = pipe(188, 88)
    put(o, i, 2, 46 - i.height // 2)
    return o


def torn(wall):
    """The wall where the second pipe was: its two ends, bent"""
    o = clear(14, 84)
    o.paste(wall, (0, 0))
    d = ImageDraw.Draw(o)
    for y, k in ((0, 1), (83, -1)):
        d.rectangle((2, min(y, y + 9 * k), 11, max(y, y + 9 * k)), fill=INK)
        for a, c in enumerate((0xF4A0A8, 0xFFD9D2, 0xE8697C, 0xE8697C, 0xC04468, 0xC04468, 0x86305E, 0x86305E)):
            d.line((3 + a, y, 3 + a, y + (8 - a % 3 * 2) * k), fill=rgb(c))
    return o


def ship_figures(piece):
    whole = ship(piece)[0]
    bay = 1920
    above = whole.crop((bay - 2, 0, bay + 96, 22))
    beside = whole.crop((bay + 74 + 46, 24, bay + 74 + 46 + 1, 24 + 84)).resize((14, 84), Image.Resampling.NEAREST)
    down = [rolled(above, h) for h in range(96, 0, -8)] + [rolled(above, 6)]
    at = lambda i, x, y, *hit: (i, x, y, *hit)
    ball = []
    for k in range(2):
        o = clear(20, 20)
        d = ImageDraw.Draw(o)
        for r, c in ((9 - k, 0xF0803C), (7, 0xFFC84A), (4 + k, 0xFFF6C8)):
            d.ellipse((10 - r, 10 - r, 9 + r, 9 + r), fill=rgb(c))
        ball.append(o)
    shot = clear(18, 7)
    d = ImageDraw.Draw(shot)
    d.rounded_rectangle((0, 0, 17, 6), 3, fill=rgb(0xF0803C))
    d.rounded_rectangle((1, 1, 13, 5), 2, fill=rgb(0xFFF0A8))
    held, low, high_, wide = pipe(112), pipe(165), pipe(62), swung()
    placed = lambda i, x, y: (i, x - i.width // 2, y - i.height // 2)
    gun = lambda step, fires=False: (deck_gun(step, fires), -40, -40, (24, 40))
    turret = lambda step, lit=False: (dome(step, lit), -34, -28, (30, 28))
    door = lambda step: (open_door(step), -24, -79)
    lid = lambda up: (red_hatch(up), -28, -40)
    return {
        0x23: (False, [(4, (blast(k), -42, -60), None) for k in range(5)]),
        0x30: (False, [(11, turret(0), None), (11, turret(1), None), (1, turret(2), None)]),
        0x31: (False, [(0, turret(2), None)]),
        0x32: (False, [(8, turret(2, True), None), (1, turret(2), None)]),
        0x33: (True, [(5, (ball[0], -10, -10), (0, -6, 8, 8, 14)), (5, (ball[1], -10, -10), (0, -6, 8, 8, 14))]),
        0x34: (False, [(0, (deck_gun(0), -40, 6), None)]),
        0x35: (False, [(7, gun(1), None), (6, gun(2), None)]),
        0x36: (False, [(5, gun(2, True), None), (1, gun(2), None)]),
        0x37: (False, [(9, gun(1), None)]),
        0x38: (False, [(0, (shot, -9, -3), (0, -4, 6, 9, 10))]),
        0x39: (False, [(6, lid(False), None), (1, lid(True), None)]),
        0x3A: (False, [(8, lid(False), None)]),
        0x3B: (False, [(6, door(0), None), (1, door(1), None)]),
        0x3C: (False, [(6, door(0), None)]),
        0x3D: (False, [(0, (bay_inside(), -49, -88), None)]),
        0x3E: (False, [(12, (i, -49, -119), None) for i in down]),               # the shutter up
        0x3F: (False, [(12, (i, -49, -119), None) for i in reversed(down)]),     # and down
        0x40: (False, [(0, (torn(beside), -7, -84), None)]),
        0x41: (False, [(0, placed(held, -32, -66), None)]),                      # the pipe on his shoulder
        0x42: (False, [(0, placed(low, 50, -42), None)]),                        # ...as he charges
        0x43: (False, [(9, placed(high_, 8, -104), None), (4, (wide, -112, -98), (-58, 24, 14, 46, 44)),
                       (5, placed(pipe(200), -62, -42), (-56, 20, 14, 40, 40)), (8, placed(pipe(200), -62, -38), None)]),
        # Groundchuck's, whose pictures are Shredder's Revenge's
        0x50: (False, nothing(0)),                # stands
        0x51: (True, nothing(50)),                # walks
        0x52: (False, nothing(26)),               # about to charge
        0x53: (True, [(25, None, (-26, 10, 12, 30, 60))]),
        0x54: (False, nothing(30)),               # stops, out of breath
        0x55: (False, nothing(26)),               # swings the pipe
        0x56: (False, nothing(16)),               # hit
        0x57: (False, nothing(30)),               # falls
        0x58: (False, nothing(60)),               # lies there
        0x59: (False, nothing(40)),               # pulls at the pipe
    }
