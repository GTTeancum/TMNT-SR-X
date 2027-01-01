"""The Manhattan Project's figures from level 3 on: what's in its places, who and what Shredder's Revenge has no picture of, and
how long its own animations last there and where they hit. Under manhattan.h's names, which are read from it.

Each: whether it starts again, and its steps (manhattan_art.figures): frames (0: it stays), picture, attack."""
import math
import random
import re
from pathlib import Path

from PIL import Image, ImageDraw

from manhattan_art import INK, LETTERS, STEEL, clear, put, rgb, sea_figures, shutter, words

HERE = Path(__file__).resolve().parent
RED = [rgb(c) for c in (0x7D2347, 0xC8404F, 0xF08A6C)]
GLASS = [rgb(c) for c in (0x1B3A54, 0x2F6C8C, 0x58C7DC, 0xD5FBF8)]
GOLD = [rgb(c) for c in (0x8A4A2C, 0xE89A3C, 0xFFD25A, 0xFFF6C8)]
DARK = rgb(0x1B1730)
DOOR_W, DOOR_H = 52, 84


def keys():
    """manhattan.h's names and numbers"""
    text = (HERE / "manhattan.h").read_text(encoding="utf-8")
    body = re.sub(r"//.*", "", re.search(r"FIGURES = (0x[0-9A-Fa-f]+),(.*?)\}", text, re.S)[0])
    first = int(re.search(r"0x[0-9A-Fa-f]+", body)[0], 16)
    return {n: first + 1 + i for i, n in enumerate(re.findall(r"\b[FGS]_\w+", body))}


def drawn(w, h):
    o = clear(w, h)
    return o, ImageDraw.Draw(o)


