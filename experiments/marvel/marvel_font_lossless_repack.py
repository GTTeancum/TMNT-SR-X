"""Independent private all-font exact lossless LZ11 repack.

Never changes original/approved native package. It requires exact original
font/page receipts and byte-identical old approved MFNB; encodes each
already verified native raw slice with official pinned tex3ds and requires
the actual Xbox host codec to decode identical headers and ABGR bytes.
Only after ALL 593 physical slices pass are new candidate nine MFNB files
emitted. Source hashes, glyph rows, source geometry and native decoded
pixel extent are identical. New manifests remain private/non-default.
"""
import argparse
import concurrent.futures
import copy
import hashlib
import json
from pathlib import Path
import struct
import tempfile

from marvel_font_lossless_tile_prototype import prototype
from marvel_default_font_bundle import emit

def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

def canon(key):
    p=Path(key)
    if not key or p.is_absolute() or "\\" in key or any(x in ("",".","..") for x in key.split("/")):
        raise ValueError("unsafe noncanonical native resource")
    return p

def invariant_manifest(path):
    """Erase only each physical native tile SHA and native file extent.
    The resulting exact binary verifies all original fields unchanged."""
    b=bytearray(path.read_bytes()); at=0
    def take(n):
        nonlocal at
        if n<0 or at+n>len(b): raise ValueError("MFNB bounds")
        a=at;at+=n;return a
    def u32():
        return struct.unpack_from("<I",b,take(4))[0]
    def text():
        n=u32();take(n)
    if bytes(b[take(4):at])!=b"MFNB" or u32()!=1:raise ValueError("MFNB source version")
    pages=u32(); take(32);text();take(32);take(16)
    rows=0
    for _ in range(pages):
        text();take(32);take(12); count=u32()
        for _ in range(count):
            text();i=take(32);b[i:i+32]=bytes(32)
            take(32);i=take(4);b[i:i+4]=bytes(4);rows+=1
    if at!=len(b):raise ValueError("MFNB trailing bytes")
    return bytes(b),rows,pages

def repack(content,native,destination,tex3ds,decoder,receipt_paths,workers):
    content,native,destination,tex3ds,decoder=map(Path,(content,native,destination,tex3ds,decoder))
    if destination.exists() or destination.resolve()==native.resolve() or len(receipt_paths)!=9 or workers<1 or workers>8:
        raise ValueError("distinct absent private candidate, exact nine source receipts, bounded workers required")
    rows=[]; updated=[]; jobs={}
    # First independently re-emit each old exact original/native manifest
    # and compare its entire contents to the current approved manifest.
    with tempfile.TemporaryDirectory(dir=destination.parent) as temp:
        tmp=Path(temp)
        for path in receipt_paths:
            p=Path(path);r=json.loads(p.read_text());name=r["source_font_key"].split("\\")[-1].split("/")[-1]
            if not name.endswith("Settings"):raise ValueError("unexpected exact original font key")
            mf="ScopeFont"+name[:-8]+".mfnb"
            old=native/"manifest"/mf
            emit(content,native,p,tmp/mf)
            if (tmp/mf).read_bytes()!=old.read_bytes():raise ValueError("approved native manifest changed")
            q=copy.deepcopy(r);rows.append((mf,r));updated.append(q)
            for page in q["pages"]:
                for s in page["slices"]:
                    key=s["key"];canon(key)
                    if key in jobs:raise ValueError("duplicate native font slice")
                    jobs[key]=s
    if len(jobs)!=593 or sum(len(q["pages"]) for q in updated)!=15 or sum(q["glyph_count"] for q in updated)!=232978:
        raise ValueError("changed actual full source font closure")
    destination.mkdir()
    out=destination/"MarvelNative";out.mkdir()
    def one(item):
        key,row=item; old=native/canon(key); new=out/canon(key)
        if old.is_symlink() or not old.is_file() or old.stat().st_size!=row["bytes"] or sha(old)!=row["sha256"]:
            raise ValueError("existing authorized native slice changed")
        old_bytes=row["bytes"];old_digest=row["sha256"]
        prototype(old,new,tex3ds,decoder)
        row["bytes"]=new.stat().st_size;row["sha256"]=sha(new)
        if sha(old)!=old_digest or old.stat().st_size!=old_bytes:
            raise ValueError("approved source slice changed")
        return key,old_bytes,row["bytes"],old_digest,row["sha256"]
    proofs=[]; seen=set()
    with concurrent.futures.ThreadPoolExecutor(max_workers=workers) as pool:
        futures={pool.submit(one,item):item[0] for item in jobs.items()}
        for f in concurrent.futures.as_completed(futures):
            key,ob,nb,oh,nh=f.result()
            if key in seen:raise ValueError("duplicate physical verifier result")
            seen.add(key);proofs.append(dict(key=key,old_bytes=ob,new_bytes=nb,old_sha256=oh,new_sha256=nh))
            if len(seen)%25==0:print("Complete exact native slice proofs",len(seen),"/",len(jobs),flush=True)
    if seen!=set(jobs):raise ValueError("incomplete physical native proof set")
    (out/"manifest").mkdir(); (destination/"receipts").mkdir()
    manifests=[]
    for (mf,r),q in zip(rows,updated):
        p=destination/"receipts"/(mf+".private.json")
        p.write_text(json.dumps(q,indent=2)+"\n")
        new=out/"manifest"/mf
        emit(content,out,p,new)
        old=native/"manifest"/mf
        if invariant_manifest(old)!=invariant_manifest(new):raise ValueError("non-native manifest field changed")
        manifests.append(dict(path="manifest/"+mf,bytes=new.stat().st_size,old_sha256=sha(old),new_sha256=sha(new)))
    report=dict(scope="private non-default lossless native font overlay; no guest qualification",
                exact_slices=len(proofs),source_glyphs=232978,source_pages=15,
                old_slice_bytes=sum(x["old_bytes"] for x in proofs),
                new_slice_bytes=sum(x["new_bytes"] for x in proofs),
                manifests=manifests,slices=sorted(proofs,key=lambda x:x["key"]))
    (destination/"candidate.private.json").write_text(json.dumps(report,indent=2)+"\n")
    print("ALL EXACT NATIVE SLICES",len(proofs),"original bytes",report["old_slice_bytes"],
          "candidate bytes",report["new_slice_bytes"],"manifest count",len(manifests),flush=True)

if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for arg in ("content","native","destination","tex3ds","decoder"):p.add_argument(arg,type=Path)
    p.add_argument("--receipt",action="append",required=True,type=Path)
    p.add_argument("--workers",type=int,default=2)
    a=p.parse_args();repack(a.content,a.native,a.destination,a.tex3ds,a.decoder,a.receipt,a.workers)
