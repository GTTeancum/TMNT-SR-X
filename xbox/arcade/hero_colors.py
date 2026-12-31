"""More colours for the heroes at the character select: Turtles in Time's on the SNES, the first comics', the cartoon's, and
the two arcade games' (read from the player's ROMs).

    python hero_colors.py [tmnt.zip] [tmnt2.zip] --game GAME --work WORK --data DATA

Adds rows to the palettes of the heroes' converted sets in DATA, after the game's own: the game offers every row there is.
Again with other ROMs, it starts from the game's rows again.

A hero's palette file has a row per set of colours, and its first row is the artists' own key: there each part of the body has
a colour nothing else has. So a set here is a ramp per part, and fits every one of a hero's palettes (his sprites, his faces)."""
import argparse
import json
from pathlib import Path
import sys

import numpy as np

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), str(HERE.parents[1] / "tools")]

import pack_anims
import xnb
from boss_colors import HEAD, as_drawn

TURTLES = "Leonardo", "Michelangelo", "Donatello", "Raphael"   # (in the arcades' order)
LIGHTER, LIGHT, MID, DARK, DARKER = range(5)
# The key: each part's colours in the first row
KEY = {
    "mask": {0xFF00CD: LIGHT, 0xCC00A4: MID, 0x680054: DARK, 0xFFFF00: LIGHT, 0x00FF00: MID},
    "pads": {0x0091FF: LIGHT, 0x9148FF: MID, 0x482491: DARK},
    "belt": {0xFF0019: LIGHT, 0xC60014: MID, 0x7F000D: DARK},
    "buckle": {0xB0FFC2: LIGHTER, 0x00FF88: LIGHT, 0x00B85C: MID, 0x007E3F: DARK},
    "back": {0xFFFB00: LIGHT, 0xB0AD00: MID, 0x666500: DARK},
    "metal": {0xFFE0B8: LIGHTER, 0xFFB357: LIGHT, 0xFF8400: MID, 0xCE6A00: DARK},
    "handle": {0x3686FF: LIGHTER, 0x004CFF: LIGHT, 0x1700C9: MID, 0x0D0071: DARK},
    "hilt": {0xA1FFEF: LIGHTER, 0x9CFFFF: LIGHTER, 0x00FFF7: LIGHT, 0x1EA4B3: MID, 0x005E5E: DARK},
    "skin": {0xFFDBCC: LIGHTER, 0xFFDFD1: LIGHTER, 0xFFA880: LIGHT, 0xFFAB85: LIGHT, 0xFF5500: MID, 0xFF5805: MID, 0xB33B00: DARK,
             0xB83D00: DARK, 0x802200: DARKER, 0x839E00: LIGHTER, 0x677C00: LIGHT, 0x6A8000: LIGHT, 0xB66000: LIGHT, 0xB63000: MID,
             0x1A5200: MID, 0x002900: DARK, 0x8800FF: LIGHT, 0xBA00C7: MID, 0x690070: DARK},
}
# What the key leaves in the usual colours
USUAL = {
    "skin": {0xBBF66C: LIGHTER, 0xBFF05E: LIGHTER, 0x91DA24: LIGHT, 0x81D53C: LIGHT, 0x249124: MID, 0x269224: MID, 0x369C24: MID,
             0x004824: DARK, 0x005030: DARK},
    "front": {0xFCF5A0: LIGHTER, 0xFFDA24: LIGHT, 0xB69100: MID, 0xB69002: MID, 0x914800: DARK, 0x904900: DARK, 0x482424: DARKER,
              0x503401: DARKER},
    "back": {0x875403: MID},
    "mask": {0x0099E0: LIGHT, 0x4E67E0: MID, 0x313D84: DARK, 0xF85000: LIGHT, 0xAD2131: MID, 0x4E0E00: DARK,
             0xDA48FF: LIGHT, 0x7826E2: MID, 0x4D2C93: DARK, 0xFDA917: LIGHT, 0xE26F09: MID, 0x944013: DARK},
}


def mixed(colour, other, share):
    return tuple(round(a + (b - a) * share) for a, b in zip(colour, other))


def ramp(light, mid, dark=None, darker=None):
    """Five shades from what's given: a lighter one, and darker ones if there are none"""
    light, mid, dark, darker = (None if c is None else tuple(c) if not isinstance(c, int) else (c >> 16, c >> 8 & 255, c & 255)
                                for c in (light, mid, dark, darker))
    dark = dark or mixed(mid, (0, 0, 0), 0.5)
    return mixed(light, (255, 255, 255), 0.5), light, mid, dark, darker or mixed(dark, (0, 0, 0), 0.4)


STEEL = ramp(0xDADADA, 0x9191B6, 0x4E4E62)