def foot(o):
    """A picture by where it stands, and how large it is to a blow"""
    return o, -(o.width // 2), -o.height, (o.width * 2 // 5, o.height)


def mid(o):
    return o, -(o.width // 2), -(o.height // 2), (o.width * 2 // 5, o.height // 2)


def still(p, attack=None):
    return False, [(0, p, attack)]


def loop(pictures, frames=5, attack=None):
    return True, [(frames, p, attack) for p in pictures]


def once(pictures, frames=4, attack=None, stays=False):
    steps = [(frames, p, attack) for p in pictures]
    return False, steps[:-1] + [(0, pictures[-1], attack)] if stays else steps


def hit(half, high, up=0, across=0, depth=10):
    return across, up, depth, half, high


def globe(d, cx, cy, r, dark, mid_, light, spot=None):
    """A ball, lit from the upper left"""
    d.ellipse((cx - r, cy - r, cx + r, cy + r), fill=INK)
    d.ellipse((cx - r + 1, cy - r + 1, cx + r - 1, cy + r - 1), fill=dark)
    d.ellipse((cx - r + 1, cy - r + 1, cx + r * .62, cy + r * .62), fill=mid_)
    d.ellipse((cx - r * .74, cy - r * .74, cx + r * .2, cy + r * .1), fill=light)
    if spot:
        d.ellipse((cx - r * .55, cy - r * .6, cx - r * .2, cy - r * .32), fill=spot)


# ---- What's carried and thrown

def iron(turn):
    o, d = drawn(28, 28)
    globe(d, 13, 13, 13, STEEL[0], STEEL[1], STEEL[2], STEEL[5])
    if turn is not None:
        a = turn * math.pi / 4
        for k in (0, math.pi):
            x, y = 13 + math.cos(a + k) * 8, 13 + math.sin(a + k) * 8
            d.rectangle((x - 2, y - 2, x + 1, y + 1), fill=STEEL[4], outline=INK)
    return o


def weight():
    o, d = drawn(40, 32)
    d.rectangle((15, 0, 24, 7), fill=STEEL[2], outline=INK)
    d.rectangle((18, 3, 21, 6), fill=INK)
    d.polygon([(8, 6), (31, 6), (39, 31), (0, 31)], fill=STEEL[1], outline=INK)
    d.polygon([(9, 7), (14, 7), (7, 30), (2, 30)], fill=STEEL[3])
    d.line((9, 7, 30, 7), fill=STEEL[4])
    LETTERS.setdefault("1", "010110010010111")
    LETTERS.setdefault("6", "011100111101111")
    LETTERS.setdefault("T", "111010010010010")
    words(d, 10, 13, "16T", 2, STEEL[5])
    return o


def drum(turn=0):
    o, d = drawn(44, 26)
    d.rounded_rectangle((0, 0, 43, 25), 5, fill=INK)
    d.rounded_rectangle((1, 1, 42, 24), 4, fill=RED[1])
    d.rectangle((3, 3, 40, 7), fill=RED[2])
    d.rectangle((2, 18, 41, 23), fill=RED[0])
    for x in (12, 30):
        d.rectangle((x, 1, x + 2, 24), fill=RED[0])
        d.line((x, 1, x, 24), fill=RED[2])
    y = 5 + turn * 5
    d.rectangle((17, y, 26, min(22, y + 5)), fill=GOLD[2])
    return o


def lid(high):
    o, d = drawn(46, 2 * high + 3)
    d.ellipse((0, 0, 45, 2 * high + 2), fill=INK)
    d.ellipse((1, 1, 44, 2 * high), fill=STEEL[2])
    d.ellipse((3, 1, 40, max(2, 2 * high - 2)), fill=STEEL[3])
    for k in range(-1, 2):
        d.line((12 - abs(k) * 2, high + k * high * .5, 33 + abs(k) * 2, high + k * high * .5), fill=STEEL[1])
    d.arc((1, 1, 44, 2 * high), 190, 320, fill=STEEL[5])
    return o


def big_ball(turn):
    o, d = drawn(57, 57)
    c = 28
    globe(d, c, c, 28, rgb(0xA83A54), rgb(0xE0566A), rgb(0xF27E82))
    a = turn * math.pi / 9
    for k in range(3):
        p = a + k * 2 * math.pi / 3
        pts = [(c + math.cos(p + s) * q, c + math.sin(p + s) * q) for s, q in ((-.28, 27), (.28, 27), (.1, 6), (-.1, 6))]
        d.polygon(pts, fill=rgb(0xF4EBD6))
        d.line([pts[1], pts[2]], fill=rgb(0xC9B7A8), width=2)
    d.ellipse((c - 9, c - 9, c + 9, c + 9), fill=INK)
    d.ellipse((c - 8, c - 8, c + 8, c + 8), fill=GOLD[1])
    d.ellipse((c - 7, c - 7, c + 3, c + 3), fill=GOLD[2])
    d.ellipse((0, 0, 56, 56), outline=INK)
    d.arc((3, 3, 53, 53), 200, 260, fill=rgb(0xFFF4EC), width=2)
    return o


def egg(step):
    o, d = drawn(40, 34)
    d.ellipse((4, 2, 35, 33), fill=INK)
    d.ellipse((5, 3, 34, 32), fill=STEEL[3])
    d.ellipse((6, 4, 27, 24), fill=STEEL[4])
    d.ellipse((9, 6, 17, 13), fill=STEEL[5])
    d.line((5, 19, 34, 19), fill=STEEL[1])
    d.ellipse((16, 15, 23, 22), fill=INK)
    d.ellipse((17, 16, 22, 21), fill=rgb(0xFF5A4C if step != 1 else 0xFFD25A))
    if step > 0:
        d.line((10, 4 + 2, 14, 12, 11, 18), fill=INK)
        d.line((27, 5, 24, 11, 29, 17), fill=INK)
    if step > 1:                    # open, its top off to both sides
        d.rectangle((0, 0, 39, 18), fill=(0, 0, 0, 0))
        d.ellipse((6, 15, 33, 23), fill=INK)
        for x, s in ((0, 1), (30, -1)):
            d.polygon([(x, 20), (x + 9, 20), (x + 4 + s * 3, 8), (x + 1, 10)], fill=STEEL[3], outline=INK)
    return o


def robot(turn, looks=False):
    o, d = drawn(42, 42)
    globe(d, 20, 20, 20, rgb(0x4A4A74), rgb(0x7E83B0), rgb(0xAFB6D6), rgb(0xF0F4FF))
    if looks:
        d.rectangle((3, 14, 32, 25), fill=INK)
        for x in (5, 18):
            d.ellipse((x, 14, x + 11, 25), fill=rgb(0xFFD25A))
            d.ellipse((x + 1, 17, x + 6, 22), fill=rgb(0xD83A3A))
        d.line((8, 31, 27, 31), fill=INK, width=2)
    else:
        a = turn * math.pi / 4
        d.line((20 - math.cos(a) * 18, 20 - math.sin(a) * 18, 20 + math.cos(a) * 18, 20 + math.sin(a) * 18), fill=INK, width=3)
        for k in (1, 3):
            x, y = 20 + math.cos(a + k * math.pi / 2) * 11, 20 + math.sin(a + k * math.pi / 2) * 11
            d.ellipse((x - 4, y - 4, x + 4, y + 4), fill=STEEL[0], outline=INK)
            d.rectangle((x - 1, y - 1, x + 1, y + 1), fill=rgb(0xFF5A4C))
    return o


def spikes(turn):
    o, d = drawn(44, 44)
    for k in range(10):
        a = k * math.pi / 5 + turn * math.pi / 15
        tip = 22 + math.cos(a) * 21, 22 + math.sin(a) * 21
        side = [(22 + math.cos(a + s) * 12, 22 + math.sin(a + s) * 12) for s in (-.3, .3)]
        d.polygon([tip, *side], fill=STEEL[4] if k % 2 else STEEL[5], outline=INK)
    globe(d, 22, 22, 13, RED[0], RED[1], RED[2], rgb(0xFFE2D0))
    return o


def drone(step):
    o, d = drawn(46, 36)
    y = 2 if step else 8
    for s in (-1, 1):
        d.polygon([(23 + s * 9, 15), (23 + s * 22, y), (23 + s * 20, y + 7), (23 + s * 10, 21)], fill=STEEL[3], outline=INK)
        d.line((23 + s * 11, 15, 23 + s * 20, y + 2), fill=STEEL[5])
    globe(d, 23, 20, 13, rgb(0x3F4470), rgb(0x6A74A8), rgb(0x95A2CC))
    d.ellipse((11, 13, 26, 28), fill=INK)
    d.ellipse((12, 14, 25, 27), fill=rgb(0xF4F0E0))
    d.ellipse((13, 17, 21, 25), fill=rgb(0xD83A3A))
    d.rectangle((15, 19, 18, 22), fill=INK)
    d.rectangle((14, 18, 15, 19), fill=rgb(0xFFFFFF))
    for x in (17, 27):
        d.line((x, 32, x - 1, 35), fill=INK, width=2)
    return o


def disc(step):
    o, d = drawn(50, 22)
    d.ellipse((0, 0, 49, 13), fill=INK)
    d.ellipse((1, 1, 48, 12), fill=rgb(0x8E5AC0))
    d.ellipse((4, 1, 44, 8), fill=rgb(0xC79AE8))
    d.ellipse((12, 2, 36, 7), fill=rgb(0x54367E))
    for x in (12, 24, 36):
        n = 7 if (x // 12 + step) % 2 else 4
        d.polygon([(x - 4, 12), (x + 4, 12), (x, 13 + n)], fill=GOLD[1])
        d.line((x, 12, x, 11 + n), fill=GOLD[3])
    return o


def bolt_line(d, points, colors, widths):
    for c, w in zip(colors, widths):
        d.line(points, fill=rgb(c), width=w)


def crackle(r, x0, y0, x1, y1, n, rough):
    return [(x0 + (x1 - x0) * k / n + (r.randint(-rough, rough) if 0 < k < n else 0),
             y0 + (y1 - y0) * k / n + (r.randint(-rough, rough) if 0 < k < n else 0)) for k in range(n + 1)]


def beam(step):
    o, d = drawn(48, 58)
    bolt_line(d, crackle(random.Random(step), 6, 6, 42, 52, 7, 4), (0x5A3CC8, 0x8FD8FF, 0xFFFFFF), (6, 4, 1))
    for x, y in ((6, 6), (42, 52)):
        d.ellipse((x - 5, y - 5, x + 5, y + 5), fill=rgb(0x8FD8FF))
        d.ellipse((x - 2, y - 2, x + 2, y + 2), fill=rgb(0xFFFFFF))
    return o


def barrel(turn):
    """On its side, its round end to us"""
    o, d = drawn(40, 40)
    globe(d, 19, 19, 19, rgb(0x6A3A2C), rgb(0xA8643A), rgb(0xC98A4C))
    a = turn * math.pi / 8
    for k in range(-2, 3):
        x, y = math.cos(a + math.pi / 2) * k * 6, math.sin(a + math.pi / 2) * k * 6
        n = math.sqrt(max(0, 15 * 15 - (k * 6) ** 2))
        d.line((19 + x - math.cos(a) * n, 19 + y - math.sin(a) * n, 19 + x + math.cos(a) * n, 19 + y + math.sin(a) * n), fill=rgb(0x6A3A2C))
    d.ellipse((2, 2, 36, 36), outline=STEEL[2], width=3)
    d.arc((2, 2, 36, 36), 180, 280, fill=STEEL[4], width=2)
    d.ellipse((0, 0, 38, 38), outline=INK)
    return o


def log():
    o, d = drawn(116, 22)
    d.rounded_rectangle((0, 0, 115, 21), 8, fill=INK)
    d.rounded_rectangle((1, 1, 114, 20), 7, fill=rgb(0xA8643A))
    d.rectangle((8, 3, 108, 6), fill=rgb(0xD9A066))
    d.rectangle((8, 15, 108, 19), fill=rgb(0x6A3A2C))
    for x, y, n in ((30, 9, 20), (58, 12, 30), (80, 9, 18), (22, 13, 14)):
        d.line((x, y, x + n, y), fill=rgb(0x7D4A30))
    d.ellipse((1, 2, 17, 19), fill=rgb(0xE8C08A), outline=INK)
    d.ellipse((5, 6, 13, 15), outline=rgb(0xA8643A))
    for x in (34, 92):
        d.rectangle((x, 0, x + 5, 21), fill=STEEL[2], outline=INK)
        d.line((x + 1, 1, x + 1, 20), fill=STEEL[5])
    return o


def rock(size, seed, colors=(0x5F5A74, 0x92949F, 0xCFC9BE)):
    o, d = drawn(size, size)
    r, c = random.Random(seed), (size - 1) / 2
    p = [(c + math.cos(k * .785) * c * r.uniform(.78, 1), c + math.sin(k * .785) * c * r.uniform(.78, 1)) for k in range(8)]
    d.polygon(p, fill=rgb(colors[1]), outline=INK)
    q = [(c + (x - c) * .62 - size * .09, c + (y - c) * .56 - size * .12) for x, y in p]
    d.polygon(q, fill=rgb(colors[2]))
    d.line([p[0], p[1], p[2]], fill=rgb(colors[0]), width=2)
    return o


def breaks(step):
    o, d = drawn(84, 60)
    r = random.Random(5)
    for k in range(10):
        a, far, n = r.uniform(3.4, 6), (10, 22, 33, 40)[step] * r.uniform(.6, 1), r.randint(3, 7) - step
        x, y = 42 + math.cos(a) * far, 52 + math.sin(a) * far * (1, 1, .9, .55)[step]
        if n > 0:
            d.rectangle((x - n // 2, y - n // 2, x + n // 2 + 1, y + n // 2 + 1), fill=rgb((0x92949F, 0xCFC9BE)[k % 2]), outline=INK)
    for k in range(5):
        x, n = 42 + (k - 2) * (9 + step * 4), (6, 8, 6, 3)[step]
        d.ellipse((x - n, 54 - n, x + n, 56), fill=rgb(0xD8D2CC if k % 2 else 0xB8B2B4))
    return o


def smoke(step):
    o, d = drawn(72, 60)
    r, n = random.Random(8), (10, 14, 13, 8)[step]
    for k in range(7):
        x, y = 36 + math.cos(k * .9) * (8 + step * 5), 34 + math.sin(k * .9) * (6 + step * 4) - step * 3
        m = n - r.randint(0, 5)
        d.ellipse((x - m, y - m, x + m, y + m), fill=rgb((0xF4F0EE, 0xD8D2D8, 0xB4AEC0)[(k + step) % 3]))
    return o


# ---- What's large

def copter(step):
    """The Foot's helicopter, facing left"""
    o, d = drawn(232, 96)
    dark, mid_, light = rgb(0x3A2A5E), rgb(0x6A4A98), rgb(0x9A7AC8)
    d.polygon([(118, 40), (214, 30), (222, 12), (231, 12), (226, 44), (126, 64)], fill=mid_, outline=INK)
    d.line((122, 42, 214, 32), fill=light, width=2)
    d.ellipse((16, 24, 148, 82), fill=INK)
    d.ellipse((17, 25, 147, 81), fill=mid_)
    d.chord((17, 25, 147, 81), 20, 160, fill=dark)
    d.arc((19, 27, 145, 79), 200, 320, fill=light, width=3)
    d.chord((18, 27, 92, 78), 120, 272, fill=INK)
    d.chord((20, 29, 90, 74), 124, 270, fill=GLASS[1])
    d.line((28, 50, 48, 33), fill=GLASS[3], width=3)
    d.rectangle((76, 36, 116, 72), fill=DARK, outline=INK)
    d.line((76, 72, 116, 72), fill=STEEL[4], width=2)
    d.ellipse((122, 44, 136, 58), fill=RED[1], outline=INK)
    for x in (50, 112):
        d.line((x, 78, x - 4, 91), fill=INK, width=3)
    d.line((22, 91, 138, 91), fill=INK, width=4)
    d.line((22, 90, 138, 90), fill=STEEL[3], width=2)
    d.rectangle((80, 12, 90, 27), fill=STEEL[2], outline=INK)
    reach = (112, 60, 88)[step]
    d.line((85 - min(85, reach), 9, 85 + reach, 9), fill=INK, width=4)
    d.line((85 - min(85, reach), 8, 85 + reach, 8), fill=STEEL[4], width=2)
    a = step * 1.05
    for k in (0, math.pi):
        d.line((226, 16, 226 + math.cos(a + k) * 5, 16 + math.sin(a + k) * 15), fill=STEEL[5], width=2)
    return o


def train():
    """One car: two doors, three windows"""
    w, h = 300, 116
    o, d = drawn(w, h)
    d.rounded_rectangle((0, 0, w - 1, h - 9), 7, fill=INK)
    d.rounded_rectangle((1, 1, w - 2, h - 10), 6, fill=STEEL[3])
    d.rectangle((4, 2, w - 5, 9), fill=STEEL[5])
    d.rectangle((1, 10, w - 2, 12), fill=STEEL[1])
    for y in (74, 80, 86, 92):
        d.line((2, y, w - 3, y), fill=STEEL[2])
        d.line((2, y + 1, w - 3, y + 1), fill=STEEL[5])
    d.rectangle((1, 64, w - 2, 70), fill=RED[1])
    d.line((1, 64, w - 2, 64), fill=RED[2])
    for x in (10, 118, 236):
        d.rounded_rectangle((x, 20, x + 54 - (x == 118) * -10, 56), 4, fill=INK)
        d.rounded_rectangle((x + 2, 22, x + 52 + (x == 118) * 10, 54), 3, fill=GLASS[1])
        d.polygon([(x + 6, 52), (x + 26, 23), (x + 38, 23), (x + 18, 52)], fill=GLASS[2])
    for x in (76, 224):
        d.rectangle((x - 21, 16, x + 1 + 20, h - 10), fill=INK)
        for k in (-20, 1):
            d.rectangle((x + k, 18, x + k + 19, h - 11), fill=STEEL[4])
            d.rectangle((x + k + 4, 24, x + k + 15, 56), fill=GLASS[1], outline=INK)
            d.line((x + k + 6, 50, x + k + 13, 28), fill=GLASS[3])
            d.line((x + k, 18, x + k, h - 11), fill=STEEL[5])
    d.rectangle((0, h - 9, w - 1, h - 1), fill=DARK)
    for x in (34, 60, 240, 266):
        d.ellipse((x - 8, h - 15, x + 8, h - 1), fill=STEEL[1], outline=INK)
    return o


def girders():
    w, h = 496, 120
    o, d = drawn(w, h)
    for x in (26, 250, 462):
        d.rectangle((x - 9, 0, x + 9, h), fill=rgb(0x4A2848))
        d.line((x - 9, 0, x - 9, h), fill=rgb(0x9C5468), width=2)
        d.line((x + 9, 0, x + 9, h), fill=INK)
    for a, b in ((26, 250), (250, 462)):
        d.line((a, 16, b, h - 2), fill=INK, width=9)
        d.line((a, 16, b, h - 2), fill=rgb(0x643454), width=6)
    d.rectangle((0, 0, w, 16), fill=rgb(0x5A2E4E), outline=INK)
    d.line((0, 1, w, 1), fill=rgb(0xB8647A), width=2)
    for x in range(8, w, 18):
        d.point((x, 8), fill=rgb(0xE08A8A))
    return o


def cart(step=0):
    o, d = drawn(88, 46)
    d.polygon([(2, 2), (85, 2), (77, 32), (10, 32)], fill=rgb(0x8A5236), outline=INK)
    for y in (10, 18, 26):
        d.line((4 + y // 4, y, 83 - y // 4, y), fill=rgb(0x5A3028))
        d.line((4 + y // 4, y - 6, 83 - y // 4, y - 6), fill=rgb(0xB87848))
    for x in (18, 62):
        d.polygon([(x, 2), (x + 7, 2), (x + 7, 32), (x, 32)], fill=STEEL[2], outline=INK)
        d.line((x + 1, 3, x + 1, 31), fill=STEEL[4])
    d.rectangle((0, 0, 87, 4), fill=STEEL[3], outline=INK)
    d.line((1, 1, 86, 1), fill=STEEL[5])
    for x in (22, 64):
        d.ellipse((x - 10, 25, x + 10, 45), fill=INK)
        d.ellipse((x - 8, 27, x + 8, 43), fill=STEEL[2])
        a = step * math.pi / 4
        for k in range(2):
            p = a + k * math.pi / 2
            d.line((x - math.cos(p) * 7, 35 - math.sin(p) * 7, x + math.cos(p) * 7, 35 + math.sin(p) * 7), fill=STEEL[0], width=2)
        d.ellipse((x - 2, 33, x + 2, 37), fill=STEEL[5])
    return o


def jaws(wide):
    """Mother Mouser: the machine a Foot Soldier sits in, all mouth"""
    o, d = drawn(96, 70)
    for x, lean in ((34, -4), (62, 5)):                 # legs
        d.line((x, 46, x + lean, 62), fill=INK, width=11)
        d.line((x, 46, x + lean, 62), fill=STEEL[3], width=7)
        d.polygon([(x + lean - 15, 69), (x + lean + 9, 69), (x + lean + 7, 59), (x + lean - 9, 59)], fill=STEEL[4], outline=INK)
        d.line((x + lean - 8, 61, x + lean + 5, 61), fill=STEEL[5])
    d.ellipse((24, 22, 84, 56), fill=INK)                 # where he sits
    d.ellipse((25, 23, 83, 55), fill=STEEL[2])
    d.ellipse((27, 23, 76, 44), fill=STEEL[4])
    d.ellipse((34, 20, 76, 33), fill=INK)
    d.ellipse((36, 22, 74, 31), fill=rgb(0x4B30A0))
    gape = 13 if wide else 2
    low = [(4, 40 + gape), (44, 36 + gape // 2), (52, 50), (38, 57), (12, 50 + gape // 2)]
    top = [(0, 36 - gape), (10, 16 - gape // 2), (38, 12), (54, 24), (50, 40)]
    d.polygon([(8, 36), (46, 30), (48, 48), (12, 46)], fill=rgb(0x5A1838))
    for p, c in ((low, STEEL[3]), (top, STEEL[4])):
        d.polygon(p, fill=c, outline=INK)
    for k in range(5):
        x = 4 + k * 9
        y = 36 - gape + k * (4 + gape) // 5
        d.polygon([(x, y), (x + 8, y + 1), (x + 4, y + 8)], fill=rgb(0xFFFFFF), outline=INK)
        y = 40 + gape - k * (4 + gape // 2) // 5
        d.polygon([(x + 3, y), (x + 11, y - 1), (x + 7, y - 7)], fill=rgb(0xFFFFFF), outline=INK)
    d.ellipse((16, 15 - gape // 2, 28, 26 - gape // 2), fill=INK)
    d.ellipse((17, 16 - gape // 2, 27, 25 - gape // 2), fill=rgb(0xFF5A4C))
    d.rectangle((19, 18 - gape // 2, 21, 20 - gape // 2), fill=rgb(0xFFE2D0))
    d.line((12, 15 - gape // 2, 36, 12), fill=STEEL[5], width=2)
    return o


def snout(step):
    """Leatherhead on his way, what there is over the water"""
    o, d = drawn(96, 34)
    dark, mid_, light = rgb(0x205000), rgb(0x38A81C), rgb(0x8CE860)
    y = step
    d.polygon([(6, 24 + y), (10, 17 + y), (40, 13 + y), (48, 4 + y), (60, 3 + y), (67, 12 + y), (88, 17 + y), (92, 26 + y)], fill=mid_, outline=INK)
    d.line((12, 18 + y, 40, 14 + y), fill=light, width=2)
    d.ellipse((47, 3 + y, 59, 13 + y), fill=rgb(0xF4E6A0), outline=INK)
    d.rectangle((50, 6 + y, 52, 10 + y), fill=INK)
    d.ellipse((9, 14 + y, 16, 20 + y), fill=dark)
    for x in range(14, 46, 7):
        d.polygon([(x, 22 + y), (x + 5, 22 + y), (x + 2, 27 + y)], fill=rgb(0xFFFFFF))
    for x in (68, 76, 84):
        d.polygon([(x, 15 + y), (x + 3, 9 + y), (x + 6, 17 + y)], fill=dark, outline=INK)
    d.rectangle((0, 27, 95, 33), fill=(0, 0, 0, 0))
    for x0, x1, yy in ((0, 30, 27), (36, 95, 27), (8, 52, 30), (62, 90, 31)):
        d.line((x0 + step * 2, yy, x1 - step * 2, yy), fill=rgb(0xD6F7D0), width=2 if yy == 27 else 1)
    return o


def spotlight(step):
    """(every other dot: the picture has no half colours)"""
    o = clear(104, 112)
    p, gone = o.load(), step
    for y in range(112):
        half = 24 + y * 28 // 112
        for x in range(52 - half, 52 + half):
            if (x + y) % 2 == 0 and (gone < 2 or (x // 2 + y) % 3 < 4 - gone):
                p[x, y] = rgb(0xFFF6C8) if abs(x - 52) < half * .6 else rgb(0xFFD25A)
    return o


def column(step):
    o = clear(84, 236)
    d = ImageDraw.Draw(o)
    half = (5, 18, 32, 38, 30, 14)[step]
    for k, c in ((1, 0x8E5AE0), (.72, 0xD28CFF), (.42, 0xFFFFFF)):
        d.rectangle((42 - half * k, 0, 42 + half * k, 228), fill=rgb(c))
        d.ellipse((42 - half * k, 228 - 8 * k, 42 + half * k, 228 + 7 * k), fill=rgb(c))
    for y in range(step * 7 % 20, 228, 20):
        d.arc((42 - half, y - 6, 42 + half, y + 6), 0, 180, fill=rgb(0x8E5AE0))
    return o


# ---- What opens

def rolling(up):
    """A shutter, so far up, in its frame"""
    o, d = drawn(102, 104)
    d.rectangle((0, 0, 101, 103), fill=STEEL[2], outline=INK)
    d.line((1, 1, 100, 1), fill=STEEL[5], width=2)
    d.line((1, 1, 1, 102), fill=STEEL[4], width=2)
    put(o, shutter(96 - up), 4, 8)
    return o


def door(gone):
    """A steel door that slides into the wall"""
    o, d = drawn(DOOR_W, DOOR_H)
    d.rounded_rectangle((0, 0, DOOR_W - 1, DOOR_H + 6), 6, fill=INK)
    d.rounded_rectangle((1, 1, DOOR_W - 2, DOOR_H + 6), 5, fill=STEEL[3])
    d.line((7, 2, DOOR_W - 8, 2), fill=STEEL[5])
    d.rectangle((5, 7, DOOR_W - 6, DOOR_H), fill=DARK)
    leaf = clear(DOOR_W - 10, DOOR_H - 7)
    e = ImageDraw.Draw(leaf)
    w, h = leaf.size
    e.rectangle((0, 0, w - 1, h), fill=STEEL[2], outline=INK)
    e.rectangle((3, 3, w - 4, h - 4), fill=STEEL[3])
    e.line((3, 3, w - 4, 3), fill=STEEL[5])
    e.line((3, 3, 3, h - 5), fill=STEEL[4])
    e.rectangle((11, 11, w - 12, 25), fill=GLASS[1], outline=INK)
    e.line((14, 23, 22, 13), fill=GLASS[3], width=2)
    for k in range(0, w - 8, 9):
        e.polygon([(4 + k, 50), (8 + k, 50), (4 + k + 9, 41), (k + 9, 41)], fill=GOLD[2])
    e.line((3, 40, w - 4, 40), fill=STEEL[0])
    e.line((3, 51, w - 4, 51), fill=STEEL[0])
    left = gone * w // 4
    if left < w:
        o.paste(leaf.crop((left, 0, w, h)), (5, 7))
    return o


def window(step):
    o, d = drawn(68, 78)
    at = 10, 10, 57, 61
    d.rectangle((at[0] - 4, at[1] - 4, at[2] + 4, at[3] + 4), fill=rgb(0xD9CBB8), outline=INK)
    d.rectangle(at, fill=DARK)
    if step < 1:
        d.rectangle(at, fill=GLASS[1])
        d.polygon([(14, 60), (40, 11), (52, 11), (26, 60)], fill=GLASS[2])
        d.line((33, 10, 33, 61), fill=rgb(0xB5A79A), width=3)
        d.line((10, 35, 57, 35), fill=rgb(0xB5A79A), width=3)
    else:
        for p in ([(10, 10), (24, 10), (10, 30)], [(57, 10), (44, 10), (57, 26)], [(10, 61), (26, 61), (10, 46)], [(57, 61), (38, 61), (57, 50)]):
            d.polygon(p, fill=GLASS[2], outline=GLASS[3])
    d.rectangle((at[0] - 7, at[3] + 3, at[2] + 7, at[3] + 8), fill=rgb(0xF0E6D2), outline=INK)
    r = random.Random(2)
    for _ in range(12 if step in (1, 2) else 0):
        x, y = r.randint(2, 60), r.randint(18, 50) + step * 10
        d.polygon([(x, y), (x + 5, y + 2), (x + 2, y + 6)], fill=GLASS[3], outline=GLASS[1])
    return o


def manhole():
    o, d = drawn(54, 18)
    d.ellipse((0, 0, 53, 17), fill=STEEL[3], outline=INK)
    d.ellipse((4, 2, 49, 15), fill=DARK)
    d.arc((4, 2, 49, 15), 180, 360, fill=STEEL[0], width=2)
    return o


def tube(broken_):
    """A Foot Soldier behind glass"""
    o, d = drawn(48, 122)
    d.rounded_rectangle((1, 4, 46, 121), 9, fill=rgb(0x6E6AA0), outline=INK)
    d.rounded_rectangle((5, 10, 42, 116), 7, fill=GLASS[0] if not broken_ else DARK)
    d.rectangle((3, 0, 44, 10), fill=rgb(0x2C2946), outline=INK)
    d.rectangle((9, 3, 25, 6), fill=rgb(0xFF9A7A if not broken_ else 0x5A3448))
    if broken_:
        for p in ([(6, 30), (17, 12), (6, 12)], [(41, 40), (30, 12), (41, 12)], [(6, 115), (20, 115), (6, 90)], [(41, 115), (28, 115), (41, 98)]):
            d.polygon(p, fill=GLASS[2], outline=GLASS[3])
        return o
    dark, mid_ = rgb(0x432A68), rgb(0x6A48A0)
    d.rectangle((15, 32, 32, 48), fill=mid_, outline=dark)
    d.rectangle((11, 49, 36, 86), fill=mid_, outline=dark)
    d.rectangle((15, 87, 22, 115), fill=dark)
    d.rectangle((26, 87, 33, 115), fill=dark)
    d.rectangle((18, 37, 29, 40), fill=rgb(0xE6EBF2))
    for x0, y0, x1, y1 in ((9, 80, 27, 14), (12, 96, 36, 14)):
        d.line((x0, y0, x1, y1), fill=rgb(0x4B9CB8), width=2)
    d.line((8, 18, 8, 108), fill=GLASS[3], width=2)
    return o


def tank(shift, broken_=False):
    o, d = drawn(82, 128)
    x = 6 + shift
    d.rectangle((2, 112, 79, 127), fill=STEEL[2], outline=INK)
    d.line((3, 113, 78, 113), fill=STEEL[5])
    d.rectangle((2, 0, 79, 13), fill=STEEL[2], outline=INK)
    d.line((3, 1, 78, 1), fill=STEEL[5])
    if broken_:
        for p in ([(8, 111), (8, 84), (16, 96), (22, 90), (28, 111)], [(73, 111), (73, 76), (64, 94), (58, 88), (50, 111)],
                  [(8, 14), (8, 30), (18, 14)], [(73, 14), (73, 34), (60, 14)]):
            d.polygon(p, fill=GLASS[2], outline=GLASS[3])
        return o
    d.rectangle((x, 14, x + 69, 111), fill=rgb(0x2C8A68), outline=INK)
    d.rectangle((x + 4, 14, x + 50, 110), fill=rgb(0x48B880))
    d.ellipse((x + 24, 30, x + 44, 52), fill=rgb(0x1E5A4C))
    d.rectangle((x + 20, 50, x + 48, 84), fill=rgb(0x1E5A4C))
    d.rectangle((x + 23, 84, x + 31, 108), fill=rgb(0x1E5A4C))
    d.rectangle((x + 37, 84, x + 45, 108), fill=rgb(0x1E5A4C))
    d.line((x + 6, 20, x + 6, 104), fill=rgb(0xD6F7D0), width=3)
    for k, (bx, by) in enumerate(((14, 90), (54, 70), (58, 34), (12, 48))):
        by = (by - shift * 9 + k) % 88 + 18
        d.ellipse((x + bx, by, x + bx + 5, by + 5), outline=rgb(0xD6F7D0))
    return o


def panel(open_):
    o, d = drawn(52, 44)
    d.rectangle((0, 0, 51, 43), fill=STEEL[2], outline=INK)
    d.line((1, 1, 50, 1), fill=STEEL[5])
    d.rectangle((5, 5, 46, 38), fill=DARK, outline=INK)
    n = 17 - open_ * 5
    if n > 0:
        for y0, y1 in ((6, 5 + n), (38 - n, 37)):
            d.rectangle((6, y0, 45, y1), fill=STEEL[3])
            d.line((6, y0, 45, y0), fill=STEEL[5])
            for x in range(6, 45, 12):
                d.polygon([(x, y1), (x + 5, y1), (x + 5 + (y1 - y0) // 2, y0 + 1), (x + (y1 - y0) // 2, y0 + 1)], fill=GOLD[1])
    return o


def arch():
    """A sewer's mouth, to be drawn into its wall"""
    o, d = drawn(74, 92)
    d.pieslice((0, 0, 73, 73), 180, 360, fill=rgb(0x54618E))
    d.rectangle((0, 36, 73, 91), fill=rgb(0x54618E))
    for k in range(9):
        a = math.pi + k * math.pi / 8
        d.line((36 + math.cos(a) * 27, 36 + math.sin(a) * 27, 36 + math.cos(a) * 36, 36 + math.sin(a) * 36), fill=rgb(0x2E3560), width=2)
    for y in range(48, 90, 12):
        d.line((0, y, 9, y), fill=rgb(0x2E3560), width=2)
        d.line((64, y, 73, y), fill=rgb(0x2E3560), width=2)
    d.arc((0, 0, 73, 73), 180, 360, fill=rgb(0x9FB3D6))
    d.pieslice((9, 9, 64, 64), 180, 360, fill=rgb(0x0E0B1C))
    d.rectangle((9, 36, 64, 91), fill=rgb(0x0E0B1C))
    d.line((9, 90, 64, 90), fill=rgb(0x2C7458), width=3)
    return o


NEON_W, FENCE_W = 330, 132


def neon(step, bright):
    """The Foot's sign as it crackles"""
    o, d = drawn(NEON_W, 120)
    c = (0xFFFFFF, 0xFFB0FF) if bright else (0xFF8CF4, 0x7A2A9C)
    for a, b in ((8, 118), (126, 206), (214, NEON_W - 8)):
        d.rounded_rectangle((a, 7, b, 89), 5, outline=rgb(c[step % 2]), width=3 if bright else 2)
    r = random.Random(step)
    for k in range(5 if bright else 2):
        x = r.randint(20, NEON_W - 40)
        bolt_line(d, crackle(r, x, 50, x + r.randint(-30, 30), 118, 5, 7), (0x8FD8FF, 0xFFFFFF), (4, 1))
    return o


def fence(step=None, bright=False):
    """Bare wires before the wall, and what goes through them"""
    o, d = drawn(FENCE_W, 104)
    if step is None:
        for x in (0, FENCE_W - 10):
            d.rectangle((x, 0, x + 9, 103), fill=STEEL[2], outline=INK)
            d.line((x + 1, 1, x + 1, 102), fill=STEEL[5])
        for y in range(10, 100, 14):
            d.line((10, y + 1, FENCE_W - 11, y + 1), fill=INK)
            d.line((10, y, FENCE_W - 11, y), fill=rgb(0xE8A85C))
            for x in (4, FENCE_W - 6):
                d.rectangle((x - 2, y - 3, x + 3, y + 3), fill=rgb(0xF4F0E0), outline=INK)
        return o
    r = random.Random(step + 20)
    for y in range(10, 100, 14 if bright else 28):
        bolt_line(d, crackle(r, 8, y, FENCE_W - 9, y, 9, 6 if bright else 3), (0x5A8CFF, 0xFFFFFF), (5 if bright else 3, 1))
    return o


# ---- What's shot

def pellet():
    o, d = drawn(13, 13)
    globe(d, 6, 6, 6, GOLD[0], GOLD[1], GOLD[2], GOLD[3])
    return o


def frost(step):
    o, d = drawn(48, 36)
    r = random.Random(step + 3)
    for k in range(7):
        x, y, n = r.randint(10, 37), r.randint(10, 25), r.randint(5, 9)
        d.ellipse((x - n, y - n, x + n, y + n), fill=rgb((0x8FD8FF, 0xC9F2FF, 0x5AA8E8)[k % 3]))
    for _ in range(6):
        x, y = r.randint(6, 42), r.randint(5, 30)
        d.line((x - 2, y, x + 2, y), fill=rgb(0xFFFFFF))
        d.line((x, y - 2, x, y + 2), fill=rgb(0xFFFFFF))
    return o


def flare(d, x, y, n):
    """(a jet behind something that flies left)"""
    d.polygon([(x, y - 6), (x + n, y), (x, y + 6)], fill=GOLD[1])
    d.polygon([(x, y - 3), (x + n * 2 // 3, y), (x, y + 3)], fill=GOLD[3])


def fist(step):
    o, d = drawn(58, 30)
    flare(d, 38, 15, 12 + step * 6)
    d.rectangle((24, 6, 38, 23), fill=STEEL[3], outline=INK)
    d.line((25, 7, 37, 7), fill=STEEL[5], width=2)
    d.rounded_rectangle((0, 2, 26, 27), 6, fill=STEEL[4], outline=INK)
    for y in (8, 14, 20):
        d.line((1, y, 13, y), fill=INK)
    d.line((4, 4, 20, 4), fill=rgb(0xFFFFFF), width=2)
    d.rectangle((11, 13, 20, 20), fill=STEEL[3], outline=INK)
    return o


def missile(step):
    o, d = drawn(44, 16)
    flare(d, 28, 7, 8 + step * 6)
    d.polygon([(22, 0), (30, 0), (27, 7), (30, 14), (22, 14)], fill=RED[1], outline=INK)
    d.rounded_rectangle((6, 3, 28, 11), 3, fill=STEEL[4], outline=INK)
    d.line((8, 4, 26, 4), fill=rgb(0xFFFFFF))
    d.polygon([(0, 7), (8, 3), (8, 11)], fill=RED[1], outline=INK)
    return o


def shuriken(step):
    o, d = drawn(15, 15)
    for k in range(4):
        a = k * math.pi / 2 + step * math.pi / 4
        d.polygon([(7 + math.cos(a) * 7, 7 + math.sin(a) * 7), (7 + math.cos(a + 1) * 3, 7 + math.sin(a + 1) * 3),
                   (7 + math.cos(a - 1) * 3, 7 + math.sin(a - 1) * 3)], fill=STEEL[5], outline=INK)
    d.rectangle((6, 6, 8, 8), fill=INK)
    return o


def energy(step):
    o, d = drawn(58, 30)
    bolt_line(d, crackle(random.Random(step + 40), 16, 15, 57, 15, 5, 7), (0x5AD0C0, 0xFFFFFF), (5, 2))
    for n, c in ((13, 0x2C8A9C), (10, 0x7CF0E0), (6, 0xFFFFFF)):
        d.ellipse((14 - n, 15 - n, 14 + n, 15 + n), fill=rgb(c))
    return o


def lightning(step):
    o, d = drawn(54, 236)
    bolt_line(d, crackle(random.Random(step + 60), 27, 0, 27, 228, 12, 11), (0x5A3CC8, 0x8FD8FF, 0xFFFFFF), (9, 5, 2))
    d.ellipse((9, 222, 45, 235), fill=rgb(0x8FD8FF))
    d.ellipse((17, 225, 37, 232), fill=rgb(0xFFFFFF))
    return o


def flame(step):
    o, d = drawn(36, 46)
    lean = (-4, 3, 0)[step]
    for n, c in ((1, 0xD8452C), (.72, 0xF08A3C), (.42, 0xFFE27A)):
        w, h = 15 * n, 40 * n
        d.polygon([(18 - w, 44), (18 - w * .8, 44 - h * .5), (18 - w * .3 + lean, 44 - h * .6), (18 + lean, 44 - h), (18 + w * .5, 44 - h * .55),
                   (18 + w * .9, 44 - h * .4), (18 + w, 44)], fill=rgb(c))
    return o


def laser():
    o, d = drawn(30, 7)
    d.rounded_rectangle((0, 0, 29, 6), 3, fill=rgb(0xD83A5C))
    d.rounded_rectangle((1, 2, 26, 4), 1, fill=rgb(0xFFE2D0))
    return o


def ball_and_chain(reach):
    o, d = drawn(reach + 26, 30)
    for x in range(22, reach + 24, 7):
        d.ellipse((x, 12, x + 7, 18), outline=INK, width=2)
        d.ellipse((x + 1, 13, x + 6, 17), outline=STEEL[4])
    for k in range(8):
        a = k * math.pi / 4
        d.polygon([(14 + math.cos(a) * 14, 15 + math.sin(a) * 14), (14 + math.cos(a + .4) * 9, 15 + math.sin(a + .4) * 9),
                   (14 + math.cos(a - .4) * 9, 15 + math.sin(a - .4) * 9)], fill=STEEL[4], outline=INK)
    globe(d, 14, 15, 10, STEEL[0], STEEL[1], STEEL[2], STEEL[5])
    return o, -o.width, -15


def ripple(step):
    o, d = drawn(52, 20)
    d.polygon([(0, 19), (8, 9), (16, 4 + step), (26, 2 + step), (34, 7), (51, 19)], fill=rgb(0x2C7458))
    d.line([(1, 17), (8, 9), (16, 4 + step), (26, 2 + step), (34, 7)], fill=rgb(0xD6F7D0), width=2)
    d.line((18, 11, 30, 11), fill=rgb(0x6FCB7E), width=2)
    d.line((14, 16, 40, 16), fill=rgb(0x6FCB7E))
    return o


def bullet():
    o, d = drawn(14, 8)
    d.rounded_rectangle((0, 0, 13, 7), 3, fill=INK)
    d.rounded_rectangle((1, 1, 11, 6), 3, fill=GOLD[1])
    d.rectangle((2, 2, 7, 3), fill=GOLD[3])
    return o


# ---- Which is which

FUGITOID = "000 0-1 001 1-0 0-2 002 2-0 0-6 006 6-7 007 007-flash 7r 0-7f 7f 7f-flash 81 81-82 82 82-83 83 83-0".split()


# The NES game's own picture for each (the in-betweens have the one they lead to)
FUGITOID_NES = dict(zip(FUGITOID, (0x7D, 0x7D, 0x7C, 0x7D, 0x7D, 0x7E, 0x7D, 0x86, 0x86, 0x84, 0x84, 0x85, 0x85, 0x7F, 0x7F, 0x80,
                                   0x81, 0x82, 0x82, 0x83, 0x83, 0x7D)))


def fugitoid(rom=None):
    """His frames, 80 by 84 each: his middle at 40, his feet 4 from below; the NES game's out of the player's ROM (without one, empty)"""
    def at(name):
        frame = Image.new("RGBA", (80, 84))
        if rom:
            picture, left, top = rom.sprite(FUGITOID_NES[name])
            size = round(picture.width * 1.5), round(picture.height * 1.5)
            frame.paste(picture.resize(size, Image.Resampling.NEAREST), (40 + round(left * 1.5), 80 + round(top * 1.5)))
        return frame, -40, -80, (15, 66)

    step = lambda frames, *names: [(frames, at(n), None) for n in names]
    return {
        "G_STANDS": (False, step(0, "000")),
        "G_WALKS": (True, step(5, "000", "0-1", "001", "1-0", "000", "0-2", "002", "2-0")),
        "G_AIMS": (False, step(4, "0-6") + step(10, "006") + step(4, "6-7") + step(4, "007")),
        "G_FIRES": (False, step(5, "007-flash") + step(6, "7r") + step(9, "007")),
        "G_RISES": (False, step(5, "6-7", "006", "0-6")),
        "G_JUMPS": (False, step(4, "0-7f") + step(0, "7f")),
        "G_FIRES_UP": (False, step(8, "7f-flash") + step(0, "7f")),
        "G_HIT": (False, step(0, "81")),
        "G_FALLS": (False, step(8, "81") + step(0, "81-82")),
        "G_LIES": (False, step(0, "82")),
        "G_GETS_UP": (False, step(6, "82-83") + step(12, "83") + step(6, "83-0")),
    }


def body(time, attack=None):
    """(Shredder's Revenge has the picture)"""
    return [(time, None, attack)]


SOLDIERS = {
    "S_STANDS": (False, body(0)), "S_WALKS": (False, body(0)), "S_RUNS": (False, body(0)), "S_HIT": (False, body(15)),
    "S_FALLS": (False, body(0)), "S_LIES": (False, body(0)), "S_ROLLS": (False, body(0, hit(20, 44, 4))), "S_HOLDS": (False, body(0)),
    "S_THROWS": (False, body(36)), "S_AIMS": (False, body(0)), "S_RIDES": (False, body(0)),
    "S_SPEAR": (False, body(0, hit(28, 30, 24, -34))), "S_FLIPS": (False, body(0)),
    "S_PUNCHES": (False, body(8) + body(6, hit(18, 30, 30, -24)) + body(0)),
}

# A boss's after the first five (manhattan_bosses.c's kSprites has who plays what): frames, and where and when it hits: from
# which frame to which, (x, top, width, height) as Shredder's Revenge's animation has it, facing right
MOVES = {
    3: [(15,), (0, 0, 0, (-46, -81, 115, 80)), (86,), (56, 10, 40, (-60, -84, 130, 82)), (0, 0, 0, (-30, -80, 74, 76)), (10,)],
    4: [(60,), (25, 2, 25, (-20, -86, 64, 84))],
    5: [(73,), (0, 0, 0, (-20, -70, 110, 64)), (0,), (0,), (0,)],
    6: [(0,), (0, 0, 0, (-10, -66, 66, 64))],
    7: [(0,), (39, 18, 27, (2, -46, 98, 44)), (0,), (0,), (0,), (0, 0, 0, (-8, -80, 66, 76)), (0,)],
    8: [(56,), (36, 13, 28, (3, -62, 92, 52)), (0,)],
    9: [(14, 4, 10, (10, -90, 70, 82)), (18, 4, 11, (10, -93, 80, 84)), (0, 0, 0, (-10, -82, 92, 80)), (0, 0, 0, (-10, -62, 72, 62)), (0, 0, 0, (-18, -66, 93, 50))],
    10: [(44, 22, 30, (3, -94, 73, 92)), (0, 0, 0, (-40, -60, 92, 60)), (0,), (0,)],
    11: [(31,), (35, 16, 25, (0, -84, 92, 80)), (0,), (32,), (0,), (32, 13, 22, (-1, -84, 93, 80)), (0,)],
    12: [(36, 10, 26, (-10, -104, 86, 90)), (25,), (0,), (7,), (10,), (0, 0, 0, (-14, -96, 84, 92)), (25,)],
    13: [(0,)],
    14: [],
}
BOSSES_IN = {3: (3, 4), 5: (5,), 6: (6,), 7: (7,), 8: (8,), 9: (9,), 11: (10,), 12: (6,), 13: (11, 14), 14: (12, 13)}
FUGITOID_IN = 8, 12, 13
LARGE = {"F_GIRDERS": (10,), "F_TRUCK": (3,), "F_TRAIN": (5,), "F_COPTER": (11,), "F_NEON": (11,), "F_NEON_WARNS": (11,), "F_CART": (5,),
         "F_CART_ROLLS": (5,), "F_SNOUT": (7,), "F_JAWS": (6, 12), "F_JAWS_OPEN": (6, 12), "F_TANK_SHAKES": (12,), "F_TANK_BROKEN": (12,),
         "F_TUBE": (8,), "F_LIGHTNING": (14,), "F_BEAM_DOWN": (13,), "F_LIGHT": (9,), "F_FENCE": (12, 13), "F_FENCE_WARNS": (12, 13),
         "F_BARREL": (4,), "F_LOG": (8,), "F_WINDOW": (4,), "F_ROLL_OPENS": (4, 8), "F_ROLL_SHUTS": (4, 8), "F_BIG_BALL": (3, 8, 13)}


def moves(boss):
    base = 0x400 + 16 * (boss - 3)
    still_, hurt = 0, {8: 20, 10: 20}.get(boss, 15)
    out = {base: (False, body(still_)), base + 1: (False, body(0)), base + 2: (False, body(hurt)), base + 3: (False, body(0)), base + 4: (False, body(60))}
    for n, (time, *blow) in enumerate(MOVES[boss]):
        if not blow:
            out[base + 5 + n] = False, body(time)
            continue
        since, until, (x, top, w, h) = blow
        box = hit(w // 2, h, -(top + h), -(x + w // 2), 12)
        steps = body(since) if since else []
        steps += body(until - since, box) if until else body(0, box)
        out[base + 5 + n] = False, steps + (body(time - until) if time > until else [])
    return out


def truck(piece):
    sheet = piece("Animations/BG/TT4x4/TT4x4Texture")
    frames = (229, 170, 227, 168, -127, -150), (229, 339, 227, 168, -127, -150), (230, 0, 229, 169, -127, -151), (0, 0, 229, 169, -127, -151), (0, 170, 228, 170, -127, -152), (0, 341, 228, 170, -127, -152)
    return [(sheet.crop((x, y, x + w, y + h)).transpose(Image.Transpose.FLIP_LEFT_RIGHT), -(left + w), top) for x, y, w, h, left, top in frames]


def pizza(piece):
    sheet = piece("Animations/Objects/Pizza/PizzaTexture")
    return [(sheet.crop((x, y, x + w, y + h)), left, top) for x, y, w, h, left, top in
            ((71, 148, 60, 49, -35, -39), (132, 175, 59, 49, -34, -39))]


def named(piece):
    flat = lambda make, n: [make(k) for k in range(n)]
    doors = [rolling(k * 19) for k in range(6)]
    slid = flat(door, 5)
    panels = flat(panel, 4)
    low = lambda o: (o, -(o.width // 2), -o.height // 2)
    reach = (14, 40, 70, 96, 108, 96, 66, 34, 12)
    lifted = [(lid(h), -23, -up) for h, up in ((4, 12), (9, 50), (12, 88), (8, 124), (4, 150), (10, 172))]
    return {
        "F_BALL": still(mid(iron(None))), "F_WEIGHT": still(foot(weight()), hit(16, 30)), "F_DRUM": still(mid(drum())), "F_LID": still(mid(lid(4))),
        "F_BALL_ROLLS": loop([foot(iron(k)) for k in range(4)], 4, hit(11, 24)),
        "F_DRUM_ROLLS": loop([foot(drum(k)) for k in range(4)], 4, hit(18, 24)),
        "F_LID_SPINS": loop([mid(lid(h)) for h in (3, 6, 9, 6)], 3, hit(18, 12, -6)),
        "F_BIG_BALL": loop([foot(big_ball(k)) for k in range(6)], 4, hit(22, 48)),
        "F_EGG": still(foot(egg(0))), "F_EGG_CRACKS": (False, [(10, foot(egg(1)), None), (8, foot(egg(0)), None), (10, foot(egg(1)), None), (12, foot(egg(2)), None)]),
        "F_ROBOT_ROLLS": loop([foot(robot(k)) for k in range(4)], 3, hit(16, 36)), "F_ROBOT_LOOKS": still(foot(robot(0, True))),
        "F_SPIKES": loop([mid(spikes(k)) for k in range(3)], 4, hit(16, 30, -15)),
        "F_DRONE": loop([mid(drone(k)) for k in range(2)], 3, hit(15, 26, -14)),
        "F_DISC": loop([(disc(k), -25, -6) for k in range(2)], 4),
        "F_BEAM": loop([(beam(k), -24, -62) for k in range(4)], 2, (0, 0, 24, 30, 60)),
        "F_BARREL": loop([foot(barrel(k)) for k in range(4)], 4, hit(15, 34)),
        "F_LOG": still(foot(log()), hit(54, 20)),
        "F_RUBBLE": still(foot(rock(26, 4)), hit(11, 24)),
        "F_RUBBLE_BREAKS": once([(breaks(k), -42, -54) for k in range(4)], 4),
        "F_COPTER": loop([(copter(k), -96, -92) for k in range(3)], 2),
        "F_TRAIN": still((train(), -150, -116)),
        "F_ROLL_OPENS": once([foot(i) for i in doors], 5, stays=True), "F_ROLL_SHUTS": once([foot(i) for i in doors[::-1]], 4),
        "F_DOOR_OPENS": once([foot(i) for i in slid], 3, stays=True), "F_DOOR_SHUTS": once([foot(i) for i in slid[::-1]], 3),
        "F_WINDOW": (False, [(3, (window(k), -34, -104), None) for k in range(3)] + [(0, (window(3), -34, -104), None)]),
        "F_MANHOLE": still(low(manhole())), "F_LID_FLIES": once(lifted, 4),
        "F_TUBE": (False, [(6, foot(tube(False)), None), (0, foot(tube(True)), None)]),
        "F_TANK_SHAKES": loop([foot(tank(s)) for s in (0, 1, 0, -1)], 3), "F_TANK_BROKEN": still(foot(tank(0, True))),
        "F_PANEL_OPENS": once([(i, -26, -66) for i in panels], 5, stays=True), "F_PANEL_SHUTS": once([(i, -26, -66) for i in panels[::-1]], 4),
        "F_PIZZA": loop(pizza(piece), 7),
        "F_NEON": loop([(neon(k, True), -NEON_W // 2, -132) for k in range(4)], 2, (0, 0, 20, NEON_W // 2, 60)),
        "F_NEON_WARNS": loop([(neon(k, False), -NEON_W // 2, -132) for k in range(2)], 4),
        "F_FENCE": loop([(fence(k, True), -FENCE_W // 2, -104) for k in range(4)], 2, (0, 0, 20, FENCE_W // 2, 90)),
        "F_FENCE_WARNS": loop([(fence(k), -FENCE_W // 2, -104) for k in range(2)], 4),
        "F_GIRDERS": still((girders(), -248, -120)),
        "F_TRUCK": loop(truck(piece), 4, hit(92, 110, 0, 0, 22)),
        "F_CART": still(foot(cart())), "F_CART_ROLLS": loop([foot(cart(k)) for k in range(2)], 4, hit(40, 40)),
        "F_JAWS": still((jaws(False), -54, -69)), "F_JAWS_OPEN": still((jaws(True), -54, -69)),
        "F_SNOUT": loop([(snout(k), -48, -30) for k in range(2)], 12),
        "F_LIGHT": (False, [(40, (spotlight(0), -52, -96), None), (40, (spotlight(1), -52, -96), None), (20, (spotlight(2), -52, -96), None), (20, (spotlight(3), -52, -96), None)]),
        "F_BEAM_DOWN": once([(column(k), -42, -228) for k in range(6)], 11),
        "F_PELLET": still(mid(pellet()), hit(5, 10, -5)),
        "F_ROCK": still(foot(rock(18, 9, (0x5A3028, 0x8A6A58, 0xC9A88A))), hit(7, 16)),
        "F_FROST": loop([mid(frost(k)) for k in range(3)], 4, hit(18, 26, -13)),
        "F_FIST": loop([mid(fist(k)) for k in range(2)], 3, hit(18, 24, -12, -8)),
        "F_MISSILE": loop([mid(missile(k)) for k in range(2)], 3, hit(14, 12, -6, -6)),
        "F_SHURIKEN": loop([mid(shuriken(k)) for k in range(2)], 2, hit(6, 12, -6)),
        "F_BOLT": loop([mid(energy(k)) for k in range(3)], 2, hit(18, 22, -11, -12)),
        "F_LIGHTNING": loop([(lightning(k), -27, -229) for k in range(4)], 2, hit(13, 70)),
        "F_FLAME": loop([foot(flame(k)) for k in range(3)], 4, hit(11, 34)),
        "F_LASER": still(mid(laser()), hit(12, 8, -4)),
        "F_CHAIN": (False, [(6, ball_and_chain(n), (-n - 12, -12, 10, 13, 26)) for n in reach]),
        "F_SMOKE": once([foot(smoke(k)) for k in range(4)], 5),
        "F_WATER_RING": loop([foot(ripple(k)) for k in range(2)], 6, hit(16, 14)),
        "F_SHOT": still(mid(bullet()), hit(6, 8, -4)),
    }


def figures(piece, area):
    """manhattan.c's animations for a stage from level 3 on"""
    number, out = keys(), {k: v for k, v in sea_figures(piece).items() if k in (0x20, 0x23)}
    table = named(piece) | SOLDIERS | (fugitoid(piece.rom) if area in FUGITOID_IN else {})
    missing = {n for n in number if n not in table and not n.startswith("G_")} | {n for n in table if n not in number}
    if missing:
        raise SystemExit(f"manhattan.h and manhattan_figures.py don't have the same names: {sorted(missing)}")
    out |= {number[n]: v for n, v in table.items() if area in LARGE.get(n, (area,))}
    for boss in BOSSES_IN.get(area, ()):
        out |= moves(boss)
    return out


# What's drawn into the places, shut, where something of that kind opens; and how it's drawn from there
SHUT = {0xD0: "panel", 0xDE: "panel", 0xE1: "door", 0xEE: "door", 0xEF: "door", 0xF2: "door", 0xEA: "roll", 0xEB: "roll", 0xEC: "window",
        0xF0: "tube", 0xE0: "tank", 0xDB: "arch", 0xE2: "fence"}


def shut(kind):
    what = SHUT[kind]
    if what == "panel":
        return panel(0), -26, -66
    if what == "window":
        return window(0), -34, -104
    return foot({"door": lambda: door(0), "roll": lambda: rolling(0), "tube": lambda: tube(False), "tank": lambda: tank(0), "arch": arch, "fence": fence}[what]())[:3]
