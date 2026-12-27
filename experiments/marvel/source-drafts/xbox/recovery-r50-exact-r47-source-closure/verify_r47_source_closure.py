#!/usr/bin/env python3
"""Prospective exact staged source inventory; no compile or runtime authority."""
import argparse, hashlib, pathlib, re, json, os, collections
p=argparse.ArgumentParser();p.add_argument('manifest',type=pathlib.Path)
p.add_argument('roots',nargs='+',type=pathlib.Path);p.add_argument('--projection',type=pathlib.Path);p.add_argument('--report',type=pathlib.Path)
a=p.parse_args()
def sha(f):
 with f.open('rb') as q:return hashlib.file_digest(q,'sha256').hexdigest()
rows={}
for ln in a.manifest.read_text().splitlines():
 m=re.fullmatch(r'([0-9a-f]{64})  ((?:egr-stage|xbox)/.+)',ln)
 if not m:raise ValueError('malformed actual source manifest row')
 h,n=m.groups();relative=pathlib.PurePosixPath(n)
 if relative.is_absolute() or '..' in relative.parts or n in rows:raise ValueError('bad source path or duplicate')
 rows[n]=h
wanted=set(rows.values());idx=collections.defaultdict(list)
for root in a.roots:
 for f in sorted(root.rglob('*')):
  if not f.is_file() or f.is_symlink() or f.suffix not in ('.c','.h','.inl','.inc'):continue
  h=sha(f)
  if h in wanted:idx[h].append(f)
matched={};missing=[]
for n,h in rows.items():
 candidates=idx.get(h,[])
 if not candidates:missing.append(n);continue
 # Prefer same path suffix, then exact canonical/draft match. Byte digest is absolute authority.
 preferred=next((f for f in candidates if str(f).endswith(n.removeprefix('egr-stage/'))),candidates[0])
 if sha(preferred)!=h:raise ValueError('source changed during prospective inventory')
 if a.projection:
  dest=a.projection/n;dest.parent.mkdir(parents=True,exist_ok=True)
  if dest.is_symlink():raise ValueError('refuse target symlink')
  if dest.exists():
   if sha(dest)!=h:raise ValueError('refuse differing existing exact projection path: '+n)
  else:
   b=preferred.read_bytes();assert hashlib.sha256(b).hexdigest()==h
   tmp=dest.with_name(dest.name+'.verify-tmp');tmp.write_bytes(b);os.replace(tmp,dest)
 matched[n]={'expected_sha256':h,'source_exact_sha256_match':str(preferred)}
summary={'expected_source_rows':len(rows),'exact_matched_rows':len(matched),'missing_rows':len(missing),'source_paths_by_actual_sha':matched,'missing_source_paths':missing,'compile_claim':False,'guest_claim':False}
if a.report:a.report.write_text(json.dumps(summary,indent=2)+'\n')
print('exact expected staged source SHA bytes',len(matched),'/',len(rows),'pending',len(missing),'(not actual replay or compile)')
