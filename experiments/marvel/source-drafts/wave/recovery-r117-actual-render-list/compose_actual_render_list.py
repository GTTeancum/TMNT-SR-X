#!/usr/bin/env python3
import hashlib,sys
from pathlib import Path
base,d,out=map(Path,sys.argv[1:4]);assert not out.exists();out.mkdir(parents=True)
sha=lambda b:hashlib.sha256(b).hexdigest()
h=(base/'marvel_prologue_camera_pass.h').read_bytes();c=(base/'marvel_prologue_camera_pass.c').read_bytes()
assert sha(h)=='8bad0db4f4a5c5265e19aa4ff1057ffcbde0b11106ba4273286449f8b476b2b6'
assert sha(c)=='902cb07a4514a9edebafde5eea6e422119bcebdb03304291b5ac6df7637d0005'
h+=(d/'render_list.append.h').read_bytes();c+=(d/'render_list.append.c').read_bytes()
for name,data,expected in [('marvel_prologue_camera_pass.h',h,'254211653f073979506d0fbb4e5fe74a1a4b9538d09d69fffbf46aa79f6fb0fd'),('marvel_prologue_camera_pass.c',c,'385a62609eb933b3587d078807cb0aa1969040dda050e9ae933c301b7527c748')]:
 assert sha(data)==expected,(name,sha(data));(out/name).write_bytes(data)
