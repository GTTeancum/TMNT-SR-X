"""Private exact shared Animator owner union, rejects conflicting aliases.

The input JSON receipts are independently verified original/native rows; this
tool re-reads ALL original raw source bytes, native tables and physical sheets
and native host parser/decode for each selected row. It deduplicates only exact
canonical equal source/native identities, never an artistically similar asset.
Content residency and live actor ownership remain native runtime obligations.
"""
import argparse,json,struct,subprocess,shutil
from pathlib import Path,PurePosixPath
from marvel_attack_fx_bundle import sha,raw,text

def canonical(p):
    q=PurePosixPath(p)
    if q.is_absolute() or '\\' in p or any(x in ('','.','..') for x in p.split('/')):
        raise ValueError("noncanonical resource path")
    return p

def union(content,dest,bundle,reader,inputs,only=()):
    content,dest,bundle,reader=map(Path,(content,dest,bundle,reader))
    if dest.exists() or bundle.exists() or bundle.with_suffix(".private.json").exists():
        raise ValueError("private output exists")
    selected=set(only)
    if len(selected)!=len(only):raise ValueError("duplicate requested key")
    rows={};paths={};roots={}
    for root,receipt in inputs:
        root=Path(root);r=json.loads(Path(receipt).read_text())
        for key,row in r.items():
            if selected and key not in selected:continue
            canonical(key);a=row["native"];p=canonical(a["set_path"])
            if not key.startswith("Animations/") or row["key"]!=key or p!="anim/"+key+".anm":
                raise ValueError("noncanonical source/native identity")
            if sha(raw(content/(key+".zpbn"))).hex()!=row["source_sha256"]:
                raise ValueError("changed original source")
            all_files=[dict(path=p,bytes=a["bytes"],sha256=a["sha256"])]+a["sheets"]
            for q in all_files:
                name=canonical(q["path"]);file=root/name
                if file.is_symlink() or not file.is_file():raise ValueError("missing/nonordinary native file")
                b=file.read_bytes()
                if len(b)!=q["bytes"] or sha(b).hex()!=q["sha256"]:raise ValueError("changed native physical file")
                if name in paths and paths[name]!=(key,q["sha256"],q["bytes"]):
                    raise ValueError("conflicting or cross-owner native path")
                paths[name]=(key,q["sha256"],q["bytes"])
            checked=subprocess.check_output([str(reader),str(root),p],text=True)
            if checked!=row["host_readback"]:raise ValueError("native parser/texture readback changed")
            if key in rows:
                prior=rows[key]
                if (prior["source_sha256"],prior["palette_names"],prior["palette_rows"],prior["variants"],prior["native"],prior["host_readback"]) != (row["source_sha256"],row["palette_names"],row["palette_rows"],row["variants"],row["native"],row["host_readback"]):
                    raise ValueError("duplicate canonical source has conflicting native identity")
            else:rows[key]=row;roots[key]=root
    if not rows or len(rows)>256 or selected and selected!=set(rows):
        raise ValueError("actual key closure missing or exceeds native owner limit")
    out=b"MANB"+struct.pack("<II",1,len(rows))
    for key,r in rows.items():
        a=r["native"];out+=text(key)+bytes.fromhex(r["source_sha256"])+text(a["set_path"])+bytes.fromhex(a["sha256"])
        names=r["palette_names"];out+=struct.pack("<IIII",a["bytes"],r["palette_rows"],r["variants"],len(names))
        for name in names:
            b=name.encode("utf-8");out+=struct.pack("<I",len(b))+b
        out+=struct.pack("<I",len(a["sheets"]))
        for s in a["sheets"]:
            out+=text(s["path"])+bytes.fromhex(s["sha256"])+struct.pack("<IIIII",s["bytes"],s["width"],s["height"],s["format"],s["decoded_bytes"])
    dest.mkdir(parents=True)
    for path,(key,digest,extent) in paths.items():
        target=dest/path;target.parent.mkdir(parents=True,exist_ok=True)
        shutil.copy2(roots[key]/path,target)
        if target.stat().st_size!=extent or sha(target.read_bytes()).hex()!=digest:
            raise ValueError("native union copy changed")
    bundle.write_bytes(out)
    bundle.with_suffix(".private.json").write_text(json.dumps(rows,indent=2)+"\n")
    print("Private exact shared owner union",len(rows),"sets",len(paths),"files",len(out),sha(out).hex())
    print("Native logical bytes",sum(r["native"]["bytes"] for r in rows.values()),
          sum(s["decoded_bytes"] for r in rows.values() for s in r["native"]["sheets"]))
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for arg in ("content","dest","bundle","reader"):p.add_argument(arg,type=Path)
    p.add_argument("--input",nargs=2,action="append",required=True)
    p.add_argument("--only",action="append",default=[])
    a=p.parse_args();union(a.content,a.dest,a.bundle,a.reader,a.input,a.only)