def arcade(lines, skin, front, band, metal):
    """A game's own, by the four turtles' sprite palettes: which pens each part's shades are"""
    sets = {}
    for name, pens in zip(TURTLES, lines):
        def shades(which):
            return ramp(*(pens[i] for i in which))
        mask, body, steel = shades(band), shades(front), shades(metal)
        sets[name] = {"mask": mask, "pads": mask, "belt": (body[MID], body[MID], body[DARK], body[DARKER], body[DARKER]), "buckle": steel,
                      "back": (body[LIGHT], body[MID], body[DARK], body[DARKER], body[DARKER]), "metal": steel, "handle": body,
                      "hilt": steel, "skin": shades(skin), "front": body}
    return sets


def drawn(skin, front, leather, buckle, masks, pads=None):
    sets = {}
    for name, mask in zip(TURTLES, masks):
        sets[name] = {"mask": mask, "pads": pads or mask, "belt": leather, "buckle": buckle, "back": leather, "metal": STEEL,
                      "handle": leather, "hilt": STEEL, "skin": skin, "front": front}
    return sets


def _pairs(text):
    return {int(a, 16): int(b, 16) for a, b in (pair.split(">") for pair in text.split())}


# The others who change: what a colour of the key's becomes
OTHERS = {
    # A denim suit, brown boots, darker hair
    ("Mirage Comic Colors", "April"): _pairs(
        "9f00ff>6484cc 63009f>3e589c 360057>26366c ffce3b>6484cc d5920b>3e589c 77471e>26366c 77540d>26366c 4a80ff>7c9cdc 3029ff>4c68b0 "
        "07008a>26366c ffff00>6484cc 00ff00>3e589c f2b502>4c68b0 26ff00>8a5a3c 1c770c>603c2a 123a0b>38221c ff00ee>4c68b0 a51b9c>3e589c "
        "c25421>6e4230 b74c21>6e4230 e7843c>8c5a3e 7a3e32>4a2a28 733317>4a2a28 c65622>6e4230 7e4033>4a2a28"),
    # A red robe, nothing round his legs, no pattern
    ("Mirage Comic Colors", "Splinter"): _pairs(
        "c1597f>b42c3a 772c61>7a1a2e 331a3e>40101e 11ffa8>b42c3a 00992d>7a1a2e 184e00>40101e ffff00>b42c3a 00ff00>7a1a2e "
        "7f9997>845241 2292ca>845241 d7dddd>c88d4e"),
    # Blue jeans, a grey vest
    ("Mirage Comic Colors", "Casey"): _pairs("939bba>9a9a9e 545e89>62626a 333a5e>404048 777784>5c80bc 403a4f>38508a 2f2234>22305c"),
    # A bluer vest, browner trousers
    ("1987 Cartoon Colors", "Casey"): _pairs("939bba>6ea4d4 545e89>4070a8 333a5e>28487a 777784>8c7c74 403a4f>5a4c48 2f2234>342a2a"),
}


FIRST_LINE = {"Arcade Colors": 16, "Turtles in Time Colors, arcade": 0}   # (the turtles' of the sprites' palettes)


def sets(tmnt, tmnt2):
    """The sets, in the order they're added: name: hero: part: five shades (tmnt, tmnt2: the ROMs, or None)"""
    red = ramp(0xD0342C, 0x921C24, 0x4C1018)
    brown, tan = ramp(0xA06A3C, 0x6E4428, 0x3C241A), ramp(0xC8B890, 0x8C7850, 0x504430)
    plastron, green = ramp(0xDDBB74, 0xA98148, 0x6C4A2C), ramp(0x86A04E, 0x55703A, 0x2A3C28)
    # The SNES game's own values, light to dark: a green for each turtle, as the toys had
    skins = (0x738A39, 0x526929, 0x314918), (0x428A52, 0x396942, 0x003831), (0x7B6900, 0x5A5121, 0x313021), (0x63B24A, 0x528A39, 0x314918)
    bands = [ramp(*c) for c in ((0x4A69E7, 0x005194), (0xFF6900, 0xBD4910), (0x7349A5, 0x523873), (0xE74939, 0xA53000))]
    snes = drawn(None, ramp(0xF6AE20, 0xBE7410, 0x7A4410), brown, ramp(0xDEDEDE, 0x9C9C9C, 0x5A5A5A), bands)
    for name, skin in zip(TURTLES, skins):
        snes[name]["skin"] = ramp(*skin)
    found = {
        "Turtles in Time Colors": snes,
        "Mirage Comic Colors": drawn(green, plastron, brown, tan, [red] * 4, brown),
        "Mirage Comic Colors, own masks": drawn(green, plastron, brown, tan, bands, brown),
        "1987 Cartoon Colors": drawn(ramp(0x7E9C46, 0x546E38, 0x2C4228), ramp(0xE0A848, 0xAE7430, 0x744620), ramp(0xA8683A, 0x784428, 0x40241C),
                              ramp(0xF6E070, 0xCCA038, 0x80602C),
                              [ramp(0x4484E8, 0x2C54B0, 0x1C2C68), ramp(0xFF9030, 0xD85E1C, 0x80301C), ramp(0xA468D8, 0x7040A4, 0x3C2464),
                               ramp(0xEC4034, 0xAC2030, 0x5C1020)]),
    }
    for name, rom in (("Arcade Colors", tmnt), ("Turtles in Time Colors, arcade", tmnt2)):
        if rom:
            found[name] = arcade(rom.palette(0).reshape(-1, 16, 3)[FIRST_LINE[name]:][:4].tolist(), (4, 3, 2), (8, 7, 6, 5), (11, 10), (14, 13, 12))
    return found


