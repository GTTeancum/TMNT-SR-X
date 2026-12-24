"""Exact original Renderer.Init and GameContextManager.Init effect resource metadata.
Private original .fxb source bytes are read unchanged. No interpreter,
native shader claim, converted shader bytecode, or original assets in Git.
"""
import argparse,hashlib,struct
from pathlib import Path
KEYS=("IndexedEffect","SimpleShaderEffect","GradientFontEffect","InnerOutlineFontEffect","InnerGlowFontEffect",
      "TintedFlashEffect","IndexedTintedFlashEffect","OutlineEffect","CRTFilterEffect")
def emit(content,output):
    if output.exists():raise ValueError("private manifest exists")
    rows=[]
    for name in KEYS:
        path=content/"Shaders"/(name+".fxb")
        if path.is_symlink() or not path.is_file():raise ValueError("missing exact original source effect")
        b=path.read_bytes()
        if len(b)<4 or len(b)%4 or struct.unpack_from("<I",b)[0]!=0xfeff0901:raise ValueError("invalid source effect envelope")
        # These are explicit source envelope markers only; native executable
        # program parsing must independently prove valid bounded stages.
        words=struct.unpack("<"+"I"*(len(b)//4),b)
        if 0xfffe0300 not in words or 0xffff0300 not in words:raise ValueError("expected original source shader stage markers absent")
        k=("Shaders\\"+name).encode("ascii");sha=hashlib.sha256(b).digest()
        rows.append(struct.pack("<I",len(k))+k+struct.pack("<I",len(b))+sha)
        print(k.decode(),len(b),sha.hex())
    out=b"MSFX"+struct.pack("<II",1,len(rows))+b"".join(rows)
    output.write_bytes(out)
    print("MSFX exact original source manifest",len(out),hashlib.sha256(out).hexdigest())
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("original",type=Path);p.add_argument("private_manifest",type=Path);a=p.parse_args();emit(a.original,a.private_manifest)
