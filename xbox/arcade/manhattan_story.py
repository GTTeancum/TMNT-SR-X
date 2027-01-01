"""The Manhattan Project's story as the NES game tells it: its stills and its words, all out of the player's ROM. Each page is
one picture (twice its size) with its lines below; modpack.film() makes the film of them, and a pack's panels come instead.

A packed screen is its address, then: 01-7E that many of the next byte; 81-BF that many as they are; C1-FE a count up from the
next byte; 7F another address; FF the end."""
import numpy as np
from PIL import Image

NES = np.array([[c >> 16, c >> 8 & 255, c & 255] for c in (
    0x626262, 0x001FB2, 0x2404C8, 0x5200B2, 0x730076, 0x800024, 0x730B00, 0x522800, 0x244400, 0x005700, 0x005C00, 0x005324, 0x003C76, 0, 0, 0,
    0xABABAB, 0x0D57FF, 0x4B30FF, 0x8A13FF, 0xBC08D6, 0xD21269, 0xC72E00, 0x9D5400, 0x607B00, 0x209800, 0x00A300, 0x009942, 0x007DB4, 0, 0, 0,
    0xFFFFFF, 0x53AEFF, 0x9085FF, 0xD365FF, 0xFF57FF, 0xFF5DCF, 0xFF7757, 0xFA9E00, 0xBDC700, 0x7AE700, 0x43F611, 0x26EF7E, 0x2CD5F6, 0x4E4E4E, 0, 0,
    0xFFFFFF, 0xB6E1FF, 0xCED1FF, 0xE9C3FF, 0xFFBCFF, 0xFFBDF4, 0xFFC6C3, 0xFFD59A, 0xE9E681, 0xCEF481, 0xB6FB9A, 0xA9FAC3, 0xA9F0F4, 0xB8B8B8, 0, 0)], np.uint8)

TOP, ROWS = 64, 96                       # the picture's part of the screen
FONT = 0x3C000                           # (its tiles by the letters' codes)
SEA = 67                                 # where the sea begins on the city's screen: what's above it scrolls by itself
RISES = range(-36, 1)                    # ...so far
TV_FRAME = [(0x201C8, 60, 111, False), (0x201C8, 188, 111, True)]

# A screen: where it is packed, its graphics banks and colours (backgrounds, sprites), its sprites (list, x, y, mirrored)
STILLS = {
    "beach": (0x2F205, "d0d28c8d4a4b", "0f20372c0f2031390f2037290f203717", "0029270a0029160a001218000029120a", [(0x2005D, 148, 111, False)]),
    "tv": (0x2F2DD, "d0d24d00fff2", "0f2021290f2016290f2037290f203727", "0029120a002031100020312c0029120a", [(0x202BA, 120, 95, False)]),
    "no signal": (0x2F2DD, "d0d24d00fff2", "0f2021290f2016290f2037290f203727", "0020100000002010002010000029120a", [(0x202E3, 120, 95, False)]),
    "april": (0x2F3B8, "d4d6d7d88d8e", "0f2016000f2037180f2037280f29120a", "0020180f0029120a0029120a0029120a",
              [(0x200D9, 128, 95, False), (0x200D4, 124, 95, False)]),
    "shredder": (0x2F491, "d4d6d78e8c8d", "0f2016000f2037140f2037280f203710", "002010140020100f0029120a0029120a",
                 [(0x2022B, 128, 96, False), (0x200EB, 144, 112, False)]),
    "hostage": (0x2F6D7, "d4d6d78e8c8d", "0f2016000f2037140f2037280f203710", "0029120a0020100f0037180f0020180f",
                [(0x200F0, 151, 111, False), (0x20222, 128, 96, False)]),
    "turtles": (0x2F7B3, "dce01d8e1f27", "0f2028290f2021290f2016290f202429", "0029120a002010000020242900202829", [(0x20201, 104, 95, False)]),
    "city": (0x2F579, "fcfe8d27310a", "0f20311c0f2031000f3727170f312717", "0016000f0028180f0029120a0029120a", TV_FRAME),
    "done": (0x13F93, "fcee1f27e0ee", "0f2026290f3627290f3639290f361229", "00203916002039140010001800372717",
             [(0x20550, 175, 110, False), (0x2057D, 113, 98, False)]),
    "home": (0x2F579, "fcfe8d8e0028", "0f3132210f2032000f3727170f322717", "0027170f0020000f00381a0f0038270f", []),
}


def packed(rom, at):
    """A screen's tables of 1024, one after the other"""
    code, out = rom.program, []
    at += 2
    now = bytearray()
    while True:
        c = code[at]
        at += 1
        if c in (0x7F, 0xFF):
            out.append(np.frombuffer(bytes(now), np.uint8))
            if c == 0xFF:
                return out
            at, now = at + 2, bytearray()
        elif c < 0x80:
            now += code[at:at + 1] * c
            at += 1
        elif c < 0xC0:
            now += code[at:at + (c & 63)]
            at += c & 63
        else:
            now += bytes(code[at] + i & 255 for i in range(c & 63))
            at += 1


def tile(rom, banks, number):
    """8 by 8 of 0 to 3; number: up to 511, by the graphics chip's addresses"""
    bank = (banks[number >> 7] & 0xFE) + (number >> 6 & 1) if number < 256 else banks[2 + (number - 256 >> 6)]
    at = bank * 1024 + (number & 63) * 16
    bits = np.unpackbits(np.frombuffer(rom.graphics[at:at + 16], np.uint8)).reshape(2, 8, 8)
    return bits[0] + 2 * bits[1]


