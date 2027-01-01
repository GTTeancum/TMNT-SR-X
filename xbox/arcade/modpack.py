"""Optional art for The Manhattan Project from a separate pack: a folder or a zip with a pack.json and its PNG files. What a
pack leaves out keeps the campaign's own picture. Only pictures change: how long a step lasts and where it hits stay the game's.

pack.json: {"name": "...",
            "sprites": {"F_BARREL": {"sheet": "barrel.png", "frame": [64, 64], "origin": [32, 60]}},
            "panels": {"64": [{"image": "one.png", "seconds": 5}]}}
sprites: by manhattan.h's names, one row of equal frames, one per step, facing left; origin: the point of a frame that's on the floor
(or the middle, as the template has it). panels: 400x240 pictures shown one after another before that stage (76: after the last).

    python modpack.py names
    python modpack.py template <folder> --game <the PC game>     blank sheets with each frame's size, origin and body
    python modpack.py check <pack> --game <the PC game>"""
import argparse
import io
import json
import struct
import sys
import zipfile
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

HERE = Path(__file__).resolve().parent
SCREEN = 400, 240
LARGEST = 512            # a frame's side: what the sprite packer takes
LONGEST = 60             # seconds for a panel
STAGES = range(61, 77)
FPS = 60


class PackError(Exception):
    pass


class Pack:
    def __init__(self, path):
        self.path, self.zip = Path(path), None
        if self.path.is_file() and zipfile.is_zipfile(self.path):
            self.zip = zipfile.ZipFile(self.path)
        elif not self.path.is_dir():
            raise PackError(f"{path}: neither a folder nor a zip")
        try:
            doc = json.loads(self.read("pack.json").decode("utf-8-sig"))
        except ValueError as e:
            raise PackError(f"pack.json: {e}") from None
        if not isinstance(doc, dict) or not all(isinstance(doc.get(k, {}), dict) for k in ("sprites", "panels")):
            raise PackError("pack.json: \"sprites\" and \"panels\" are to be objects")
        self.name, self.sprites, self.panels = str(doc.get("name", self.path.stem)), doc.get("sprites", {}), doc.get("panels", {})

    def read(self, name):
        parts = Path(str(name).replace("\\", "/")).parts
        if not parts or ".." in parts or Path(name).is_absolute() or ":" in str(name):
            raise PackError(f"{name}: not a file inside the pack")
        try:
            return self.zip.read("/".join(parts)) if self.zip else self.path.joinpath(*parts).read_bytes()
        except (KeyError, OSError):
            raise PackError(f"{name}: not in the pack") from None

    def picture(self, name):
        try:
            return Image.open(io.BytesIO(self.read(name))).convert("RGBA")
        except (OSError, Image.DecompressionBombError) as e:
            raise PackError(f"{name}: {e}") from None

    def frames(self, name, count):
        """A sprite's pictures, each with its left and top from the origin"""
        entry = self.sprites[name]
        try:
            (w, h), (x, y), sheet = map(int, entry["frame"]), map(int, entry["origin"]), entry["sheet"]
        except (KeyError, TypeError, ValueError):
            raise PackError(f"{name}: needs \"sheet\", \"frame\" [width, height] and \"origin\" [x, y]") from None
        if not (0 < w <= LARGEST and 0 < h <= LARGEST):
            raise PackError(f"{name}: a frame is 1 to {LARGEST} pixels a side, not {w}x{h}")
        image = self.picture(sheet)
        if image.size != (w * count, h):
            raise PackError(f"{name}: {sheet} is {image.width}x{image.height}; {count} frames of {w}x{h} are {w * count}x{h}")
        out = [image.crop((w * i, 0, w * i + w, h)) for i in range(count)]
        empty = [i + 1 for i, f in enumerate(out) if not f.getchannel("A").getbbox()]
        if empty:
            raise PackError(f"{name}: nothing in frame {', '.join(map(str, empty))}")
        return [(f, -x, -y) for f in out]

    def onto(self, animations, number):
        """These animations (manhattan_figures.figures') with the pack's pictures where it has some"""
        out = dict(animations)
        for name in self.sprites:
            if name not in number:
                raise PackError(f"{name}: no such sprite (modpack.py names)")
            if number[name] not in out:
                continue                       # (not in this stage)
            again, steps = out[number[name]]
            if not replaceable(steps):
                raise PackError(f"{name}: Shredder's Revenge's own sprite plays this; a pack can't replace it")
            new = self.frames(name, len(steps))
            out[number[name]] = again, [(time, (*p, *picture[3:]), attack) for p, (time, picture, attack) in zip(new, steps)]
        return out

    def film(self, stage):
        """What plays before a stage, as film.c has it; None without panels"""
        panels = self.panels.get(str(stage))
        if not panels:
            return None
        if not isinstance(panels, list):
            raise PackError(f"panels {stage}: a list of pictures")
        pages = []
        for panel in panels:
            try:
                image, seconds = self.picture(panel["image"]), float(panel.get("seconds", 5))
            except (KeyError, TypeError, ValueError):
                raise PackError(f"panels {stage}: each needs an \"image\", and \"seconds\" as a number") from None
            if image.size != SCREEN:
                raise PackError(f"{panel['image']}: {image.width}x{image.height}, not {SCREEN[0]}x{SCREEN[1]}")
            if not 0 < seconds <= LONGEST:
                raise PackError(f"{panel['image']}: {seconds} seconds; up to {LONGEST}")
            black = Image.new("RGBA", SCREEN, (0, 0, 0, 255))
            black.alpha_composite(image)
            pages.append((black.convert("RGB"), seconds))
        return film(pages)


