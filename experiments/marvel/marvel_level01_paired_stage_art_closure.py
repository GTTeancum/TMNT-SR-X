"""Exact closed paired Stage art receipt gate (offline, no room admission).

Receive real writer append receipts (not reconstructions), original full
role coverage, exact Stage bytes, BasicAnim native indices from this actual
room's closed paired Level, and actual independently accepted dependency
files. The Level owner still authenticates native identity/terrain/bytes.
"""
from collections import namedtuple
import hashlib
import struct

from marvel_level01_art_occurrence_receipt import complete_level01_art_occurrences
from marvel_level01_anim_handoffs import level01_anim_handoffs
from marvel_native_room_art_closure import NativeRoomArt, room_art_gaps

KEY = "stage/Level/Scene2d/Level01/Level01.stg"
Tables = namedtuple("Tables","sheet_paths set_paths sprite_count anim_count anim_materials")
ClosedStageArt = namedtuple("ClosedStageArt",
    "stage_path extent sha256 sheet_count native_art handoffs missing_optional")

def read_actual_native_stage_art(data):
    """Bounded TSTG v5 native table readback; terrain proof itself is separate."""
    if not isinstance(data,bytes) or len(data)<64:
        raise ValueError("unavailable actual Stage byte extent")
    h=struct.unpack_from("<IHHHHIIIIIIHH4BIIHHHHHH",data)
    magic,version,sheet_count,priority_count,set_count,img_count,piece_count,sprite_count,anim_count,obj_count,string_bytes = h[:11]
    hm_w,hm_h,hm_tile,path_count,palette_groups,reserved=h[-6:]
    if magic!=0x47545354 or version!=5 or reserved:
        raise ValueError("unsupported actual Stage header")
    at=64
    def take(n):
        nonlocal at
        if n<0 or n>len(data)-at:
            raise ValueError("Stage section exceeds actual extent")
        j=at;at+=n;return data[j:at]
    def rec(fmt,n):
        f=struct.Struct(fmt);return tuple(f.iter_unpack(take(f.size*n)))
    sheet_offs=rec("<I",sheet_count)
    if palette_groups:
        take(palette_groups*1024)
        groups=take(sheet_count)
        if any(g!=255 and g>=palette_groups for g in groups) or any(take(-sheet_count%4)):
            raise ValueError("invalid native sheet group")
    priorities=rec("<IB3x",priority_count)
    set_offs=rec("<I",set_count)
    images=rec("<IHHHH",img_count)
    pieces=rec("<5H2hH",piece_count)
    sprites=rec("<I7fBBH4B",sprite_count)
    anims=rec("<HHI5f4B4B",anim_count)
    objects=rec("<II3fBBH",obj_count)
    cells=hm_w*hm_h
    for cell_size in (2,2,2,2,2,1):
        count,=rec("<I",1)[0]
        if count:
            strips=(cells+31)//32
            if count>65535 or not strips or any(i[0]>=count for i in rec("<H",strips)):
                raise ValueError("invalid native terrain index")
            if any(take(-2*strips%4)):raise ValueError("native terrain padding")
            size=count*32*cell_size
            take(size)
            if any(take(-size%4)):raise ValueError("native terrain padding")
    take(path_count*8)
    strings=take(string_bytes)
    if at!=len(data):
        raise ValueError("actual native Stage extent mismatch")
    def name(off):
        if not 0<=off<len(strings):raise ValueError("native Stage string offset")
        end=strings.find(b"\0",off)
        if end<0:raise ValueError("unterminated native Stage string")
        return strings[off:end].decode("utf-8")
    sheet_paths=tuple(name(p[0]) for p in sheet_offs)
    sets=tuple(name(p[0]) for p in set_offs)
    layers=tuple(name(p[0]) for p in priorities)
    if any(not n for n in (*sheet_paths,*sets,*layers)) or len(set(sheet_paths))!=len(sheet_paths) or len(set(sets))!=len(sets):
        raise ValueError("unavailable/ambiguous Stage dependency table")
    for s in sprites:
        if s[0]>=img_count or s[8]>=priority_count:
            raise ValueError("unbounded native sprite reference")
    for i in images:
        if i[0]+i[1]>piece_count:raise ValueError("unbounded native image pieces")
    if any(p[0]>=sheet_count for p in pieces):raise ValueError("unbounded native sheet reference")
    materials=[]
    for a in anims:
        # Layout TstgAnim: set, frame, name, x/y/z/parallaxX/Y,
        # priority, flags, palette, variant, RGBA.
        if a[0]>=set_count or a[8]>=priority_count:
            raise ValueError("unbounded native animation reference")
        materials.append((sets[a[0]],name(a[2]),layers[a[8]],a[10],a[11]))
    return Tables(sheet_paths,sets,sprite_count,anim_count,tuple(materials))

