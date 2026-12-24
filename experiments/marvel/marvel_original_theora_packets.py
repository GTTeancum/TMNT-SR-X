"""Strict actual original Ogg/Theora source packet and official decoder audit.

Ogg segment lacing distinguishes authored zero-byte repeat-frame packets from
missing data. Check every source page CRC and stream sequence. The installed
official libtheoradec ABI is from Xiph codec.h/theoradec.h and ogg_packet;
TH_DUPFRAME is the codec's explicit hold, never synthesized missing content.
No output frame is reconstructed. Original user-provided file only.
"""
import ctypes as C,hashlib,struct
from pathlib import Path

class Info(C.Structure):
    _fields_=[("version_major",C.c_ubyte),("version_minor",C.c_ubyte),("version_subminor",C.c_ubyte)]+[(x,C.c_uint32) for x in ("frame_width","frame_height","pic_width","pic_height","pic_x","pic_y","fps_numerator","fps_denominator","aspect_numerator","aspect_denominator")]+[(x,C.c_int) for x in ("colorspace","pixel_fmt","target_bitrate","quality","keyframe_granule_shift")]
class Comment(C.Structure):
    _fields_=[("user_comments",C.POINTER(C.c_char_p)),("comment_lengths",C.POINTER(C.c_int)),("comments",C.c_int),("vendor",C.c_char_p)]
class Packet(C.Structure):
    _fields_=[("packet",C.POINTER(C.c_ubyte)),("bytes",C.c_long),("b_o_s",C.c_long),("e_o_s",C.c_long),("granulepos",C.c_int64),("packetno",C.c_int64)]
class Plane(C.Structure):
    _fields_=[("width",C.c_int),("height",C.c_int),("stride",C.c_int),("data",C.POINTER(C.c_ubyte))]
def crc_table():
    t=[]
    for i in range(256):
        v=i<<24
        for _ in range(8):v=((v<<1)^0x04c11db7)&0xffffffff if v&0x80000000 else (v<<1)&0xffffffff
        t.append(v)
    return t
CRC=crc_table()
def crc(page):
    v=0
    for q in page:v=((v<<8)&0xffffffff)^CRC[(v>>24)^q]
    return v
def packets(path,exact_lacing_container_audit=False):
    streams={}
    with Path(path).open("rb") as f:
        while (h:=f.read(27)):
            if len(h)!=27 or h[:4]!=b"OggS" or h[4]!=0:raise ValueError("invalid original Ogg page")
            flags=h[5];granule,serial,seq,want=struct.unpack_from("<qIII",h,6)
            lace=f.read(h[26]);payload=f.read(sum(lace))
            if len(lace)!=h[26] or len(payload)!=sum(lace):raise ValueError("truncated original Ogg page")
            raw=bytearray(h+lace+payload);raw[22:26]=b"\0"*4
            if crc(raw)!=want:raise ValueError("original Ogg CRC mismatch")
            s=streams.setdefault(serial,dict(seq=-1,prefix=bytearray(),count=0,theora=False,eos=False,prev_granule=-1))
            if s["eos"] or seq!=s["seq"]+1:raise ValueError("original Ogg stream sequence discontinuity")
            if bool(flags&1)!=bool(s["prefix"]):
                # Diagnostic exact lacing only: both pages have valid CRC,
                # sequential source page numbers, prior packet complete,
                # explicit prior and current source granules. The authored
                # continuation bit contradicts the actual complete payload.
                # Do not change or invent any source payload bytes. Default
                # strict production reader still rejects this container.
                prior_complete=bool(flags&1) and not s["prefix"] and s["prev_granule"]>=0 and granule>=0
                prior_partial=not(flags&1) and bool(s["prefix"]) and s["prev_granule"]==-1 and granule>=0
                if not (exact_lacing_container_audit and s["theora"] and (prior_complete or prior_partial)):
                    raise ValueError("original Ogg stream continuation discontinuity")
                print("ACTUAL noncanonical source continuation flag at source page",seq,"prior granule",s["prev_granule"],"current",granule,flush=True)
            s["seq"]=seq;s["prev_granule"]=granule;at=0;complete=[]
            for n in lace:
                s["prefix"].extend(payload[at:at+n]);at+=n
                if n<255:
                    q=bytes(s["prefix"]);s["prefix"].clear()
                    if s["count"]==0:s["theora"]=q.startswith(b"\x80theora")
                    complete.append((q,s["count"]));s["count"]+=1
            if flags&4:s["eos"]=True
            for i,(q,no) in enumerate(complete):
                if s["theora"]:
                    yield q,no,(granule if i==len(complete)-1 else -1),bool(flags&2 and i==0),bool(flags&4 and i==len(complete)-1)
        if not streams or any(s["prefix"] or not s["eos"] for s in streams.values()):raise ValueError("incomplete original Ogg stream")
