"""Create a private source-to-native attack FX bundle receipt from independently
verified typed source and converted native outputs. Exact source and native
SHA-256s, canonical keys and physical texture metadata. This receipt is
private generated input; never put it or source assets/native binaries in Git.
"""
import argparse,hashlib,json,struct,zlib
from pathlib import Path
KEYS=(("FX\\SlowFX","Animations/FX/Status/Slowed/Slowed"),
      ("FX\\Webbed","Animations/FX/Status/Webbed/Webbed"),
      ("FX\\CosmicHold","Animations/FX/Status/Cosmic/Cosmic"))
def sha(b):return hashlib.sha256(b).digest()
def raw(path):
    z=zlib.decompressobj(-15);d=z.decompress(path.read_bytes(),128*1024*1024)
    if not z.eof or z.unused_data or z.unconsumed_tail:raise ValueError("incomplete original source")
    return d
def text(s):
    b=s.encode("utf-8")
    if not b or len(b)>=256 or b"\0" in b:raise ValueError("invalid exact source key")
    return struct.pack("<I",len(b))+b
def emit(content,native,receipt,output,include_regen=False):
    root,native=Path(content),Path(native)
    accepted=json.loads(Path(receipt).read_text());keys=KEYS+((("FX\\HealthRegen","Animations/FX/Status/Regen/Regen"),) if include_regen else ())
    out=b"MFXB"+struct.pack("<II",1,len(keys))
    for actor,animator in keys:
        source_actor=raw(root/"Actor2d"/(actor.replace("\\","/")+".zpbn"))
        source_anim=raw(root/(animator+".zpbn"))
        q=accepted[animator];key="anim/"+animator+".anm"
        if q["set_path"]!=key or not q["native_animdata_parse_verified"] or not q["native_texture_decode_verified"]:
            raise ValueError("independent actual native receipt required")
        b=(native/key).read_bytes()
        if len(b)!=q["bytes"] or sha(b).hex()!=q["sha256"]:raise ValueError("native asset changed")
        out+=text(actor)+sha(source_actor)+text(animator)+sha(source_anim)+text(key)+sha(b)+struct.pack("<II",len(b),len(q["sheets"]))
        for s in q["sheets"]:
            sb=(native/s["path"]).read_bytes()
            if len(sb)!=s["bytes"] or sha(sb).hex()!=s["sha256"]:raise ValueError("native sheet changed")
            out+=text(s["path"])+sha(sb)+struct.pack("<IIIII",len(sb),s["width"],s["height"],s["format"],s["decoded_bytes"])
    output=Path(output)
    if output.exists():raise ValueError("private output exists")
    output.write_bytes(out);print("Private exact FX manifest bytes",len(out),sha(out).hex())
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for k in ("content","native","verified_receipt","private_output"):p.add_argument(k,type=Path)
    p.add_argument("--include-regen",action="store_true")
    a=p.parse_args();emit(a.content,a.native,a.verified_receipt,a.private_output,a.include_regen)
