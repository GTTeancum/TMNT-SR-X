"""Pack actual original source decoded by the exact shipped Theora version.
Requires prior official libogg/Theora matching audit and repeats it while
streaming real decoded images, preserving every actual TH_DUPFRAME hold
as a gap in the decoder-outcome timestamp table. No synthetic frames,
repaired Ogg bytes, forced EOF, duplicate expansion, or audio substitution.
Only the original user-authorized local media is read.
"""
import argparse,hashlib,json,shutil,struct,subprocess,tempfile
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
from marvel_original_video_pack import W,H,HEIGHT,FPS,FRAME,HEADER,KEY,SOURCE,digest,exact_read,encode
def audit(path):
    images=[];holds=[];version=None;summary=None
    for line in path.read_text().splitlines():
        words=line.split()
        if line.startswith("DECODER "):
            if version is not None:raise ValueError("duplicate decoder identity")
            version=line[8:]
        elif words and words[0]=="PACKET":
            _,idx,pno,length,result,tick=words
            idx,pno,length,result,tick=map(int,(idx,pno,length,result,tick))
            if idx!=len(images)+len(holds) or idx!=tick or pno!=idx+3 or length<0 or result not in (0,1):
                raise ValueError("nonsequential actual decoder outcome")
            if result==0:
                if not length:raise ValueError("empty actual image packet")
                images.append(idx)
            else:
                if not images or length:raise ValueError("unqualified hold packet")
                holds.append(idx)
        elif words and words[0]=="SUMMARY":
            if summary is not None:raise ValueError("duplicate source EOF")
            summary={k:int(v) for k,v in (x.split("=") for x in words[1:])}
        else:raise ValueError("actual source decoder error/hole/unrecognized output")
    if version!="Xiph.Org libtheora 1.1 20090822 (Thusnelda)" or not summary or not images or images[0]!=0:
        raise ValueError("actual matching official decoder version/EOF")
    expected=dict(headers=3,outcomes=len(images)+len(holds),real_images=len(images),repeats=len(holds),errors=0,holes=0,source_page_eos=1,physical_eof=1)
    if any(summary.get(k)!=v for k,v in expected.items()) or summary.get("actual_pages",0)<1:
        raise ValueError("actual complete source outcome census")
    return images,holds,summary
