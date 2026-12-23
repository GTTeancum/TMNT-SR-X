"""Static preflight for one actual selected Marvel body's full-set writer input."""

def _parts(value):
    # Restrict this first product path to unambiguous relative Xbox names;
    # no generic managed-key, Windows, or XDVDFS path policy.
    if type(value) is not str or not value.isascii():
        return None
    parts = value.replace("\\", "/").split("/")
    if any(not part or part.strip() != part or part[-1] == "." or
           not all(c.isalnum() or c in "_- ." for c in part) for part in parts):
        return None
    return parts


def _positive_extent(value):
    return (type(value) in (tuple, list) and len(value) == 2 and
            all(type(n) is int and n > 0 for n in value))


def first_hero_visual_inputs(effective_key, full_doc, decoded_extents,
                             required_clip_ordinals):
    """Return (native .anm path, exact required source texture paths) or None.

    Caller supplies the single actual selected Player Animator's authenticated
    effective set and stable unfiltered exported doc for that same set. The
    retained decoded_extents map contains actual exact-path supported images
    as (width, height), not a filename inventory or claimed default texture.
    Required clip ordinals are the actual first-route presentation choices,
    not inferred from names, TMNT defaults or numeric aliases. No I/O.
    """
    key = _parts(effective_key)
    if not key or type(full_doc) is not dict or type(decoded_extents) is not dict:
        return None
    if _parts(full_doc.get("source")) != key[:-1] + [key[-1] + ".zpbn"]:
        return None
    if "2d/Animations/" in "/".join(key):
        # Direct Marvel path only; do not emulate the stock prefix rewrite.
        return None

    textures = full_doc.get("textures")
    base = full_doc.get("baseTextureCount")
    palette = full_doc.get("palette")
    if (type(textures) is not list or type(base) is not int or base <= 0 or
            not textures or len(textures) % base != 0 or len(textures) // base > 65535 or
            type(palette) is not str):
        return None

    prefix = "Content/" + ("/".join(key[:-1]) + "/" if key[:-1] else "")
    paths, sizes, folded = [], [], set()
    for name in textures + ([palette] if palette else []):
        part = _parts(name)
        if not part:
            return None
        path = prefix + "/".join(part) + ".zxnb"
        size = decoded_extents.get(path)
        if not _positive_extent(size) or path.lower() in folded:
            return None
        folded.add(path.lower())
        paths.append(path)
        sizes.append(size)
    if palette and (sizes[-1][0] != 256 or sizes[-1][1] > 65535):
        return None

    clips = full_doc.get("animations")
    if (type(clips) is not list or not 0 < len(clips) <= 65535 or
            type(required_clip_ordinals) not in (list, tuple) or not required_clip_ordinals or
            any(type(i) is not int or not 0 <= i < len(clips) for i in required_clip_ordinals)):
        return None
    required = set(required_clip_ordinals)
    for i, clip in enumerate(clips):
        frames = clip.get("frames") if type(clip) is dict else None
        if type(frames) is not list or len(frames) > 65535:
            return None
        has_positive_crop = False
        for frame in frames:
            if type(frame) is not dict:
                return None
            tex = frame.get("tex")
            rect = frame.get("rect")
            if (type(tex) is not int or not 0 <= tex < base or
                    type(rect) not in (list, tuple) or len(rect) != 4 or
                    any(type(n) is not int or n < 0 for n in rect)):
                return None
            x, y, w, h = rect
            if w and h:
                for j in range(tex, len(textures), base):
                    tw, th = sizes[j]
                    if x + w > tw or y + h > th:
                        return None
                has_positive_crop = True
        if i in required and not has_positive_crop:
            return None
    return ("anim/" + "/".join(key) + ".anm", tuple(paths))
