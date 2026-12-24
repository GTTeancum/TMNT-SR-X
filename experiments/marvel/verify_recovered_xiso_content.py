"""Private native XISO readback audit, not an emulator result.

Inputs are the exact staging tree, separately extracted actual XISO,
original user-authorized Content root and separately source-verified
native artifact roots. No generated assets/receipt are embedded here.
"""
import argparse, hashlib
from pathlib import Path
def files(root):
    if not root.is_dir():raise ValueError(f"missing directory {root}")
    rows={}
    for p in root.rglob("*"):
        if p.is_symlink():raise ValueError(f"nonordinary alias {p}")
        if p.is_file():rows[p.relative_to(root)]=p
    return rows
def sha(p):
    h=hashlib.sha256()
    with p.open("rb") as f:
        for b in iter(lambda:f.read(1024*1024),b""):h.update(b)
    return h.digest()
def compare(actual,expected,scope):
    for k,p in expected.items():
        q=actual.get(k)
        if q is None or q.stat().st_size!=p.stat().st_size or sha(q)!=sha(p):
            raise ValueError(f"{scope}: missing or changed exact path {k}")
    print(scope,len(expected),"exact files")
def audit(disc,readback,original,native_roots,manifest_pairs):
    a,b=files(readback),files(disc)
    if a.keys()!=b.keys():raise ValueError("XISO extracted/staged file list differs")
    compare(a,b,"XISO readback")
    source=files(readback/"Marvel")
    if not source:raise ValueError("no original sourced entries")
    compare(source,{k:original/k for k in source},"actual original source")
    native=files(readback/"MarvelNative")
    for i,root in enumerate(native_roots):
        compare(native,files(root),f"independent native root {i}")
    for key,p in manifest_pairs:
        k=Path("manifest")/key
        if Path(key).name!=key:raise ValueError("invalid manifest relative key")
        compare(native,{k:p},f"exact manifest {key}")
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for x in ("disc","readback","original"):p.add_argument(x,type=Path)
    p.add_argument("--native-root",type=Path,action="append",default=[])
    p.add_argument("--manifest",nargs=2,action="append",default=[])
    a=p.parse_args();audit(a.disc,a.readback,a.original,a.native_root,[(k,Path(v)) for k,v in a.manifest])
