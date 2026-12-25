"""One private exact font T3X lossless LZ11 prototype.

Input is an independently verified existing native RGBA8 512x512 raw font
slice from authorized content. Reconstruct exact input pixels, use the
official pinned tex3ds encoder, and require actual Xbox host decoder
proof of identical native headers and all swizzled ABGR bytes. Do not
replace current native files or any approved MFNB. Full package would
require every slice independently proved, then new approved receipt.
"""
import argparse
import hashlib
from pathlib import Path
import subprocess
import tempfile
import numpy as np
from PIL import Image

def prototype(original, destination, tex3ds, native_compare):
    original, destination, tex3ds, native_compare = map(Path, (original,destination,tex3ds,native_compare))
    if destination.exists() or destination.resolve() == original.resolve() or not original.is_file():
        raise ValueError("choose distinct absent private output")
    before = original.read_bytes()
    if len(before)<9: raise ValueError("short native source")
    off = 5 + 12*int.from_bytes(before[:2],"little")
    w,h = 1<<((before[2]&7)+3),1<<(((before[2]>>3)&7)+3)
    if (w,h)!=(512,512) or before[3] or before[4] or off+4>len(before) or before[off]:
        raise ValueError("not exact raw RGBA8 native font slice")
    n = w*h*4
    if int.from_bytes(before[off+1:off+4],"little") != n or len(before)!=off+4+n:
        raise ValueError("native source extent mismatch")
    pixels = np.frombuffer(before[off+4:],np.uint8).reshape(-1,4)
    y,x = np.indices((h,w)); idx=((y//8)*(w//8)+x//8)*64
    for i in range(3): idx|=((x>>i)&1)<<(2*i);idx|=((y>>i)&1)<<(2*i+1)
    image = pixels[idx][:,:,::-1]
    destination.parent.mkdir(parents=True,exist_ok=True)
    with tempfile.TemporaryDirectory(dir=destination.parent) as tmp:
        png=Path(tmp)/"exact-source.png"; candidate=Path(tmp)/"candidate.t3x"
        Image.fromarray(image,"RGBA").save(png)
        subprocess.run([str(tex3ds.resolve()),"-f","rgba8","-z","lz11","-o",str(candidate),str(png)],check=True)
        subprocess.run([str(native_compare.resolve()),str(original.resolve()),str(candidate)],check=True)
        if original.read_bytes()!=before: raise ValueError("source changed")
        if destination.exists(): raise ValueError("private destination changed")
        candidate.rename(destination)
    after=destination.read_bytes()
    print("Original/native candidate SHA256",hashlib.sha256(before).hexdigest(),hashlib.sha256(after).hexdigest())

if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for arg in ("original","destination","tex3ds","native_compare"):p.add_argument(arg,type=Path)
    a=p.parse_args();prototype(a.original,a.destination,a.tex3ds,a.native_compare)
