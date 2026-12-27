#!/usr/bin/env python3
"""Prospective exact pinned canonical build-input tree (not staged ABI)."""
import hashlib,sys,pathlib,re,os
root=pathlib.Path(sys.argv[1]).resolve(); idx=pathlib.Path(sys.argv[2])
missing=[];bad=[];count=0
for l in idx.read_text().splitlines():
 h,n,mode,name=l.split(' ',3); p=pathlib.PurePosixPath(name);assert re.fullmatch('[0-9a-f]{40}',h) and mode in ('100644','100755') and not p.is_absolute() and '..' not in p.parts
 f=root/pathlib.Path(p)
 if not f.is_file() or f.is_symlink():missing.append(name);continue
 b=f.read_bytes()
 if len(b)!=int(n) or hashlib.sha1(b'blob '+str(len(b)).encode()+b'\0'+b).hexdigest()!=h or bool(f.stat().st_mode&0o111)!=(mode=='100755'):bad.append(name)
 else:count+=1
print('canonical pinned source/build inputs exact',count,'missing',len(missing),'differing',len(bad))
for x in bad:print('DIFFERING',x)
for x in missing:print('MISSING',x)
sys.exit(bool(missing or bad))
