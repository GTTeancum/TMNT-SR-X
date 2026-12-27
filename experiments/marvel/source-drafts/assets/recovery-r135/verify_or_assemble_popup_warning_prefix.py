#!/usr/bin/env python3
"""Exact R104 Popup Warning source diagnostic input extension; no conversion."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import zlib

BASE="72fe6035253e904dd5a17e7035cc213bcf47bc9909e93a0b33b6e5f7e2dcf495"
RAW="5415de7013b0d88d7907759155b118f68db77f0b30347b212c530274c5e9974a"
DECODED="c86620bf80e0d6b0d662da1abde480680d46aca720d9069c888928c4d396341e"
KEY="Marvel/Menu/Project/Popup.zpbn"
EXPECTED="856482ef553078d32cd24b3acf73e86401c5b1605586834d82748f3687682f6f"

def h(b):
    return hashlib.sha256(b).hexdigest()

def check(root,rows):
    files={p.relative_to(root).as_posix():p for p in root.rglob("*") if p.is_file()}
    assert set(files)=={r["path"] for r in rows}
    for r in rows:
        p=files[r["path"]]
        assert not p.is_symlink() and p.stat().st_size==r["bytes"] and h(p.read_bytes())==r["sha256"],p

def main():
    ap=argparse.ArgumentParser()
    for k in ("source","base","base_inventory","output","inventory"):
        ap.add_argument(k,type=Path)
    ap.add_argument("--assemble",action="store_true")
    a=ap.parse_args()
    b=a.base_inventory.read_bytes()
    assert h(b)==BASE
    rows=json.loads(b)
    assert len(rows)==619 and sum(r["bytes"] for r in rows)==2016942
    check(a.base,rows)
    raw=a.source.read_bytes()
    assert len(raw)==1194 and h(raw)==RAW
    z=zlib.decompressobj(-15)
    dec=z.decompress(raw)+z.flush()
    assert z.eof and not z.unused_data and not z.unconsumed_tail and len(dec)==3452 and h(dec)==DECODED
    assert KEY.lower() not in {r["path"].lower() for r in rows}
    result=sorted(rows+[dict(path=KEY,bytes=len(raw),sha256=RAW)],key=lambda r:r["path"])
    inv=(json.dumps(result,sort_keys=True,indent=2)+"\n").encode()
    assert len(result)==620 and sum(r["bytes"] for r in result)==2018136
    assert not EXPECTED or h(inv)==EXPECTED
    assert a.output.resolve() not in a.inventory.resolve().parents
    if a.assemble:
        assert not a.output.exists() and not a.inventory.exists()
        shutil.copytree(a.base,a.output)
        p=a.output/KEY
        p.parent.mkdir(parents=True,exist_ok=True)
        p.write_bytes(raw)
        a.inventory.write_bytes(inv)
    assert a.inventory.read_bytes()==inv
    check(a.output,result)
    check(a.base,rows)
    assert a.base_inventory.read_bytes()==b
    print("PASS exact Popup Warning scoped input 620 files/2018136B inventory SHA256",h(inv))
if __name__=="__main__":
    main()
