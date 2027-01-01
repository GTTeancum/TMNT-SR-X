"""Build a bonus campaign's stages (TMNT Arcade's from tmnt.zip, Turtles in Time's from tmnt2.zip, The Manhattan Project's from its NES ROM) from the player's own ROM and the converted game's exports.

Usage: python xbox/arcade/build_campaign.py tmnt.zip --game <PC game dir> --work <converter work dir> --data <TMN3DS data dir>

Writes stage/.../Stage_NN/*.stg (the level's art, walls and camera path), level/Stage_NN.lvl (Shredder's Revenge's enemies,
in pools), anim/Arcade/Stage_NN.anm (the arcade's own figures) and arcade/Stage_NN.arc (its enemy list and animations, for
xbox/arcade/arcade.c).
"""
import argparse
import copy
import json
import os
import struct
import subprocess
import sys
import zipfile
from pathlib import Path

import numpy as np

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), str(HERE.parents[1] / "tools")]

import xnb  # noqa: E402
from tmnt2_rom import SEQUEL, Tmnt2Rom  # noqa: E402
from tmnt_rom import TmntRom  # noqa: E402

import areas as arcade_areas  # noqa: E402
import boss_colors  # noqa: E402
import manhattan  # noqa: E402
import manhattan_story  # noqa: E402
import modpack  # noqa: E402
import scenes as arcade_scenes  # noqa: E402
import sprites as arcade_sprites  # noqa: E402
import time_areas  # noqa: E402

FIRST_STAGE, FIRST_TIME_STAGE, FIRST_THIRD_STAGE = 21, 41, 61

# Arcade soldier kind: Shredder's Revenge's in its place
ENEMIES = {
    0x00: "FootSoldier", 0x01: "FootKatana", 0x02: "FootShortMelee", 0x03: "FootKunai", 0x05: "FootSpear", 0x07: "FootAxe",
    0x09: "FootArbalest", 0x0B: "FootBoomerang", 0x0D: "FootKunai", 0x18: "FootDynamite", 0x4E: "Mouser", 0x53: "RoadkillRodney",
    # Turtles in Time's, by what they carry
    0x100: "FootSoldier", 0x101: "FootSoldier", 0x102: "FootSoldier", 0x103: "FootKatana", 0x104: "FootShortMelee", 0x105: "FootKunai",
    0x106: "FootSpear", 0x107: "FootAxe", 0x108: "FootKunai", 0x109: "FootBoomerang", 0x10A: "FootDynamite", 0x10B: "FootArbalest",
    0x10C: "StoneWarrior", 0x10D: "StoneWarrior", 0x10E: "StoneWarrior", 0x10F: "StoneWarriorGrenadier", 0x110: "StoneWarriorGrenadier",
    0x111: "StoneWarriorGrenadier", 0x112: "StoneWarriorGrenadier",
    0x154: "FootArbalest",
    **{manhattan.THIRD | kind: name for kind, name in manhattan.SOLDIERS.items()},
}
POOL_SIZE = 8
PUPPETS = 36  # (actors.c's)