def row(palette, parts):
    """A row more for one of a hero's palettes (rows, 256, RGBA): the first of the game's own (1) in these colours"""
    key, usual, out = palette[0], palette[1], palette[1].copy()
    changes = (palette[1:, :, :3] != usual[None, :, :3]).any((0, 2))   # (what no set changes isn't the hero's: his blade's trail)
    for i in np.flatnonzero(changes & (usual[:, 3] > 0)):
        debug, own = (int(c[0]) << 16 | int(c[1]) << 8 | int(c[2]) for c in (key[i], usual[i]))
        for table, colour in ((KEY, debug), (USUAL, own)):
            found = [(part, shades[colour]) for part, shades in table.items() if colour in shades]
            if found:
                part, shade = found[0]
                out[i, :3] = parts[part][shade]
                break
    return out


def recoloured(palette, colours):
    """The same from one of OTHERS, by the key's colours"""
    key, out = palette[0], palette[1].copy()
    for i in np.flatnonzero(out[:, 3] > 0):
        colour = colours.get(int(key[i][0]) << 16 | int(key[i][1]) << 8 | int(key[i][2]))
        if colour is not None:
            out[i, :3] = colour >> 16, colour >> 8 & 255, colour & 255
    return out


# Where a hero is drawn, by the names his sets have there
PLACES = ("HUD/PlayerHUD/{0}/{0}", "Menu/CharacterSelect/{0}/{0}", "Menu/LevelComplete/{0}/{0}", "Menu/Pause/PowerLevel/{0}/{0}",
          "Menu/WorldMap/PlayerPanels/{0}/{0}")


def add(game, work, data, hero, found):
    """The sets' rows to all of a hero's palettes; how many"""
    short = "Leo" if hero == "Leonardo" else hero
    count = 0
    for place in [p.format(short) for p in PLACES] + [f"Players/{hero}/{hero}"]:
        doc = json.loads((work / "anims/2d/Animations" / (place + ".json")).read_text(encoding="utf-8"))
        palette, _ = pack_anims.load_palette(str((game / "Content" / doc["source"].replace("\\", "/")).parent), doc, [])
        palette = np.ascontiguousarray(palette[:, :256])
        rows = [row(palette, parts[hero]) for parts in found.values()] if hero in TURTLES else \
               [recoloured(palette, OTHERS[name, hero]) for name in found if (name, hero) in OTHERS]
        count = len(rows)
        whole = as_drawn(np.concatenate([palette, np.stack(rows)]))
        own = whole[:len(palette)].tobytes()
        path = data / "anim" / place
        for path in (path.with_suffix(".anm"), path.with_name(path.name + "__Menu.anm")):
            if not path.exists():
                if path.name.endswith("__Menu.anm"):   # (only his sprites have one)
                    continue
                raise SystemExit(f"{path} isn't there: convert the game first")
            blob = path.read_bytes()
            head = list(HEAD.unpack_from(blob))
            at, had = HEAD.size + 4 * head[2], head[3]
            if head[4] != 1 or had < len(palette) or blob[at:at + len(own)] != own:
                raise SystemExit(f"{path} doesn't have the game's palettes")
            head[3] = len(whole)
            path.write_bytes(HEAD.pack(*head) + blob[HEAD.size:at] + whole.tobytes() + blob[at + had * 1024:])
    return count


def main():
    from tmnt2_rom import Tmnt2Rom
    from tmnt_rom import TmntRom
    import zipfile
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("roms", type=Path, nargs="*")
    parser.add_argument("--game", type=Path, required=True)
    parser.add_argument("--work", type=Path, required=True)
    parser.add_argument("--data", type=Path, required=True)
    options = parser.parse_args()
    roms = [None, None]
    for path in options.roms:
        with zipfile.ZipFile(path) as z:
            sequel = any(Path(n).name.startswith("063uaa") for n in z.namelist())
        roms[sequel] = (Tmnt2Rom if sequel else TmntRom)(path)
    found = sets(*roms)
    for hero in (*TURTLES, *sorted({h for _, h in OTHERS})):
        print(f"{hero}: {add(options.game, options.work, options.data, hero, found)} more sets of colors")


if __name__ == "__main__":
    main()
