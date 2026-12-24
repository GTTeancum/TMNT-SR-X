#!/usr/bin/env python3
"""Create private MVOP proof only after complete exact matching original decoder
and actual native per-image TETC readback. Never produce/fill/repair a frame.
The output manifest and all source/converted media remain outside Git."""
import argparse
import hashlib
import json
import struct
import wave
from pathlib import Path

DECODER="Xiph.Org libtheora 1.1 20090822 (Thusnelda)"
SOURCE="Videos/MCI_IntroAnimation.ogv"
NATIVE="video/MCI_IntroAnimation"
SUMMARY=dict(actual_pages=3917,headers=3,outcomes=5979,real_images=5755,repeats=224,
             errors=0,holes=0,source_page_eos=1,physical_eof=1)
HEADER=struct.Struct("<4sHHHHIIIII")
GEOMETRY=(b"TETC",1,480,272,60,5755,65280,0,0,0)

def sha(path):
    h=hashlib.sha256()
    with path.open("rb") as f:
        for b in iter(lambda:f.read(1024*1024),b""):
            h.update(b)
    return h.hexdigest()

def audit(path):
    lines=path.read_text().splitlines()
    if len(lines)!=5981 or lines[0]!="DECODER "+DECODER or not lines[-1].startswith("SUMMARY "):
        raise ValueError("source decoder/version/EOF mismatch")
    summary={k:int(v) for k,v in (x.split("=") for x in lines[-1].split()[1:])}
    if summary!=SUMMARY:
        raise ValueError("actual source outcome census mismatch")
    images=[]
    for i,line in enumerate(lines[1:-1]):
        tag,idx,pno,n,result,tick=line.split()
        idx,pno,n,result,tick=map(int,(idx,pno,n,result,tick))
        if tag!="PACKET" or idx!=i or tick!=i or pno!=i+3 or n<0 or result not in (0,1):
            raise ValueError("actual source outcome order")
        if result==0:
            if not n:
                raise ValueError("image has no actual source payload")
            images.append(i)
        elif not images or n:
            raise ValueError("source repeat not authored")
    if len(images)!=5755 or images[0]!=0:
        raise ValueError("incomplete original visual image closure")
    return images

