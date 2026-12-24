"""Canonical private PCM16 WAV from exact existing user-provided original
OGV soundtrack; no music generation, repair, replacement or synthesized audio.
The source video/image codec is independently qualified. A complete source audio
artifact does not authorize playable video or source context EOF.
"""
import argparse,hashlib,json,subprocess,wave
from pathlib import Path
SOURCE="Videos/MCI_IntroAnimation.ogv"
KEY="video/MCI_IntroAnimation.wav"
def digest(path):
    with Path(path).open("rb") as f:return hashlib.file_digest(f,"sha256").hexdigest()
def decode(content,dest,receipt,ffmpeg="ffmpeg"):
    src=content/SOURCE;out=dest/KEY
    if not src.is_file() or src.is_symlink() or out.exists() or receipt.exists():raise ValueError("source or private output")
    original_sha=digest(src);out.parent.mkdir(parents=True,exist_ok=True)
    p=subprocess.Popen([ffmpeg,"-v","error","-xerror","-nostdin","-i",str(src),"-map","0:a:0","-vn","-c:a","pcm_s16le","-f","s16le","-"],stdout=subprocess.PIPE)
    h=hashlib.sha256();frames=0
    try:
        with wave.open(str(out),"wb") as w:
            w.setnchannels(2);w.setsampwidth(2);w.setframerate(48000)
            while True:
                b=p.stdout.read(131072)
                if not b:break
                if len(b)%4:raise ValueError("partial decoded actual PCM frame")
                h.update(b);w.writeframesraw(b);frames+=len(b)//4
        if p.wait()!=0 or out.stat().st_size!=44+frames*4 or digest(src)!=original_sha:raise ValueError("actual complete audio decode changed")
    finally:
        if p.poll() is None:p.kill();p.wait()
    with wave.open(str(out),"rb") as w:
        if (w.getnchannels(),w.getsampwidth(),w.getframerate(),w.getnframes())!=(2,2,48000,frames):
            raise ValueError("actual canonical PCM geometry")
        verify=hashlib.sha256()
        while b:=w.readframes(32768):verify.update(b)
        if verify.hexdigest()!=h.hexdigest():raise ValueError("actual original PCM bytes changed")
    result=dict(source_key=SOURCE,source_sha256=original_sha,source_bytes=src.stat().st_size,
        native_key=KEY,native_sha256=digest(out),native_bytes=out.stat().st_size,
        pcm_sha256=h.hexdigest(),frames=frames,channels=2,rate=48000,bits=16,canonical_header_bytes=44)
    receipt.write_text(json.dumps(result,indent=2)+"\n");print(json.dumps(result))
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for key in ("content","dest","receipt"):p.add_argument(key,type=Path)
    p.add_argument("--ffmpeg",default="ffmpeg");a=p.parse_args();decode(a.content,a.dest,a.receipt,a.ffmpeg)
