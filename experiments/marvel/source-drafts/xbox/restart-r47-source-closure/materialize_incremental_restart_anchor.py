#!/usr/bin/env python3
"""Restore exact staged source from pinned Git blob cache and UTF-8 source-only delta text. No network or build."""
import argparse,hashlib,json,pathlib,os
P=pathlib.Path
def sha(b):return hashlib.sha256(b).hexdigest()
def git(b):return hashlib.sha1(b'blob '+str(len(b)).encode()+b'\0'+b).hexdigest()
def verify_file(root,entry):
 n=entry['name']
 if P(n).name!=n:raise ValueError(n)
 p=root/n
 if p.is_symlink() or not p.is_file():raise ValueError(n)
 b=p.read_bytes()
 if len(b)!=entry['size'] or sha(b)!=entry['sha256']:raise ValueError('part hash '+n)
 return b
def main():
 a=argparse.ArgumentParser();a.add_argument('--anchor',required=True);a.add_argument('--base-anchor',required=True);a.add_argument('--base-stage');a.add_argument('--blob-cache',required=True);a.add_argument('--output',required=True);a.add_argument('--plan-only',action='store_true');args=a.parse_args()
 root=P(args.anchor);cache=P(args.blob_cache);out=P(args.output)
 meta=json.loads((root/'ANCHOR.json').read_text())
 if meta['version']!=2:raise ValueError('version')
 rows=[]
 for x in meta['index_parts']:rows.extend(json.loads(l) for l in verify_file(root,x).decode().splitlines())
 chunks={x['name']:verify_file(root,x) for x in meta['source_chunks']}
 if len(rows)!=meta['record_count'] or len({x['path'] for x in rows})!=len(rows):raise ValueError('rows')
 if args.plan_only:
  plan={x['git_blob']:x['repo_path'] for x in rows if x['kind']=='pinned_blob'}
  for g,p in sorted(plan.items()):print(f"{g}\t{meta['pinned_ref']}\t{p}")
  return
 
 if not args.base_stage:raise ValueError('verified base stage required')
 parent=P(args.base_anchor);base=P(args.base_stage);pb=(parent/'ANCHOR.json').read_bytes();pm=json.loads(pb)
 if sha(pb)!=meta['parent_anchor_sha256'] or pm['expected_sha256']!=meta['parent_expected_sha256'] or pm['record_count']!=2235:raise ValueError('parent identity')
 parent_rows=0
 for entry in pm['index_parts']:
  for l in verify_file(parent,entry).decode().splitlines():
   x=json.loads(l);q=P(x['path'])
   if q.is_absolute() or '..' in q.parts:raise ValueError('parent path')
   f=base/q
   if f.is_symlink() or not f.is_file():raise ValueError('parent missing')
   b=f.read_bytes()
   if sha(b)!=x['sha256'] or git(b)!=x['git_blob'] or len(b)!=x['size']:raise ValueError('parent source '+x['path'])
   parent_rows+=1
 if parent_rows!=pm['record_count']:raise ValueError('parent count')
 if out.exists():
  if out.is_symlink() or any(out.iterdir()):raise ValueError('output must be empty')
 else:out.mkdir(parents=True)
 # Validate all bytes before publication. Only source paths, no binary/media.
 values=[]
 for x in rows:
  q=P(x['path'])
  if q.is_absolute() or '..' in q.parts or q.suffix not in {'.c','.h','.inl','.inc','.pica'} or q.parts[0] not in ('egr-stage','xbox'):raise ValueError(str(q))
  if x['kind']=='base_source':
   qbase=P(x['base_path'])
   if qbase.is_absolute() or '..' in qbase.parts:raise ValueError('base path')
   f=base/qbase
   if f.is_symlink() or not f.is_file():raise ValueError('base missing')
   b=f.read_bytes()
  elif x['kind']=='pinned_blob':
   f=cache/x['git_blob']
   if f.is_symlink() or not f.is_file():raise ValueError('missing pinned blob '+x['git_blob']+' '+x['repo_path'])
   b=f.read_bytes()
  elif x['kind']=='source_delta':
   bb=[]
   for r in x['parts']:
    c=chunks[r['chunk']];o=r['offset'];n=r['size']
    if o<0 or n<0 or o+n>len(c):raise ValueError('delta bounds')
    bb.append(c[o:o+n])
   b=b''.join(bb)
  else:raise ValueError(x['kind'])
  if len(b)!=x['size'] or sha(b)!=x['sha256'] or git(b)!=x['git_blob']:raise ValueError('source hash '+x['path'])
  b.decode('utf-8')
  if x['mode'] not in ('100644','100755'):raise ValueError('mode')
  values.append((q,b,0o755 if x['mode']=='100755' else 0o644))
 for q,b,m in values:
  f=out/q;f.parent.mkdir(parents=True,exist_ok=True);f.write_bytes(b);f.chmod(m)
 # Independent full staged manifest and source-mode readback.
 check=[]
 for x in rows:
  f=out/x['path'];b=f.read_bytes();m='100755' if f.stat().st_mode&0o111 else '100644'
  if sha(b)!=x['sha256'] or git(b)!=x['git_blob'] or m!=x['mode']:raise ValueError('readback '+x['path'])
  check.append(f"{sha(b)}  {x['path']}")
 expected=('\n'.join(check)+'\n').encode()
 if sha(expected)!=meta['expected_sha256']:raise ValueError('manifest readback')
 print(json.dumps({'verified':len(rows),'manifest_sha256':sha(expected),'base_rows':meta['base_rows'],'pinned_rows':meta['pinned_rows'],'delta_rows':meta['delta_rows'],'missing':0,'differing':0}))
if __name__=='__main__':main()
