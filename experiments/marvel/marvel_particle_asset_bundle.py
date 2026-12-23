"""Private generated exact original Particle source/native resource receipt.
Never commit manifest or original assets/native outputs.
"""
import argparse,json,struct
from pathlib import Path
from marvel_attack_fx_bundle import sha,raw,text
KEYS=("Animations/Particles/CarDebris/CarDebris",
      "Animations/Particles/Garbage/Garbage",
      "Animations/Particles/BrickDebris/BrickDebris")
def emit(content,native,receipt,output):
    root,native=Path(content),Path(native)
    accepted=json.loads(Path(receipt).read_text());out=b"MPAB"+struct.pack("<II",1,len(KEYS))
    for animator in KEYS:
        source=raw(root/(animator+".zpbn"));q=accepted[animator];key="anim/"+animator+".anm"
        if q["set_path"]!=key or not q["native_animdata_parse_verified"] or not q["native_texture_decode_verified"]:
            raise ValueError("independent actual native receipt required")
        b=(native/key).read_bytes()
        if len(b)!=q["bytes"] or sha(b).hex()!=q["sha256"]:raise ValueError("native asset changed")
        out+=text(animator)+sha(source)+text(key)+sha(b)+struct.pack("<II",len(b),len(q["sheets"]))
        for s in q["sheets"]:
            sb=(native/s["path"]).read_bytes()
            if len(sb)!=s["bytes"] or sha(sb).hex()!=s["sha256"]:raise ValueError("native sheet changed")
            out+=text(s["path"])+sha(sb)+struct.pack("<IIIII",len(sb),s["width"],s["height"],s["format"],s["decoded_bytes"])
    if Path(output).exists():raise ValueError("private output exists")
    Path(output).write_bytes(out);print("Private exact particle manifest bytes",len(out))
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for k in ("content","native","verified_receipt","private_output"):p.add_argument(k,type=Path)
    a=p.parse_args();emit(a.content,a.native,a.verified_receipt,a.private_output)
