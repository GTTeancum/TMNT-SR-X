"""Strict BasicAnim source-to-native candidates and actual typed cast receipts.

Original code evidence (the private owned ParisEngine.dll/Game.exe; no
asset bytes embedded): BasicAnimated.Init associates real Animation/Texture
IDs with its Animator. Reset invokes Animator.Reset, selects nonempty
AnimationID, sets the authored initial frame, flips/rotation/visibility,
then authored random frame. Animator.Reset sets animation texture min=0.
ApplyShaderPaletteIndex only writes when Animator2dData.HasIndexedShader;
LoadTextures creates indexed shader only from nonempty original palette key
resolved relative to Animations. TryGetDrawArguments selects
currentTexture*BaseTextureCount+actualFrame.TextureID. Native writer full
clip order and actual sheet/table readbacks are separate prerequisites.

A source candidate is never an actual TSTG/LVL append or active actor.
Original cast GUID and original GameObject GUID are distinct identities.
"""
from collections import namedtuple
from pathlib import Path
import struct
import zlib

from marvel_level01_basic_decor_source_receipts import project_basic_stage_writer_row
from marvel_level01_static_texture_source_receipts import Reader, PREFIX

CastSource = namedtuple("CastSource", "slot kind cast_id name object_name set_key start_anim")
CastAction = namedtuple("CastAction", "ordinal kind base_cast animation_cast animation fallback extra")
CastMember = namedtuple("CastMember", "owner_guid owner_ordinal asset_key casts actions")
ActorCastLink = namedtuple("ActorCastLink", "owner_guid asset_key cast_slot cast_id actor_guid actor_ordinal")
FlatDrawSource = namedtuple("FlatDrawSource", "guid ordinal layer_ordinal layer_name scene_is_3d")
Material = namedtuple("Material", "native_set_path native_clip native_variant native_palette_row")
BasicCandidate = namedtuple("BasicCandidate", "guid ordinal stage_input native_material lvl_record shadow orientation live_cast_links requires_fresh_animator draw_route")

# include/level_format.h::LvlBasicAnim; exact stock 400-byte table record.
LVL_BASIC = struct.Struct("<96s48s6i4ifi48s2i3f4B4Bi48s48s32s")
assert LVL_BASIC.size == 400

def _text(hexstr):
    return bytes.fromhex(hexstr).decode("utf-8", "strict")

def _id(hexstr):
    key = bytes.fromhex(hexstr)
    if len(key) != 16:
        raise ValueError("invalid typed GUID")
    return key

def original_cutscene_key(row):
    """Concrete CutscenePlayerReadWriter tail decoded to exact EOF."""
    if row.kind != PREFIX + "CutscenePlayerReadWriter":
        raise ValueError("not the original CutscenePlayer type")
    p = Reader(row.payload)
    p.flag(); p.flag()
    key = p.text()
    for _ in range(7):
        p.flag()
    p.end()
    if not key:
        raise ValueError("unavailable original cutscene member")
    return key

def read_cast_member_from_typed_receipt(source, owner_ordinal, asset_key, native_reader_stdout, decoded_extent):
    """Read exact original C typed reader's complete output from this same asset.

    Caller owns actual raw-deflate source and invoked the source-only typed
    readback on that exact member to EOF successfully. Serialized cast
    ID is not an actor ID. No marker search, guessed object names or casts.
    """
    row = source.rows[owner_ordinal]
    if original_cutscene_key(row) != asset_key:
        raise ValueError("source owner does not name this cutscene")
    lines = native_reader_stdout.splitlines()
    h = lines[0].split("\t")
    if len(h) != 6 or h[0] != "CUT" or int(h[1]) != decoded_extent:
        raise ValueError("missing complete typed cutscene header")
    cast_count, chapter_count, action_count, stored_wait = map(int,h[2:])
    if len(lines) != 1 + cast_count + action_count:
        raise ValueError("incomplete typed cast/action records")
    casts, actions = [], []
    for i in range(cast_count):
        tag,slot,kind,key,name,obj,anim,start = lines[i+1].split("\t")
        if tag != "CAST" or int(slot) != i or int(kind) not in (0,1,2):
            raise ValueError("invalid typed cast ordering")
        casts.append(CastSource(i,int(kind),_id(key),_text(name),_text(obj),_text(anim),_text(start)))
    if len({c.cast_id for c in casts}) != cast_count or any(not any(c.cast_id) for c in casts):
        raise ValueError("ambiguous authored cast identity")
    for i in range(action_count):
        tag,ordinal,kind,base,*extra = lines[1+cast_count+i].split("\t")
        if tag != "ACT" or int(ordinal) != i:
            raise ValueError("invalid typed action ordering")
        kind = int(kind)
        override = animation = fallback = None
        if kind == 8: # MARVEL_COOKED_CUT_PLAY_ANIMATION
            if len(extra) != 4:
                raise ValueError("missing original animation action")
            override,animation,fallback = _id(extra[0]),_text(extra[1]),_text(extra[2])
            extra = (int(extra[3]),)
        elif kind in (5,6): # ACT_SET_ACTIVE, ACT_SET_VISIBLE
            if extra not in (["0"],["1"]):
                raise ValueError("invalid typed visibility action")
            extra = (int(extra[0]),)
        elif kind == 15: # ACT_SET_ANIM_COLOR
            if len(extra) != 1 or len(bytes.fromhex(extra[0])) != 4:
                raise ValueError("invalid typed authored animation color")
            extra = (tuple(bytes.fromhex(extra[0])),)
        elif extra:
            raise ValueError("unexpected typed action extra")
        actions.append(CastAction(i,kind,_id(base),override,animation,fallback,tuple(extra)))
    return CastMember(row.guid,owner_ordinal,asset_key,tuple(casts),tuple(actions))

