#!/usr/bin/env python3
import hashlib,sys
from pathlib import Path
base,d,out=map(Path,sys.argv[1:4]);assert not out.exists();out.mkdir(parents=True)
sha=lambda b:hashlib.sha256(b).hexdigest()
h=(base/'marvel_prologue_camera_pass.h').read_bytes();c=(base/'marvel_prologue_camera_pass.c').read_bytes()
assert sha(h)=='9ab115bc115c61580652c1fb336a9bfdb7e666a987d508c2c5214c4bc49a1c52'
assert sha(c)=='407ac4f71129039a905414d80a9d5c42cd8e3cab0d4fcdd42dd51c0413298635'
key=b'MPCP_COPY_CAMERA\n';assert h.count(key)==1
h=h.replace(key,b'MPCP_COPY_CAMERA,MPCP_BEGIN_HUD_OUTPUT,MPCP_COPY_HUD_OUTPUT,MPCP_CHECK_WIPE_OUTPUT,MPCP_BEGIN_WIPE_OUTPUT,MPCP_COPY_WIPE_OUTPUT\n')+(d/'camera_overlay_output.append.h').read_bytes()
c+=(d/'camera_overlay_output.append.c').read_bytes()
for name,data,expected in [('marvel_prologue_camera_pass.h',h,'8bad0db4f4a5c5265e19aa4ff1057ffcbde0b11106ba4273286449f8b476b2b6'),('marvel_prologue_camera_pass.c',c,'902cb07a4514a9edebafde5eea6e422119bcebdb03304291b5ac6df7637d0005')]:
 assert sha(data)==expected,(name,sha(data));(out/name).write_bytes(data)