# Boss kind: (the Shredder's Revenge animations it wears, their palette row, how many)
BOSSES = {
    0x0F: ("Bosses\\Shredder\\Shredder", 1, 3), 0x10: ("Bosses\\Bebop\\Bebop", 1, 1),
    0x11: ("Bosses\\Rocksteady\\Rocksteady", 1, 1), 0x1D: ("Bosses\\Traag\\Traag", 0, 1),
    0x1E: ("Enemies\\StoneWarrior\\StoneWarriorBlueStone", 0, 1), 0x65: ("Bosses\\Krang\\Krang", 1, 1),
    0x141: ("Enemies\\PizzaMonster\\PizzaMonster", 0, 8),
    0x115: ("Bosses\\Baxter\\Baxter", 0, 1), 0x116: ("Bosses\\Metalhead\\Metalhead", 0, 1),
    0x177: ("Bosses\\Leatherhead\\Leatherhead", 0, 1), 0x113: ("Bosses\\Krang\\Krang", 0, 1), 0x114: ("Bosses\\Krang\\Krang", 0, 1),
    0x11D: ("Bosses\\Shredder\\Shredder", 0, 1),
    0x11B: ("Bosses\\Tokka\\Tokka", 0, 1), 0x11C: ("Bosses\\Rahzar\\Rahzar", 0, 1),
    manhattan.ROCKSTEADY: ("Bosses\\Rocksteady\\Rocksteady", 0, 1), manhattan.GROUNDCHUCK: ("Bosses\\Groundchuck\\Groundchuck", 0, 1),
    manhattan.DIVER: ("Enemies\\Foot\\Foot", 7, 7),
    0x283: ("Bosses\\Slash\\Slash", 0, 1), 0x284: ("Bosses\\Bebop\\Bebop", 0, 1), 0x285: ("Bosses\\Dirtbag\\Dirtbag", 0, 1),
    0x286: ("Enemies\\Foot\\Foot", 7, 1), 0x28E: ("Enemies\\Foot\\Foot", 7, 1), 0x287: ("Bosses\\Leatherhead\\Leatherhead", 0, 1),
    0x288: ("Bosses\\Rahzar\\Rahzar", 0, 1), 0x289: ("Bosses\\Shredder\\Shredder", 0, 1), 0x28A: ("Bosses\\Tokka\\Tokka", 0, 1),
    0x28B: ("Bosses\\Krang\\Krang", 0, 2), 0x28C: ("Bosses\\SuperShredder\\SuperShredder", 0, 1), 0x28D: ("Bosses\\Shredder\\Shredder", 0, 1),
}


def read_json(path):
    return json.loads(Path(path).read_text(encoding="utf-8"))


def player_start(area):
    return [getattr(area, "start", 0) + 120, area.path[0][1] + 72, 0]


def party_starts(area):
    """Where each of four players begins: around the first one's place, those of these there's floor at"""
    x, y, z = player_start(area)
    around = [(0, 0), (-28, -16), (28, -16), (0, -32), (-28, 16), (28, 16), (56, 0), (-56, 0), (84, 0)]
    floor = [(x + dx, y + dy) for dx, dy in around if np.asarray(area.floor(np.array([x + dx]), np.array([y + dy - arcade_areas.TOP]))).all()]
    return [[*p, z] for p in (floor + [(x, y)] * 4)[:4]]


def stage_doc(template, scene, art, area, intro):
    """The template stage's document with only the arcade's picture in it"""
    doc = {k: copy.deepcopy(template[k]) for k in ("priorities", "backgroundColor")}
    doc.update(music=area.music, musicIntro=intro, playfieldSize=[area.width, area.height], heightmap=arcade_areas.heightmap(area),
               cameraPath=[list(p) for p in area.path], anims=[], source=scene, objects=[
                   {"type": "BeatEmUpCamera", "name": "ArcadeCamera", "pos": [0, 0, 0], "priority": "Default",
                    "startActive": True, "baseScene": False},
                   {"type": "PlayerSpawnPoint", "name": "ArcadeStart", "pos": player_start(area), "priority": "Default",
                    "startActive": True, "baseScene": False}])
    doc["textures"] = [{
        "common": {"type": "TextureGameObject", "name": name, "pos": [*(x if isinstance(x, list) else (x, 0)), 0], "priority": priority,
                   "startActive": True, "baseScene": True},
        "texture": name, "crop": [0, 0, 0, 0], "origin": [0, 0], "parallax": list(parallax) if isinstance(parallax, tuple) else [parallax, 0], "flipH": False, "flipV": False,
        "rotation": 0, "color": [255, 255, 255, 255], "translucent": False} for name, priority, parallax, x in art]
    return doc


