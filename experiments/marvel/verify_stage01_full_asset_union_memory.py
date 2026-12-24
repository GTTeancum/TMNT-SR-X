"""Actual private Stage01 unique native asset-file/geometry accounting.
This is logical exact source/native file/backing byte closure, NOT guest
available memory, process heap, class lifecycle or live texture proof.
Actual native parser/decode and source owner receipts are separately proved.
"""
import argparse,hashlib,json
from pathlib import Path,PurePosixPath
BPP=(32,24,16,16,16,16,16,8,8,8,4,4,4,8)
def digest(path):
    with path.open("rb") as f:return hashlib.file_digest(f,"sha256").hexdigest()
def check(root,key,extent,sha,seen,owner):
    p=PurePosixPath(key)
    if p.is_absolute() or "\\" in key or any(x in ("",".","..") for x in key.split("/")) or key in seen:
        raise ValueError("duplicate/invalid actual native canonical file key")
    f=root/key
    if not f.is_file() or f.is_symlink() or f.stat().st_size!=extent or digest(f)!=sha:
        raise ValueError("actual native artifact identity changed")
    seen[key]=owner
def geometry(row):
    w,h,k=row["width"],row["height"],row["format"]
    if w<8 or h<8 or w>1024 or h>1024 or w&(w-1) or h&(h-1) or not 0<=k<len(BPP):
        raise ValueError("invalid native texture dimension")
    n=w*h*BPP[k]//8
    if n!=row["decoded_bytes"]:
        raise ValueError("actual native texture backing extent")
    return n
def verify(master,master_root,fx,fx_root,particles,particle_root,stage,stage_root):
    m=json.loads(master.read_text());f=json.loads(fx.read_text());p=json.loads(particles.read_text())
    s=json.loads(stage.read_text())["static"]
    if len(m) not in (34,38,40) or len(f)!=4 or len(p)!=3 or len(s)!=8:
        raise ValueError("wrong exact source owner set count")
    source_keys=set();seen={};native_bytes=texture_bytes=physical_file_bytes=0;sets=sheets=0
    for tag,root,rows in (("shared_master",master_root,{k:v["native"] for k,v in m.items()}),("global_fx4",fx_root,f),("particle_mpab3",particle_root,p)):
        a=b=0
        for key,row in rows.items():
            if key in source_keys or row["set_path"]!="anim/"+key+".anm":
                raise ValueError("duplicated original resource master or wrong canonical native key")
            source_keys.add(key)
            check(root,row["set_path"],row["bytes"],row["sha256"],seen,tag)
            a+=row["bytes"];physical_file_bytes+=row["bytes"];sets+=1
            for tx in row["sheets"]:
                check(root,tx["path"],tx["bytes"],tx["sha256"],seen,tag)
                b+=geometry(tx);physical_file_bytes+=tx["bytes"];sheets+=1
        native_bytes+=a;texture_bytes+=b
        print(tag,"sets",len(rows),"native_blob",a,"logical_texture",b)
    t=0
    for tx in s:
        check(stage_root,tx["path"],tx["bytes"],tx["sha256"],seen,"stage_static")
        t+=geometry(tx);physical_file_bytes+=tx["bytes"];sheets+=1
    texture_bytes+=t
    print("stage_static sheets",len(s),"logical_texture",t)
    print("ACTUAL unique native file closure",len(seen),"animation_sets",sets,"texture_sheets",sheets,
          "native_blob",native_bytes,"logical_texture",texture_bytes,"logical_blob_plus_texture",native_bytes+texture_bytes,"physical_file_bytes",physical_file_bytes)
    return len(seen),native_bytes,texture_bytes
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for name in ("master","master_root","fx","fx_root","particles","particle_root","stage","stage_root"):
        p.add_argument(name,type=Path)
    x=p.parse_args();verify(x.master,x.master_root,x.fx,x.fx_root,x.particles,x.particle_root,x.stage,x.stage_root)