def screen(rom, table, banks, colours):
    out = np.zeros((240, 256), np.uint8)
    for r in range(30):
        for c in range(32):
            how = table[960 + r // 4 * 8 + c // 4] >> (r & 2) * 2 + (c & 2) & 3
            piece = tile(rom, banks, int(table[r * 32 + c]))
            out[r * 8:r * 8 + 8, c * 8:c * 8 + 8] = np.where(piece, np.frombuffer(colours, np.uint8)[how * 4 + piece], colours[0])
    return out


def still(rom, name, risen=None):
    """Its picture, 256 by 96. risen: how far up the city is"""
    at, banks, back, front, sprites = STILLS[name]
    banks, back, front = map(bytes.fromhex, (banks, back, front))
    tables = packed(rom, at)
    out = screen(rom, tables[0], banks, back)[TOP:TOP + ROWS]
    if risen is not None:
        city = screen(rom, tables[1], banks, back)
        out[:SEA] = city[TOP + risen:TOP + risen + SEA]
    for where, x0, y0, mirrored in sprites:
        for k in reversed(range(rom.program[where])):
            y, t, how, x = rom.program[where + 1 + 4 * k:where + 5 + 4 * k]
            piece = np.concatenate([tile(rom, banks, (t & 1) * 256 + (t & 0xFE) + i) for i in (0, 1)])
            piece = piece[::-1 if how & 0x80 else 1, ::-1 if bool(how & 0x40) != mirrored else 1]
            x = (x0 + (-x if mirrored else x)) & 255
            y = ((y0 + y) & 255) + 1 - TOP
            for r in range(16):
                for c in range(8):
                    if piece[r, c] and 0 <= y + r < ROWS and x + c < 256:
                        out[y + r, x + c] = front[(how & 3) * 4 + piece[r, c]]
    return out


def lines(rom, at):
    """One text's lines, as the letters' codes, and where the next one begins"""
    out, code = [b""], rom.program
    while code[at] != 0xFF:
        if code[at] == 0xFE:
            out.append(b"")
        else:
            out[-1] += code[at:at + 1]
        at += 1
    return out, at + 2


def card(rom, at):
    """A scene's: its lines have their places on the screen with them"""
    out, code = [b""], rom.program
    while code[at] != 0xFF:
        if code[at] == 0xFE:
            out.append(b"")
            at += 3
        elif code[at] in (0xFC, 0xFD):
            at += 2
        else:
            out[-1] += code[at:at + 1]
            at += 1
    return out, at + 1


def written(rom, page, text, top, left=None):
    for n, line in enumerate(text):
        x = (400 - 8 * len(line)) // 2 if left is None else left
        for c in line:
            at = FONT + c * 16
            bits = np.unpackbits(np.frombuffer(rom.graphics[at:at + 16], np.uint8)).reshape(2, 8, 8)
            page[top + n * 15:top + n * 15 + 8, x:x + 8][(bits[0] | bits[1]) > 0] = 255
            x += 8


def page(rom, picture=None, text=(), seconds=4, whole=False):
    """400 by 240; whole: the picture's all 256 wide, not the 160 in its middle"""
    out = np.zeros((240, 400, 3), np.uint8)
    if picture is not None:
        shown = NES[picture if whole else picture[:, 48:208]]
        shown = shown.repeat(2, 0).repeat(2, 1)[:, 56 if whole else 0:][:, :400]
        left = (400 - shown.shape[1]) // 2
        out[:192, left:left + shown.shape[1]] = shown
    written(rom, out, text, 196 if picture is not None else 90)
    return Image.fromarray(out), seconds


def find(rom, text, before=None):
    """before: the last one before there"""
    code = bytes(0 if c == " " else ord(c) + 79 for c in text)
    return rom.program.index(code) if before is None else rom.program.rindex(code, 0, before)


def pages(rom, stage, level):
    """Before a stage: the opening, a level's card (level: its number, if it begins there), the ending (after the last)"""
    out = []
    if stage == 61:
        at, told = find(rom, "THE TURTLES ARE ENJOYING"), []
        for _ in range(8):
            text, at = lines(rom, at)
            told.append(text)
        beach, tv = still(rom, "beach"), still(rom, "tv")
        out += [page(rom, beach, told[0], 5), page(rom, beach, told[1], 3), page(rom, tv, told[2], 5), page(rom, still(rom, "april"), told[3], 5),
                page(rom, still(rom, "no signal"), told[4], 4), page(rom, still(rom, "shredder"), told[5], 4)]
        out += city(rom, "city", RISES, 6)
        out += [page(rom, still(rom, "hostage"), told[6], 5), page(rom, still(rom, "hostage"), told[7], 5), page(rom, still(rom, "turtles"), (), 3)]
    if level:
        at = find(rom, "SCENE ", find(rom, "LET^S GO TURTLES"))      # (the first level's; the others follow)
        for _ in range(level):
            text, at = card(rom, at)
        out.append(page(rom, None, text, 4))
    if stage == 76:
        out += city(rom, "home", RISES[::-1], 7)
        at = find(rom, "CONGRATULATIONS")
        out.append(page(rom, still(rom, "done"), [rom.program[at:at + 15]], 6, whole=True))
    return out


def city(rom, name, way, seconds):
    return [page(rom, still(rom, name, at), (), seconds / len(way)) for at in way]
