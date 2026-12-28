#!/usr/bin/env python3
"""Exact original CharacterManager #1106 loose directory source input."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import zlib

BASE="856482ef553078d32cd24b3acf73e86401c5b1605586834d82748f3687682f6f"
LOOSE="37db3a5f662b2c794ddfbc23dd5df80a97422ae838745929ef9fc0aa1df0b2a1"
EXPECTED="7e73332dbdeef725eeea97ccf56b5af62ca4e4a0882023d983aad94a691ef226"
NAMES=("BetaRayBill","BlackPanther","CaptainAmerica","CosmicGhostRider","Ironman","Nova","Phoenix","PhylaVell","Rocket","SheHulk","SilverSurfer","Spiderman","Storm","Venom","Wolverine")

def sha(b):
    return hashlib.sha256(b).hexdigest()

def encode(rows):
    return (json.dumps(rows,sort_keys=True,indent=2)+"\n").encode()

def check(root,rows):
    files={p.relative_to(root).as_posix():p for p in root.rglob("*") if p.is_file()}
    assert set(files)=={r["path"] for r in rows}
    for r in rows:
        f=files[r["path"]]
        assert not f.is_symlink() and f.stat().st_size==r["bytes"] and sha(f.read_bytes())==r["sha256"],f

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    for k in ("source","base","base_inventory","output","inventory"):
        ap.add_argument(k,type=Path)
    ap.add_argument("--assemble",action="store_true")
    a=ap.parse_args()
    base=a.base_inventory.read_bytes()
    assert sha(base)==BASE
    rows=json.loads(base)
    assert len(rows)==620 and sum(r["bytes"] for r in rows)==2018136
    check(a.base,rows)
    # Only the host receipt is sorted. Actual original #1106 must enumerate
    # genuine filesystem-return order; never treat this list as runtime order.
    paths=sorted(a.source.iterdir())
    assert tuple(p.stem for p in paths)==NAMES
    extra=[]
    for p in paths:
        assert p.is_file() and not p.is_symlink() and p.suffix==".zpbn"
        b=p.read_bytes()
        z=zlib.decompressobj(-15)
        d=z.decompress(b)+z.flush()
        assert z.eof and not z.unused_data and not z.unconsumed_tail and d
        extra.append(dict(path="Marvel/Characters/"+p.name,bytes=len(b),sha256=sha(b)))
    assert len(extra)==15 and sum(r["bytes"] for r in extra)==24508
    assert sha(encode(extra))==LOOSE
    allrows=sorted(rows+extra,key=lambda r:r["path"])
    assert len(allrows)==635 and sum(r["bytes"] for r in allrows)==2042644
    assert len({r["path"].lower() for r in allrows})==635
    inv=encode(allrows)
    assert sha(inv)==EXPECTED
    assert a.output.resolve() not in a.inventory.resolve().parents
    if a.assemble:
        assert not a.output.exists() and not a.inventory.exists()
        shutil.copytree(a.base,a.output)
        for r in extra:
            p=a.output/r["path"]
            p.parent.mkdir(parents=True,exist_ok=True)
            shutil.copyfile(a.source/p.name,p)
        a.inventory.write_bytes(inv)
    assert a.inventory.read_bytes()==inv
    check(a.output,allrows)
    check(a.base,rows)
    assert a.base_inventory.read_bytes()==base
    print("PASS exact CharacterInfo enumeration input635 files 2042644B inventory SHA256",EXPECTED)

if __name__=="__main__":
    main()
