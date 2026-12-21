#!/usr/bin/env python3
"""Construct a *new*, local Scene 1 pack from owned arcade and SR data. Never edits the base game."""
import argparse
from copy import deepcopy
import json
import math
import os
from pathlib import Path
import subprocess
import sys
import tempfile

import numpy as np
from PIL import Image

from arcade_data import ImageData, art_and_route, spawn_records

HERE = Path(__file__).resolve().parent
TOOLS = HERE.parents[1] / "tools"


def placed(kind, name, pos, active, extra=None):
    props = dict(Name=name, Position=pos, InitialPosition=pos, StartActive=active)
    props.update(extra or {})
    return dict(type=kind, props=props)


def create_level(base, spec, areas):
    # The owned SR stage is used only as a library of class settings, player's
    # classes, particle effects and actor pools (Rocksteady's projectiles etc).
    if int(base["stage"]) != spec["bankStage"] or base.get("gameMode", "Arcade") != "Arcade":
        raise ValueError("This adapter requires the Arcade (not Story) export of SR Stage_02")
    catalog = {}
    for obj in base["objects"]:
        if not obj.get("pool"):
            catalog.setdefault(obj["type"], obj)
    boss_type = spec["boss"]["actor"]
    if boss_type not in catalog or "FootSoldier" not in catalog:
        raise ValueError("Expected the single-Rocksteady Arcade stage export with native Foot soldiers")
    lv = deepcopy(base)
    lv.update(scene=r"2d\Level\Scene2d\Arc89\Scene1", externalStage="arc89/scene1.stg",
              groups={}, objects=[], cutscenes={}, gameMode="Arcade")
    # Stage-bound template pools are not portable. Standard player, projectile and FX pools stay native.
    lv["pools"] = [p for p in lv["pools"] if not p["key"].startswith("SceneInstance:")]
    width = sum(a["width"] for a in areas)
    fw, fh = spec["view"]["width"], spec["view"]["height"]
    top, bottom = spec["lane"]["top"], spec["lane"]["bottom"]
    objects = lv["objects"]
    objects.append(placed("BeatEmUpCamera", "Camera", [fw / 2, fh / 2, 0], True))
    objects.append(placed("PlayerSpawnPoint", "Entry", [112, (top + bottom) // 2, 0], True))
    def clamp(v, lo, hi):
        return max(lo, min(v, hi))

    report = {"actors": {}, "adaptations": [], "unmapped": {}, "scenery": {}, "areas": []}
    # Base X spacing and door placement are donor events. Native wave gates are
    # a deliberate SR adaptation: nearby events share a fight, capped to avoid
    # the original game’s camera moving on before SR enemies can finish.
    gates = []
    for a in areas:
        last_gate = None
        placed_count = 0
        for rec in a["spawns"]:
            key = f"{rec.kind:02x}"
            variants = spec["roles"].get(key)
            if not variants:
                bucket = "scenery" if key in spec["knownScenery"] else "unmapped"
                report[bucket][key] = report[bucket].get(key, 0) + 1
                continue
            variant = next((v for v in variants if v in catalog), "FootSoldier")
            # Camera left edge at this entry, relative to where this area's spawn scroll began.
            anchor = a["offset"] + clamp(round((rec.scroll - a["spawnBase"]) * a["scale"]), 0, a["width"] - 1)
            left = clamp(anchor, 0, width - fw)
            if last_gate is None or left - last_gate["left"] >= spec["arenaSpacing"]:
                last_gate = {"left": left, "waves": []}
                gates.append(last_gate)
            flags = rec.flags & 15
            # The arcade record’s lower nibble is a cabinet difficulty threshold. The
            # SR party-count flags mean something different. Don’t conflate them:
            # include records admitted by the chosen cabinet value and keep all 4 seats.
            if flags > a["arcadeThreshold"]:
                continue
            if not last_gate["waves"] or len(last_gate["waves"][-1]) >= 4:
                last_gate["waves"].append([])
            edge = 30 if rec.flags & 0x40 else fw - 30
            p = [last_gate["left"] + edge, clamp(round(a["yToHost"](rec.y)), top + 8, bottom - 8), 0]
            enemy = deepcopy(catalog[variant])
            name = f"Arcade{a['id']}_{placed_count}"
            enemy["props"].update(Name=name, Id=name, InitialPosition=p, Position=p, StartActive=False)
            enemy.pop("spawnCoordinator", None)
            enemy.pop("pool", None)
            index = len(objects)
            objects.append(enemy)
            last_gate["waves"][-1].append(index)
            placed_count += 1
            report["actors"][variant] = report["actors"].get(variant, 0) + 1
            if variant != variants[0] and [key, variant] not in report["adaptations"]:
                report["adaptations"].append([key, variant])
        if a["id"] == spec["areas"][0]["id"] and not placed_count:
            raise ValueError("No opening-area Foot records were mapped; refusing a boss-only conversion")
        report["areas"].append({"id": a["id"], "width": a["width"], "sourceScroll": a["segments"],
                                "sourceSpawnRecords": len(a["spawns"]), "mappedActors": placed_count})

    # The cabinet creates Rocksteady from the drill sequence, not an ordinary
    # spawn-list entry. Make him the final wave, *after* every apartment Foot.
    final = width - fw
    bpos = [final + fw - 80, (top + bottom) // 2, 0]
    boss = deepcopy(catalog[boss_type]); boss.pop("spawnCoordinator", None)
    props = boss["props"]
    props.update(Name="ArcadeBoss", Id="ArcadeBoss", Position=bpos, InitialPosition=bpos,
                 StartActive=False, MidBoss=False, IntroCutsceneObjectName="", OutroCutsceneObjectName="",
                 PostCreditCutsceneObjectName="", Summons=[])
    # boss.inl uses these four absolute points for his hop/blast pattern.
    # His RoamPacingArea and GrenadeRainRandomArea are relative to their center.
    for side, x in (("Left", final + 48), ("Right", final + fw - 48)):
        for end, y in (("Top", top + 12), ("Bottom", bottom - 12)):
            props["AttackPosition" + end + side] = [x, y]
    idx = len(objects)
    objects.append(boss)
    final_gate = gates[-1] if gates and gates[-1]["left"] == final else {"left": final, "waves": []}
    if not gates or gates[-1] is not final_gate:
        gates.append(final_gate)
    final_gate["waves"].append([idx])

    # CameraBlockTrigger consumes an ordered array of blocks on native SR's camera path.
    # Its trigger is a strict greater-than: use a reachable ratio at both endpoints.
    gates = [g for g in gates if g["waves"]]
    for number, gate in enumerate(gates):
        if len(gate["waves"]) > 32:
            raise ValueError("Too many waves in a single native camera block")
        waves = []
        for j, members in enumerate(gate["waves"]):
            name = f"Wave{number}_{j}"
            lv["groups"][name] = {"type": "Group", "members": members}
            waves.append(dict(Group=name, StartActive=False, EnemyThresholdToNextWave=0,
                              DelayToNextWave=0, AvailableDifficulty="All"))
        left = gate["left"]
        ratio = left / max(1, width - fw)
        # Negative epsilon at 0 lets the first arena request its fight immediately.
        objects.append(placed("CameraBlockTrigger", f"Arena{number}", [left, 0, 0], True,
                              dict(Zone=[0, 0, fw, fh], PathPosRatio=ratio - .001,
                                   PathMin=max(0.,ratio - .003), PathMax=min(1.,ratio + .003),
                                   TriggerPoint="Mid", IntroWave=None, EndOfBlockActivation=[], Waves=waves)))
    if len(gates) > 32 or len(objects) > 900:
        raise ValueError("Scene exceeds the native encounter budget")
    report.update(boss=boss_type, gates=len(gates), waves=sum(len(g["waves"]) for g in gates))
    return lv, report


def stage_art(spec, areas, output):
    import pack_stages
    width = sum(a["width"] for a in areas)
    fw, fh = spec["view"]["width"], spec["view"]["height"]
    top, bottom = spec["lane"]["top"], spec["lane"]["bottom"]
    # Physical walls, separate from the painted pixels. No arcade actor or
    # floor physics code is present at runtime: SR heroes use SR collision.
    cols, rows = math.ceil(width / 8), math.ceil(fh / 8)
    heights = []
    for y in range(rows):
        for x in range(cols):
            heights.append(32767 if y * 8 < top or y * 8 > bottom or x == 0 or x == cols - 1 else 0)
    scene = dict(priorities=[{"name":"Background","background":True},{"name":"Default","background":False}],
                 textures=[], anims=[], objects=[], music="", musicIntro="", playfieldSize=[width,fh],
                 backgroundColor=[0,0,0,255], cameraPath=[[fw/2,fh/2],[width-fw/2,fh/2]],
                 heightmap=dict(width=cols,height=rows,tileSize=8,heights=heights,
                                flags=[0x80 if h else 0x100 for h in heights]))
    for kind, pos in (("BeatEmUpCamera", [fw/2,fh/2,0]),("PlayerSpawnPoint", [112,(top+bottom)//2,0])):
        scene["objects"].append(dict(type=kind,name=kind,pos=pos,priority="Default",startActive=True))
    strips = {}
    for a in areas:
        art = a["art"]
        # A sheet per typical screen-width strip, packed by the existing atlas;
        # do not bake actors or capture screenshots of the arcade output.
        for x in range(0, art.width, 256):
            name = f"area{a['id']}_{x}"
            img = art.crop((x,0,min(x + 256, art.width),art.height)).convert("RGBA")
            strips[name] = np.asarray(img, dtype=np.uint8)
            scene["textures"].append(dict(texture=name,crop=[0,0,img.width,img.height],origin=[0,0],
                parallax=[1,1],color=[255]*4,common=dict(pos=[a["offset"]+x,0,0],priority="Background",startActive=True)))
    pack_stages.pack_stage(scene, "", str(output), "arc89/scene1.stg", "", None, texture_loader=strips.__getitem__)


def import_pack(args):
    spec = json.loads((HERE / "scene1.json").read_text(encoding="utf8"))
    sys.path.insert(0, str(TOOLS))
    sys.path.insert(0, str(args.donor.resolve(strict=True) / "tools"))
    import tmnt_rom, tmnt_graphics
    owned = tmnt_rom.load_set(args.rom)
    program = ImageData(tmnt_rom.build_program(owned))
    tiles = tmnt_graphics.tiles_for_chips(tmnt_rom.build_tiles(owned))
    del owned
    areas = []
    offset = 0
    for section in spec["areas"]:
        area = section["id"]
        art, segs, spawn0 = art_and_route(program, tiles, tmnt_graphics, area)
        # One cabinet screen approximately fills an SR arena. Hold the same
        # pixel transform for every room; no interpolation between tile pixels.
        scale = spec["view"]["width"] / 320
        w = round(art.width * scale)
        # Board sprite Y counts upward (256 - screen_y gives feet from the top).
        # Use the spawn scroll's baseline, not the background layer's baseline.
        start_y = program.n(0x0479e6 + 8 * area, 4) >> 8
        def to_host(y, start=start_y):
            return (start - y) * spec["view"]["height"] / 256
        areas.append(dict(id=area, width=w, offset=offset, segments=segs, spawnBase=spawn0, scale=scale,
                          arcadeThreshold=args.arcade_threshold, yToHost=to_host, spawns=list(spawn_records(program, area)),
                          art=art.resize((w,spec["view"]["height"]), Image.Resampling.NEAREST)))
        offset += w
    lv, report = create_level(json.loads(args.sr_level.read_text(encoding="utf8")), spec, areas)
    out = args.output.absolute()
    if out.exists() or out.is_symlink() or not out.parent.is_dir():
        raise ValueError("Output must be a NEW directory under an existing parent; do not select your game directory")
    # Stage in a private sibling. Only the arc89 directory leaves it; no stock
    # menu, title card, ROM, loose export or second copy of the base assets.
    with tempfile.TemporaryDirectory(dir=out.parent, prefix=".arc89-") as tmp:
        tmp = Path(tmp)
        stage_art(spec, areas, tmp)
        src = tmp / "input.json"
        src.write_text(json.dumps(lv), encoding="utf8")
        subprocess.run([sys.executable, str(TOOLS / "pack_level.py"), str(src), str(tmp/"arc89"/"scene1.lvl")],
                       check=True, env={**os.environ, "TMN_EXTRACTED":str(args.sr_level.resolve().parent.parent)})
        (tmp/"arc89"/"mapping.json").write_text(json.dumps(report,indent=2)+"\n", encoding="utf8")
        # Create the destination atomically without replacing any existing file/dir.
        out.mkdir()
        (tmp/"arc89").rename(out/"arc89")


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--donor", type=Path, required=True, help="trusted tmnt-port-x checkout (see README for revision)")
    p.add_argument("--rom", type=Path, required=True, help="your World four-player version X set")
    p.add_argument("--sr-level", type=Path, required=True, help="your exported Arcade level/Stage_02.json")
    p.add_argument("--output", type=Path, required=True, help="new output directory")
    p.add_argument("--arcade-threshold", type=int, choices=range(16), default=4,
                   help="include cabinet encounter records up through this difficulty threshold (default 4)")
    import_pack(p.parse_args())
