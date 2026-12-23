"""Full original cooked Animator2d writer inputs for opt-in TANM v4.

No message/clip filtering. Mirrors actual original serializer fields in
source order including OnlyTriggerOnce, typed string/audio/custom and
full signed custom type, exact authored LoopFrame. Actual owner/resource
dispatch remains a separate product readiness requirement. Keep all source
asset bytes and generated JSON/native files private.
"""
from pathlib import Path
import math
import zlib
from recover_combat import Reader

PREFIX = "ParisSerializer."

def _key(value):
    if type(value) is not str or not value or "\0" in value or ":" in value:
        raise ValueError("invalid exact relative original asset key")
    parts=value.replace("\\","/").split("/")
    if any(not p or p in (".","..") or p.strip()!=p for p in parts):
        raise ValueError("ambiguous exact original asset key")
    return "/".join(parts)

def _member(root,key):
    p=Path(root)
    for part in _key(key).split("/"):
        p=p/part
        if p.is_symlink():raise ValueError("non-original alias in source key")
    if not p.is_file():raise ValueError("exact source member missing")
    return p

def _text(reader):
    value=reader.str()
    if "\0" in value:raise ValueError("native string representation cannot preserve embedded NUL")
    return value

def _count(reader,bound):
    count=reader.u32()
    if count>bound or count>len(reader.data)-reader.pos:
        raise ValueError("unsupported original typed collection extent")
    return count

def _finite(reader):
    value=reader.unpack("<f")
    if not math.isfinite(value):raise ValueError("nonfinite original field")
    return value

def _rect(reader):
    return tuple(reader.unpack("<i") for _ in range(4))

def _box(reader):
    x,y,w,h=_rect(reader); name=_text(reader)
    if w>0 and h>0 and any(not -32768<=v<=32767 for v in (x,y,w,h)):
        raise ValueError("positive original box exceeds native i16")
    return dict(name=name,x=x,y=y,w=w,h=h)

def _decode(path):
    raw=Path(path).read_bytes()
    z=zlib.decompressobj(-15);data=z.decompress(raw,64*1024*1024)
    if not z.eof or z.unused_data or z.unconsumed_tail:
        raise ValueError("not the complete ordinary raw-deflate member")
    return data

def complete_marvel_animator_inputs(content_root, authored_key, extent_for_exact_path):
    """Return complete actual source writer doc. Extent callback decodes
    the exact given original file (no basename lookup, inventory, substitution).
    """
    root=Path(content_root)
    key=_key(authored_key)
    r=Reader(_decode(_member(root,key+".zpbn")))
    r.expect(PREFIX+"Animator2dDataReadWriter")
    clips=[]
    for _ in range(_count(r,65535)):
        cycle=r.flag(); frames=[]
        for _ in range(_count(r,65535)):
            anchors=[dict(name=_text(r),x=_finite(r),y=_finite(r)) for _ in range(_count(r,255))]
            attack=[_box(r) for _ in range(_count(r,65535))]
            dt=_finite(r); freezable=r.flag()
            messages=[]
            for _ in range(_count(r,255)):
                kind=r.str(); once=r.flag()
                if kind==PREFIX+"AnimationStringMessageReadWriter":
                    messages.append(dict(kind="string",onlyTriggerOnce=once,customType=0,data=_text(r)))
                elif kind==PREFIX+"AnimationAudioMessageReadWriter":
                    messages.append(dict(kind="sound",onlyTriggerOnce=once,customType=0,data=_text(r)))
                elif kind==PREFIX+"AnimationCustomMessageReadWriter":
                    custom=r.unpack("<i")
                    messages.append(dict(kind="custom",onlyTriggerOnce=once,customType=custom,data=_text(r)))
                else:
                    raise ValueError("unsupported original animation message type")
            pos=(_finite(r),_finite(r)); rect=_rect(r); tex=r.unpack("<B")
            vulnerable=[_box(r) for _ in range(_count(r,65535))]
            x,y,w,h=rect
            if (dt<0 or min(x,y,w,h)<0 or max(w,h)>32767 or 
                    any(not -32768<=math.trunc(v)<=32767 or not -32768<=round(v)<=32767 for v in pos) or
                    sum(b["w"]>0 and b["h"]>0 for b in attack)>255 or
                    sum(b["w"]>0 and b["h"]>0 for b in vulnerable)>255):
                raise ValueError("original frame not representable by accepted native layout")
            frames.append(dict(anchors=anchors,attack=attack,vulnerable=vulnerable,duration=dt,
                freezable=freezable,messages=messages,pos=pos,rect=rect,tex=tex))
        freeze=r.flag();loop=r.unpack("<i");name=_text(r)
        if not frames or not 0<=loop<len(frames) or not name:
            raise ValueError("empty or unsupported original clip/loop")
        clips.append(dict(name=name,cycleOnLastFrame=cycle,freezeOnAllowedFrames=freeze,
                          loopFrame=loop,frames=frames))
    base=r.u32()
    palettes=[_text(r) for _ in range(_count(r,65535))]
    palette=_text(r)
    textures=[_text(r) for _ in range(_count(r,65535))]
    if r.pos!=len(r.data) or not clips or len({a["name"].lower() for a in clips})!=len(clips):
        raise ValueError("unconsumed or ambiguous original Animator payload")
    if not 0<base<=len(textures) or len(textures)%base or len(textures)//base>65535:
        raise ValueError("unsupported exact authored variants")
    parent=key.rsplit("/",1)[0]
    extents=[];texture_members=[]
    for name in textures:
        texkey=parent+"/"+_key(name)+".zxnb"
        ext=extent_for_exact_path(_member(root,texkey))
        if type(ext) is not tuple or len(ext)!=2 or any(type(n) is not int or n<=0 for n in ext):
            raise ValueError("unavailable actual decoded texture extent")
        extents.append(ext);texture_members.append(texkey)
    if len(set(texture_members))!=len(texture_members):
        raise ValueError("ambiguous original texture member")
    palette_member=None;palette_extent=None
    if palette:
        # Original Animator2dData.LoadTextures combines Animations root
        # with actual ShaderPaletteFile, not the selected Animator folder.
        palette_member="Animations/"+_key(palette)+".zxnb"
        palette_extent=extent_for_exact_path(_member(root,palette_member))
        if (type(palette_extent) is not tuple or len(palette_extent)!=2 or
                palette_extent[0]!=256 or type(palette_extent[1]) is not int or not 0<palette_extent[1]<=65535):
            raise ValueError("unavailable actual authored indexed palette")
    for clip in clips:
        for f in clip["frames"]:
            x,y,w,h=f["rect"]; tex=f["tex"]
            if not 0<=tex<base:raise ValueError("original base texture index outside source")
            for i in range(tex,len(extents),base):
                aw,ah=extents[i]
                if x+w>aw or y+h>ah:
                    raise ValueError("original crop exceeds actual source variant")
    return dict(source=key+".zpbn",baseTextureCount=base,textures=textures,
        palette=palette,originalPaletteNames=palettes,textureMembers=texture_members,
        textureExtents=extents,paletteMember=palette_member,paletteExtent=palette_extent,
        animations=clips,marvelFormat=4)

