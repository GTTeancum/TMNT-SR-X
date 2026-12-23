"""Actual authored TSTG producer. Complete original source visual and debug
rows, canonical verified original art, actual native terrain section. Actual
paired Level membership/art gate remains required before product admission.
No stock IntroPlayerStart or fake actor is emitted.
"""
from collections import namedtuple
from pathlib import Path
import struct, math
from sheets import Strings
from marvel_level01_static_texture_source_receipts import (
    MAIN,PREFIX,Reader,_scene,_ordinary_raw_deflate,capture_level01_source_pair)
from marvel_level01_basic_decor_source_receipts import BASIC,SHADOW
from marvel_level01_render_priority_source import load_original_render_priorities
from marvel_level01_native_static_atlas import StaticAtlas
from marvel_level01_basic_live_writer import BasicCandidate,exact_stage_material_bytes
HEADER=struct.Struct("<IHHHHIIIIIIHH4BIIHHHHHH")
KEY="stage/"+MAIN+".stg"
TerrainReceipt=namedtuple("TerrainReceipt","decoded_playfield section width height tile_size")
StageAppend=namedtuple("StageAppend","role index source_ordinal guid byte_offset")
StageResult=namedtuple("StageResult","data append_receipt sheet_paths set_paths sprite_source_plus_one anim_source_plus_one")

def original_world_camera_route(source):
    rows=[row for row in source.rows if row.kind==PREFIX+"WaypointContainerReadWriter"]
    if len(rows)!=1:raise ValueError("unavailable selected original camera route")
    p=Reader(rows[0].payload)
    if p.flag() is not True:raise ValueError("unqualified original route indicator")
    points=[]
    for _ in range(p.count()):
        p.expect(PREFIX+"WaypointInfoReadWriter")
        x,y,tolerance=p.f32(),p.f32(),p.f32()
        # Exact source world points; do not add the authored container origin.
        if tolerance!=0 or not math.isfinite(x) or not math.isfinite(y):
            raise ValueError("unsupported authored route tolerance or position")
        points.append((x,y))
    p.end()
    if len(points)<2:raise ValueError("empty original route")
    return tuple(points)

def _flags(a):
    return (int(bool(a.get("flipH")))*1|int(bool(a.get("flipV")))*2|
            int(bool(a.get("translucent")))*4|
            int(not a["common"]["startActive"] or not a.get("startVisible",True))*8|
            int(bool(a.get("randomFrame")))*16)

