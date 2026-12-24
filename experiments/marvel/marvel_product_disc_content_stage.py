"""Private normal product runtime content staging, never an XBE or claim of boot.

Original source paths from actual already verified guest readbacks must compare
byte-for-byte with the user's original local Content root. Additional exact
source paths are explicitly supplied by the caller. The approved native
shared master and all original/native master rows are independently rehashed;
other native artifacts must be from already independently verified source/guest
packages. Duplicate physical destinations must be identical. Output and
private hash inventory never enter Git; no source assets bundled in releases.
"""
import argparse,hashlib,json,shutil,zlib
from pathlib import Path,PurePosixPath

def canon(key):
    key=str(key);p=PurePosixPath(key)
    if not key or p.is_absolute() or '\\' in key or any(x in ('','.','..') for x in key.split('/')):
        raise ValueError('noncanonical private runtime path')
    return key

def file_sha(p):
    if p.is_symlink() or not p.is_file():raise ValueError(f'missing/nonordinary file {p}')
    h=hashlib.sha256();n=0
    with p.open('rb') as f:
        while b:=f.read(1024*1024):h.update(b);n+=len(b)
    return n,h.hexdigest()

def decoded_sha(p):
    z=zlib.decompressobj(-15);raw=z.decompress(p.read_bytes(),128*1024*1024)
    if not raw or not z.eof or z.unused_data or z.unconsumed_tail:raise ValueError('incomplete original raw source')
    return hashlib.sha256(raw).hexdigest()

def stage(a):
    source=a.original;dest=a.destination
    if dest.exists() or a.receipt.exists():raise ValueError('private output already exists')
    files={}
    def register(side,key,p,expected=None):
        key=canon(key);n,h=file_sha(p)
        if expected and (n,h)!=expected:raise ValueError(f'changed actual authorized input {key}')
        q=side+'/'+key
        if q in files:
            if files[q][1:]!=(n,h):raise ValueError(f'conflicting actual physical destination {q}')
        else:files[q]=(p,n,h)
    def original(key):
        key=canon(key);register('Marvel',key,source/key)
    for root in a.source_readback:
        for p in sorted(root.rglob('*')):
            if p.is_file():
                key=canon(p.relative_to(root).as_posix());expected=file_sha(p)
                register('Marvel',key,source/key,expected)
    for key in a.source_file:original(key)
    root,manb,receipt=a.master
    if file_sha(manb)[1]!=a.master_sha256:raise ValueError('unapproved exact native master digest')
    rows=json.loads(receipt.read_text())
    for key,r in rows.items():
        key=canon(key);p=source/(key+'.zpbn')
        if r['key']!=key or decoded_sha(p)!=r['source_sha256']:raise ValueError(f'changed original animator source {key}')
        original(key+'.zpbn');n=r['native'];path=canon(n['set_path'])
        if path!='anim/'+key+'.anm' or not r['host_readback']:raise ValueError('invalid prior independent native readback')
        register('MarvelNative',path,root/path,(n['bytes'],n['sha256']))
        for s in n['sheets']:
            path=canon(s['path']);register('MarvelNative',path,root/path,(s['bytes'],s['sha256']))
    register('MarvelNative','manifest/ProductAssets.manb',manb)
    for r,sub in a.native_dir:
        sub=str(sub);base=r if sub=='.' else r/canon(sub)
        if not base.is_dir() or base.is_symlink():raise ValueError(f'missing native root {base}')
        count=0
        for p in sorted(base.rglob('*')):
            if p.is_file():
                register('MarvelNative',p.relative_to(r).as_posix(),p);count+=1
        if not count:raise ValueError(f'empty native root {base}')
    for key,p in a.native_file:register('MarvelNative',str(key),p)
    if not files:raise ValueError('empty private content closure')
    dest.mkdir(parents=True)
    for key,(p,n,h) in sorted(files.items()):
        q=dest/key;q.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(p,q)
        if file_sha(q)!=(n,h):raise ValueError(f'private output changed {key}')
    receipt={'scope':'private product staging only, no XBE, boot, native GPU or source worker readiness',
             'actual_master_sha256':a.master_sha256,'actual_master_sets':len(rows),
             'files':{k:{'extent':n,'sha256':h} for k,(_,n,h) in sorted(files.items())}}
    a.receipt.write_text(json.dumps(receipt,indent=2)+'\n')
    for side in ('Marvel','MarvelNative'):
        v=[r for k,r in receipt['files'].items() if k.startswith(side+'/')]
        print(side,len(v),'files',sum(r['extent'] for r in v),'bytes')
    print('Private content receipt',a.receipt.stat().st_size,file_sha(a.receipt)[1])

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for arg in ('original','destination','receipt'):p.add_argument(arg,type=Path)
    p.add_argument('--master',type=Path,nargs=3,required=True,metavar=('NATIVE_ROOT','MANB','VERIFIED_RECEIPT'))
    p.add_argument('--master-sha256',required=True)
    p.add_argument('--source-readback',type=Path,action='append',default=[])
    p.add_argument('--source-file',action='append',default=[])
    p.add_argument('--native-dir',type=Path,nargs=2,action='append',default=[])
    p.add_argument('--native-file',type=Path,nargs=2,action='append',default=[])
    stage(p.parse_args())