def enemy_models(work):
    """For each SR enemy type used, a run-in soldier of a real stage to copy, and the stage it's from"""
    models = {}
    for path in sorted((work / "level").glob("Stage_??.json")):
        level = read_json(path)
        candidates = [o for p in level["pools"] if not p["key"].startswith("SceneInstance") for o in p["objects"][:1]]
        for o in candidates + level["objects"]:
            if o["type"] in set(ENEMIES.values()) and (o["type"] not in models or
                                                       (not models[o["type"]][0].get("pool") and o in candidates)):
                models[o["type"]] = (o, level)
    missing = set(ENEMIES.values()) - set(models)
    if missing:
        raise SystemExit(f"No Shredder's Revenge enemy to stand in: {', '.join(sorted(missing))}")
    return models


def soldier_clothes(game, models):
    """Each kind of soldier's three cloth colors, light to dark: where the types' rows of their palette differ"""
    palette = xnb.load_texture(str(game / "Content/2d/Animations/Enemies/Foot/FootPalette.zxnb"))
    rows = {k: palette[models[t][0]["props"]["ShaderPaletteIndex"]] for k, t in ENEMIES.items() if t.startswith("Foot")}
    cloth = [i for i in range(256) if any((row[i] != rows[0][i]).any() for row in rows.values())]
    if len(cloth) != 3:
        raise SystemExit(f"The Foot soldiers' palette has {len(cloth)} cloth colors, not 3")
    return {k: sorted((tuple(int(c) for c in row[i][:3]) for i in cloth), key=sum, reverse=True) for k, row in rows.items()}


def pooled(model, key, name, count, **changes):
    copies = []
    for i in range(count):
        o = copy.deepcopy(model)
        o.pop("room", None)
        o["props"].update(Name=f"POOLED_Arcade{name}_{i:03d}", Id=f"arcade-{name}-{i}", Active=False, Disposed=True, PoolObject=True,
                          StartActive=True, Position=[0, 0, 0], InitialPosition=[0, 0, 0], Trigger="CameraView", Strategy="RunIn",
                          SpawnAnimation="", RunInDistanceInstance=0, **changes)
        copies.append(o)
    return {"key": f"Arcade\\{key}", "objects": copies}


def road_objects(area, number, work):
    """An area that goes by on its own: Shredder's Revenge's own scrolling road, with the arcade's pictures, and boards to ride.
    A layer: its name, its picture, how much of the speed it has, what it's behind, where it starts and after how many pixels it comes again"""
    level = read_json(work / "level/Stage_08.json")
    found = {o["type"]: copy.deepcopy(o) for o in level["objects"] if o["type"] in ("AutoScrollController", "VehicleSpawner")}
    road, rate = found["AutoScrollController"]["props"], [60 * area.rate, 0, 0]
    base = road["LayerInfos"][0]
    road["LayerInfos"] = [dict(copy.deepcopy(base), Name=name, AnimationSetPath=f"2d\\Animations\\Arcade\\Road_{number}", Animation=name,
                               ParallaxFactorX=factor, ParallaxFactorY=0, ParallaxFactor=[factor, 0], RepeatSpacingX=every,
                               RepeatSpacingY=area.height, RepeatSpacing=[every, area.height], OffsetX=x, OffsetY=0, Offset=[x, 0],
                               Priority=priority, Visible=True) for name, _, factor, priority, x, every in area.layers]
    road.update(InitialSpeed=rate, InitialMaxSpeed=rate, InitialAcceleration=[0, 0, 0])
    found["VehicleSpawner"]["props"]["VehicleStartingType"] = area.ride + "Player"
    return list(found.values())


