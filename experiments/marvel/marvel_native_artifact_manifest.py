"""Private native artifact integrity manifest from actual verified converter outputs.

These bytes belong to the user-provided asset conversion/package, never Git.
The package owner retains exact manifest provenance with the same original
source conversion, not a list of acceptable names invented at runtime.
"""
from pathlib import Path
import hashlib,struct

def produce_native_artifact_manifest(verified_closures,actual_static_sheets=()):
    members={}
    def add(root,path,size,digest,kind):
        if type(path) is not str or not path.isascii() or any(p in ('','.','..') for p in path.split('/')) or "\\" in path or ":" in path:
            raise ValueError("invalid canonical native artifact key")
        if kind==0 and (not path.startswith("anim/Animations/") or not path.endswith(".anm")):
            raise ValueError("noncanonical original animator")
        if kind==1 and (not path.endswith(".t3x") or not path.startswith(("anim/Animations/","stage/Level/Scene2d/Level01/"))):
            raise ValueError("noncanonical native sheet")
        file=Path(root).joinpath(*path.split('/'))
        data=file.read_bytes()
        if not data or len(data)!=size or hashlib.sha256(data).hexdigest()!=digest:
            raise ValueError("actual native artifact changed after strict converter receipt")
        row=(kind,size,bytes.fromhex(digest))
        if path in members and members[path]!=row:raise ValueError("conflicting canonical native artifact")
        members[path]=row
    for closure in verified_closures:
        root=closure["actual_native_root"]
        reached=set()
        for s in closure["sets"]:
            if s.get("native_animdata_parse_verified") is not True or s.get("native_texture_decode_verified") is not True:
                raise ValueError("unverified original native set")
            add(root,s["set_path"],s["bytes"],s["sha256"],0);reached.add(s["set_path"])
            for sheet in s["sheets"]:
                add(root,sheet["path"],sheet["bytes"],sheet["sha256"],1);reached.add(sheet["path"])
        if reached!=set(closure["verified_closed_files"]):raise ValueError("native source file closure mismatch")
    for root,sheet in actual_static_sheets:
        if sheet.get("native_texture_decode_verified") is not True:raise ValueError("unverified real static sheet")
        add(root,sheet["path"],sheet["bytes"],sheet["sha256"],1)
    if not members or len(members)>65535:raise ValueError("invalid real artifact inventory")
    out=bytearray(struct.pack("<4sHHI",b"MART",1,0,len(members)))
    for path,(kind,size,digest) in sorted(members.items()):
        raw=path.encode("ascii")
        if len(raw)>65535 or size>0xffffffff:raise ValueError("native artifact extent")
        out+=struct.pack("<BBHI32s",kind,0,len(raw),size,digest)+raw
    return bytes(out)