def close_level01_paired_stage_art(source_main_order, source_companion_guids, visual_roles,
        actual_stage_bytes, actual_level_stage_path, actual_append_receipt, actual_room_basic_ordinals,
        original_stage_anim_owners, original_stage_anim_assets, actual_live_anim_rows, original_required_live_guids,
        actual_native_decor, verified_closed_files, positively_proved_optional_sets=frozenset()):
    """Refuse on any unresolved required actual authored art or native owner.

    actual_append_receipt comes from Level01WriterReceipt.finish after both
    real writers; original_stage_anim_owners is the exact source-qualified
    StageAnim rows in native append order, actual_live_anim_rows the genuine
    Level BasicAnim global indices. Required live actor GUIDs include original
    cinematic cast identities resolved to this authored room, never slot guesses.
    """
    if actual_level_stage_path!=KEY:return None
    try:
        t=read_actual_native_stage_art(actual_stage_bytes)
        if (t.sprite_count!=len(actual_append_receipt.sprites) or
                t.anim_count!=len(actual_append_receipt.anims) or
                actual_room_basic_ordinals!=frozenset(i for i,g in actual_append_receipt.live_basics) or
                tuple((r.basic_ordinal,r.occurrence) for r in actual_live_anim_rows)!=actual_append_receipt.live_basics or
                tuple((i,r.occurrence) for i,r in enumerate(original_stage_anim_owners))!=actual_append_receipt.anims):
            return None
        expanded=tuple(("sprite",i,g) for i,g in actual_append_receipt.sprites)+tuple(("anim",i,g) for i,g in actual_append_receipt.anims)
        source_key="Level\\Scene2d\\Level01\\Level01"
        if not complete_level01_art_occurrences(source_key,source_key+"Art",KEY,KEY,
                source_main_order,source_companion_guids,visual_roles,expanded):return None
        if not original_required_live_guids <= {g for _,g in actual_append_receipt.live_basics}:return None
        if not original_required_live_guids <= {r.occurrence for r in original_stage_anim_owners if r.runtime_owner=="live"}:return None
        if (type(original_stage_anim_assets) is not tuple or len(original_stage_anim_assets)!=t.anim_count):return None
        for r,expected,(set_path,clip,layer,palette,variant) in zip(original_stage_anim_owners,original_stage_anim_assets,t.anim_materials):
            if (r.layer,r.palette,r.variant)!=(layer,palette,variant) or expected!=(set_path,clip):return None
        handoffs=level01_anim_handoffs(original_stage_anim_owners,actual_live_anim_rows,actual_room_basic_ordinals)
        if handoffs is None:return None
        room=NativeRoomArt(KEY,t.sheet_paths,t.set_paths)
        mandatory,optional=room_art_gaps(KEY,room,actual_native_decor,verified_closed_files,positively_proved_optional_sets)
        if mandatory:return None
        return ClosedStageArt(KEY,len(actual_stage_bytes),hashlib.sha256(actual_stage_bytes).hexdigest(),
                              len(t.sheet_paths),room,handoffs,optional)
    except (AttributeError,ValueError,TypeError,IndexError,struct.error):
        return None