def decoder(path,with_pixels=False,exact_lacing_container_audit=False):
    lib=C.CDLL("libtheoradec.so.1")
    for n in ("th_info_init","th_info_clear"):getattr(lib,n).argtypes=[C.POINTER(Info)];getattr(lib,n).restype=None
    for n in ("th_comment_init","th_comment_clear"):getattr(lib,n).argtypes=[C.POINTER(Comment)];getattr(lib,n).restype=None
    lib.th_decode_headerin.argtypes=[C.POINTER(Info),C.POINTER(Comment),C.POINTER(C.c_void_p),C.POINTER(Packet)];lib.th_decode_headerin.restype=C.c_int
    lib.th_decode_alloc.argtypes=[C.POINTER(Info),C.c_void_p];lib.th_decode_alloc.restype=C.c_void_p
    lib.th_setup_free.argtypes=[C.c_void_p];lib.th_setup_free.restype=None
    lib.th_decode_packetin.argtypes=[C.c_void_p,C.POINTER(Packet),C.POINTER(C.c_int64)];lib.th_decode_packetin.restype=C.c_int
    lib.th_granule_frame.argtypes=[C.c_void_p,C.c_int64];lib.th_granule_frame.restype=C.c_int64
    lib.th_decode_ycbcr_out.argtypes=[C.c_void_p,C.POINTER(Plane)];lib.th_decode_ycbcr_out.restype=C.c_int
    lib.th_decode_free.argtypes=[C.c_void_p];lib.th_decode_free.restype=None
    info=Info();comment=Comment();setup=C.c_void_p();ctx=None
    lib.th_info_init(C.byref(info));lib.th_comment_init(C.byref(comment))
    n=0
    try:
        for q,no,gran,bos,eos in packets(path,exact_lacing_container_audit):
            mem=(C.c_ubyte*len(q)).from_buffer_copy(q) if q else None
            packet=Packet(C.cast(mem,C.POINTER(C.c_ubyte)) if mem is not None else None,len(q),int(bos),int(eos),gran,no)
            if no<3:
                if lib.th_decode_headerin(C.byref(info),C.byref(comment),C.byref(setup),C.byref(packet))<=0:raise ValueError("actual official Theora header rejected")
                continue
            if ctx is None:
                if (info.pic_width,info.pic_height,info.fps_numerator,info.fps_denominator,info.pixel_fmt)!=(1920,1080,60,1,0):
                    raise ValueError("unexpected actual original Theora source format")
                if info.pic_x%2 or info.pic_y%2:raise ValueError("source crop alignment")
                ctx=lib.th_decode_alloc(C.byref(info),setup)
                if not ctx:raise ValueError("official decoder allocation")
            if no!=n+3:raise ValueError("actual source packet sequence")
            pos=C.c_int64(-1);ret=lib.th_decode_packetin(ctx,C.byref(packet),C.byref(pos))
            if ret not in (0,1):raise ValueError(f"official Theora decode error {ret}, packet {no}, source tick {n}")
            decoded_tick=lib.th_granule_frame(ctx,pos.value)
            if decoded_tick!=n:raise ValueError(f"actual source granule frame mismatch {decoded_tick} != {n}")
            if ret==1:
                if not n:raise ValueError("first actual frame is repeat without decoded source")
                yield n,None,True,len(q)
            elif with_pixels:
                planes=(Plane*3)()
                if lib.th_decode_ycbcr_out(ctx,planes)!=0:raise ValueError("actual source frame unavailable")
                out=[]
                for j,plane in enumerate(planes):
                    shift=0 if not j else 1;w=info.pic_width>>shift;h=info.pic_height>>shift;x=info.pic_x>>shift;y=info.pic_y>>shift
                    if not plane.data or plane.stride<plane.width or x+w>plane.width or y+h>plane.height:raise ValueError("actual original decoded plane geometry")
                    addr=C.addressof(plane.data.contents)
                    out.append(b"".join(C.string_at(addr+(y+i)*plane.stride+x,w) for i in range(h)))
                yield n,b"".join(out),False,len(q)
            else:yield n,None,False,len(q)
            n+=1
        if not ctx or not n:raise ValueError("empty original decoded video")
    finally:
        if ctx:lib.th_decode_free(ctx)
        if setup:lib.th_setup_free(setup)
        lib.th_comment_clear(C.byref(comment));lib.th_info_clear(C.byref(info))
if __name__=="__main__":
    import argparse,json
    p=argparse.ArgumentParser(description=__doc__);p.add_argument("source",type=Path);p.add_argument("--receipt",type=Path);p.add_argument("--exact-lacing-container-audit",action="store_true");a=p.parse_args()
    images=[];holds=[];zeros=0
    for pts,_,repeat,size in decoder(a.source,exact_lacing_container_audit=a.exact_lacing_container_audit):
        (holds if repeat else images).append(pts)
        if not size:zeros+=1
        if pts%600==0:print("ACTUAL official decoder source tick",pts,flush=True)
    doc=dict(source_ticks=len(images)+len(holds),decoded_images=len(images),explicit_holds=len(holds),zero_packets=zeros,image_pts=images,hold_pts=holds)
    if a.receipt:a.receipt.write_text(json.dumps(doc,indent=2)+"\n")
    print("Actual source official decode",len(images),"real images",len(holds),"authored holds",zeros,"empty packets",flush=True)