def level_doc(template, scene, models, used, bosses, area, number, work, data):
    level = {k: copy.deepcopy(v) for k, v in template.items() if k not in ("objects", "pools", "cutscenes", "groups")}
    wanted = {"BeatEmUpCamera", "WaypointContainer", "PlayerSpawnPoint"}
    objects = [copy.deepcopy(o) for o in template["objects"] if o["type"] in wanted]
    first = next(o for o in objects if o["type"] == "PlayerSpawnPoint")
    objects = [o for o in objects if o["type"] != "PlayerSpawnPoint"]
    path = area.path
    for o in objects:
        p = o["props"]
        spot = [0, 0, 0]
        p["Position"], p["InitialPosition"], p["Position2D"] = spot, list(spot), spot[:2]
        if o["type"] == "WaypointContainer":
            p["Waypoints"] = [{"$type": "WaypointInfo", "X": x, "Y": y, "Position": [x, y], "Tolerance": 0} for x, y in path]
            legs = [(np.hypot(b[0] - a[0], b[1] - a[1]), a, b) for a, b in zip(path, path[1:])]
            length, gone, p["SegmentInfo"] = float(sum(n for n, _, _ in legs)), 0.0, []
            for n, a, b in legs:
                p["SegmentInfo"].append({"$type": "WaypointSegmentInfo", "StartRatio": gone / length, "EndRatio": (gone + float(n)) / length,
                                         "Length": float(n), "Direction": [(b[0] - a[0]) / float(n), (b[1] - a[1]) / float(n)]})
                gone += float(n)
            p["Length"] = length
    for k, spot in enumerate(party_starts(area)):
        o = copy.deepcopy(first)
        name = f"ArcadeStart{k}"
        o["props"].update(PlayerIndex=k, Position=spot, InitialPosition=list(spot), Position2D=spot[:2], Name=name, GameObject="@" + name,
                          RecursiveChildren=["@" + name])
        objects.append(o)
    if area.layers:
        objects += road_objects(area, number, work)
    pools = [copy.deepcopy(p) for p in template["pools"] if not p["key"].startswith(("SceneInstance", "Enemy\\Foot"))]
    if area.layers:  # (the boards' dust, sparks and wrecks)
        boards = ("FX\\Cheapskate", "FX\\Footboard") if area.ride.startswith("Hover") else "FX\\Cheapskate"
        pools += [copy.deepcopy(p) for p in read_json(work / "level/Stage_08.json")["pools"] if p["key"].startswith(boards)]
    known = {p["key"] for p in pools}
    for kind in {*used, "FootSoldier"}:
        model, source = models[kind]
        for p in source["pools"]:  # (its projectiles and effects)
            if p["key"] not in known and p["key"].startswith(("Projectile", "FX")):
                pools.append(copy.deepcopy(p))
                known.add(p["key"])
        for part in ("attacks", "particles", "strings"):
            for name, value in source[part].items():
                level[part].setdefault(name, copy.deepcopy(value))
        if kind in used:
            pools.append(pooled(model, kind, kind, POOL_SIZE, **({"VehicleStartingType": area.ride + "Foot"} if area.layers else {})))
    body = models["FootSoldier"][0]  # (what shows the arcade's objects: actors.c gives it its own code)
    pools.append(pooled(body, "Actor", "Actor", PUPPETS, AnimationSet=f"2d\\Animations\\Arcade\\Stage_{number}", ShaderPaletteIndex=0))
    for kind in bosses:
        art, row, count = BOSSES[kind]
        art = boss_colors.pack(data, art, kind)
        pools.append(pooled(body, f"Boss{kind:02x}", f"Boss{kind:02x}", count, AnimationSet=f"2d\\Animations\\{art}", ShaderPaletteIndex=row))
    level.update(scene=scene, objects=objects, pools=pools, cutscenes={}, groups={})
    return level


def check_cycles(path, cycles):
    """The picture's palettes must have each changing color's mark, once: arcade.c finds it by that"""
    stage = path.read_bytes()
    sheets, groups = struct.unpack_from("<H", stage, 6)[0], struct.unpack_from("<H", stage, 60)[0]
    entries = [stage[at:at + 3] for at in range(64 + 4 * sheets, 64 + 4 * sheets + 1024 * groups, 4)]
    lost = [mark for mark, _ in cycles.values() if not 1 <= entries.count(bytes(mark)) <= groups]
    if lost:
        raise SystemExit(f"{path.name}: {len(lost)} of {len(cycles)} changing colors aren't in its palettes: {lost}")