def pack(args):
    r=json.loads(args.receipt.read_text())
    root=args.native_root
    expect={
        "source_key":SOURCE,"source_bytes":153718178,"source_decoder_version":DECODER,
        "source_pages":3917,"source_headers":3,"source_width":1920,"source_height":1080,
        "source_tick_rate":60,"source_duration_ticks":5979,"source_images":5755,"explicit_repeat_ticks":224,
        "source_page_eos":True,"source_physical_eof":True,"source_decoder_errors":0,"source_ogg_holes":0,
        "native_video_key":NATIVE+".etc","native_video_bytes":375686432,"native_video_format":"TETC",
        "native_width":480,"native_height":272,"visible_width":480,"visible_height":270,
        "fps":60,"frame_count":5755,"frame_bytes":65280,"frame_hash_key":NATIVE+".frame-sha256",
        "frame_hash_bytes":5755*32,"source_pts_key":NATIVE+".source-pts","source_pts_bytes":5755*4,
        "native_audio_key":NATIVE+".wav","native_audio_bytes":19148844,"audio_channels":2,
        "audio_rate":48000,"audio_bits":16,"audio_frames":4787200}
    for k,v in expect.items():
        if r.get(k)!=v:
            raise ValueError(f"receipt mismatch: {k}")
    source=args.content/SOURCE
    if source.stat().st_size!=r["source_bytes"] or sha(source)!=r["source_sha256"]:
        raise ValueError("actual user original OGV mismatch")
    pts=audit(args.prior_audit)
    repeated=root/"actual-decoder-repeat-private.log"
    if audit(repeated)!=pts or sha(repeated)!=r["actual_decoder_report_sha256"] or (r["source_first_pts"],r["source_last_pts"])!=(pts[0],pts[-1]):
        raise ValueError("actual original repeat decoder mismatch")
    ptspath=root/r["source_pts_key"]
    table=root/r["frame_hash_key"]
    video=root/r["native_video_key"]
    audio=root/r["native_audio_key"]
    for path,extent,expected in [(ptspath,r["source_pts_bytes"],r["source_pts_sha256"]),
        (table,r["frame_hash_bytes"],r["frame_hash_sha256"]),(video,r["native_video_bytes"],r["native_video_sha256"]),
        (audio,r["native_audio_bytes"],r["native_audio_sha256"])]:
        if path.stat().st_size!=extent or sha(path)!=expected:
            raise ValueError(f"actual verified artifact mismatch: {path}")
    if ptspath.read_bytes()!=b"".join(struct.pack("<I",x) for x in pts):
        raise ValueError("actual source PTS order mismatch")
    frame_hashes=table.read_bytes()
    with video.open("rb") as f:
        if HEADER.unpack(f.read(HEADER.size))!=GEOMETRY:
            raise ValueError("native source header")
        for i in range(5755):
            b=f.read(65280)
            if len(b)!=65280 or hashlib.sha256(b).digest()!=frame_hashes[32*i:32*(i+1)]:
                raise ValueError(f"native physical frame hash {i}")
        if f.read(1):
            raise ValueError("native source trailing data")
    with wave.open(str(audio),"rb") as f:
        if (f.getnchannels(),f.getsampwidth(),f.getframerate(),f.getnframes())!=(2,2,48000,4787200):
            raise ValueError("unaltered actual source PCM geometry")
        h=hashlib.sha256()
        for b in iter(lambda:f.readframes(16384),b""):
            h.update(b)
        if h.hexdigest()!=r["pcm_sha256"]:
            raise ValueError("explicit original PCM sample hash")
    def u32(*v):
        return struct.pack("<"+"I"*len(v),*v)
    def u64(v):
        return struct.pack("<Q",v)
    def txt(v):
        b=v.encode("ascii")
        return u32(len(b))+b
    def binary_sha(k):
        b=bytes.fromhex(r[k])
        if len(b)!=32 or not any(b):
            raise ValueError("receipt digest")
        return b
    manifest=bytearray(b"MVOP"+u32(1)+txt("Videos\\MCI_IntroAnimation")+txt(DECODER))
    manifest+=u32(3917,3,5755,224,5979,0,0,1,1)
    manifest+=u64(r["source_bytes"])+binary_sha("source_sha256")+u32(1920,1080,60)
    manifest+=txt(r["native_video_key"])+u64(r["native_video_bytes"])+binary_sha("native_video_sha256")+u32(480,270,480,272,65280)
    manifest+=txt(r["native_audio_key"])+u64(r["native_audio_bytes"])+binary_sha("native_audio_sha256")+u32(4787200,48000,2)
    for i,t in enumerate(pts):
        manifest+=u32(t)+frame_hashes[32*i:32*(i+1)]
    if args.output.exists():
        if args.output.read_bytes()!=manifest:
            raise ValueError("manifest output conflict")
    else:
        args.output.parent.mkdir(parents=True,exist_ok=True)
        args.output.write_bytes(manifest)
    print(json.dumps({"manifest":str(args.output),"bytes":len(manifest),"sha256":hashlib.sha256(manifest).hexdigest(),
        "source_images":len(pts),"authored_holds":224,"source_duration_ticks":5979,
        "source_audio_frames":4787200,"actual_guest_playback":False},indent=2))

if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--content",type=Path,required=True)
    p.add_argument("--native-root",type=Path,required=True)
    p.add_argument("--receipt",type=Path,required=True)
    p.add_argument("--prior-audit",type=Path,required=True)
    p.add_argument("--output",type=Path,required=True)
    pack(p.parse_args())
