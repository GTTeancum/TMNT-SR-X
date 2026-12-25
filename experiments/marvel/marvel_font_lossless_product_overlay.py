"""Make a distinct private full product root using a verified font-only overlay.
Never overwrite the prior approved root. Verify all original, native and new
manifest file identities against exact private receipts; only 593 native font
slices and 9 corresponding MFNB may differ. No guest speed/residency claim.
"""
import argparse, hashlib, json, os
from pathlib import Path
import shutil

def sha(p):
    h=hashlib.sha256()
    with p.open('rb') as f:
        for b in iter(lambda:f.read(1024*1024),b''):h.update(b)
    return h.hexdigest()
def canonical(k):
    if not k or '\\' in k or any(x in ('','.','..') for x in k.split('/')):raise ValueError(k)
    return Path(k)
def verify(p,m):
    if not p.is_file() or p.is_symlink() or p.stat().st_size!=m['extent'] or sha(p)!=m['sha256']:raise ValueError('physical extent/hash mismatch '+str(p))
def overlay(base,baseline,candidate,out,receipt):
    if out.exists() or receipt.exists():raise ValueError('private output must be new')
    old=json.loads(baseline.read_text());c=json.loads((candidate/'candidate.private.json').read_text()); files=old['files']; new={}
    if old['actual_master_sets']!=100 or c['exact_slices']!=593 or len(c['slices'])!=593 or len(c['manifests'])!=9:raise ValueError('wrong scope')
    for row in c['slices']+c['manifests']:
        k='MarvelNative/'+row.get('key',row.get('path','')); p=canonical(k)
        if k in new or k not in files or not (k.startswith('MarvelNative/font/') or k.startswith('MarvelNative/manifest/ScopeFont')):raise ValueError(k)
        b={'extent':row.get('old_bytes',row.get('bytes')),'sha256':row['old_sha256']};n={'extent':row.get('new_bytes',row.get('bytes')),'sha256':row['new_sha256']}
        if files[k]!=b:raise ValueError('prior approved file differs '+k)
        verify(candidate/p,n);new[k]=n
    if len(new)!=602:raise ValueError('incomplete font overlay')
    actual={str(p.relative_to(base)) for p in base.rglob('*') if p.is_file()}
    if actual!=set(files):raise ValueError('original exact file inventory differs')
    out.mkdir(); allfiles={}
    for i,(k,m) in enumerate(sorted(files.items())):
        p=canonical(k);src=base/p;verify(src,m)
        dest=out/p;dest.parent.mkdir(parents=True,exist_ok=True)
        # Explicit hardlinks only for read-only staging of unchanged files;
        # write no files through linked paths, and copy replaced files from
        # the independent candidate, never edit baseline.
        if k in new:shutil.copyfile(candidate/p,dest)
        else:os.link(src,dest)
        allfiles[k]=new.get(k,m);verify(dest,allfiles[k])
        if (i+1)%250==0:print('strict independent full product file identities',i+1,flush=True)
    if set(str(p.relative_to(out)) for p in out.rglob('*') if p.is_file())!=set(allfiles):raise ValueError('candidate inventory differs')
    report={'scope':'private optional complete product root; exact LZ11 font-only physical replacement; no guest boot/GPU/playback claim','actual_master_sha256':old['actual_master_sha256'],'actual_master_sets':old['actual_master_sets'],'prior_inventory_sha256':sha(baseline),'font_candidate_receipt_sha256':sha(candidate/'candidate.private.json'),'files':allfiles}
    receipt.write_text(json.dumps(report,indent=2,sort_keys=True)+'\n');print('actual exact staged full file count',len(allfiles),'changed',len(new),'receipt',sha(receipt),flush=True)
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for x in ('base','baseline','candidate','out','receipt'):p.add_argument(x,type=Path)
    a=p.parse_args();overlay(a.base,a.baseline,a.candidate,a.out,a.receipt)