def cycles_file(cycles):
    """The picture's colors that change: each one's mark in it, how many steps, then each step's frames and color"""
    out = b""
    for mark, steps in cycles.values():
        out += struct.pack("<4B", *mark, len(steps))
        for frames, value in steps:
            out += struct.pack("<4B", frames, *((value >> s & 31) * 255 // 31 for s in (0, 5, 10)))
    return out


def crowd_word(crowds):
    """How many can be in before the screen waits, less one, by rank: three bits each, the last for every rank from 4"""
    return sum(min(n - 1, 7) << 3 * i for i, n in enumerate(crowds[:5]))


def spawn_file(spawns, area, pools, soldiers, animations, counts, following, offsets, cycles, sequel=False, crowds=(), third=False):
    road = bool(area.layers)
    end = area.length if road or getattr(area, "endless", 0) and third else area.width
    base = manhattan.THIRD if third else SEQUEL if sequel else 0
    table = bytes(pools.index(ENEMIES[k]) if k in soldiers else 0xFF for k in range(base, base + 128))
    passing = (area.passing, area.back[0].shape[1]) if sequel and area.passing else (0, 0)
    out = struct.pack("<IHHHHHHhBBHHhhHHhHHH", 0x43524154, 5, len(pools), len(spawns), following, 0 if road else getattr(area, "start", 0) + 352, end, area.floor_base,
                      area.area + (manhattan.AREA if third else time_areas.AREA if sequel else 0), area.last or 0, *counts, area.rate if road else 0, area.exit, len(cycles), crowd_word(crowds), *passing, getattr(area, "endless", 0), manhattan.AT_ONCE if third else 0) + table
    for kind in pools:
        out += f"Arcade\\{kind}".encode().ljust(48, b"\0")
    out += animations
    for s in spawns:
        depth = s.y - 0x10000 if s.y & 0x8000 else s.y
        out += struct.pack("<HhhBBBB", max(0, min(s.scroll, end)), depth, s.height, s.flags, s.kind & 0xFF, s.parameter,
                           offsets(s.kind))
    return out + cycles_file(cycles)


def road_pictures(area, number, data, pack_anims):
    """The scrolling layers' pictures, as the animation set they're drawn from"""
    cache, animations, names = {}, [], []
    for name, picture in ({layer[0]: layer[1] for layer in area.layers} | getattr(area, "pieces", {})).items():
        names.append(name)
        cache[os.path.join(os.path.dirname("arcade-art/2d/Animations/Arcade/x"), name + ".zxnb")] = arcade_areas.with_top(picture)
        animations.append({"name": name, "cycleOnLastFrame": False, "freezeOnAllowedFrames": False, "frames": [
            {"rect": [0, 0, picture.shape[1], area.height], "pos": [0, 0], "tex": len(names) - 1, "duration": 1.0, "freezable": False,
             "anchors": [], "attack": [], "vulnerable": [], "messages": []}]})
    doc = {"source": f"2d/Animations/Arcade/Road_{number}", "textures": names, "baseTextureCount": len(names), "palette": "",
           "animations": animations}
    cache = {os.path.join(os.path.dirname(os.path.join("arcade-art", doc["source"])), n + ".zxnb"): v for n, v in zip(names, cache.values())}
    pack_anims.pack_set(doc, "arcade-art", str(data), f"anim/Arcade/Road_{number}.anm", cache)


# The Manhattan Project's levels by their first stages: each begins with its card
LEVELS = {61: 1, 62: 2, 64: 3, 65: 4, 67: 5, 69: 6, 71: 7, 73: 8}


def story(rom, pack, stage):
    """Its film before a stage: the pack's panels, or the NES game's own pages"""
    film = pack.film(stage) if pack else None
    pages = [] if film else manhattan_story.pages(rom, stage, LEVELS.get(stage))
    return film or (modpack.film(pages) if pages else None)


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("rom", type=Path)
    parser.add_argument("--game", type=Path, required=True, help="the PC game (its sounds and music)")
    parser.add_argument("--work", type=Path, required=True, help="the converter's work folder (its JSON exports)")
    parser.add_argument("--data", type=Path, required=True, help="the converted TMN3DS data folder to add to")
    parser.add_argument("--pack", type=Path, help="other art for The Manhattan Project (modpack.py)")
    parser.add_argument("--stages", type=int, nargs="+", help="only these again (the others built before)")
    options = parser.parse_args()
    work, data = options.work.resolve(), options.data.resolve()
    os.environ["TMN_EXTRACTED"] = str(work)
    import pack_level
    import pack_stages

    import pack_anims
    third, sequel = not zipfile.is_zipfile(options.rom), False
    if not third:
        with zipfile.ZipFile(options.rom) as z:
            sequel = any(Path(n).name.startswith("063uaa") for n in z.namelist())
    rom = (manhattan.Tmnt3Rom if third else Tmnt2Rom if sequel else TmntRom)(options.rom)
    if options.pack and not third:
        parser.error("--pack is for The Manhattan Project")
    pack = modpack.Pack(options.pack) if options.pack else None
    first = FIRST_THIRD_STAGE if third else FIRST_TIME_STAGE if sequel else FIRST_STAGE
    models = enemy_models(work)
    level_template = read_json(work / "level/Stage_01.json")
    stage_template = read_json(work / "stages" / (level_template["scene"].replace("\\", "/") + ".json"))
    art = {}
    load_texture = xnb.load_texture
    xnb.load_texture = lambda path: art[Path(path).stem] if Path(path).stem in art else load_texture(path)
    clothes = soldier_clothes(options.game, models)
    sounds, ported = [], manhattan.areas(rom, load_texture, options.game) if third else (time_areas if sequel else arcade_areas).areas(rom)
    for place, area in enumerate(ported):
        number = first + place
        following = number + 1 if place + 1 < len(ported) else 0
        if options.stages and number not in options.stages:
            continue
        scene = f"2d\\Level\\Scene2d\\Stage\\Stage_{number}\\Arcade_{number}"
        art[f"Arcade_{number}"] = area.art
        pictures = [(f"Arcade_{number}", "BG/Main Ground" if not area.layers else "BG/Background 09", 0, 0)]
        if (sequel or third) and area.back:
            art[f"Back_{number}"], *moved = area.back
            pictures[:0] = [(f"Back_{number}", "BG/Background 09", *moved)] * (2 if area.passing else 1)  # (one after the other)
        if area.front is not None:
            rate = area.front_rate
            art[f"Front_{number}"] = arcade_areas.with_top(area.front)
            pictures.append((f"Front_{number}", "Foreground", rate - 1, ((1 - rate) * -(time_areas.VIEW_W / 2) - area.front_at) / rate))
        intro = area.music.replace("_Loop_A", "_Intro").replace("_Loop", "_Intro")
        if not (data / "music" / f"{intro}.mus").is_file():
            intro = ""
        doc = stage_doc(stage_template, scene, pictures, area, intro)
        pack_stages.pack_stage(doc, str(work), str(data), f"stage/Stage/Stage_{number}/Arcade_{number}.stg",
                               str(work / "anims"), None)
        check_cycles(data / f"stage/Stage/Stage_{number}/Arcade_{number}.stg", rom.scenery_cycles(area.area))
        if area.layers:
            road_pictures(area, number, data, pack_anims)

        spawns = manhattan.spawns(rom, area) if third else rom.spawns(area.area)
        if not sequel and not third:
            spawns = sorted(spawns + area.extra, key=lambda s: s.scroll)
        kinds = {s.kind for s in spawns} | ({area.last, area.exit} - {0, None})
        if not sequel and not third:
            kinds |= ({0xF3, 0x11} if area.area == 1 else {0x54} if area.area == 7 else set()) | ({0xF0} if area.area < 2 else set())
        if third:
            figures, animations, counts, names = manhattan.figures(area, pack)
            fighters = {k for k in kinds if k & 0x7F in manhattan.FIGHTERS and not k & 0x80}
            objects, soldiers, missing = {k for k in kinds if k & 0x80} | fighters, {manhattan.PLAIN}, []
            if manhattan.DIVERS in kinds or {k & 0xFF for k in kinds} & (manhattan.WITH_BODIES | {0xE4, 0xE6}):
                objects.add(manhattan.DIVER)
            if {k & 0xFF for k in kinds} & {0xC9, 0xCA, 0x72, 0x86, 0x8E}:
                soldiers.add(manhattan.THIRD | 0x71)
            if 0x28C in kinds:                  # (Shredder first)
                objects.add(0x28D)
        else:
            figures, animations, counts, objects, soldiers, names, missing = arcade_sprites.area_sprites(
                rom, area.area, kinds, [k for k in BOSSES if k not in (0x0F, 0x65)], clothes)  # (more doubles than bodies; Krang's head is the arcade's)
        if missing:
            print(f"  nothing at {' '.join(hex(k) for k in missing)}")
        figures.pack(f"Stage_{number}", pack_anims, data, f"anim/Arcade/Stage_{number}.anm")
        (data / "arcade").mkdir(exist_ok=True)
        for ahead in range(1 if following else 2):   # (a film has the sounds of the stage it's before, the ending the last one's)
            before = area.area + ahead + (SEQUEL if sequel else 0)
            if third:
                shown, film = data / "arcade" / f"Stage_{number + ahead}.flm", story(rom, pack, number + ahead)
                shown.write_bytes(film) if film else shown.unlink(missing_ok=True)   # (an earlier pack's)
            if not third and before in arcade_scenes.SCENES:
                film, heard = arcade_scenes.film(rom, before, f"Stage_{number}")
                (data / "arcade" / f"Stage_{number + ahead}.flm").write_bytes(film)
                print(f"  its scene: {len(film) / 1048576:.1f} MB")
                names |= heard
        soldiers |= (kinds - objects) & set(ENEMIES)
        used = sorted({ENEMIES[k] for k in soldiers})
        level = work / "arcade" / f"Stage_{number}.json"
        level.parent.mkdir(exist_ok=True)
        level.write_text(json.dumps(level_doc(level_template, scene, models, used, sorted(objects & set(BOSSES)), area, number, work, data)),
                         encoding="utf-8")
        (data / "level").mkdir(exist_ok=True)
        sys.argv = ["pack_level.py", str(level), str(data / "level" / f"Stage_{number}.lvl")]
        pack_level.main()
        (data / "arcade").mkdir(exist_ok=True)
        (data / "arcade" / f"Stage_{number}.arc").write_bytes(
            spawn_file(spawns, area, used, soldiers, animations, counts, following,
                       rom.offset, rom.scenery_cycles(area.area), sequel, rom.crowds(area.area) if sequel else (), third))
        print(f"Stage {number}: area {area.area}, {area.width}x{area.height}, {len(spawns)} spawns, {len(figures.frames)} figures; left out: " +
              (" ".join(f"{k:02x}" for k in sorted(kinds - objects - soldiers)) or "nothing"))
        scene_json = work / f"arcade_scene_{number}.json"  # (its music)
        scene_json.write_text(json.dumps({"music": doc["music"], "musicIntro": doc["musicIntro"]}), encoding="utf-8")
        env = dict(os.environ, STAGE_JSON=str(scene_json), SKIP_CHARACTER_BANKS="1", SOUND_CACHE=str(work / "audio/cache"),
                   EXTRA_SOUNDS=",".join(sorted(names)))
        sounds.append(subprocess.Popen([sys.executable, str(HERE.parents[1] / "tools/pack_sounds.py"), str(options.game.resolve()),
                                        str(data), str(level), f"Stage_{number}"], env=env, stdout=subprocess.DEVNULL))
        if len(sounds) == 2:  # (each of the first two packs the shared banks)
            sounds[0].wait()
            sounds[1].wait()
    if any([p.wait() for p in sounds]):  # (all waited for)
        raise SystemExit("A stage's sounds couldn't be packed")


if __name__ == "__main__":
    main()