def convert(content,dest,receipt,prior,decoder,audio_path,audio_receipt,tex3ds,ffmpeg,workers):
    src=content/SOURCE
    if not src.is_file() or src.is_symlink() or dest.exists() or receipt.exists() or not 1<=workers<=12:raise ValueError("source/output/workers")
    source_sha=digest(src);pts,holds,summary=audit(prior)
    original_audio=json.loads(audio_receipt.read_text())
    if original_audio["source_sha256"]!=source_sha or digest(audio_path)!=original_audio["native_sha256"]:
        raise ValueError("source PCM identity mismatch")
    count=len(pts);dest.mkdir(parents=True);out=dest/(KEY+".etc");out.parent.mkdir()
    table=dest/(KEY+".frame-sha256");ptspath=dest/(KEY+".source-pts")
    audio=dest/(KEY+".wav");shutil.copyfile(audio_path,audio)
    report=dest/"actual-decoder-repeat-private.log"
    with report.open("wb") as log:
        d=subprocess.Popen([str(decoder),str(src),"--raw-yuv420p"],stdout=subprocess.PIPE,stderr=log)
        args=[ffmpeg,"-v","error","-xerror","-nostdin","-f","rawvideo","-pix_fmt","yuv420p","-video_size","1920x1080","-framerate","60","-i","-","-an","-vf",
            f"scale={W}:{HEIGHT}:flags=lanczos:in_color_matrix=bt709:in_range=tv:out_range=pc,pad={W}:{H}:0:0:black","-fps_mode","passthrough","-f","rawvideo","-pix_fmt","rgb24","-threads","2","-"]
        f=subprocess.Popen(args,stdin=d.stdout,stdout=subprocess.PIPE);d.stdout.close()
        packed=0
        try:
            with tempfile.TemporaryDirectory(dir=dest) as tmp,ThreadPoolExecutor(workers) as pool,out.open("wb") as o,table.open("wb") as t:
                o.write(HEADER.pack(b"TETC",1,W,H,FPS,count,FRAME,0,0,0))
                while True:
                    batch=[]
                    for _ in range(workers*2):
                        b=exact_read(f.stdout,W*H*3)
                        if b is None:break
                        batch.append(b)
                    if not batch:break
                    if packed+len(batch)>count:raise ValueError("extra actual decoded images")
                    for frame in pool.map(lambda z:encode(z[1],Path(tmp),z[0],tex3ds),enumerate(batch,packed)):
                        o.write(frame);t.write(hashlib.sha256(frame).digest())
                    packed+=len(batch)
                    if packed%120<workers*2:print("PACKED ACTUAL ORIGINAL IMAGES",packed,"/",count,flush=True)
            if f.wait()!=0 or d.wait()!=0 or packed!=count:raise ValueError("actual repeat decoder/frame count changed")
        finally:
            for p in (f,d):
                if p.poll() is None:p.kill();p.wait()
    if audit(report)!=(pts,holds,summary) or digest(src)!=source_sha:raise ValueError("actual original decode outcome repeat mismatch")
    ptspath.write_bytes(b"".join(struct.pack("<I",p) for p in pts))
    if out.stat().st_size!=32+count*FRAME or table.stat().st_size!=count*32 or ptspath.stat().st_size!=count*4:raise ValueError("actual packed artifact extent")
    with out.open("rb") as f,table.open("rb") as t:
        if f.read(32)!=HEADER.pack(b"TETC",1,W,H,FPS,count,FRAME,0,0,0):raise ValueError("native header changed")
        for _ in pts:
            b=f.read(FRAME);want=t.read(32)
            if len(b)!=FRAME or len(want)!=32 or hashlib.sha256(b).digest()!=want:raise ValueError("native image payload hash mismatch")
        if f.read(1) or t.read(1):raise ValueError("native trailing bytes")
    doc=dict(source_key=SOURCE,source_sha256=source_sha,source_bytes=src.stat().st_size,source_codec="Theora 1.1 20090822 (Thusnelda)",source_decoder_version="Xiph.Org libtheora 1.1 20090822 (Thusnelda)",
      source_pages=summary["actual_pages"],source_headers=summary["headers"],
      source_width=1920,source_height=1080,source_color_matrix="BT.709",source_yuv_range="limited",native_rgb_range="full",source_tick_rate=60,source_duration_ticks=summary["outcomes"],source_images=count,explicit_repeat_ticks=len(holds),
      source_first_pts=pts[0],source_last_pts=pts[-1],source_page_eos=True,source_physical_eof=True,source_decoder_errors=0,source_ogg_holes=0,
      native_video_key=KEY+".etc",native_video_sha256=digest(out),native_video_bytes=out.stat().st_size,native_video_format="TETC",native_width=W,native_height=H,
      visible_width=W,visible_height=HEIGHT,fps=FPS,frame_count=count,frame_bytes=FRAME,frame_hash_key=KEY+".frame-sha256",frame_hash_sha256=digest(table),frame_hash_bytes=table.stat().st_size,
      source_pts_key=KEY+".source-pts",source_pts_sha256=digest(ptspath),source_pts_bytes=ptspath.stat().st_size,actual_decoder_report_sha256=digest(report),
      native_audio_key=KEY+".wav",native_audio_sha256=digest(audio),native_audio_bytes=audio.stat().st_size,audio_channels=2,audio_rate=48000,audio_bits=16,
      audio_frames=original_audio["frames"],pcm_sha256=original_audio["pcm_sha256"])
    receipt.write_text(json.dumps(doc,indent=2)+"\n");print("MATCHED ACTUAL ORIGINAL PACK COMPLETE",json.dumps(doc),flush=True)
if __name__=="__main__":
    a=argparse.ArgumentParser(description=__doc__)
    for n in ("content","dest","receipt","prior","decoder","audio_path","audio_receipt"):a.add_argument(n,type=Path)
    a.add_argument("--tex3ds",required=True);a.add_argument("--ffmpeg",default="ffmpeg");a.add_argument("--workers",type=int,default=4)
    x=a.parse_args();convert(x.content,x.dest,x.receipt,x.prior,x.decoder,x.audio_path,x.audio_receipt,x.tex3ds,x.ffmpeg,x.workers)