def write_actual_level01_stage(content_root,static,basic,terrain,verify_native_terrain,
                              verify_native_set,verify_native_sheet):
    """Actual native Stage bytes and append receipt from the actual writer.
    Callbacks qualify actual native files and six-plane terrain against same
    retained original source, not filenames or table-only placeholders.
    """
    root=Path(content_root);source=capture_level01_source_pair(root)
    _,playfield,rows,_,metadata=_scene(_ordinary_raw_deflate(root/(MAIN+".zpbn")),retain_metadata=True)
    if rows!=source.rows or type(static) is not StaticAtlas or type(terrain) is not TerrainReceipt:
        raise ValueError("unbound original source rows")
    raw_playfield=_ordinary_raw_deflate(root/(playfield.replace("\\","/")+".zpbn"))
    if terrain.decoded_playfield!=raw_playfield or not verify_native_terrain(terrain):
        raise ValueError("actual native terrain source not qualified")
    w,h,t=terrain.width,terrain.height,terrain.tile_size
    if min(w,h,t)<=0 or max(w*t,h*t)>65535 or not terrain.section:
        raise ValueError("invalid physical authored terrain extent")
    points=original_world_camera_route(source)
    g,l,ids=load_original_render_priorities(root)
    priorities=l.writer_priorities()
    index={p["name"]:i for i,p in enumerate(priorities)}
    texture_ord={i for i,r in enumerate(rows) if r.kind==PREFIX+"TextureGameObjectReadWriter"}
    anim_ord={i for i,r in enumerate(rows) if r.kind in (BASIC,SHADOW)}
    if set(c.ordinal for c in static.placements)!=texture_ord or len(static.placements)!=len(texture_ord):
        raise ValueError("incomplete actual static source placement projection")
    if any(type(c) is not BasicCandidate for c in basic) or set(c.ordinal for c in basic)!=anim_ord or len(basic)!=len(anim_ord):
        raise ValueError("incomplete original live Basic source placement projection")
    if any(not verify_native_sheet(p) for p in static.sheet_paths):
        raise ValueError("unqualified actual static sheet")
    strings=Strings()
    sheet_offs=[strings.add(p) for p in static.sheet_paths]
    prio=[(strings.add(p["name"]),int(p["background"])) for p in priorities]
    set_paths=[];sprites=[];anims=[];objects=[]
    for candidate in sorted(static.placements,key=lambda x:x.ordinal):
        row=rows[candidate.ordinal];a=candidate.stage_input;c=a["common"]
        if candidate.guid!=row.guid or tuple(c["pos"])!=row.position or c["priority"]!=row.priority:
            raise ValueError("detached static source identity")
        sprites.append((candidate,(candidate.image_index,*c["pos"],*a["origin"],*a["parallax"],
            index[c["priority"]],_flags(a),0,*a["color"])))
    for candidate in sorted(basic,key=lambda x:x.ordinal):
        row=rows[candidate.ordinal];a=candidate.stage_input;c=a["common"];m=candidate.native_material
        if candidate.guid!=row.guid or tuple(c["pos"])!=row.position or            m.native_set_path!="anim/"+a["set"].replace("\\","/")+".anm" or not verify_native_set(candidate):
            raise ValueError("detached original live Basic source or native material")
        if candidate.orientation==1 and candidate.draw_route!="original_flat_3d":
            raise ValueError("unqualified original flat owner route")
        if m.native_set_path not in set_paths:set_paths.append(m.native_set_path)
        palette,variant=exact_stage_material_bytes(candidate)
        anims.append((candidate,(set_paths.index(m.native_set_path),a["initialFrame"],strings.add(a["anim"]),
            *c["pos"],*a["parallax"],index[c["priority"]],_flags(a),palette,variant,*a["color"])))
    for ordinal,row in enumerate(rows):
        if ordinal in texture_ord or ordinal in anim_ord:continue
        if not row.kind.startswith(PREFIX) or not row.kind.endswith("ReadWriter"):
            raise ValueError("unknown source debug row type envelope")
        kind=row.kind.removeprefix(PREFIX).removesuffix("ReadWriter")
        # TSTG Object is source lookup/debug metadata, not native actor role.
        # Original priority ID selects actual cached Default when absent.
        objects.append((ordinal,row,(strings.add(kind),strings.add(row.name),*row.position,
            index.get(row.priority,index["Default"]),0 if row.starts_active else 8,0)))
    if len(sprites)+len(anims)+len(objects)!=len(rows):
        raise ValueError("source partition not exactly complete")
    set_offs=[strings.add(p) for p in set_paths]
    music,music_intro=strings.add(metadata["music"]),strings.add(metadata["music_intro"])
    if metadata["offset"]!=(0.,0.):
        raise ValueError("unsupported original scene offset")
    out=bytearray(HEADER.pack(0x47545354,5,len(sheet_offs),len(prio),len(set_offs),
        len(static.images),len(static.pieces),len(sprites),len(anims),len(objects),len(strings.blob),
        w*t,h*t,*metadata["background"],music,music_intro,w,h,t,len(points),len(static.palettes),0))
    for off in sheet_offs:out+=struct.pack("<I",off)
    if static.palettes:
        for colors in static.palettes:
            if len(colors)>255:raise ValueError("native static palette capacity")
            out+=bytes(4)+b"".join(bytes(c) for c in colors)+bytes((255-len(colors))*4)
        groups=bytes(static.sheet_groups)
        out+=groups+bytes(-len(groups)%4)
    for p in prio:out+=struct.pack("<IB3x",*p)
    for off in set_offs:out+=struct.pack("<I",off)
    for i in static.images:out+=struct.pack("<IHHHH",i[0],i[1],0,i[2],i[3])
    for p in static.pieces:out+=struct.pack("<5H2hH",*p,0)
    appended=[]
    for i,(c,s) in enumerate(sprites):
        at=len(out);out+=struct.pack("<I7fBBH4B",*s)
        appended.append(StageAppend("sprite",i,c.ordinal,c.guid,at))
    for i,(c,a) in enumerate(anims):
        at=len(out);out+=struct.pack("<HHI5f4B4B",*a)
        appended.append(StageAppend("anim",i,c.ordinal,c.guid,at))
    for i,(ordinal,row,o) in enumerate(objects):
        at=len(out);out+=struct.pack("<II3fBBH",*o)
        appended.append(StageAppend("object",i,ordinal,row.guid,at))
    out+=terrain.section
    for x,y in points:out+=struct.pack("<ff",x,y)
    out+=strings.blob
    if len({a.guid for a in appended})!=len(rows) or set(a.guid for a in appended)!=set(source.main_order):
        raise ValueError("actual Stage append receipt does not cover original unique source")
    return StageResult(bytes(out),tuple(appended),tuple(static.sheet_paths),tuple(set_paths),
        tuple(c.ordinal+1 for c,_ in sprites),tuple(c.ordinal+1 for c,_ in anims))
