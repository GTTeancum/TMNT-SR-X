#!/usr/bin/env python3
"""Apply exact 22 source-only R78 deltas to independently verified R76 source."""
import argparse,hashlib,json,pathlib
P=pathlib.Path
def sha(b):return hashlib.sha256(b).hexdigest()
def git(b):return hashlib.sha1(b'blob '+str(len(b)).encode()+b'\0'+b).hexdigest()
def safe(name):
 q=P(name)
 if q.is_absolute() or '..' in q.parts or q.parts[0] not in ('egr-stage','xbox') or q.suffix not in {'.c','.h','.inl','.inc','.pica'}:raise ValueError(name)
 return q
def modes(p,expect):
 b=p.read_bytes()
 if sha(b)!=expect:raise ValueError('mode manifest')
 r={}
 for l in b.decode().splitlines():
  m,n=l.split('\t',1);safe(n)
  if m not in ('100644','100755') or n in r:raise ValueError(n)
  r[n]=m
 return r
def main():
 a=argparse.ArgumentParser();a.add_argument('--anchor',required=True);a.add_argument('--base-anchor',required=True);a.add_argument('--base-stage',required=True);a.add_argument('--output',required=True);args=a.parse_args()
 root=P(args.anchor);parent=P(args.base_anchor);base=P(args.base_stage);out=P(args.output)
 meta=json.loads((root/'ANCHOR.json').read_text());pb=(parent/'ANCHOR.json').read_bytes();pm=json.loads(pb)
 old=(parent/'PROLOGUE-RENDERER-PIXEL-CIRCLE-STAGED-SOURCE-SHA256SUMS').read_bytes()
 if meta['version']!=1 or sha(pb)!=meta['parent_anchor_sha256'] or sha(old)!=meta['parent_expected_sha256'] or pm['expected_sha256']!=meta['parent_expected_sha256'] or pm['record_count']!=2360:raise ValueError('parent')
 bm=modes(root/'BASE-MODES.tsv',meta['base_modes_sha256']);tm=modes(root/'TARGET-MODES.tsv',meta['target_modes_sha256'])
 rows={}
 for l in old.decode().splitlines():
  h,n=l.split('  ',1);f=base/safe(n)
  if f.is_symlink() or not f.is_file():raise ValueError('parent missing')
  b=f.read_bytes();m='100755' if f.stat().st_mode&0o111 else '100644'
  if sha(b)!=h or bm[n]!=m:raise ValueError('parent source '+n)
  rows[n]=(b,m)
 if len(rows)!=meta['parent_count'] or len(rows)!=len(bm):raise ValueError('parent count')
 for x in meta['changes']:
  safe(x['path']);n=x['name']
  if P(n).name!=n:raise ValueError(n)
  f=root/n
  if f.is_symlink() or not f.is_file():raise ValueError(n)
  b=f.read_bytes();b.decode('utf-8')
  if sha(b)!=x['sha256'] or git(b)!=x['git_blob'] or len(b)!=x['size'] or x['mode'] not in ('100644','100755'):raise ValueError(n)
  rows[x['path']]=(b,x['mode'])
 expected=(root/'PROLOGUE-BINARY-READERS-ROW7-STAGED-SOURCE-SHA256SUMS').read_bytes()
 if sha(expected)!=meta['expected_sha256'] or len(rows)!=meta['record_count'] or len(meta['changes'])!=22:raise ValueError('manifest')
 check=[]
 for l in expected.decode().splitlines():
  h,n=l.split('  ',1);safe(n);b,m=rows[n]
  if sha(b)!=h or tm[n]!=m:raise ValueError(n)
  check.append(n)
 if len(set(check))!=len(rows) or len(tm)!=len(rows):raise ValueError('row set')
 if out.exists():
  if out.is_symlink() or any(out.iterdir()):raise ValueError('output not empty')
 else:out.mkdir(parents=True)
 for n in check:
  b,m=rows[n];f=out/n;f.parent.mkdir(parents=True,exist_ok=True);f.write_bytes(b);f.chmod(0o755 if m=='100755' else 0o644)
  if f.read_bytes()!=b or ('100755' if f.stat().st_mode&0o111 else '100644')!=m:raise ValueError('readback '+n)
 actual=('\n'.join(f'{sha((out/n).read_bytes())}  {n}' for n in check)+'\n').encode()
 if sha(actual)!=meta['expected_sha256']:raise ValueError('readback manifest')
 print(json.dumps({'verified':len(rows),'manifest_sha256':sha(actual),'changed_or_new':len(meta['changes']),'missing':0,'differing':0}))
if __name__=='__main__':main()
