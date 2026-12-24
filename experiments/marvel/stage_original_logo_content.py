#!/usr/bin/env python3
"""Assemble only verified original LogoScreen content into a private DVD staging tree.
No source binaries, assets or outputs belong in Git. This is resource proof, not
an actual entered logo context or playback. Existing destination files must match.
"""
import argparse
import hashlib
import json
import shutil
import struct
import zlib
from pathlib import Path

LOGOS=("Animations/Global/Tribute/Tribute","Animations/Global/Dotemu/Dotemu")
STATIC="Global/Logos/fmod-logo"
NATIVE_STATIC="ui/Global/Logos/fmod-logo.t3x"

def digest(data):
    return hashlib.sha256(data).hexdigest()

def copy_checked(src,dst,sha=None,size=None):
    b=src.read_bytes()
    if size is not None and len(b)!=size:
        raise ValueError(f"extent disagreement: {src}")
    if sha is not None and digest(b)!=sha:
        raise ValueError(f"hash disagreement: {src}")
    if dst.exists():
        if dst.read_bytes()!=b:
            raise ValueError(f"destination conflict: {dst}")
    else:
        dst.parent.mkdir(parents=True,exist_ok=True)
        shutil.copyfile(src,dst)
    return {"bytes":len(b),"sha256":digest(b)}

def decompress_exact(raw):
    d=zlib.decompressobj(-15)
    out=d.decompress(raw)+d.flush()
    if not d.eof or d.unused_data or d.unconsumed_tail or not out:
        raise ValueError("invalid original typed source")
    return out

def read_mltx(raw):
    at=0
    def take(n):
        nonlocal at
        b=raw[at:at+n]
        if len(b)!=n:
            raise ValueError("truncated MLTX")
        at+=n
        return b
    def number():
        return struct.unpack("<I",take(4))[0]
    def string():
        return take(number()).decode("ascii")
    if take(4)!=b"MLTX" or number()!=1 or number()!=1:
        raise ValueError("wrong original logo static manifest")
    if string()!=STATIC.replace("/","\\"):
        raise ValueError("wrong raw source key")
    original_sha=take(32).hex()
    if string()!=NATIVE_STATIC:
        raise ValueError("wrong native logo key")
    native_sha=take(32).hex()
    width,height,nw,nh,fmt,decoded,extent=(number() for _ in range(7))
    if at!=len(raw) or (width,height,nw,nh,fmt,decoded)!=(964,253,1024,256,0,1024*256*4):
        raise ValueError("wrong original geometry")
    return original_sha,native_sha,extent

def main():
    p=argparse.ArgumentParser()
    p.add_argument("--source",type=Path,required=True)
    p.add_argument("--animation-root",type=Path,required=True)
    p.add_argument("--animation-manifest",type=Path,required=True)
    p.add_argument("--animation-sha",required=True)
    p.add_argument("--animation-receipt",type=Path,required=True)
    p.add_argument("--texture-root",type=Path,required=True)
    p.add_argument("--texture-manifest",type=Path,required=True)
    p.add_argument("--texture-sha",required=True)
    p.add_argument("--output",type=Path,required=True)
    a=p.parse_args()
    r=json.loads(a.animation_receipt.read_text())
    if set(r)!=set(LOGOS):
        raise ValueError("wrong source logo closure")
    out={}
    # Actual original scoped view settings; source guest independently
    # strict typed-parses full EngineSettings and GameSettings.
    for k in ("Global/EngineSettings","Global/GameSettings"):
        raw=a.source/(k+".zpbn")
        decompress_exact(raw.read_bytes())
        out[f"Marvel/{k}.zpbn"]=copy_checked(raw,a.output/"Marvel"/(k+".zpbn"))
    for k in LOGOS:
        row=r[k]
        raw=a.source/(k+".zpbn")
        if digest(decompress_exact(raw.read_bytes()))!=row["source_sha256"]:
            raise ValueError("typed original logo mismatch")
        out[f"Marvel/{k}.zpbn"]=copy_checked(raw,a.output/"Marvel"/(k+".zpbn"))
        n=row["native"]
        if n["messages"]!=0 or len(n["clip_names"])!=1 or n["variants"]!=1 or n["palette_rows"]!=0 or n["format_version"]!=4:
            raise ValueError("unexpected actual logo source metadata")
        if n["set_path"]!="anim/"+k+".anm":
            raise ValueError("wrong actual canonical native key")
        for x in [(n["set_path"],n["sha256"],n["bytes"])]+[(s["path"],s["sha256"],s["bytes"]) for s in n["sheets"]]:
            name,sha,extent=x
            if not name.startswith("anim/"+k) or ".." in name:
                raise ValueError("unexpected native path")
            out[f"MarvelNative/{name}"]=copy_checked(a.animation_root/name,a.output/"MarvelNative"/name,sha,extent)
    if digest(a.texture_manifest.read_bytes())!=a.texture_sha:
        raise ValueError("texture manifest not approved")
    osh,nsh,extent=read_mltx(a.texture_manifest.read_bytes())
    src=a.source/(STATIC+".zxnb")
    out[f"Marvel/{STATIC}.zxnb"]=copy_checked(src,a.output/"Marvel"/(STATIC+".zxnb"),osh)
    out[f"MarvelNative/{NATIVE_STATIC}"]=copy_checked(a.texture_root/NATIVE_STATIC,a.output/"MarvelNative"/NATIVE_STATIC,nsh,extent)
    for filename,path,sha in [
        ("OriginalLogoAnimations.manb",a.animation_manifest,a.animation_sha),
        ("OriginalLogoStatic.mltx",a.texture_manifest,a.texture_sha),
    ]:
        name=f"MarvelNative/manifest/{filename}"
        out[name]=copy_checked(path,a.output/name,sha)
    print(json.dumps({"files":out,"file_count":len(out),"total_bytes":sum(x["bytes"] for x in out.values()),"actual_context_entered":False},indent=2))

if __name__=="__main__":
    main()
