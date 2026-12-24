#!/usr/bin/env python3
"""Build a private source-qualified DVD overlay from exact completed MVOP v2
and matching original BT709 source-native package. Never convert/generate
media. Existing files must match; no overwrite conflicts or Git output."""
import argparse
import hashlib
import json
import shutil
from pathlib import Path

MANIFEST_SHA="a2f515d21f786b7c5dbbc4c54b5178c85e878d556a8300dd5a8b1909237f5f96"

def sha(path):
    h=hashlib.sha256()
    with path.open("rb") as f:
        for b in iter(lambda:f.read(1024*1024),b""):
            h.update(b)
    return h.hexdigest()

def add(out,src,relative,extent,expected):
    if src.stat().st_size!=extent or sha(src)!=expected:
        raise ValueError(f"source identity mismatch {src}")
    dst=out/relative
    if dst.exists():
        if dst.stat().st_size!=extent or sha(dst)!=expected:
            raise ValueError(f"destination conflict {dst}")
    else:
        dst.parent.mkdir(parents=True,exist_ok=True)
        shutil.copyfile(src,dst)
        if dst.stat().st_size!=extent or sha(dst)!=expected:
            raise ValueError(f"destination readback mismatch {dst}")
    return {"bytes":extent,"sha256":expected}

def main():
    p=argparse.ArgumentParser(description=__doc__)
    for n in ("content","native_root","receipt","manifest","output"):
        p.add_argument(n,type=Path)
    a=p.parse_args()
    r=json.loads(a.receipt.read_text())
    if (r["source_color_matrix"],r["source_yuv_range"],r["native_rgb_range"],r["frame_count"],r["source_duration_ticks"])!=("BT.709","limited","full",5755,5979):
        raise ValueError("unqualified original native color/timeline receipt")
    if (r["source_key"],r["native_video_key"],r["native_audio_key"])!=(
        "Videos/MCI_IntroAnimation.ogv","video/MCI_IntroAnimation.etc","video/MCI_IntroAnimation.wav"):
        raise ValueError("wrong canonical original/native media keys")
    out={}
    for source,rel,n,h in (
        (a.content/r["source_key"],"Marvel/"+r["source_key"],r["source_bytes"],r["source_sha256"]),
        (a.native_root/r["native_video_key"],"MarvelNative/"+r["native_video_key"],r["native_video_bytes"],r["native_video_sha256"]),
        (a.native_root/r["native_audio_key"],"MarvelNative/"+r["native_audio_key"],r["native_audio_bytes"],r["native_audio_sha256"]),
        (a.manifest,"MarvelNative/manifest/OriginalOpeningVideo.mvop",207557,MANIFEST_SHA),
    ):
        out[rel]=add(a.output,source,rel,n,h)
    print(json.dumps({"files":out,"count":len(out),"bytes":sum(v["bytes"] for v in out.values()),"source_context":False},indent=2))

if __name__=="__main__":
    main()
