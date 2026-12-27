#!/usr/bin/env python3
import hashlib,sys
from pathlib import Path
r114,d,backend,out=map(Path,sys.argv[1:5]);assert not out.exists();out.mkdir(parents=True)
sha=lambda b:hashlib.sha256(b).hexdigest()
h=(r114/'marvel_prologue_camera_pass.h').read_bytes()
c=(r114/'marvel_prologue_camera_pass.c').read_bytes()
r=backend.read_bytes();a=(r114/'render_original_camera_opaque_state.append.c').read_bytes()
assert sha(h)=='a03eaa5b580ba6bac2974d97af4d65aded61a9d5eb36713200a12aa513055fc4'
assert sha(c)=='dc785d04a0576a76fa264bbea297250b461283f5dbf5cd4f77632a4d4be99621'
assert sha(r)=='8a9fb397ffb6ce3b266ebc96b387db8c1534ee7be07ecfe4251b58afadbd2022'
assert sha(a)=='0695a752ec450214dcd041747fce9350236f9ea6a146ecc6410e301fcb54b4a0'
key=b'MPCP_DISPOSE_TARGET\n';assert h.count(key)==1
h=h.replace(key,b'MPCP_DISPOSE_TARGET,MPCP_BEGIN_PARENT,MPCP_COPY_CAMERA\n')+(d/'camera_composite.append.h').read_bytes()
c+=(d/'camera_composite.append.c').read_bytes();r+=a+(d/'render_original_camera_composite.append.c').read_bytes()
for name,data,expected in [('marvel_prologue_camera_pass.h',h,'9ab115bc115c61580652c1fb336a9bfdb7e666a987d508c2c5214c4bc49a1c52'),('marvel_prologue_camera_pass.c',c,'407ac4f71129039a905414d80a9d5c42cd8e3cab0d4fcdd42dd51c0413298635'),('render.c',r,'47da601d4b83e9919ba97f0514a9d783a90162ce33b6cfa22067605f31d23096')]:
 assert sha(data)==expected,(name,sha(data));(out/name).write_bytes(data)