def link_exact_basic_casts(capture, members):
    """Positively link only exact unique source named Basic GameObject casts.

    This is original pre-native source identity, not authorization to create
    actor/cast handles. Source may legitimately omit non-Basic/Player casts;
    no missing required cast is repaired by a similarly named prefab.
    """
    source = capture.source
    by_name = {}
    for row in source.rows:
        by_name.setdefault(row.name,[]).append(row)
    by_id = {r.occurrence.guid:r for r in capture.basics}
    links = []
    for m in members:
        owner = source.rows[m.owner_ordinal]
        if owner.guid != m.owner_guid or original_cutscene_key(owner) != m.asset_key:
            raise ValueError("cast member detached from original owner")
        for cast in m.casts:
            if cast.kind != 0:
                continue
            candidates = by_name.get(cast.object_name,[])
            basic = [row for row in candidates if row.guid in by_id]
            if not basic:
                continue
            if len(candidates) != 1 or len(basic) != 1:
                raise ValueError("ambiguous original Basic actor cast name")
            actor = by_id[basic[0].guid]
            if (not cast.set_key or cast.set_key != actor.basic.animation_set):
                raise ValueError("authored cast Animator key differs from same actor")
            links.append(ActorCastLink(m.owner_guid,m.asset_key,cast.slot,cast.cast_id,
                                      actor.occurrence.guid,actor.ordinal))
    return tuple(links)