def film(pages):
    """Pictures of the screen's size and how many seconds each, as film.c has them"""
    from scenes import COLOURS, changes, event, rgb565
    out, before = [], np.full(SCREEN[0] * SCREEN[1], -1, int)
    for image, seconds in pages:
        flat = image.quantize(256, dither=Image.Dither.NONE)
        colours = np.array(flat.getpalette()[:768], np.uint8).reshape(-1, 3)
        now = np.asarray(flat).astype(int).ravel()
        palette = b"".join(struct.pack("<HH", i, rgb565(c)) for i, c in enumerate(colours))
        out.append(struct.pack("<I", 1) + event(COLOURS, 255, palette) + changes(before, now))
        out += [struct.pack("<I", 0) + bytes(8)] * (max(1, round(seconds * FPS)) - 1)
        before = now
    return struct.pack("<4sHHHHI16s", b"TFLM", 2, *SCREEN, FPS, len(out), b"") + b"".join(out)


def replaceable(steps):
    return all(picture is not None for _, picture, _ in steps)


def known(game):
    """Every sprite a pack may replace: its name and steps"""
    sys.path[:0] = [str(HERE.parents[1] / "tools")]
    import manhattan_art
    import manhattan_figures
    import xnb
    piece = manhattan_art.Pieces(xnb.load_texture, Path(game))
    table = manhattan_figures.named(piece) | manhattan_figures.fugitoid()
    return {n: steps for n, (_, steps) in table.items() if replaceable(steps)}


def check(pack, sprites):
    """All that's wrong with it, not only the first"""
    wrong = []
    for name in pack.sprites:
        try:
            if name not in sprites:
                raise PackError(f"{name}: no such sprite, or one a pack can't replace (modpack.py names)")
            pack.frames(name, len(sprites[name]))
        except PackError as e:
            wrong.append(str(e))
    for stage in pack.panels:
        try:
            if not stage.isdigit() or int(stage) not in STAGES:
                raise PackError(f"panels {stage}: stages are {STAGES[0]} to {STAGES[-1]}")
            pack.film(int(stage))
        except PackError as e:
            wrong.append(str(e))
    return wrong


def template(folder, sprites):
    """Blank sheets: each frame's border, its origin as a cross, the body a blow can hit as a box"""
    folder = Path(folder)
    if folder.exists() and any(folder.iterdir()):
        raise PackError(f"{folder}: not empty")
    folder.mkdir(parents=True, exist_ok=True)
    doc = {"name": "My pack", "sprites": {}, "panels": {}}
    for name, steps in sprites.items():
        left, top = min(p[1] for _, p, _ in steps) - 8, min(p[2] for _, p, _ in steps) - 8
        right, bottom = max(p[1] + p[0].width for _, p, _ in steps) + 8, max(max(p[2] + p[0].height for _, p, _ in steps) + 8, 4)
        w, h, x, y = right - left, bottom - top, -left, -top
        sheet = Image.new("RGBA", (w * len(steps), h))
        d = ImageDraw.Draw(sheet)
        for i, (_, picture, _) in enumerate(steps):
            at = w * i
            d.rectangle((at, 0, at + w - 1, h - 1), outline=(255, 0, 255, 255))
            d.line((at + x - 4, y, at + x + 4, y), fill=(255, 255, 0, 255))
            d.line((at + x, y - 4, at + x, y + 4), fill=(255, 255, 0, 255))
            if len(picture) > 3:
                half, high = picture[3]
                d.rectangle((at + x - half, y - high, at + x + half, y), outline=(0, 255, 255, 255))
        sheet.save(folder / f"{name}.png")
        doc["sprites"][name] = {"sheet": f"{name}.png", "frame": [w, h], "origin": [x, y]}
    (folder / "pack.json").write_text(json.dumps(doc, indent=1), encoding="utf-8")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("what", choices=("names", "template", "check"))
    parser.add_argument("path", type=Path, nargs="?")
    parser.add_argument("--game", type=Path, required=True)
    options = parser.parse_args()
    sprites = known(options.game)
    if options.what == "names":
        for name, steps in sprites.items():
            print(f"{name}: {len(steps)} frame{'s' * (len(steps) > 1)}")
        return
    if not options.path:
        parser.error("which folder or pack?")
    try:
        if options.what == "template":
            template(options.path, sprites)
            print(f"{len(sprites)} blank sheets in {options.path}")
            return
        pack = Pack(options.path)
        wrong = check(pack, sprites)
    except PackError as e:
        raise SystemExit(str(e)) from None
    for w in wrong:
        print(w)
    print(f"{pack.name}: {len(pack.sprites)} sprites, panels before {len(pack.panels)} stages; " + (f"{len(wrong)} to fix" if wrong else "all good"))
    sys.exit(bool(wrong))


if __name__ == "__main__":
    main()
