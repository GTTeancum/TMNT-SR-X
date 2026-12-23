"""Generate private exact subset of independently accepted Animator master assets.

No aliases or new native conversion. Recheck original bytes, native artifact
and each physical sheet SHA and independent host parser/texture readback.
Use one manifest per actual scoped source content lifetime; no game state.
"""
import argparse,json,struct,subprocess,shutil
from pathlib import Path
from marvel_attack_fx_bundle import sha,raw,text
def subset(content,native,prior,dest,bundle,reader,keys):
    content,native,prior,dest,bundle,reader=map(Path,(content,native,prior,dest,bundle,reader))
    source=json.loads(prior.read_text())
    if len(set(keys))!=len(keys) or not keys or bundle.exists():raise ValueError("invalid requested subset")
    accepted={}
    out=b"MANB"+struct.pack("<II",1,len(keys))
    for key in keys:
        r=source[key];a=r["native"];path="anim/"+key+".anm"
        if r["key"]!=key or a["set_path"]!=path or sha(raw(content/(key+".zpbn"))).hex()!=r["source_sha256"]:
            raise ValueError("changed original resource")
        payload=(native/path).read_bytes()
        if sha(payload).hex()!=a["sha256"] or len(payload)!=a["bytes"]:raise ValueError("changed native artifact")
        checked=subprocess.check_output([str(reader),str(native),path],text=True)
        if checked!=r["host_readback"]:raise ValueError("native readback changed")
        out+=text(key)+bytes.fromhex(r["source_sha256"])+text(path)+sha(payload)
        names=r["palette_names"]
        out+=struct.pack("<IIII",len(payload),r["palette_rows"],r["variants"],len(names))
        for n in names:
            b=n.encode();out+=struct.pack("<I",len(b))+b
        out+=struct.pack("<I",len(a["sheets"]))
        for s in a["sheets"]:
            blob=(native/s["path"]).read_bytes()
            if len(blob)!=s["bytes"] or sha(blob).hex()!=s["sha256"]:raise ValueError("changed native sheet")
            out+=text(s["path"])+sha(blob)+struct.pack("<IIIII",len(blob),s["width"],s["height"],s["format"],s["decoded_bytes"])
        accepted[key]=r
    dest.mkdir(parents=True,exist_ok=False)
    for key,r in accepted.items():
        for name in [r["native"]["set_path"]]+[s["path"] for s in r["native"]["sheets"]]:
            target=dest/name;target.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(native/name,target)
    bundle.write_bytes(out);bundle.with_suffix(".private.json").write_text(json.dumps(accepted,indent=2)+"\n")
    print("Private exact subset",len(accepted),len(out),sha(out).hex())
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for n in ("content","native","prior","dest","bundle","reader"):p.add_argument(n,type=Path)
    p.add_argument("keys",nargs="+")
    a=p.parse_args();subset(a.content,a.native,a.prior,a.dest,a.bundle,a.reader,a.keys)