def resolve_basic_reset_material(receipt, original, verified_native, *, fresh_original_animator=False, canonical_marvel=False):
    """Use actual original Basic reset semantics and full native table receipt.

    Scope: original empty AnimationTextureID, exact nonempty authored clip,
    or empty clip only on confirmed fresh source-constructed Animator2d (CLR
    zero current animation ID, Reset preserves it). No empty-ID replay fallback.
    actual original texture/variant 0 at Reset, and no unknown row clamp.
    Future native material changes via actual casting remain separately owned.
    """
    f = receipt.basic
    src = f.animation_set.replace("\\","/") + ".zpbn"
    if (f.animation_texture or (not f.animation and fresh_original_animator is not True) or original.get("source") != src or
            verified_native.get("native_animdata_parse_verified") is not True or
            verified_native.get("native_texture_decode_verified") is not True or
            verified_native.get("set_path") !=
                ("anim/" if canonical_marvel else "stage/Level/Scene2d/Level01/Level01_decor/") + src[:-5] + ".anm" or
            verified_native.get("variants") != len(original["textures"]) // original["baseTextureCount"]):
        return None
    names = tuple(clip["name"] for clip in original["animations"])
    if tuple(verified_native["clip_names"]) != names:
        return None
    lookup = ([i for i,name in enumerate(names) if name == f.animation]
              if f.animation else ([0] if names else []))
    # Exact equality only. Case alias needs original AnimationID resolution
    # evidence and must not be accepted by native case-insensitive coincidence.
    if len(lookup) != 1:
        return None
    if original["palette"]:
        height = verified_native["palette_rows"]
        if not 0 <= f.shader_palette < height:
            return None
        row = f.shader_palette
    else:
        if verified_native["palette_rows"] != 0:
            return None
        row = None # original HasIndexedShader=false; retained intrinsic palette differs from shader row
    return Material(verified_native["set_path"],lookup[0],0,row)

def _fixed(value, limit):
    if type(value) is not str or "\0" in value:
        raise ValueError("invalid native field string")
    b = value.encode("utf-8","strict")
    if len(b) >= limit:
        raise ValueError("no truncation of original native field")
    return b

def qualify_original_basic_flat_source(receipt, resolved_layer, actual_typed_playfield_is_3d):
    """Original BasicAnimated.RenderFlat, source Playfield.Is3D and priority.
    
    Scope is the positively observed authored flat Basic route: GetRenderFlatPriority
    returns the exact background priority row, Animator.SetPosition uses (x,y-z),
    parallax/rotation are original zero, no extra shadow in this concrete class.
    Actual native owner and source-order receipt remain independently required.
    """
    f=receipt.basic
    if (actual_typed_playfield_is_3d is not True or resolved_layer is None or
            resolved_layer.background is not True or f.orientation != 1 or
            receipt.shadow is not None or f.parallax!=(0.0,0.0) or f.rotation!=0 or
            f.flip_v or f.translucent or receipt.occurrence.priority!=resolved_layer.name):
        return None
    return FlatDrawSource(receipt.occurrence.guid,receipt.ordinal,resolved_layer.ordinal,
                          resolved_layer.name,True)

def basic_candidate(receipt, original, native, actor_cast_links, resolved_layer, *, fresh_original_animator=False, canonical_marvel=False, flat_source=None):
    """Exact source candidate for actual live BasicAnim writer, not appended yet."""
    material = resolve_basic_reset_material(receipt, original, native,
        fresh_original_animator=fresh_original_animator,canonical_marvel=canonical_marvel)
    if material is None or resolved_layer is None:
        return None
    winning_layer = resolved_layer.name
    f = receipt.basic
    exact_flat = (flat_source is not None and type(flat_source) is FlatDrawSource and
        flat_source == qualify_original_basic_flat_source(receipt,resolved_layer,flat_source.scene_is_3d))
    if (f.orientation != 0 and not exact_flat) or (flat_source is not None and not exact_flat):
        return None
    # Original Reset commits actual white tint (and these authored trigger
    # colors are white), exact upright or separately qualified flat route, zero rotation/parallax.
    # Native live owner still handles subsequent animations/casts/fades.
    stage = project_basic_stage_writer_row(receipt,winning_layer,f.animation_set,
        f.animation,material.native_variant,material.native_palette_row,
        "live", f.animation_color==(255,255,255,255) and f.triggered_color==(255,255,255,255),
        (f.orientation==0 or exact_flat) and not f.flip_v, True)
    if stage is None:
        return None
    if receipt.shadow is not None:
        s = receipt.shadow
        if s.enabled and not s.blob_animation:
            return None
        shadow,zone,floor = s.enabled,s.detection_zone,s.floor_height_override
    else:
        # Concrete BasicAnimatedGameObject has no ShadowRenderer.
        shadow,zone,floor = False,(0,0,0,0),0.0
    # These real types have no Triggerable/Survival/CutsceneTenderizer
    # subclass fields. Preserve actual source shader index even when direct;
    # the final material row None is separate, never an invented source 0.
    record=LVL_BASIC.pack(_fixed(material.native_set_path,96),_fixed(f.animation,48),
        f.initial_frame,int(f.random_frame),int(f.start_visible),int(f.flip_h),f.shader_palette,int(shadow),
        *zone,floor,0,b"",0,0,*receipt.occurrence.position,*f.animation_color,*f.triggered_color,0,b"",b"",b"")
    links = tuple(link for link in actor_cast_links if link.actor_guid == receipt.occurrence.guid)
    if any(link.actor_ordinal != receipt.ordinal for link in links):
        return None
    return BasicCandidate(receipt.occurrence.guid,receipt.ordinal,stage,material,record,
                          receipt.shadow,f.orientation,links,not bool(f.animation),
                          "original_flat_3d" if exact_flat else "original_upright")



def exact_stage_material_bytes(candidate):
    """Direct no-row native byte zero is a nonoperative packed representation,
    not a replacement authored shader index. Original index is in LvlBasicAnim.
    """
    m=candidate.native_material
    return (0 if m.native_palette_row is None else m.native_palette_row,m.native_variant)
