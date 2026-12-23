"""Independent complete native TANM v4 readback against exact typed source.

Uses only actual closed native bytes and the independently accepted original
writer doc. Checks every original typed message, OnlyTriggerOnce metadata,
signed custom type, forward LoopFrame, clip/frame ordering, variants,
sheet/palette dependencies and native table bounds. Actual owner dispatch
and host-native parser/texture decompressor are separate evidence.
"""
from pathlib import Path
import hashlib
import math
import struct

from marvel_level01_native_decor_receipts import (
    HEADER, IMAGE, CLIP, FRAME, PIECE, BOX, ANCHOR, MSG, TANM_NONE,
    Tables, _path, _string, _f32, _sheet_info,
)

LOOP = struct.Struct("<i")
META = struct.Struct("<Ii")

def verify_marvel_v4_native(root,set_path,original):
    source=original["source"]
    if (original.get("marvelFormat")!=4 or not source.endswith(".zpbn") or
            set_path not in ("anim/"+source[:-5]+".anm",
                "stage/Level/Scene2d/Level01/Level01_decor/"+source[:-5]+".anm")):
        raise ValueError("native v4 path does not name actual original set")
    data=_path(root,set_path).read_bytes(); r=Tables(data)
    (magic,version,ns,rows,groups,variants,nclip,nframe,npiece,nbox,nanchor,nmsg,nstr)=HEADER.unpack(r.bytes(HEADER.size))
    if (magic!=0x4d4e4154 or version!=4 or not nclip or not nframe or
            not variants or variants!=len(original["textures"])//original["baseTextureCount"]):
        raise ValueError("native v4 header or exact original variant count mismatch")
    palette_extent=original["paletteExtent"]
    if original["palette"]:
        if tuple(palette_extent)!=(256,rows) or not rows or groups!=1:
            raise ValueError("native original authored indexed palette mismatch")
    elif rows or palette_extent is not None:
        raise ValueError("invented original shader palette row")
    offsets=r.records(struct.Struct("<I"),ns)
    if groups:
        r.bytes(max(rows,1)*groups*1024)
        sheet_groups=r.bytes(ns)
        if any(r.bytes(-ns%4)):raise ValueError("nonzero native palette group padding")
    else:
        sheet_groups=bytes([255])*ns
    images=r.records(IMAGE,variants*nframe);clips=r.records(CLIP,nclip)
    frames=r.records(FRAME,nframe);pieces=r.records(PIECE,npiece)
    boxes=r.records(BOX,nbox);anchors=r.records(ANCHOR,nanchor);messages=r.records(MSG,nmsg)
    loops=r.records(LOOP,nclip);meta=r.records(META,nmsg); strings=r.bytes(nstr)
    if r.at!=len(data):raise ValueError("native v4 exact extent mismatch")
    names=tuple(_string(strings,x[0]) for x in offsets)
    if len(set(names))!=len(names):raise ValueError("ambiguous native sheet key")
    if any((g!=255 and g>=groups) or (rows and g==255) for g in sheet_groups):
        raise ValueError("bad actual native material group")
    sheets=[_sheet_info(root,p,sheet_groups[i]!=255) for i,p in enumerate(names)]
    for sheet,x,y,w,h,ox,oy,reserved in pieces:
        if reserved or sheet>=ns or not w or not h or x+w>sheets[sheet]["width"] or y+h>sheets[sheet]["height"]:
            raise ValueError("native piece outside actual sheet")
    for first,count,reserved in images:
        if reserved or (first==TANM_NONE and count) or (first!=TANM_NONE and (not count or first+count>npiece)):
            raise ValueError("native variant image slice mismatch")
    if nclip!=len(original["animations"]):raise ValueError("native original clip count mismatch")
    frame_at=box_at=anchor_at=msg_at=0
    clip_names=[]; authored_loop_count=0; authored_once_count=0; message_kinds=[0,0,0]
    for i,((name,first,count,flags),src) in enumerate(zip(clips,original["animations"])):
        want_flags=int(src["cycleOnLastFrame"]) | int(src["freezeOnAllowedFrames"])<<1
        if (_string(strings,name)!=src["name"] or first!=frame_at or count!=len(src["frames"]) or
                flags!=want_flags or loops[i][0]!=src["loopFrame"] or not 0<=loops[i][0]<count):
            raise ValueError("native original clip/loop metadata mismatch")
        clip_names.append(src["name"])
        authored_loop_count+=bool(loops[i][0])
        for f in src["frames"]:
            (dur,bf,anf,mf,ac,vc,anc,mc,ff,rx,ry,rw,rh,res)=frames[frame_at]
            attack=[b for b in f["attack"] if b["w"]>0 and b["h"]>0]
            vulnerable=[b for b in f["vulnerable"] if b["w"]>0 and b["h"]>0]
            if (dur!=_f32(f["duration"]) or (bf,anf,mf)!=(box_at,anchor_at,msg_at) or
                    (ac,vc,anc,mc)!=(len(attack),len(vulnerable),len(f["anchors"]),len(f["messages"])) or
                    ff!=int(f["freezable"]) or res or
                    (rx,ry,rw,rh)!=(*map(math.trunc,f["pos"]),*f["rect"][2:])):
                raise ValueError("native original frame mismatch")
            for b in attack+vulnerable:
                name,x,y,w,h=boxes[box_at]
                if (_string(strings,name),x,y,w,h)!=(b["name"],b["x"],b["y"],b["w"],b["h"]):
                    raise ValueError("native original positive collision box mismatch")
                box_at+=1
            for a in f["anchors"]:
                name,x,y=anchors[anchor_at]
                if (_string(strings,name),x,y)!=(a["name"],_f32(a["x"]),_f32(a["y"])):
                    raise ValueError("native original anchor mismatch")
                anchor_at+=1
            for m in f["messages"]:
                kind,dataoff=messages[msg_at]; flags,custom=meta[msg_at]
                expected_kind={"string":0,"sound":1,"custom":2}[m["kind"]]
                if (kind!=expected_kind or _string(strings,dataoff)!=m["data"] or
                        flags!=int(m["onlyTriggerOnce"]) or custom!=m["customType"]):
                    raise ValueError("native original typed message/once/type/value mismatch")
                authored_once_count+=bool(flags);message_kinds[kind]+=1;msg_at+=1
            for v in range(variants):
                pf,n,_=images[v*nframe+frame_at]
                if pf!=TANM_NONE:
                    ox,oy=map(round,f["pos"])
                    for _,_,_,pw,ph,dx,dy,_ in pieces[pf:pf+n]:
                        if dx<ox or dy<oy or dx+pw>ox+rw or dy+ph>oy+rh:
                            raise ValueError("native original frame crop slice mismatch")
            frame_at+=1
    if (frame_at,box_at,anchor_at,msg_at)!=(nframe,nbox,nanchor,nmsg):
        raise ValueError("native actual extended section counts mismatch")
    return dict(set_path=set_path,sha256=hashlib.sha256(data).hexdigest(),bytes=len(data),
        format_version=version,clip_names=clip_names,frames=nframe,variants=variants,
        palette_rows=rows,palette_groups=groups,pieces=npiece,messages=nmsg,
        message_kinds=tuple(message_kinds),only_once_count=authored_once_count,
        nonzero_loop_count=authored_loop_count,sheets=sheets,native_animdata_parse_verified=False,
        native_texture_decode_verified=False,actual_actor_message_owner_ready=False)

