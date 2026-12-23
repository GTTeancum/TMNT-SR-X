"""Actual ordinary cooked Stage01 decor Animator2d to full existing writer input.

Only original loop-frame 0, no animation-message decor is admitted here;
message/loop semantics outside this subset must obtain a native owner, never
silently disappear. Source path and every image are exact owned keys.
"""
from pathlib import Path
import math
import zlib

from recover_combat import Reader, read_anim

def _key(value):
    if type(value) is not str or not value or not value.isascii():
        raise ValueError("unavailable original key")
    parts = value.replace("\\", "/").split("/")
    if any(not p or p in (".", "..") or ":" in p or p.strip() != p for p in parts):
        raise ValueError("ambiguous original key")
    return "/".join(parts)

def _exact_decoded(path):
    decoder = zlib.decompressobj(-15)
    data = decoder.decompress(Path(path).read_bytes(), 64 * 1024 * 1024)
    if not decoder.eof or decoder.unused_data or decoder.unconsumed_tail:
        raise ValueError("nonordinary or oversized cooked Animator")
    return data

def _box_input(box):
    rect, name = box
    x,y,w,h = rect
    if w > 0 and h > 0 and any(not -32768 <= v <= 32767 for v in rect):
        raise ValueError("native positive box exceeds signed i16")
    return dict(name=name, x=x, y=y, w=w, h=h)

def complete_stage01_decor_animator_inputs(content_root, authored_key, extent_for_exact_path):
    """Return writer doc preserving every serialized clip in actual ordinal order.

    authored_key is the genuine effective Animator key without file extension;
    extent_for_exact_path(path) decodes that exact source atlas/palette and returns
    positive dimensions. This is a producer for the no-message decor subset,
    not a generic hero converter or authorization to omit needed clip behavior.
    """
    key = _key(authored_key)
    root = Path(content_root)
    data = _exact_decoded(root / (key + ".zpbn"))
    original = Reader(data)
    original.expect("ParisSerializer.Animator2dDataReadWriter")
    original_count = original.u32()
    parsed, (base, palette_names, palette, textures) = read_anim(data)
    if not original_count or len(parsed) != original_count:
        raise ValueError("duplicate or missing original clip")
    if len({name.lower() for name in parsed}) != len(parsed):
        raise ValueError("ambiguous case-insensitive native clip selection")
    if not 0 < base <= len(textures) or len(textures) % base or len(textures)//base > 65535:
        raise ValueError("unsupported source variant layout")
    parent = (root / key).parent
    extents = []
    for name in textures:
        member = _key(name)
        if member != name:
            raise ValueError("texture key needs unsupported rewrite")
        extent = extent_for_exact_path(parent / (member + ".zxnb"))
        if type(extent) is not tuple or len(extent) != 2 or any(type(n) is not int or n <= 0 for n in extent):
            raise ValueError("missing actual decoded atlas")
        extents.append(extent)
    writer_palette = ""
    if palette:
        # The actual Stage01 NPC palette serializer uses an Animations-root
        # key. The stock writer uses an animator-directory relative member.
        # Admit this exact same path only, not basename search or fallback.
        src = root / "Animations" / (_key(palette) + ".zxnb")
        if src.parent != parent:
            raise ValueError("unsupported nonlocal original palette ownership")
        writer_palette = src.stem
        extent = extent_for_exact_path(src)
        if type(extent) is not tuple or len(extent) != 2 or extent[0] != 256 or not 0 < extent[1] <= 65535:
            raise ValueError("unavailable native palette dimensions")
    animations = []
    for name, clip in parsed.items():
        if clip["loop_frame"] != 0:
            raise ValueError("native writer cannot preserve authored nonzero loop frame")
        frames = []
        for fr in clip["frames"]:
            if fr["messages"]:
                raise ValueError("native message/once mapping not qualified by this decor producer")
            x,y,w,h = fr["atlas_rect"]
            tex = fr["texture_id"]
            pos = fr["draw_offset"]
            dt = fr["duration_s"]
            if (min(x,y,w,h) < 0 or max(w,h) > 32767 or not 0 <= tex < base or
                    not math.isfinite(dt) or dt < 0 or
                    any(not math.isfinite(v) or not -32768 <= math.trunc(v) <= 32767 for v in pos)):
                raise ValueError("unsupported native frame field")
            for i in range(tex, len(extents), base):
                aw,ah = extents[i]
                if x+w > aw or y+h > ah:
                    raise ValueError("source crop outside an authored variant")
            a = [_box_input(b) for b in fr["attack_boxes"]]
            v = [_box_input(b) for b in fr["hurt_boxes"]]
            anchors = [dict(name=n,x=ax,y=ay) for n,ax,ay in fr["anchors"]]
            if any(not math.isfinite(p) for row in anchors for p in (row["x"],row["y"])):
                raise ValueError("nonfinite native anchor")
            if any(n > 255 for n in (sum(b["w"] > 0 and b["h"] > 0 for b in a),
                    sum(b["w"] > 0 and b["h"] > 0 for b in v),len(anchors))):
                raise ValueError("native frame count exceeds u8")
            frames.append(dict(duration=dt, freezable=fr["freezable"], rect=(x,y,w,h),
                pos=pos, tex=tex, attack=a, vulnerable=v, anchors=anchors, messages=[]))
        if not 0 < len(frames) <= 65535:
            raise ValueError("native clip frame count")
        animations.append(dict(name=name, cycleOnLastFrame=clip["cycle_on_last_frame"],
            freezeOnAllowedFrames=clip["freeze_on_allowed_frames"], frames=frames))
    return dict(source=key+".zpbn", baseTextureCount=base, textures=list(textures),
        palette=writer_palette, originalPaletteKey=palette,
        originalPaletteNames=list(palette_names), animations=animations)

