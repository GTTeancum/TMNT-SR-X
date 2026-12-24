"""Independent ordinary Vorbis decoder cross-check of existing original
authorized video audio. This is a source waveform corroboration, not a
claim of bit-identical original FNA float output or native guest playback.
No generated or repaired samples; both decoders consume the same source.
"""
import argparse,hashlib,subprocess,wave
from pathlib import Path
import numpy as np
def verify(source,canonical,ffmpeg):
    p=subprocess.Popen([ffmpeg,"-v","error","-xerror","-nostdin","-c:a","libvorbis","-i",str(source),"-map","0:a:0","-vn","-c:a","pcm_s16le","-f","s16le","-"],stdout=subprocess.PIPE)
    n=0;changed=0;peak=0;sse=0;ah=hashlib.sha256();bh=hashlib.sha256()
    try:
        with wave.open(str(canonical),"rb") as f:
            if (f.getnchannels(),f.getsampwidth(),f.getframerate(),f.getnframes())!=(2,2,48000,4787200):
                raise ValueError("actual original PCM geometry")
            while a:=f.readframes(32768):
                b=bytearray()
                while len(b)<len(a):
                    q=p.stdout.read(len(a)-len(b))
                    if not q:break
                    b.extend(q)
                if len(b)!=len(a):raise ValueError("independent source decoder sample extent changed")
                ah.update(a);bh.update(b)
                d=np.frombuffer(a,dtype="<i2").astype(np.int32)-np.frombuffer(b,dtype="<i2").astype(np.int32)
                n+=len(d);changed+=int(np.count_nonzero(d));peak=max(peak,int(np.max(np.abs(d))))
                sse+=int(np.dot(d.astype(np.int64),d.astype(np.int64)))
        if p.stdout.read(1) or p.wait()!=0 or n!=4787200*2 or peak>1:
            raise ValueError("actual original cross-decoder waveform mismatch")
    finally:
        if p.poll() is None:p.kill();p.wait()
    print("ACTUAL existing soundtrack PCM twin decode samples",n,"changed",changed,"max LSB",peak,"RMS",(sse/n)**.5)
    print("ACTUAL canonical source PCM SHA",ah.hexdigest(),"independent reference SHA",bh.hexdigest())
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("source",type=Path);p.add_argument("canonical",type=Path);p.add_argument("--ffmpeg",default="ffmpeg")
    a=p.parse_args();verify(a.source,a.canonical,a.ffmpeg)
