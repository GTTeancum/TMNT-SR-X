"""Pack the exact local user-supplied original MCI intro video for Xbox.

Uses the project's established TETC 8x8 tile format and official tex3ds ETC1
encoder. Retains EVERY actual decoded original 60fps frame in strict source
PTS order; no FPS filter, frame duplication, missing-frame reconstruction or
music generation. Existing source Vorbis track decoded to signed PCM16 WAV.
The logical source viewport is 480x270; two bottom rows are native padding.
Generated video/audio/receipts remain private, never Git artifacts.
"""
import argparse,hashlib,json,os,struct,subprocess,tempfile,wave
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
import numpy as np
from PIL import Image
SOURCE="Videos/MCI_IntroAnimation.ogv"
KEY="video/MCI_IntroAnimation"
W,HEIGHT,H,FPS=480,270,272,60
TW,TH=512,512
FRAME=(W//8)*(H//8)*32
HEADER=struct.Struct("<4sHHHHIIIII")
assert HEADER.size==32
def digest(path):
    with Path(path).open("rb") as f:return hashlib.file_digest(f,"sha256").hexdigest()
def probe(src,ffprobe):
    q=subprocess.check_output([ffprobe,"-v","error","-select_streams","v:0","-show_streams","-show_frames",
        "-show_entries","stream=codec_name,width,height,r_frame_rate,time_base,start_pts:frame=best_effort_timestamp",
        "-of","json",str(src)])
    d=json.loads(q);assert len(d["streams"])==1
    s=d["streams"][0]
    if (s["codec_name"],s["width"],s["height"],s["r_frame_rate"],s["time_base"],s.get("start_pts"))!=("theora",1920,1080,"60/1","1/60",0):
        raise ValueError("unexpected actual original video format")
    pts=[f["best_effort_timestamp"] for f in d["frames"]]
    if not pts or pts!=list(range(len(pts))):raise ValueError("noncontiguous original source PTS; no repair")
    return pts,s
def exact_read(f,n):
    b=bytearray()
    while len(b)<n:
        q=f.read(n-len(b))
        if not q:break
        b.extend(q)
    if not b:return None
    if len(b)!=n:raise ValueError("partial decoded video frame")
    return bytes(b)
def encode(b,tmp,i,tex3ds):
    img=np.frombuffer(b,np.uint8).reshape(H,W,3)
    canvas=np.zeros((TH,TW,3),np.uint8);canvas[:H,:W]=img
    png=tmp/f"frame-{i:06d}.png";out=tmp/f"frame-{i:06d}.bin"
    Image.fromarray(canvas,"RGB").save(png,compress_level=1)
    subprocess.run([tex3ds,"-f","etc1","-r","-z","none","-o",str(out),str(png)],check=True,stdout=subprocess.DEVNULL)
    raw=out.read_bytes();size=TW*TH//2
    if len(raw)!=size+4:raise ValueError("unexpected raw ETC1 texture extent")
    tex=raw[-size:];row=(TW//8)*32
    frame=b"".join(tex[r*row:r*row+(W//8)*32] for r in range(H//8))
    png.unlink();out.unlink()
    if len(frame)!=FRAME:raise ValueError("unexpected native frame extent")
    return frame
def convert(content,dest,receipt,tex3ds,ffmpeg,ffprobe,workers):
    src=content/SOURCE
    if not src.is_file() or src.is_symlink() or dest.exists() or receipt.exists() or not 1<=workers<=16:raise ValueError("source/output/workers")
    source_sha=digest(src);pts,stream=probe(src,ffprobe)
    print("ACTUAL source frames",len(pts),"PTS first/last",pts[0],pts[-1],"timebase",stream["time_base"],flush=True)
    dest.mkdir(parents=True);out=dest/(KEY+".etc");out.parent.mkdir()
    audio=dest/(KEY+".wav");table=dest/(KEY+".frame-sha256")
    # Source original Vorbis audio is existing user-provided material only.
    from marvel_original_video_audio_decode import decode as decode_audio
    decode_audio(content,dest,receipt.with_suffix(".audio-private.json"),ffmpeg)
    with wave.open(str(audio),"rb") as a:
        if (a.getnchannels(),a.getsampwidth(),a.getframerate(),a.getcomptype())!=(2,2,48000,"NONE"):raise ValueError("actual decoded source audio geometry")
        samples=a.getnframes();pcm=hashlib.sha256();n=0
        while True:
            b=a.readframes(32768)
            if not b:break
            if len(b)%4:raise ValueError("partial native PCM source frame")
            pcm.update(b);n+=len(b)//4
        if n!=samples:raise ValueError("native PCM frame extent")
    print("ACTUAL original decoded PCM frames",samples,"48k stereo",flush=True)
    args=[ffmpeg,"-v","error","-xerror","-nostdin","-threads","2","-i",str(src),"-map","0:v:0","-an","-vf",
        f"scale={W}:{HEIGHT}:flags=lanczos,pad={W}:{H}:0:0:black","-fps_mode","passthrough","-f","rawvideo","-pix_fmt","rgb24","-threads","2","-"]
    p=subprocess.Popen(args,stdout=subprocess.PIPE)
    count=0
    try:
        with tempfile.TemporaryDirectory(dir=dest) as tmp,ThreadPoolExecutor(workers) as pool,out.open("wb") as o,table.open("wb") as t:
            o.write(HEADER.pack(b"TETC",1,W,H,FPS,len(pts),FRAME,0,0,0))
            while True:
                batch=[]
                for _ in range(workers*2):
                    b=exact_read(p.stdout,W*H*3)
                    if b is None:break
                    batch.append(b)
                if not batch:break
                if count+len(batch)>len(pts):raise ValueError("extra decoded frames")
                for frame in pool.map(lambda z:encode(z[1],Path(tmp),z[0],tex3ds),enumerate(batch,count)):
                    o.write(frame);t.write(hashlib.sha256(frame).digest())
                count+=len(batch)
                if count%240<workers*2:print("PACKED",count,"/",len(pts),flush=True)
        if p.wait()!=0 or count!=len(pts):raise ValueError("source video decode/frame count changed")
    finally:
        if p.poll() is None:p.kill();p.wait()
    if out.stat().st_size!=32+count*FRAME or table.stat().st_size!=count*32 or digest(src)!=source_sha:
        raise ValueError("source/native extent or source identity changed")
    # Independently re-read every emitted native payload in exact source order.
    with out.open("rb") as f,table.open("rb") as t:
        if f.read(32)!=HEADER.pack(b"TETC",1,W,H,FPS,count,FRAME,0,0,0):raise ValueError("native header changed")
        for i in range(count):
            b=f.read(FRAME);want=t.read(32)
            if len(b)!=FRAME or len(want)!=32 or hashlib.sha256(b).digest()!=want:raise ValueError("native per-frame artifact SHA mismatch")
        if f.read(1) or t.read(1):raise ValueError("native trailing data")
    doc=dict(source_key=SOURCE,source_sha256=source_sha,source_bytes=src.stat().st_size,source_codec="theora",source_width=1920,source_height=1080,
        source_timebase_num=1,source_timebase_den=60,source_first_pts=pts[0],source_last_pts=pts[-1],source_frames=count,
        source_pts_sha256=hashlib.sha256(b"".join(struct.pack("<q",v) for v in pts)).hexdigest(),
        native_video_key=KEY+".etc",native_video_sha256=digest(out),native_video_bytes=out.stat().st_size,native_video_format="TETC",
        native_width=W,native_height=H,visible_width=W,visible_height=HEIGHT,texture_width=TW,texture_height=TH,fps=FPS,frame_count=count,frame_bytes=FRAME,
        frame_hash_key=KEY+".frame-sha256",frame_hash_sha256=digest(table),frame_hash_bytes=table.stat().st_size,
        native_audio_key=KEY+".wav",native_audio_sha256=digest(audio),native_audio_bytes=audio.stat().st_size,pcm_sha256=pcm.hexdigest(),
        audio_channels=2,audio_rate=48000,audio_bits=16,audio_frames=samples)
    receipt.write_text(json.dumps(doc,indent=2)+"\n");print("ACTUAL exact source video conversion complete",json.dumps(doc),flush=True)
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for n in ("content","dest","receipt"):p.add_argument(n,type=Path)
    p.add_argument("--tex3ds",required=True);p.add_argument("--ffmpeg",default="ffmpeg");p.add_argument("--ffprobe",default="ffprobe");p.add_argument("--workers",type=int,default=6)
    a=p.parse_args();convert(a.content,a.dest,a.receipt,a.tex3ds,a.ffmpeg,a.ffprobe,a.workers)
