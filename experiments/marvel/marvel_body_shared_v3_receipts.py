"""Independent v3 closed-file readback for four exact Stage01 shared body init assets.
Based on parallel Wave v3 decor verifier; explicit canonical shared-key relation only.

Never publishes a room, invents a source identity, rewrites a file or treats
a filename as a decoded sheet. Takes the same accepted original writer doc
and the exact emitted relative path. Private caller retains actual files and
passes the readback result through native parser/texture decoder evidence.
"""
from pathlib import Path
import hashlib
import math
import struct

HEADER = struct.Struct("<I6H6I")
IMAGE = struct.Struct("<IHH")
CLIP = struct.Struct("<IIHH")
FRAME = struct.Struct("<fIII4BH4hH")
PIECE = struct.Struct("<5H2hH")
BOX = struct.Struct("<I4h")
ANCHOR = struct.Struct("<Iff")
MSG = struct.Struct("<II")
TANM_NONE = 0xffffffff

def _path(root, key):
    if (type(key) is not str or not key or "\\" in key or ":" in key or
            any(not part or part in (".", "..") for part in key.split("/"))):
        raise ValueError("invalid relative emitted path")
    p = Path(root)
    for part in key.split("/"):
        p = p / part
        if p.is_symlink():
            raise ValueError("nonexclusive emitted file path")
    if not p.is_file():
        raise ValueError("missing emitted regular file: " + key)
    return p

class Tables:
    def __init__(self, data):
        self.data, self.at = data, 0

    def bytes(self, size):
        if type(size) is not int or size < 0 or size > len(self.data) - self.at:
            raise ValueError("native table exceeds actual file")
        off = self.at
        self.at += size
        return self.data[off:self.at]

    def records(self, layout, count):
        return tuple(layout.iter_unpack(self.bytes(layout.size * count)))

def _digest(data):
    return hashlib.sha256(data).hexdigest()

def _string(blob, off):
    if not 0 <= off < len(blob):
        raise ValueError("native string offset outside file")
    end = blob.find(b"\0", off)
    if end < 0:
        raise ValueError("unterminated native string")
    return blob[off:end].decode("utf-8", "strict")

def _f32(x):
    return struct.unpack("<f", struct.pack("<f", x))[0]

def _sheet_info(root, path, indexed):
    data = _path(root, path).read_bytes()
    if len(data) < 9 or data[2] & 0xc0 or data[4]:
        raise ValueError("not supported .t3x sheet header")
    count, = struct.unpack_from("<H", data)
    offset = 5 + 12 * count
    formats = (32,24,16,16,16,16,16,8,8,8,4,4,4,8)
    fmt = data[3]
    if offset + 4 > len(data) or fmt >= len(formats) or indexed and fmt not in (7,10):
        raise ValueError("unsupported native sheet format")
    width, height = 8 << (data[2] & 7), 8 << ((data[2] >> 3) & 7)
    decoded_size = width * height * formats[fmt] // 8
    head = 8 if data[offset] & 128 else 4
    if offset + head > len(data):
        raise ValueError("invalid sheet compressed header")
    size = int.from_bytes(data[offset+1:offset+4], "little")
    if head == 8:
        size |= data[offset+4] << 24
        if any(data[offset+5:offset+8]):
            raise ValueError("invalid large compression header")
    if size != decoded_size or data[offset] & 127 not in (0,0x10,0x11,0x24,0x28,0x30):
        raise ValueError("native sheet declared decoded size/compression mismatch")
    return dict(path=path, width=width, height=height, format=fmt,
                bytes=len(data), decoded_bytes=decoded_size, sha256=_digest(data))

def verify_native_shared_body_tables(root, set_path, original, actual_authored_palette_extent, *, shared_source_key):
    """Match full writer output to exact complete typed original doc.

    Verify table extents, original clip order/frame geometry/duration/anchor/
    collision-box data and every variant image and sheet reference. Texture
    header/declared size is not accepted decoder output; caller performs
    separate native decoder check. Palette extent must come from actual
    independently decoded original palette, or None if no authored palette.
    """
    allowed = {
        "Animations/HUD/Special/Special", "Animations/HUD/Players/Players",
        "Animations/FX/Swap/Swap", "Animations/Players/Spiderman/WebPull/WebPull"
    }
    if shared_source_key not in allowed or original["source"] != shared_source_key + ".zpbn":
        raise ValueError("shared resource key is not the exact original body init asset")
    prefix = "anim/"
    if original["source"][-5:] != ".zpbn" or set_path != prefix + original["source"][:-5] + ".anm":
        raise ValueError("native key is not the accepted exact original decor set")
    data = _path(root, set_path).read_bytes()
    r = Tables(data)
    (magic,version,sheet_count,rows,groups,variants,clip_count,frame_count,
        piece_count,box_count,anchor_count,msg_count,string_bytes) = HEADER.unpack(r.bytes(HEADER.size))
    if magic != 0x4d4e4154 or version != 3 or not variants or not clip_count or not frame_count:
        raise ValueError("unsupported native animator header")
    if variants != len(original["textures"]) // original["baseTextureCount"]:
        raise ValueError("actual native variant count differs from source")
    if original["palette"]:
        if actual_authored_palette_extent != (256, rows) or rows <= 0 or groups != 1:
            raise ValueError("native authored palette rows/group differ from exact source")
    elif rows != 0 or actual_authored_palette_extent is not None:
        raise ValueError("unqualified native authored palette")
    paths = r.records(struct.Struct("<I"), sheet_count)
    if groups:
        palettes = r.bytes(max(rows,1)*groups*1024)
        sheet_groups = r.bytes(sheet_count)
        padding = r.bytes(-sheet_count%4)
        if any(padding):
            raise ValueError("nonzero native group padding")
    else:
        palettes = b""
        sheet_groups = bytes([255])*sheet_count
    images = r.records(IMAGE, variants*frame_count)
    clips = r.records(CLIP, clip_count)
    frames = r.records(FRAME, frame_count)
    pieces = r.records(PIECE, piece_count)
    boxes = r.records(BOX, box_count)
    anchors = r.records(ANCHOR, anchor_count)
    messages = r.records(MSG, msg_count)
    names = r.bytes(string_bytes)
    if r.at != len(data):
        raise ValueError("trailing native animator data")
    sheet_paths = tuple(_string(names, p[0]) for p in paths)
    if len(set(sheet_paths)) != len(sheet_paths):
        raise ValueError("duplicate emitted native sheet key")
    for i, group in enumerate(sheet_groups):
        if group != 255 and group >= groups:
            raise ValueError("unavailable native palette group")
        if (rows and group == 255) or (not groups and group != 255):
            raise ValueError("unsupported native mixed material")
    sheets = [_sheet_info(root, path, sheet_groups[i] != 255) for i,path in enumerate(sheet_paths)]
    # Independent native atlas-piece readback. Pieces may repeat an atlas
    # rectangle but every image references a bounded exact table slice.
    for sheet,x,y,w,h,ox,oy,reserved in pieces:
        if (reserved or sheet >= len(sheets) or not w or not h or
                x+w > sheets[sheet]["width"] or y+h > sheets[sheet]["height"]):
            raise ValueError("native atlas piece outside actual emitted sheet")
    for first,count,reserved in images:
        if reserved or (first == TANM_NONE and count) or (
                first != TANM_NONE and (not count or first+count > len(pieces))):
            raise ValueError("invalid native per-variant image slice")
    if len(original["animations"]) != clip_count or msg_count:
        raise ValueError("original no-message decor clip count mismatch")
    frame_at = box_at = anchor_at = 0
    clip_names = []
    for (name,first,count,flags), src in zip(clips, original["animations"]):
        want_flags = int(src["cycleOnLastFrame"]) | (int(src["freezeOnAllowedFrames"]) << 1)
        if (_string(names,name) != src["name"] or first != frame_at or
                count != len(src["frames"]) or flags != want_flags):
            raise ValueError("native original clip ordering or flags mismatch")
        clip_names.append(src["name"])
        for sf in src["frames"]:
            (duration,box_first,anchor_first,msg_first,ac,vc,nanc,nmsg,fflags,rx,ry,rw,rh,reserved) = frames[frame_at]
            positive_attack = [b for b in sf["attack"] if b["w"]>0 and b["h"]>0]
            positive_vuln = [b for b in sf["vulnerable"] if b["w"]>0 and b["h"]>0]
            if (duration != _f32(sf["duration"]) or box_first != box_at or anchor_first != anchor_at or
                    msg_first or nmsg or fflags != int(sf["freezable"]) or reserved or
                    (rx,ry,rw,rh) != (*map(math.trunc,sf["pos"]),*sf["rect"][2:]) or
                    ac != len(positive_attack) or vc != len(positive_vuln) or nanc != len(sf["anchors"])):
                raise ValueError("native original frame mismatch")
            for sb in positive_attack + positive_vuln:
                bn,x,y,w,h = boxes[box_at]
                if (_string(names,bn),x,y,w,h) != (sb["name"],sb["x"],sb["y"],sb["w"],sb["h"]):
                    raise ValueError("native original positive box mismatch")
                box_at += 1
            for sa in sf["anchors"]:
                an,x,y = anchors[anchor_at]
                if (_string(names,an),x,y) != (sa["name"],_f32(sa["x"]),_f32(sa["y"])):
                    raise ValueError("native original anchor mismatch")
                anchor_at += 1
            for variant in range(variants):
                pf,n,_ = images[variant*frame_count+frame_at]
                if pf != TANM_NONE:
                    ox,oy = map(round,sf["pos"])
                    for _,_,_,pw,ph,dx,dy,_ in pieces[pf:pf+n]:
                        if dx < ox or dy < oy or dx+pw > ox+rw or dy+ph > oy+rh:
                            raise ValueError("native frame image piece outside original crop")
            frame_at += 1
    if (frame_at,box_at,anchor_at) != (frame_count,box_count,anchor_count):
        raise ValueError("unused trailing native frame/box/anchor")
    return dict(set_path=set_path, sha256=_digest(data), bytes=len(data),
                clip_names=clip_names, frames=frame_count, variants=variants,
                palette_rows=rows,palette_groups=groups,pieces=piece_count,
                sheets=sheets, native_texture_decode_verified=False)

